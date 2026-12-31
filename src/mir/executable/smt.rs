//! QF_BV trap query for an acyclic main. Each SSA definition is constant-size.
//! Only forward edges are accepted. Never publish a partially built query.
use super::*;
use std::fmt::Write;

#[derive(Clone)]
struct Path {
    pc: usize,
    guard: String,
    regs: Vec<String>,
}
#[derive(Default)]
struct Query {
    text: String,
    serial: usize,
    traps: Vec<String>,
}
fn width(ty: Ty) -> Result<usize, String> {
    match ty {
        Ty::I32 => Ok(32),
        Ty::I64 => Ok(64),
        _ => Err("esperava inteiro".into()),
    }
}
impl Query {
    fn bind(&mut self, t: Ty, rhs: &str) -> Result<String, String> {
        self.serial += 1;
        let name = format!("v{}", self.serial);
        let sort = if t == Ty::Bool {
            "Bool".to_owned()
        } else {
            format!("(_ BitVec {})", width(t)?)
        };
        writeln!(self.text, "(define-fun {name} () {sort} {rhs})").unwrap();
        Ok(name)
    }
    fn trap(&mut self, p: &mut Path, inst: &Inst, reason: &str, bad: &str) -> Result<(), String> {
        let name = format!("fault_{}_{}_{}", self.traps.len(), reason, inst.line);
        writeln!(
            self.text,
            "(define-fun {name} () Bool (and {} {bad}))",
            p.guard
        )
        .unwrap();
        p.guard = self.bind(Ty::Bool, &format!("(and {} (not {name}))", p.guard))?;
        self.traps.push(name);
        Ok(())
    }
    fn arithmetic(&mut self, p: &mut Path, f: &Function, inst: &Inst) -> Result<(), String> {
        let Op::Binary(d, op, a, b) = &inst.op else {
            unreachable!()
        };
        let ty = f.types[*a];
        let (x, y) = (p.regs[*a].clone(), p.regs[*b].clone());
        let operator = match op.as_str() {
            "+" => "bvadd",
            "-" => "bvsub",
            "*" => "bvmul",
            "/" => "bvsdiv",
            "%" => "bvsrem",
            "<" => "bvslt",
            "<=" => "bvsle",
            ">" => "bvsgt",
            ">=" => "bvsge",
            "==" => "=",
            "!=" => "distinct",
            _ => return Err("operador desconhecido".into()),
        };
        let value = self.bind(f.types[*d], &format!("({operator} {x} {y})"))?;
        if matches!(op.as_str(), "+" | "-" | "*") {
            let w = width(ty)?;
            // Double width holds the exact product of any two signed operands.
            let ext = |s: &str| format!("((_ sign_extend {w}) {s})");
            self.trap(
                p,
                inst,
                "overflow",
                &format!(
                    "(distinct {} ({operator} {} {}))",
                    ext(&value),
                    ext(&x),
                    ext(&y)
                ),
            )?;
        } else if matches!(op.as_str(), "/" | "%") {
            let w = width(ty)?;
            self.trap(p, inst, "zero", &format!("(= {y} (_ bv0 {w}))"))?;
            self.trap(
                p,
                inst,
                "overflow",
                &format!(
                    "(and (= {x} (_ bv{} {w})) (= {y} (bvnot (_ bv0 {w}))))",
                    1u64 << (w - 1)
                ),
            )?;
        }
        p.regs[*d] = value;
        Ok(())
    }
}

impl Image {
    pub fn trap_query(&self) -> Result<String, String> {
        let f = &self.functions[&self.main];
        if f.types.len() > 2048 {
            return Err("mais de 2048 registradores".into());
        }
        let mut q = Query::default();
        q.text.push_str("; BeFaster: one supplied i32 argument, no others\n(set-logic QF_BV)\n(declare-const arg0 (_ BitVec 32))\n");
        let mut paths = vec![Path {
            pc: 0,
            guard: "true".into(),
            regs: vec![String::new(); f.types.len()],
        }];
        let mut visits = 0;
        while let Some(mut p) = paths.pop() {
            loop {
                visits += 1;
                if visits > 8192 || paths.len() > 128 {
                    return Err("limite de exploração simbólica".into());
                }
                let inst = &f.code[p.pc];
                p.pc += 1;
                match &inst.op {
                    Op::Const(d, Value::Int(n)) => {
                        let w = width(f.types[*d])?;
                        let bits = if w == 32 { *n as u32 as u64 } else { *n as u64 };
                        p.regs[*d] = format!("(_ bv{bits} {w})");
                    }
                    Op::Const(d, Value::Bool(b)) => p.regs[*d] = b.to_string(),
                    Op::Copy(d, s) => p.regs[*d] = p.regs[*s].clone(),
                    Op::Binary(..) => q.arithmetic(&mut p, f, inst)?,
                    Op::Not(d, s) => {
                        p.regs[*d] = q.bind(Ty::Bool, &format!("(not {})", p.regs[*s]))?
                    }
                    Op::Arg(d, i, default) => {
                        let ix = p.regs[*i].clone();
                        q.trap(
                            &mut p,
                            inst,
                            "negative_arg",
                            &format!("(bvslt {ix} (_ bv0 32))"),
                        )?;
                        p.regs[*d] = q.bind(
                            Ty::I32,
                            &format!("(ite (= {ix} (_ bv0 32)) arg0 {})", p.regs[*default]),
                        )?;
                    }
                    Op::Assert(r) => {
                        let bad = format!("(not {})", p.regs[*r]);
                        q.trap(&mut p, inst, "assert", &bad)?;
                    }
                    Op::Branch(r, when, dest) if *dest >= p.pc => {
                        let cond = if *when {
                            p.regs[*r].clone()
                        } else {
                            format!("(not {})", p.regs[*r])
                        };
                        let mut taken = p.clone();
                        taken.pc = *dest;
                        taken.guard = q.bind(Ty::Bool, &format!("(and {} {cond})", p.guard))?;
                        paths.push(taken);
                        p.guard = q.bind(Ty::Bool, &format!("(and {} (not {cond}))", p.guard))?;
                    }
                    Op::Jump(dest) if *dest >= p.pc => p.pc = *dest,
                    Op::Out(..) => {} // I/O itself is outside this query.
                    Op::Ret(_) => break,
                    _ => {
                        return Err(format!(
                            "operação fora do fragmento SMT na linha {}",
                            inst.line
                        ));
                    }
                }
            }
        }
        writeln!(
            q.text,
            "(assert (or false {}))\n(check-sat)",
            q.traps.join(" ")
        )
        .unwrap();
        Ok(q.text)
    }
}
