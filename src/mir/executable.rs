//! Pre-optimization executable MIR. The evaluator sees no HIR expressions.
//! Local and temporary registers share a typed namespace within each function.
use crate::hir::{Block, Elem, Expr, Id, Kind, Literal, Program, Stmt, Type};
use std::{collections::BTreeMap, rc::Rc};
mod buffers;
mod machine;
mod services;
mod smt;
mod verify;
mod x64;
pub use machine::{Failure, Report};

type Reg = usize;
type Pc = usize;

#[derive(Debug, Clone, Copy, PartialEq, Eq)]
enum Ty {
    I32,
    I64,
    F64,
    Ref(Elem),
    Bool,
    Text,
    Bytes,
    Gc,
    Weak,
    Channel,
    Buffer(Elem),
    Record(usize),
    Unit,
}
fn ty(t: Type) -> Result<Ty, String> {
    Ok(match t {
        Type::I32 | Type::Tag(_) => Ty::I32,
        Type::Record(i, _) => Ty::Record(i),
        Type::Vector(elem) | Type::Array(elem) | Type::View(elem, _) => Ty::Buffer(elem),
        Type::F64 => Ty::F64,
        Type::Ref(elem, _) => Ty::Ref(elem),
        Type::Gc => Ty::Gc,
        Type::Weak => Ty::Weak,
        Type::Channel => Ty::Channel,
        Type::I64 => Ty::I64,
        Type::Bool => Ty::Bool,
        Type::Str | Type::Borrow | Type::Owned => Ty::Text,
        Type::Void => Ty::Unit,
        Type::Bytes => Ty::Bytes,
    })
}

#[derive(Debug, Clone, PartialEq, Eq, PartialOrd, Ord)]
enum Value {
    Int(i64),
    Float(u64),
    Ref(usize, Reg, Rc<[usize]>),
    Bool(bool),
    Text(Rc<str>),
    Handle(usize),
    Channel(
        Rc<std::cell::RefCell<std::collections::VecDeque<i64>>>,
        usize,
    ),
    Buffer(buffers::Buffer),
    Record(Rc<[Value]>),
    Variant(usize, Rc<Value>),
    Unit,
}

#[derive(Debug)]
enum Op {
    Const(Reg, Value),
    Copy(Reg, Reg),
    Address(Reg, Reg, Vec<usize>),
    Load(Reg, Reg),
    StoreRef(Reg, Reg),
    NegFloat(Reg, Reg),
    Service(Reg, String, Vec<Reg>),
    Array(Reg, Vec<Reg>, Option<Reg>),
    Slice(Reg, Reg, Reg, Reg),
    Count(Reg, Reg, bool),
    Index(Reg, Reg, Reg),
    Write(Reg, Reg, Reg),
    Vector(Reg, String, Vec<Reg>, Option<Reg>),
    Take(Reg, Reg, usize),
    Pack(Reg, Vec<Reg>),
    Variant(Reg, usize, Option<Reg>),
    Field(Reg, Reg, Vec<usize>),
    ParseInt(Reg, Reg),
    Length(Reg, Reg, bool),
    Binary(Reg, String, Reg, Reg),
    Not(Reg, Reg),
    Arg(Reg, Reg, Reg),
    Call(Reg, Id, Vec<Reg>),
    Out(Vec<Reg>, bool),
    Assert(Reg),
    Acquire(Reg, Reg),
    Move(Reg, Reg),
    DropIfLive(Reg),
    Branch(Reg, bool, Pc),
    Jump(Pc),
    Ret(Option<Reg>),
    Unreachable,
}

#[derive(Debug)]
struct Inst {
    line: usize,
    op: Op,
}
#[derive(Debug)]
struct Function {
    guard: Option<usize>,
    params: usize,
    result: Ty,
    types: Vec<Ty>,
    code: Vec<Inst>,
}
#[derive(Debug)]
struct Layout {
    tagged: bool,
    fields: Vec<Option<Ty>>,
}
#[derive(Debug)]
pub struct Image {
    layouts: Vec<Layout>,
    main: Id,
    functions: BTreeMap<Id, Function>,
}

