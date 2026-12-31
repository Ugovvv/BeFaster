//! Check the instruction signatures and definite initialization at every join.
//! Keep only block entry sets, not a registers × instructions matrix.
use super::*;
use std::collections::{BTreeSet, VecDeque};

impl Image {
    pub(super) fn verify(&self) -> Result<(), String> {
        let entry = self.functions.get(&self.main).ok_or("main ausente")?;
        if entry.params != 0 || !matches!(entry.result, Ty::Unit | Ty::I32) {
            return Err("assinatura de main inválida".into());
        }
        for (&id, f) in &self.functions {
            self.check(f)
                .map_err(|e| format!("MIR inválido na função {id}: {e}"))?;
        }
        Ok(())
    }
    fn check(&self, f: &Function) -> Result<(), String> {
        use Op::*;
        let mut heads = BTreeSet::from([0]);
        let t = |r: &Reg| f.types.get(*r).copied().ok_or("registrador ausente");
        if f.code.is_empty() || f.params > f.types.len() {
            return Err("entrada inválida".into());
        }
        for (pc, inst) in f.code.iter().enumerate() {
            let ok = match &inst.op {
                Const(d, v) => match (t(d)?, v) {
                    (Ty::I32, Value::Int(x)) => i32::try_from(*x).is_ok(),
                    (Ty::I64, Value::Int(_))
                    | (Ty::Bool, Value::Bool(_))
                    | (Ty::Text, Value::Text(_)) => true,
                    _ => false,
                },
                Copy(d, s) => t(d)? == t(s)?,
                Acquire(d, s) | Move(d, s) => t(d)? == Ty::Text && t(s)? == Ty::Text && s != d,
                DropIfLive(r) => t(r)? == Ty::Text,
                Not(d, s) => t(d)? == Ty::Bool && t(s)? == Ty::Bool,
                Binary(d, op, a, b) => {
                    t(a)? == t(b)?
                        && match op.as_str() {
                            "+" | "-" | "*" | "/" | "%" => {
                                matches!(t(a)?, Ty::I32 | Ty::I64) && t(d)? == t(a)?
                            }
                            "==" | "!=" | "<" | "<=" | ">" | ">=" => {
                                t(d)? == Ty::Bool && t(a)? != Ty::Unit
                            }
                            _ => false,
                        }
                }
                Arg(d, i, s) => t(d)? == Ty::I32 && t(i)? == Ty::I32 && t(s)? == Ty::I32,
                Call(d, id, args) => {
                    let callee = self.functions.get(id).ok_or("função ausente")?;
                    t(d)? == callee.result
                        && args.len() == callee.params
                        && args
                            .iter()
                            .zip(&callee.types)
                            .all(|(r, ty)| t(r) == Ok(*ty))
                }
                Out(args, _) => args.iter().all(|r| matches!(t(r),Ok(ty) if ty!=Ty::Unit)),
                Assert(r) => t(r)? == Ty::Bool,
                Branch(r, _, dest) => {
                    heads.insert(*dest);
                    t(r)? == Ty::Bool && *dest < f.code.len()
                }
                Jump(dest) => {
                    heads.insert(*dest);
                    *dest < f.code.len()
                }
                Ret(r) => r.as_ref().map(t).transpose()?.unwrap_or(Ty::Unit) == f.result,
                Unreachable => true,
            };
            if !ok {
                return Err(format!("operação {pc} incompatível"));
            }
        }
        // Meet = intersection. A shrinking set can invalidate an earlier read
        // even when the edge that caused it is a back edge.
        let mut entries = BTreeMap::<Pc, Vec<bool>>::new();
        let mut initial = vec![false; f.types.len()];
        initial[..f.params].fill(true);
        entries.insert(0, initial);
        let mut work = VecDeque::from([0]);
        while let Some(mut pc) = work.pop_front() {
            let mut ready = entries[&pc].clone();
            let mut send = |dest: Pc, state: &Vec<bool>| {
                if let Some(prev) = entries.get_mut(&dest) {
                    let mut changed = false;
                    for (old, new) in prev.iter_mut().zip(state) {
                        if *old && !*new {
                            *old = false;
                            changed = true;
                        }
                    }
                    if !changed {
                        return;
                    }
                } else {
                    entries.insert(dest, state.clone());
                }
                work.push_back(dest);
            };
            loop {
                let read = |r: &Reg| {
                    ready[*r]
                        .then_some(())
                        .ok_or_else(|| format!("leitura sem definição em {pc}"))
                };
                match &f.code.get(pc).ok_or("fim sem retorno")?.op {
                    Const(d, _) => ready[*d] = true,
                    Copy(d, s) | Not(d, s) | Acquire(d, s) => {
                        read(s)?;
                        ready[*d] = true;
                    }
                    Move(d, s) => {
                        read(s)?;
                        ready[*s] = false;
                        ready[*d] = true;
                    }
                    DropIfLive(r) => ready[*r] = false,
                    Binary(d, _, a, b) | Arg(d, a, b) => {
                        read(a)?;
                        read(b)?;
                        ready[*d] = true;
                    }
                    Call(d, _, args) => {
                        args.iter().try_for_each(read)?;
                        ready[*d] = true;
                    }
                    Out(args, _) => args.iter().try_for_each(read)?,
                    Assert(r) => read(r)?,
                    Branch(r, _, dest) => {
                        read(r)?;
                        send(*dest, &ready);
                    }
                    Jump(dest) => {
                        send(*dest, &ready);
                        break;
                    }
                    Ret(r) => {
                        if let Some(r) = r {
                            read(r)?;
                        }
                        break;
                    }
                    Unreachable => return Err("fim alcançável sem valor".into()),
                }
                pc += 1;
                if heads.contains(&pc) {
                    send(pc, &ready);
                    break;
                }
            }
        }
        Ok(())
    }
}
