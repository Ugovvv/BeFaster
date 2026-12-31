//! Control-flow projection of the typed HIR. Instructions describe ownership
//! See executable for the separate, pre-optimization reference interpreter.
pub mod executable;
use crate::{
    Result,
    hir::{self, Expr, Id, Kind, Literal, Region, Stmt},
    lexer::Token,
};
use std::collections::{BTreeMap, BTreeSet};
use std::fmt::Write;

#[derive(Debug, serde::Serialize, serde::Deserialize)]
enum Op {
    Init(Id),
    Loan(Id, Id, bool),
    Access(Id, usize, bool, Region),
    Intrinsic(String),
    Read(Id, usize),
    Move(Id, Id, usize),
    DropIfLive(Id),
    Call(Id),
    Parallel(Id, usize),
    Effect,
    Step(Id),
}
#[derive(Debug, serde::Serialize, serde::Deserialize)]
enum Exit {
    Jump(usize),
    Branch(usize, usize),
    Return,
    End,
}
#[derive(serde::Serialize, serde::Deserialize)]
struct Block {
    ops: Vec<Op>,
    exit: Exit,
}
#[derive(Default, serde::Serialize, serde::Deserialize)]
pub struct Graph {
    pub(crate) gc_site: Option<usize>,
    blocks: Vec<Block>,
    loans: BTreeMap<Id, (Id, bool, Region)>,
}

#[derive(Clone, Copy)]
struct Loop {
    next: usize,
    after: usize,
    depth: usize,
}