#[derive(Default)]
struct Loop {
    depth: usize,
    breaks: Vec<Pc>,
    continues: Vec<Pc>,
}
struct Builder<'a> {
    lines: &'a [usize],
    f: Function,
    locals: BTreeMap<Id, Reg>,
    owners: Vec<Reg>,
    loops: Vec<Loop>,
}

#[derive(Debug)]
pub enum LowerError {
    Unsupported(String),
    Invalid(String),
}

pub fn lower(program: &Program, source: &str) -> Result<Image, LowerError> {
    let image = build(program, source).map_err(LowerError::Unsupported)?;
    image.verify().map_err(LowerError::Invalid)?;
    Ok(image)
}

fn build(program: &Program, source: &str) -> Result<Image, String> {
    let lines: Vec<_> = source.match_indices('\n').map(|(pos, _)| pos).collect();
    let mut main = None;
    let mut functions = BTreeMap::new();
    for f in &program.functions {
        let id = f.name.pos;
        if !program.reachable.contains(&id) {
            continue;
        }
        if f.name.text == "main" {
            main = Some(id);
        }
        let mut b = Builder {
            lines: &lines,
            locals: BTreeMap::new(),
            owners: vec![],
            loops: vec![],
            f: Function {
                guard: program.recursive.contains(&id).then(|| {
                    program
                        .external
                        .get(&id)
                        .map_or_else(|| 1 + lines.partition_point(|p| *p < id), |d| d.line)
                }),
                params: f.args.len(),
                result: ty(f.result)?,
                types: vec![],
                code: vec![],
            },
        };
        for &(id, t) in &f.args {
            if t == Type::Owned {
                return Err("parâmetro String por valor".into());
            }
            b.local(id, ty(t)?);
        }
        b.block(&f.body)?;
        b.emit(
            f.name.pos,
            if f.result == Type::Void {
                Op::Ret(None)
            } else {
                Op::Unreachable
            },
        );
        functions.insert(id, b.f);
    }
    let layouts = program
        .records
        .iter()
        .map(|record| Layout {
            tagged: record.tagged,
            fields: record.fields.iter().map(|(_, t)| ty(*t).ok()).collect(),
        })
        .collect();
    Ok(Image {
        layouts,
        main: main.ok_or("main ausente")?,
        functions,
    })
}

