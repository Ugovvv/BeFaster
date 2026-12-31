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
        let element = |r: &Reg| match t(r)? {
            Ty::Buffer(elem) => ty(elem.ty()),
            _ => Err("buffer esperado".into()),
        };
        let owned = |t| matches!(t, Ty::Text | Ty::Buffer(_) | Ty::Record(_));
        let layout = |ty| match ty {
            Ty::Record(index) => self.layouts.get(index).ok_or("layout ausente"),
            _ => Err("registro esperado"),
        };
        if f.code.is_empty() || f.params > f.types.len() {
            return Err("entrada inválida".into());
        }
        for (pc, inst) in f.code.iter().enumerate() {
            let ok = match &inst.op {
                Const(d, v) => match (t(d)?, v) {
                    (Ty::I32, Value::Int(x)) => i32::try_from(*x).is_ok(),
                    (Ty::F64, Value::Float(_))
                    | (Ty::I64, Value::Int(_))
                    | (Ty::Bool, Value::Bool(_))
                    | (Ty::Text, Value::Text(_)) => true,
                    _ => false,
                },
                Service(d, name, args) => {
                    let (params, ret) = services::signature(name).ok_or("serviço desconhecido")?;
                    t(d)? == ret
                        && params.len() == args.len()
                        && args.iter().zip(params).all(|(r, &ty)| t(r) == Ok(ty))
                }
                Array(d, args, n) => {
                    let item = element(d)?;
                    args.iter().all(|r| t(r) == Ok(item))
                        && n.is_none_or(|r| args.len() == 1 && t(&r) == Ok(Ty::I32))
                }
                Slice(d, b, l, h) => {
                    element(d)? == element(b)? && t(l)? == Ty::I32 && t(h)? == Ty::I32
                }
                Count(d, b, _) => t(d)? == Ty::I32 && element(b).is_ok(),
                Index(d, b, i) | Write(b, i, d) => t(d)? == element(b)? && t(i)? == Ty::I32,
                Vector(b, op, args, result) => {
                    let item = element(b)?;
                    let want: &[Ty] = match op.as_str() {
                        "insert" | "resize" => &[Ty::I32, item],
                        "reserve" | "remove" | "truncate" => &[Ty::I32],
                        "push" => &[item],
                        "clear" | "reverse" | "pop" => &[],
                        _ => return Err("operação de vetor".into()),
                    };
                    args.len() == want.len()
                        && args.iter().zip(want).all(|(r, &ty)| t(r) == Ok(ty))
                        && result.is_none_or(|r| {
                            matches!(op.as_str(), "remove" | "pop") && t(&r) == Ok(item)
                        })
                }
                Take(d, b, i) => {
                    let rec = layout(t(b)?)?;
                    rec.tagged && rec.fields.get(*i) == Some(&Some(Ty::Text)) && t(d)? == Ty::Text
                }
                Copy(d, s) => t(d)? == t(s)?,
                Pack(d, items) => {
                    let rec = layout(t(d)?)?;
                    !rec.tagged
                        && rec.fields.len() == items.len()
                        && items
                            .iter()
                            .zip(&rec.fields)
                            .all(|(r, field)| t(r).is_ok_and(|ty| Some(ty) == *field))
                }
                Variant(d, i, value) => {
                    let rec = layout(t(d)?)?;
                    rec.tagged
                        && *i < rec.fields.len().saturating_sub(1)
                        && value
                            .as_ref()
                            .is_none_or(|r| t(r).is_ok_and(|ty| rec.fields[*i + 1] == Some(ty)))
                }
                Load(d, ptr) | StoreRef(ptr, d) => {
                    matches!(t(ptr)?,Ty::Ref(elem) if ty(elem.ty())?==t(d)?)
                }
                NegFloat(d, s) => t(d)? == Ty::F64 && t(s)? == Ty::F64,
                Field(d, s, path) | Address(d, s, path) => {
                    let mut ty = t(s)?;
                    for &index in path {
                        ty = layout(ty)?
                            .fields
                            .get(index)
                            .copied()
                            .flatten()
                            .ok_or("campo inválido")?;
                    }
                    if matches!(inst.op, Address(..)) {
                        matches!(t(d)?,Ty::Ref(elem) if super::ty(elem.ty())?==ty)
                    } else {
                        !path.is_empty() && ty == t(d)?
                    }
                }
                ParseInt(d, s) => {
                    let rec = layout(t(d)?)?;
                    t(s)? == Ty::Text && rec.tagged && rec.fields == [Some(Ty::I32); 3]
                }
                Length(d, s, _) => t(s)? == Ty::Text && t(d)? == Ty::I32,
                Move(d, s) => s != d && owned(t(d)?) && t(s)? == t(d)?,
                Acquire(d, s) => t(d)? == Ty::Text && t(s)? == Ty::Text && s != d,
                DropIfLive(r) => owned(t(r)?) || matches!(t(r)?, Ty::Channel | Ty::Gc),
                Not(d, s) => t(d)? == Ty::Bool && t(s)? == Ty::Bool,
                Binary(d, op, a, b) => {
                    t(a)? == t(b)?
                        && match op.as_str() {
                            "+" | "-" | "*" | "/" | "%" => {
                                (matches!(t(a)?, Ty::I32 | Ty::I64)
                                    || t(a)? == Ty::F64 && op != "%")
                                    && t(d)? == t(a)?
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
                Out(args, _) => args
                    .iter()
                    .all(|r| matches!(t(r), Ok(Ty::Text | Ty::I32 | Ty::I64 | Ty::F64 | Ty::Bool))),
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
                    Service(d, name, args) => {
                        args.iter().try_for_each(read)?;
                        if name == "adopt" {
                            ready[args[0]] = false;
                        }
                        ready[*d] = true;
                    }
                    Variant(d, _, src) => {
                        if let Some(r) = src {
                            read(r)?;
                        }
                        ready[*d] = true;
                    }
                    Array(d, args, n) => {
                        args.iter().try_for_each(read)?;
                        if let Some(r) = n {
                            read(r)?;
                        }
                        ready[*d] = true;
                    }
                    Slice(d, b, l, h) => {
                        read(b)?;
                        read(l)?;
                        read(h)?;
                        ready[*d] = true;
                    }
                    Write(b, i, r) => {
                        read(b)?;
                        read(i)?;
                        read(r)?;
                    }
                    Vector(b, _, args, r) => {
                        read(b)?;
                        args.iter().try_for_each(read)?;
                        if let Some(r) = r {
                            ready[*r] = true;
                        }
                    }
                    StoreRef(ptr, value) => {
                        read(ptr)?;
                        read(value)?;
                    }
                    Address(d, s, _)
                    | Load(d, s)
                    | NegFloat(d, s)
                    | Count(d, s, _)
                    | Take(d, s, _)
                    | Field(d, s, _)
                    | ParseInt(d, s)
                    | Length(d, s, _)
                    | Copy(d, s)
                    | Not(d, s)
                    | Acquire(d, s) => {
                        read(s)?;
                        ready[*d] = true;
                    }
                    Move(d, s) => {
                        read(s)?;
                        ready[*s] = false;
                        ready[*d] = true;
                    }
                    DropIfLive(r) => ready[*r] = false,
                    Index(d, a, b) | Binary(d, _, a, b) | Arg(d, a, b) => {
                        read(a)?;
                        read(b)?;
                        ready[*d] = true;
                    }
                    Pack(d, args) | Call(d, _, args) => {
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