struct Builder {
    graph: Graph,
    at: usize,
    owners: Vec<Id>,
}
impl Builder {
    fn new_block(&mut self) -> usize {
        let id = self.graph.blocks.len();
        self.graph.blocks.push(Block {
            ops: vec![],
            exit: Exit::End,
        });
        id
    }
    fn finish(&mut self, exit: Exit) {
        self.graph.blocks[self.at].exit = exit
    }
    fn emit(&mut self, op: Op) {
        self.graph.blocks[self.at].ops.push(op)
    }
    fn cleanup(&mut self, depth: usize) {
        for i in (depth..self.owners.len()).rev() {
            self.emit(Op::DropIfLive(self.owners[i]))
        }
    }
    fn expr(&mut self, e: &Expr) {
        match &e.kind {
            Kind::Variant(_, v) => {
                if let Some(v) = v {
                    self.expr(v)
                }
            }
            Kind::TakeString(id, _) => {
                self.emit(Op::Read(*id, e.pos));
                self.emit(Op::Access(*id, e.pos, true, Region::default()));
            }
            Kind::ParseInt(x) => self.expr(x),
            Kind::Record(items) => {
                for item in items {
                    self.expr(item)
                }
            }
            Kind::Transfer(id) => {
                self.emit(Op::Access(*id, e.pos, true, Region::default()));
                self.emit(Op::Move(*id, e.pos, e.pos));
            }
            Kind::Field(id, _) => {
                self.emit(Op::Access(*id, e.pos, e.ty.exclusive(), e.region()));
                self.emit(Op::Read(*id, e.pos));
            }
            Kind::Literal(_) => (),
            Kind::Deref(id) | Kind::Address(id) => {
                self.emit(Op::Access(*id, e.pos, e.ty.exclusive(), e.region()))
            }
            Kind::Capacity(arr) => self.expr(arr),
            Kind::Len(arr) => self.expr(arr),
            Kind::Slice(id, a, z) => {
                self.emit(Op::Access(*id, e.pos, e.ty.exclusive(), e.region()));
                self.emit(Op::Read(*id, e.pos));
                self.expr(a);
                self.expr(z)
            }
            Kind::Index(id, i) => {
                self.emit(Op::Access(*id, e.pos, e.ty.exclusive(), e.region()));
                self.emit(Op::Read(*id, e.pos));
                self.expr(i)
            }
            Kind::Arg(i, d) => {
                self.emit(Op::Effect);
                self.expr(i);
                self.expr(d)
            }
            Kind::Local(id) => {
                self.emit(Op::Access(*id, e.pos, e.ty.exclusive(), e.region()));
                if e.ty.tracked() {
                    self.emit(Op::Read(*id, e.pos))
                }
            }
            Kind::Unary(_, a) => self.expr(a),
            Kind::Binary(op, a, b) => {
                self.expr(a);
                if matches!(op.as_str(), "&&" | "||") {
                    let rhs = self.new_block();
                    let join = self.new_block();
                    self.finish(if op == "&&" {
                        Exit::Branch(rhs, join)
                    } else {
                        Exit::Branch(join, rhs)
                    });
                    self.at = rhs;
                    self.expr(b);
                    self.finish(Exit::Jump(join));
                    self.at = join;
                } else {
                    self.expr(b)
                }
            }
            Kind::Parallel(id, args, _) => {
                for x in args {
                    self.expr(x)
                }
                self.emit(Op::Parallel(*id, e.pos))
            }
            Kind::Builtin(name, args) => {
                if !name.starts_with("task_")
                    && !name.starts_with("text_")
                    && !matches!(name.as_str(), "scaled_add" | "matmul" | "matmul_f64")
                {
                    self.graph.gc_site.get_or_insert(e.pos);
                }
                for arg in args {
                    self.expr(arg)
                }
                if matches!(name.as_str(), "scaled_add" | "matmul" | "matmul_f64") {
                    for a in args.iter().take_while(|a| a.ty.borrowed()) {
                        self.emit(Op::Access(a.origin(), a.pos, a.ty.exclusive(), a.region()));
                    }
                }
                self.emit(Op::Intrinsic(name.to_string()));
            }
            Kind::Call(f, args) => {
                for arg in args {
                    self.expr(arg)
                }
                // A reference passed first is still needed while computing
                // all later arguments, even across short-circuit branches.
                for arg in args.iter().filter(|x| x.ty.borrowed()) {
                    self.emit(Op::Access(
                        arg.origin(),
                        arg.pos,
                        arg.ty.exclusive(),
                        arg.region(),
                    ));
                }
                self.emit(Op::Call(*f));
            }
        }
    }
    fn condition(&mut self, e: &Expr, yes: usize, no: usize) {
        self.expr(e);
        self.finish(match e.kind {
            Kind::Literal(Literal::Bool(b)) => Exit::Jump(if b { yes } else { no }),
            _ => Exit::Branch(yes, no),
        })
    }
    fn block(&mut self, body: &hir::Block, scope: Option<Loop>) {
        let depth = self.owners.len();
        for s in body {
            match s {
                Stmt::Allocate(id, x) => {
                    self.expr(x);
                    self.emit(Op::Init(*id));
                    self.owners.push(*id)
                }
                Stmt::Array(id, _, items, count) => {
                    for x in items {
                        self.expr(x)
                    }
                    if let Some(n) = count {
                        self.expr(n)
                    }
                    self.emit(Op::Init(*id));
                    self.owners.push(*id)
                }
                Stmt::Write(target, _, rhs) => {
                    self.expr(target);
                    self.expr(rhs);
                    let (Kind::Index(id, _) | Kind::Deref(id) | Kind::Field(id, _)) = target.kind
                    else {
                        unreachable!()
                    };
                    self.emit(Op::Access(id, target.pos, true, target.region()));
                }
                Stmt::VectorOp {
                    owner,
                    args,
                    op,
                    pos,
                    ..
                } => {
                    for arg in args {
                        self.expr(arg)
                    }
                    self.emit(Op::Read(*owner, *pos));
                    self.emit(Op::Access(*owner, *pos, true, Region::default()));
                    self.emit(Op::Intrinsic(op.clone()));
                }
                Stmt::Adopt(id, from, pos) | Stmt::Move(id, from, pos, _) => {
                    self.emit(Op::Access(*from, *pos, true, Region::default()));
                    if matches!(s, Stmt::Adopt(..)) {
                        self.graph.gc_site.get_or_insert(*pos);
                        self.emit(Op::Intrinsic("adopt".into()))
                    }
                    self.emit(Op::Move(*from, *id, *pos));
                    self.owners.push(*id)
                }
                Stmt::Let(id, e) => {
                    self.expr(e);
                    if e.ty.borrowed() {
                        let owner = e.origin();
                        self.graph
                            .loans
                            .insert(*id, (owner, e.ty.exclusive(), e.region()));
                        self.emit(Op::Loan(*id, owner, e.ty.exclusive()));
                    }
                    if e.ty.tracked() {
                        self.emit(Op::Init(*id));
                        self.owners.push(*id)
                    }
                }
                Stmt::Store(id, e) => {
                    self.expr(e);
                    self.emit(Op::Access(*id, e.pos, true, Region::default()));
                }
                Stmt::Assert(e) | Stmt::Eval(e) => self.expr(e),
                Stmt::Out(args, _) => {
                    for e in args {
                        self.expr(e)
                    }
                    self.emit(Op::Effect)
                }
                Stmt::Chain(arms, tail) => {
                    let join = self.new_block();
                    for (cond, body) in arms {
                        let yes = self.new_block();
                        let next = self.new_block();
                        self.condition(cond, yes, next);
                        self.at = yes;
                        self.block(body, scope);
                        self.finish(Exit::Jump(join));
                        self.at = next;
                    }
                    self.block(tail, scope);
                    self.finish(Exit::Jump(join));
                    self.at = join;
                }
                Stmt::If(cond, y, n) => {
                    let yes = self.new_block();
                    let no = self.new_block();
                    let join = self.new_block();
                    self.condition(cond, yes, no);
                    for (id, b) in [(yes, y), (no, n)] {
                        self.at = id;
                        self.block(b, scope);
                        self.finish(Exit::Jump(join))
                    }
                    self.at = join;
                }
                Stmt::While(_, b) | Stmt::For(_, _, _, _, b) => {
                    let header = self.new_block();
                    let start = self.new_block();
                    let after = self.new_block();
                    let next = match s {
                        Stmt::For(id, a, z, _, _) => {
                            self.expr(a);
                            self.expr(z);
                            self.finish(Exit::Jump(header));
                            self.at = header;
                            self.finish(Exit::Branch(start, after));
                            let step = self.new_block();
                            self.at = step;
                            self.emit(Op::Step(*id));
                            self.finish(Exit::Jump(header));
                            step
                        }
                        Stmt::While(e, _) => {
                            self.finish(Exit::Jump(header));
                            self.at = header;
                            self.condition(e, start, after);
                            header
                        }
                        _ => unreachable!(),
                    };
                    self.at = start;
                    self.block(
                        b,
                        Some(Loop {
                            next,
                            after,
                            depth: self.owners.len(),
                        }),
                    );
                    self.finish(Exit::Jump(next));
                    self.at = after;
                }
                Stmt::Return(e) => {
                    if let Some(e) = e {
                        self.expr(e)
                    }
                    self.cleanup(0);
                    self.finish(Exit::Return);
                    self.at = self.new_block();
                }
                Stmt::Break | Stmt::Continue => {
                    let dest = scope.expect("saltos já verificados");
                    self.cleanup(dest.depth);
                    self.finish(Exit::Jump(if matches!(s, Stmt::Break) {
                        dest.after
                    } else {
                        dest.next
                    }));
                    self.at = self.new_block();
                }
            }
        }
        self.cleanup(depth);
        self.owners.truncate(depth)
    }
}