impl Builder<'_> {
    fn reg(&mut self, t: Ty) -> Reg {
        let r = self.f.types.len();
        self.f.types.push(t);
        r
    }
    fn local(&mut self, id: Id, t: Ty) -> Reg {
        let r = self.reg(t);
        self.locals.insert(id, r);
        r
    }
    fn lookup(&self, id: Id) -> Result<Reg, String> {
        self.locals
            .get(&id)
            .copied()
            .ok_or_else(|| format!("local ausente em {id}"))
    }
    fn emit(&mut self, pos: usize, op: Op) -> Pc {
        let pc = self.f.code.len();
        let line = 1 + self.lines.partition_point(|p| *p < pos);
        self.f.code.push(Inst { line, op });
        pc
    }
    fn patch(&mut self, pc: Pc) {
        let target = self.f.code.len();
        match &mut self.f.code[pc].op {
            Op::Jump(p) | Op::Branch(_, _, p) => *p = target,
            _ => unreachable!(),
        }
    }
    fn args(&mut self, args: &[Expr]) -> Result<Vec<Reg>, String> {
        args.iter().map(|a| self.expr(a)).collect()
    }
    fn expr(&mut self, e: &Expr) -> Result<Reg, String> {
        let t = ty(e.ty)?;
        let r = self.reg(t);
        let op = match &e.kind {
            Kind::Literal(Literal::Float(x)) => Op::Const(r, Value::Float(x.to_bits())),
            Kind::Address(id) => Op::Address(r, self.lookup(*id)?, vec![]),
            Kind::Deref(id) => Op::Load(r, self.lookup(*id)?),
            Kind::Field(id, path) if matches!(t, Ty::Ref(_)) => {
                Op::Address(r, self.lookup(*id)?, path.clone())
            }
            Kind::Literal(Literal::Int(n)) => Op::Const(r, Value::Int(*n)),
            Kind::Literal(Literal::Bool(v)) => Op::Const(r, Value::Bool(*v)),
            Kind::Literal(Literal::Text(s)) => Op::Const(r, Value::Text(s.as_str().into())),
            Kind::Transfer(id) => Op::Move(r, self.lookup(*id)?),
            Kind::TakeString(id, i) => Op::Take(r, self.lookup(*id)?, *i),
            Kind::Len(base) => Op::Count(r, self.expr(base)?, false),
            Kind::Capacity(base) => Op::Count(r, self.expr(base)?, true),
            Kind::Slice(id, lo, hi) => {
                Op::Slice(r, self.lookup(*id)?, self.expr(lo)?, self.expr(hi)?)
            }
            Kind::Index(id, index) => Op::Index(r, self.lookup(*id)?, self.expr(index)?),
            Kind::Record(items) => Op::Pack(r, self.args(items)?),
            Kind::Field(id, path) => Op::Field(r, self.lookup(*id)?, path.clone()),
            Kind::Variant(i, payload) => {
                Op::Variant(r, *i, payload.as_ref().map(|v| self.expr(v)).transpose()?)
            }
            Kind::ParseInt(text) => Op::ParseInt(r, self.expr(text)?),
            Kind::Builtin(name, items)
                if matches!(name.as_str(), "text_bytes" | "text_chars") && items.len() == 1 =>
            {
                Op::Length(r, self.expr(&items[0])?, *name == "text_chars")
            }
            Kind::Builtin(name, items) if services::signature(name).is_some() => {
                Op::Service(r, name.clone(), self.args(items)?)
            }
            Kind::Parallel(id, args, name) if name == "spawn" => {
                let channel = self.expr(&args[0])?;
                let x = self.expr(&args[1])?;
                self.emit(e.pos, Op::Service(r, "task_space".into(), vec![channel]));
                let skip = self.emit(e.pos, Op::Branch(r, false, 0));
                let y = self.reg(Ty::I32);
                self.emit(e.pos, Op::Call(y, *id, vec![x]));
                self.emit(e.pos, Op::Service(r, "task_send".into(), vec![channel, y]));
                self.patch(skip);
                return Ok(r);
            }
            Kind::Parallel(id, args, kind) => {
                // Serial oracle. Even any/all must evaluate every callback:
                // the native reduction may trap in the remainder of the range.
                let regs = self.args(args)?;
                let [i, end, _] = regs[..] else {
                    return Err("redução inválida".into());
                };
                let unit = self.reg(Ty::Unit);
                self.emit(e.pos, Op::Service(unit, "reduce_bounds".into(), regs));
                let identity = match kind.as_str() {
                    "sum" | "count" => Value::Int(0),
                    "any" | "all" => Value::Bool(kind == "all"),
                    _ => return Err("redução desconhecida".into()),
                };
                self.emit(e.pos, Op::Const(r, identity));
                let test = self.reg(Ty::Bool);
                let one = self.reg(Ty::I32);
                self.emit(e.pos, Op::Const(one, Value::Int(1)));
                let head = self.emit(e.pos, Op::Binary(test, "<".into(), i, end));
                let exit = self.emit(e.pos, Op::Branch(test, false, 0));
                let next = self.reg(if kind == "sum" { Ty::I32 } else { Ty::Bool });
                self.emit(e.pos, Op::Call(next, *id, vec![i]));
                self.emit(
                    e.pos,
                    Op::Service(r, format!("reduce_{kind}"), vec![r, next]),
                );
                self.emit(e.pos, Op::Binary(i, "+".into(), i, one));
                self.emit(e.pos, Op::Jump(head));
                self.patch(exit);
                return Ok(r);
            }
            Kind::Local(id) => Op::Copy(r, self.lookup(*id)?),
            Kind::Unary(op, x) if op == "!" => Op::Not(r, self.expr(x)?),
            Kind::Unary(op, x) if op == "-" && t == Ty::F64 => Op::NegFloat(r, self.expr(x)?),
            Kind::Unary(op, x) if op == "-" => {
                let zero = self.reg(t);
                self.emit(e.pos, Op::Const(zero, Value::Int(0)));
                Op::Binary(r, op.clone(), zero, self.expr(x)?)
            }
            Kind::Binary(op, a, b) if op == "&&" || op == "||" => {
                let left = self.expr(a)?;
                self.emit(e.pos, Op::Copy(r, left));
                let skip = self.emit(e.pos, Op::Branch(r, op == "||", 0));
                let right = self.expr(b)?;
                self.emit(e.pos, Op::Copy(r, right));
                self.patch(skip);
                return Ok(r);
            }
            Kind::Binary(op, a, b) => Op::Binary(r, op.clone(), self.expr(a)?, self.expr(b)?),
            Kind::Arg(i, fallback) => Op::Arg(r, self.expr(i)?, self.expr(fallback)?),
            Kind::Call(f, args) => Op::Call(r, *f, self.args(args)?),
            _ => return Err(format!("expressão em byte {}", e.pos)),
        };
        self.emit(e.pos, op);
        Ok(r)
    }
    fn cleanup(&mut self, depth: usize) {
        for i in (depth..self.owners.len()).rev() {
            self.emit(0, Op::DropIfLive(self.owners[i]));
        }
    }
    // Literal conditions also determine reachability in the ownership graph.
    // In particular an unconditional loop has no implicit edge to function exit.
    fn branch_false(&mut self, cond: &Expr) -> Result<Option<Pc>, String> {
        let op = match cond.kind {
            Kind::Literal(Literal::Bool(true)) => return Ok(None),
            Kind::Literal(Literal::Bool(false)) => Op::Jump(0),
            _ => Op::Branch(self.expr(cond)?, false, 0),
        };
        Ok(Some(self.emit(cond.pos, op)))
    }
    fn loop_body(&mut self, body: &Block) -> Result<Vec<Pc>, String> {
        self.loops.push(Loop {
            depth: self.owners.len(),
            ..Default::default()
        });
        self.block(body)?;
        let jumps = self.loops.pop().unwrap();
        for pc in jumps.continues {
            self.patch(pc);
        }
        Ok(jumps.breaks)
    }
    fn block(&mut self, body: &Block) -> Result<(), String> {
        let depth = self.owners.len();
        for s in body {
            match s {
                Stmt::Adopt(id, src, pos) => {
                    let x = self.lookup(*src)?;
                    let tmp = self.reg(Ty::Gc);
                    let d = self.local(*id, Ty::Gc);
                    self.emit(*pos, Op::Service(tmp, "adopt".into(), vec![x]));
                    self.emit(*pos, Op::Service(d, "root".into(), vec![tmp]));
                    self.owners.push(d);
                }
                Stmt::Array(id, elem, items, count) => {
                    let args = self.args(items)?;
                    let n = count.as_ref().map(|v| self.expr(v)).transpose()?;
                    let dst = self.local(*id, ty(Type::Array(*elem))?);
                    self.owners.push(dst);
                    self.emit(*id, Op::Array(dst, args, n));
                }
                Stmt::VectorOp {
                    owner,
                    elem,
                    op,
                    args,
                    pos,
                    result,
                } => {
                    let base = self.lookup(*owner)?;
                    let args = self.args(args)?;
                    let dst = result
                        .map(|id| ty(elem.ty()).map(|t| self.local(id, t)))
                        .transpose()?;
                    self.emit(*pos, Op::Vector(base, op.clone(), args, dst));
                }
                Stmt::Write(dest, op, rhs)
                    if matches!(dest.kind, Kind::Deref(_) | Kind::Field(..)) =>
                {
                    let ptr = match &dest.kind {
                        Kind::Deref(id) => self.lookup(*id)?,
                        Kind::Field(id, path) => {
                            let addr =
                                self.reg(Ty::Ref(dest.ty.scalar().ok_or("campo não escalar")?));
                            self.emit(dest.pos, Op::Address(addr, self.lookup(*id)?, path.clone()));
                            addr
                        }
                        _ => unreachable!(),
                    };
                    let old = self.reg(ty(dest.ty)?);
                    if op.text != "=" {
                        self.emit(dest.pos, Op::Load(old, ptr));
                    }
                    let mut value = self.expr(rhs)?;
                    if op.text != "=" {
                        let combined = self.reg(ty(dest.ty)?);
                        self.emit(
                            op.pos,
                            Op::Binary(combined, op.text[..1].into(), old, value),
                        );
                        value = combined;
                    }
                    self.emit(dest.pos, Op::StoreRef(ptr, value));
                }
                Stmt::Write(dest, op, rhs) if matches!(dest.kind, Kind::Index(..)) => {
                    let Kind::Index(id, index) = &dest.kind else {
                        unreachable!()
                    };
                    let base = self.lookup(*id)?;
                    let i = self.expr(index)?;
                    // Snapshot and check the place before any RHS effects, including plain assignment.
                    let old = self.reg(ty(dest.ty)?);
                    self.emit(dest.pos, Op::Index(old, base, i));
                    let mut value = self.expr(rhs)?;
                    if op.text != "=" {
                        let combined = self.reg(ty(dest.ty)?);
                        self.emit(
                            op.pos,
                            Op::Binary(combined, op.text[..1].into(), old, value),
                        );
                        value = combined;
                    }
                    self.emit(dest.pos, Op::Write(base, i, value));
                }
                Stmt::Let(id, e) | Stmt::Store(id, e) => {
                    let src = self.expr(e)?;
                    let dst = if matches!(s, Stmt::Let(..)) {
                        self.local(*id, ty(e.ty)?)
                    } else {
                        self.lookup(*id)?
                    };
                    if e.ty == Type::Gc {
                        self.owners.push(dst);
                        self.emit(e.pos, Op::Service(dst, "root".into(), vec![src]));
                    } else if e.ty == Type::Channel {
                        self.owners.push(dst);
                        self.emit(e.pos, Op::Copy(dst, src));
                    } else if matches!(e.ty, Type::Owned | Type::Record(_, true)) {
                        self.owners.push(dst);
                        self.emit(e.pos, Op::Move(dst, src));
                    } else {
                        self.emit(e.pos, Op::Copy(dst, src));
                    }
                }
                Stmt::Allocate(id, e) => {
                    let src = self.expr(e)?;
                    let dst = self.local(*id, Ty::Text);
                    self.owners.push(dst);
                    self.emit(*id, Op::Acquire(dst, src));
                }
                Stmt::Move(id, src, pos, kind) => {
                    let src = self.lookup(*src)?;
                    let dst = self.local(*id, ty(*kind)?);
                    self.owners.push(dst);
                    self.emit(*pos, Op::Move(dst, src));
                }
                Stmt::Eval(e) => {
                    self.expr(e)?;
                }
                Stmt::Out(args, nl) => {
                    let regs = self.args(args)?;
                    self.emit(args.first().map_or(0, |x| x.pos), Op::Out(regs, *nl));
                }
                Stmt::Assert(e) => {
                    let r = self.expr(e)?;
                    self.emit(e.pos, Op::Assert(r));
                }
                Stmt::Return(e) => {
                    let r = e.as_ref().map(|x| self.expr(x)).transpose()?;
                    self.cleanup(0);
                    self.emit(e.as_ref().map_or(0, |x| x.pos), Op::Ret(r));
                }
                Stmt::Chain(arms, tail) => {
                    let mut exits = Vec::with_capacity(arms.len());
                    for (cond, body) in arms {
                        let other = self.branch_false(cond)?;
                        self.block(body)?;
                        exits.push(self.emit(cond.pos, Op::Jump(0)));
                        if let Some(pc) = other {
                            self.patch(pc);
                        }
                    }
                    self.block(tail)?;
                    for pc in exits {
                        self.patch(pc);
                    }
                }
                Stmt::If(cond, a, b) => {
                    let other = self.branch_false(cond)?;
                    self.block(a)?;
                    let end = self.emit(cond.pos, Op::Jump(0));
                    if let Some(pc) = other {
                        self.patch(pc);
                    }
                    self.block(b)?;
                    self.patch(end);
                }
                Stmt::While(cond, body) => {
                    let head = self.f.code.len();
                    let exit = self.branch_false(cond)?;
                    let breaks = self.loop_body(body)?;
                    self.emit(cond.pos, Op::Jump(head));
                    if let Some(pc) = exit {
                        self.patch(pc);
                    }
                    for pc in breaks {
                        self.patch(pc);
                    }
                }
                Stmt::For(id, start, end, inclusive, body) => {
                    let lo = self.expr(start)?;
                    let hi = self.expr(end)?;
                    let t = ty(start.ty)?;
                    let i = self.local(*id, t);
                    let test = self.reg(Ty::Bool);
                    let one = self.reg(t);
                    self.emit(*id, Op::Copy(i, lo));
                    self.emit(*id, Op::Const(one, Value::Int(1)));
                    let cmp = if *inclusive { "<=" } else { "<" };
                    let head = self.emit(*id, Op::Binary(test, cmp.into(), i, hi));
                    let mut exits = vec![self.emit(*id, Op::Branch(test, false, 0))];
                    exits.extend(self.loop_body(body)?);
                    if *inclusive {
                        self.emit(*id, Op::Binary(test, "==".into(), i, hi));
                        exits.push(self.emit(*id, Op::Branch(test, true, 0)));
                    }
                    self.emit(*id, Op::Binary(i, "+".into(), i, one));
                    self.emit(*id, Op::Jump(head));
                    for pc in exits {
                        self.patch(pc);
                    }
                }
                Stmt::Break | Stmt::Continue => {
                    let depth = self.loops.last().ok_or("salto fora de laço")?.depth;
                    self.cleanup(depth);
                    let jump = self.emit(0, Op::Jump(0));
                    let l = self.loops.last_mut().unwrap();
                    if matches!(s, Stmt::Break) {
                        l.breaks.push(jump);
                    } else {
                        l.continues.push(jump);
                    }
                }
                _ => return Err("instrução fora do subconjunto do MIR executável".into()),
            }
        }
        self.cleanup(depth);
        self.owners.truncate(depth);
        Ok(())
    }
}

