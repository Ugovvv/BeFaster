//! Linear scan of single-definition scalar temporaries. No changes to MIR,
//! no alias assumptions and no repair moves across control-flow edges.
//! r8..r12 are scratch in the private ABI. Helpers, syscalls and calls
//! are barriers, even if their current implementation preserves a register.
use super::*;

#[derive(Default, Clone)]
struct Span {
    start: Option<Pc>,
    end: Pc,
    blocked: bool,
}

pub(super) fn allocate(f: &Function) -> Vec<Option<&'static str>> {
    use Op::*;
    let mut spans = vec![Span::default(); f.types.len()];
    let mut heads = vec![false; f.code.len()];
    for inst in &f.code {
        if let Branch(_, _, to) | Jump(to) = inst.op {
            heads[to] = true;
        }
    }
    let mut head = 0;
    for (pc, inst) in f.code.iter().enumerate() {
        if heads[pc] {
            head = pc;
        }
        let mut read = |r: Reg| {
            let span = &mut spans[r];
            span.blocked |= span.start.is_none_or(|first| first < head);
            span.end = pc;
        };
        let mut split = false;
        let mut def = None;
        match &inst.op {
            Const(d, _) => def = Some(*d),
            Copy(d, s) | Not(d, s) | Load(d, s) | Count(d, s, _) | Length(d, s, _) => {
                read(*s);
                def = Some(*d);
            }
            Binary(d, _, a, b) | Index(d, a, b) => {
                read(*a);
                read(*b);
                def = Some(*d);
                split = f.types[*a] == Ty::Text;
            }
            StoreRef(a, b) => {
                read(*a);
                read(*b);
            }
            Write(a, b, c) => {
                read(*a);
                read(*b);
                read(*c);
            }
            Slice(_, s, a, b) => {
                read(*s);
                read(*a);
                read(*b);
            }
            Assert(a) => read(*a),
            Branch(a, _, _) => {
                read(*a);
                split = true;
            }
            Ret(a) => {
                if let Some(r) = a {
                    read(*r);
                }
                split = true;
            }
            Jump(_) | Unreachable => split = true,
            Address(_, s, _) => spans[*s].blocked = true,
            // Calls push all operands before entering the callee.
            Call(d, _, args) => {
                for &a in args {
                    read(a);
                }
                spans[*d].blocked = true;
                split = true;
            }
            // All other operations require stack slots for their operands.
            // Unsupported operations are rejected by the emitter.
            Array(_, args, n) => {
                for &a in args.iter().chain(n) {
                    spans[a].blocked = true;
                }
                split = true;
            }
            Service(_, _, args) | Out(args, _) => {
                if let Service(d, _, _) = inst.op {
                    spans[d].blocked = true;
                }
                for &a in args {
                    spans[a].blocked = true;
                }
                split = true;
            }
            Arg(d, i, value) => {
                spans[*d].blocked = true;
                spans[*i].blocked = true;
                spans[*value].blocked = true;
                split = true;
            }
            Acquire(..) | Move(..) | DropIfLive(..) => split = true,
            Vector(..) | Pack(..) | Field(..) | Take(..) | Variant(..) | ParseInt(..)
            | NegFloat(..) => return vec![None; f.types.len()],
        }
        if let Some(d) = def {
            let span = &mut spans[d];
            span.blocked |= span.start.replace(pc).is_some();
            span.end = pc;
        }
        if split {
            head = pc + 1;
        }
    }
    let mut candidates = Vec::new();
    for (r, span) in spans.iter().enumerate().skip(f.params) {
        if !span.blocked
            && matches!(f.types[r], Ty::I32 | Ty::I64 | Ty::Bool)
            && let Some(start) = span.start
        {
            candidates.push((start, span.end, r));
        }
    }
    candidates.sort_unstable();
    let mut slots = vec![None; f.types.len()];
    let mut pool = [("r8", 0), ("r9", 0), ("r10", 0), ("r11", 0), ("r12", 0)];
    for (start, end, r) in candidates {
        if let Some((name, next)) = pool.iter_mut().find(|(_, next)| *next <= start) {
            *next = end + 1;
            slots[r] = Some(*name);
        }
    }
    slots
}