type Live = BTreeSet<Id>;
impl Graph {
    pub fn lower(body: &hir::Block) -> Self {
        let mut b = Builder {
            graph: Self::default(),
            at: 0,
            owners: vec![],
        };
        b.new_block();
        b.block(body, None);
        b.graph
    }
    // Keep lowering and symbol attribution in the host. The fixed points
    // themselves are computed by compiler/core.bfster, one owner at a time.
    fn solve(
        &self,
        params: Live,
        symbols: &[hir::Symbol],
        dump: bool,
    ) -> Result<Vec<Option<Live>>> {
        let mut cfg = vec![];
        // Zero indexes the whole owner. Negative keys encode exclusive
        // access as -offset-1. Projection storage is only needed for loans.
        let mut areas = vec![0];
        let mut ops = vec![];
        let mut ids = Live::new();
        if dump {
            ids.extend(&params);
        }
        for block in &self.blocks {
            let start = ops.len();
            for op in &block.ops {
                let row = match *op {
                    Op::Init(id) => {
                        if dump {
                            ids.insert(id);
                        }
                        [1, id, 0, 0]
                    }
                    Op::Move(from, to, pos) => {
                        ids.insert(from);
                        if dump {
                            ids.insert(to);
                        }
                        [2, from, to, pos]
                    }
                    Op::Read(id, pos) => [3, id, 0, pos],
                    Op::DropIfLive(id) => [4, id, 0, 0],
                    Op::Loan(id, ..) => [5, id, 0, 0],
                    Op::Access(id, pos, w, ref area) => {
                        let offset = if self.loans.is_empty() || area.data() == [0] {
                            0
                        } else {
                            let offset = areas.len();
                            areas.extend_from_slice(area.data());
                            if areas.len() >= i32::MAX as usize {
                                return Err(Token::new(pos, "").err("MIR grande demais"));
                            }
                            offset as i32
                        };
                        let key = if w { -offset - 1 } else { offset };
                        let to_i32 = |v: usize| {
                            i32::try_from(v)
                                .map_err(|_| Token::new(pos, "").err("MIR grande demais"))
                        };
                        ops.extend([6, to_i32(id)?, key, to_i32(pos)?]);
                        continue;
                    }
                    _ => continue,
                };
                for v in row {
                    ops.push(
                        i32::try_from(v).map_err(|_| Token::new(0, "").err("MIR grande demais"))?,
                    );
                }
            }
            let (a, b) = match block.exit {
                Exit::Jump(a) => (a as i32, -1),
                Exit::Branch(a, b) => (a as i32, b as i32),
                _ => (-1, -1),
            };
            cfg.extend([start as i32, ops.len() as i32, a, b]);
        }
        if !dump && self.blocks.len() == 1 && self.loans.is_empty() && ids.len() >= 2 {
            let ordered: Vec<_> = ids.into_iter().collect();
            let lookup: std::collections::HashMap<_, _> = ordered
                .iter()
                .enumerate()
                .map(|(i, &id)| (id as i32, i as i32))
                .collect();
            for row in ops.as_chunks_mut::<4>().0 {
                row[1] = *lookup.get(&row[1]).unwrap_or(&-1);
                if row[0] == 2 {
                    row[2] = *lookup.get(&row[2]).unwrap_or(&-1);
                }
            }
            let bad = crate::native::linear(&ops, &mut vec![0; ordered.len()]);
            if bad >= 0 {
                let row = &ops[bad as usize..];
                return Err(moved(row[3] as usize, ordered[row[1] as usize], symbols));
            }
            return Ok(vec![Some(Live::new())]);
        }
        let mut states = vec![0; self.blocks.len()];
        let mut inputs = vec![None; states.len()];
        if ids.is_empty() {
            ids.insert(usize::MAX);
        }
        for id in ids {
            let pos = crate::native::ownership(
                &cfg,
                &ops,
                &mut states,
                id as i32,
                if params.contains(&id) { 2 } else { 1 },
            );
            if pos >= 0 {
                return Err(moved(pos as usize, id, symbols));
            }
            for (entry, state) in inputs.iter_mut().zip(&states) {
                if *state != 0 {
                    let set = entry.get_or_insert_with(Live::new);
                    if dump && *state == 2 {
                        set.insert(id);
                    }
                }
            }
        }
        if !dump && self.blocks.len() == 1 && self.loans.len() >= 2 {
            self.block_loans(&ops, &mut areas, symbols)?;
            return Ok(inputs);
        }
        for (&alias, &(owner, exclusive, ref region)) in &self.loans {
            for (state, input) in states.iter_mut().zip(&inputs) {
                *state = input.is_some() as i32;
            }
            let pos = crate::native::loan(
                &cfg,
                &ops,
                &mut states,
                alias as i32,
                owner as i32,
                exclusive,
                (&areas, region.data()),
            );
            if pos >= 0 {
                return Err(conflict(pos as usize, alias, symbols));
            }
        }
        Ok(inputs)
    }
    // Project only relevant roots and aliases into dense slots. The
    // native kernel maintains liveness. MIR dumps use the CFG solver.
    fn block_loans(
        &self,
        ops: &[i32],
        areas: &mut Vec<i32>,
        symbols: &[hir::Symbol],
    ) -> Result<()> {
        use std::collections::HashMap;
        let mut offsets = HashMap::with_capacity(2 * self.loans.len());
        let mut slots = Vec::new();
        let mut slot = |id: Id| -> Result<usize> {
            if slots.len() > i32::MAX as usize - 6 {
                return Err(Token::new(0, "").err("MIR grande demais"));
            }
            Ok(*offsets.entry(id as i32).or_insert_with(|| {
                let off = slots.len();
                slots.extend([-1, -2, -1, -1, 0, id as i32]);
                off
            }))
        };
        for (&alias, (owner, _, _)) in &self.loans {
            slot(alias)?;
            slot(*owner)?;
        }
        for (&alias, (owner, exclusive, region)) in &self.loans {
            let off = offsets[&(alias as i32)];
            let at = areas.len();
            areas.extend_from_slice(region.data());
            if areas.len() >= i32::MAX as usize {
                return Err(Token::new(alias, "").err("MIR grande demais"));
            }
            slots[off + 3] = offsets[&(*owner as i32)] as i32;
            slots[off + 4] = if *exclusive {
                -(at as i32) - 1
            } else {
                at as i32
            };
        }
        let mut events = vec![];
        for &[kind, id, key, pos] in ops.as_chunks::<4>().0 {
            if matches!(kind, 5 | 6)
                && let Some(&offset) = offsets.get(&id)
            {
                events.extend([kind, offset as i32, key, pos]);
            }
        }
        if let Some((pos, alias)) = crate::native::loan_block(&events, areas, &mut slots) {
            return Err(conflict(pos, alias, symbols));
        }
        Ok(())
    }
    pub fn verify(&self, args: &[(Id, hir::Type)], symbols: &[hir::Symbol]) -> Result<bool> {
        let input = self.solve(params(args), symbols, false)?;
        Ok(self
            .blocks
            .iter()
            .zip(input)
            .any(|(b, v)| v.is_some() && matches!(b.exit, Exit::End)))
    }
}
fn params(args: &[(Id, hir::Type)]) -> Live {
    args.iter()
        .filter_map(|(id, t)| t.tracked().then_some(*id))
        .collect()
}
fn conflict(pos: usize, alias: Id, symbols: &[hir::Symbol]) -> crate::Error {
    let name = symbols
        .iter()
        .find(|s| s.token.pos == alias)
        .map_or("?", |s| &s.token.text);
    Token::new(pos, " ").err(format!(
        "acesso conflita com empréstimo '{name}' ainda em uso"
    ))
}
fn moved(pos: usize, id: Id, symbols: &[hir::Symbol]) -> crate::Error {
    let name = symbols
        .iter()
        .find(|sym| sym.token.pos == id)
        .map_or("", |sym| sym.token.text.as_str());
    Token::new(pos, name).err(format!(
        "uso após move: '{name}' indisponível em pelo menos um caminho"
    ))
}
pub fn dump(program: &hir::Program) -> Result<String> {
    let mut out = String::new();
    for s in &program.symbols {
        if s.token.pos == s.def {
            writeln!(out, "  {} = {}", s.def, s.label).unwrap()
        }
    }
    for f in &program.functions {
        writeln!(out, "fn {} (f{})", f.name.text, f.name.pos).unwrap();
        let graph = Graph::lower(&f.body);
        let input = graph.solve(params(&f.args), &program.symbols, true)?;
        for (i, (b, entry)) in graph.blocks.iter().zip(input).enumerate() {
            let Some(live) = entry else { continue };
            writeln!(out, "  bb{i} live={live:?}").unwrap();
            for op in &b.ops {
                match op {
                    Op::Intrinsic(name) => writeln!(out, "    @::{name}"),
                    Op::Loan(a, o, m) => writeln!(out, "    loan v{a} <- v{o} exclusive={m}"),
                    Op::Call(f) => writeln!(out, "    call f{f}"),
                    Op::Step(id) => writeln!(out, "    step v{id}"),
                    _ => writeln!(out, "    {op:?}"),
                }
                .unwrap()
            }
            writeln!(out, "    -> {:?}", b.exit).unwrap()
        }
    }
    Ok(out)
}
// Check the entire call graph, including forward declarations and recursion.
// Restrict workers to local arithmetic, control flow and isolated callees.
#[derive(Default, serde::Serialize, serde::Deserialize)]
pub(crate) struct Effects {
    forbidden: Live,
    calls: BTreeMap<Id, Live>,
    predicates: Vec<(Id, usize)>,
}
impl Effects {
    // Called once per unique function ID. Preserve predicate source order.
    pub fn merge(&mut self, other: Self) {
        self.forbidden.extend(other.forbidden);
        self.calls.extend(other.calls);
        self.predicates.extend(other.predicates);
    }