#[cfg(test)]
mod tests;

impl Image {
    /// Exhaustive by design: adding an opcode must revisit test selection.
    pub fn deterministic(&self) -> bool {
        self.functions
            .values()
            .flat_map(|f| &f.code)
            .all(|i| match i.op {
                Op::Service(_, ref name, _) => matches!(
                    name.as_str(),
                    "text_as_bytes"
                        | "text_octet"
                        | "text_length"
                        | "text_byte"
                        | "text_words"
                        | "text_starts"
                        | "text_ends"
                        | "text_contains"
                        | "text_substring"
                        | "text_concat"
                ),
                Op::Address(..)
                | Op::Load(..)
                | Op::StoreRef(..)
                | Op::NegFloat(..)
                | Op::Const(..)
                | Op::Array(..)
                | Op::Slice(..)
                | Op::Count(..)
                | Op::Index(..)
                | Op::Write(..)
                | Op::Vector(..)
                | Op::Take(..)
                | Op::Copy(..)
                | Op::Pack(..)
                | Op::Variant(..)
                | Op::Field(..)
                | Op::Length(..)
                | Op::ParseInt(..)
                | Op::Binary(..)
                | Op::Not(..)
                | Op::Arg(..)
                | Op::Call(..)
                | Op::Out(..)
                | Op::Assert(..)
                | Op::Acquire(..)
                | Op::Move(..)
                | Op::DropIfLive(..)
                | Op::Branch(..)
                | Op::Jump(..)
                | Op::Ret(..)
                | Op::Unreachable => true,
            })
    }
}

impl Image {
    pub(crate) fn callees(&self, id: Id) -> std::collections::BTreeSet<Id> {
        self.functions[&id]
            .code
            .iter()
            .filter_map(|i| match i.op {
                Op::Call(_, f, _) => Some(f),
                _ => None,
            })
            .collect()
    }
}