    pub fn record(&mut self, id: Id, graph: &Graph) {
        for op in graph.blocks.iter().flat_map(|b| &b.ops) {
            match op {
                Op::Call(f) => {
                    self.calls.entry(id).or_default().insert(*f);
                }
                Op::Parallel(f, pos) => {
                    self.predicates.push((*f, *pos));
                    self.calls.entry(id).or_default().insert(*f);
                    self.forbidden.insert(id);
                }
                Op::Init(_) | Op::Intrinsic(_) | Op::Effect | Op::Move(..) => {
                    self.forbidden.insert(id);
                }
                _ => (),
            }
        }
    }
    pub fn verify(self, entry: Id) -> Result<(Live, Live)> {
        let mut seen = Live::new();
        for (f, pos) in self.predicates {
            let mut work = vec![f];
            while let Some(id) = work.pop() {
                if !seen.insert(id) {
                    continue;
                }
                if self.forbidden.contains(&id) {
                    return Err(Token::new(pos,"@::parallel_count").err("tarefa ou predicado paralelo requer funções sem E/S, GC, alocações ou paralelismo aninhado"));
                }
                if let Some(calls) = self.calls.get(&id) {
                    work.extend(calls)
                }
            }
        }
        let mut work = vec![entry];
        let mut reachable = Live::new();
        while let Some(id) = work.pop() {
            if reachable.insert(id)
                && let Some(next) = self.calls.get(&id)
            {
                work.extend(next)
            }
        }
        let mut recursive = Live::new();
        if !self.calls.is_empty() {
            let ids: BTreeMap<_, _> = reachable
                .iter()
                .enumerate()
                .map(|(i, &id)| (id, i as i32))
                .collect();
            let mut offsets = vec![0];
            let mut edges = Vec::new();
            for id in &reachable {
                if let Some(next) = self.calls.get(id) {
                    edges.extend(next.iter().map(|f| ids[f]));
                }
                offsets.push(edges.len() as i32);
            }
            let marks = crate::native::cycles(&offsets, &edges);
            for (&id, flag) in reachable.iter().zip(marks) {
                if flag != 0 {
                    recursive.insert(id);
                }
            }
        }
        Ok((reachable, recursive))
    }
}

/// Source-level dependency report. Includes syntactically possible edges on
/// both sides of a branch, before constant folding, including worker callbacks.
pub fn dependencies(program: &hir::Program) -> serde_json::Value {
    use serde_json::json;
    let mut edges = BTreeMap::new();
    let mut names = BTreeMap::new();
    let mut file_ops = BTreeMap::new();
    let mut rows = vec![];
    let mut main = None;
    for f in &program.functions {
        let id = f.name.pos;
        if f.name.text == "main" {
            main = Some(id);
        }
        names.insert(id, &f.name.text);
        let graph = Graph::lower(&f.body);
        let mut calls = BTreeSet::new();
        let mut primitives = BTreeSet::new();
        for op in graph.blocks.iter().flat_map(|b| &b.ops) {
            match op {
                Op::Call(dest) | Op::Parallel(dest, _) => {
                    calls.insert(*dest);
                }
                Op::Intrinsic(name) => {
                    primitives.insert(name.clone());
                    if matches!(
                        name.as_str(),
                        "text_read"
                            | "text_write"
                            | "text_append"
                            | "text_try_read"
                            | "text_try_read_limit"
                            | "text_try_write"
                            | "text_try_append"
                    ) {
                        file_ops
                            .entry(id)
                            .or_insert_with(BTreeSet::new)
                            .insert(name.clone());
                    }
                }
                _ => (),
            }
        }
        let external = program
            .external
            .get(&id)
            .map(|d| json!({"path":d.path,"line":d.line,"utf16_column":d.column}));
        rows.push(json!({"id":id,"name":f.name.text,"external":external,"parameters":f.args.iter().map(|(_,t)|t.to_string()).collect::<Vec<_>>(),
            "result":f.result.to_string(),"calls":calls,"intrinsics":primitives,"reachable":program.reachable.contains(&id)}));
        edges.insert(id, calls);
    }
    let mut routes = vec![];
    let mut queue = std::collections::VecDeque::from_iter(main);
    let mut prev = BTreeMap::new();
    if let Some(id) = main {
        prev.insert(id, None);
    }
    while let Some(id) = queue.pop_front() {
        if let Some(ops) = file_ops.get(&id) {
            let mut path = vec![];
            let mut cursor = Some(id);
            while let Some(i) = cursor {
                path.push(names[&i]);
                cursor = prev[&i];
            }
            path.reverse();
            routes.push(json!({"path":path,"primitives":ops}));
        }
        for &next in &edges[&id] {
            if let std::collections::btree_map::Entry::Vacant(e) = prev.entry(next) {
                e.insert(Some(id));
                queue.push_back(next);
            }
        }
    }
    json!({"schema":"bfster.deps.v1","functions":rows,"file_access":routes})
}
