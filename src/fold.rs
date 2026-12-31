use crate::hir::{
    Block, Expr, Kind,
    Literal::{self, *},
    Stmt, Type,
};

pub fn optimize(block: &mut Block) {
    for s in block {
        match s {
            Stmt::Array(_, _, items, count) => {
                for x in items {
                    fold(x)
                }
                if let Some(n) = count {
                    fold(n)
                }
            }
            Stmt::Out(args, _) | Stmt::VectorOp { args, .. } => args.iter_mut().for_each(fold),
            Stmt::Write(dest, _, rhs) => {
                fold(dest);
                fold(rhs)
            }
            Stmt::Let(_, e)
            | Stmt::Store(_, e)
            | Stmt::Eval(e)
            | Stmt::Assert(e)
            | Stmt::Return(Some(e)) => fold(e),
            Stmt::Chain(arms, tail) => {
                for (e, body) in arms {
                    fold(e);
                    optimize(body);
                }
                optimize(tail);
            }
            Stmt::If(e, y, n) => {
                fold(e);
                optimize(y);
                optimize(n)
            }
            Stmt::While(e, b) => {
                fold(e);
                optimize(b)
            }
            Stmt::For(_, a, z, _, b) => {
                fold(a);
                fold(z);
                optimize(b)
            }
            _ => (),
        }
    }
}
// Leave failing operations in place: they may be on a path that is never taken.
pub fn fold(e: &mut Expr) {
    let v = match &mut e.kind {
        Kind::Unary(_, a) => {
            fold(a);
            match &a.kind {
                Kind::Literal(Bool(b)) => Some(Bool(!b)),
                Kind::Literal(Int(n)) => n.checked_neg().map(Int),
                Kind::Literal(Float(n)) => Some(Float(-n)),
                _ => None,
            }
        }
        Kind::Binary(op, a, b) => {
            fold(a);
            fold(b);
            match (&a.kind, &b.kind) {
                (Kind::Literal(x), Kind::Literal(y)) => calc(op, x, y, a.ty),
                (Kind::Literal(Bool(false)), _) if op == "&&" => Some(Bool(false)),
                (Kind::Literal(Bool(true)), _) if op == "||" => Some(Bool(true)),
                _ => None,
            }
        }
        Kind::Len(a) => {
            fold(a);
            None
        }
        Kind::Slice(_, i, d) | Kind::Arg(i, d) => {
            fold(i);
            fold(d);
            None
        }
        Kind::Index(_, i) => {
            fold(i);
            None
        }
        Kind::Record(args)
        | Kind::Call(_, args)
        | Kind::Parallel(_, args, _)
        | Kind::Builtin(_, args) => {
            for a in args {
                fold(a)
            }
            None
        }
        _ => None,
    };
    if let Some(v) = v {
        if let Int(n) = v
            && e.ty == Type::I32
            && i32::try_from(n).is_err()
        {
            return;
        }
        e.kind = Kind::Literal(v);
    }
}

fn calc(op: &str, x: &Literal, y: &Literal, ty: Type) -> Option<Literal> {
    match (x, y) {
        (Int(a), Int(b)) => {
            if ty == Type::I32 && *a == i32::MIN as i64 && *b == -1 && matches!(op, "/" | "%") {
                return None;
            }
            Some(match op {
                "+" => Int(a.checked_add(*b)?),
                "-" => Int(a.checked_sub(*b)?),
                "*" => Int(a.checked_mul(*b)?),
                "/" => Int(a.checked_div(*b)?),
                "%" => Int(a.checked_rem(*b)?),
                "<" => Bool(a < b),
                ">" => Bool(a > b),
                "<=" => Bool(a <= b),
                ">=" => Bool(a >= b),
                "==" => Bool(a == b),
                "!=" => Bool(a != b),
                _ => return None,
            })
        }
        (Bool(a), Bool(b)) => Some(Bool(match op {
            "&&" => *a && *b,
            "||" => *a || *b,
            "==" => a == b,
            "!=" => a != b,
            _ => return None,
        })),
        (Text(a), Text(b)) => Some(Bool((a == b) == (op == "=="))),
        _ => None,
    }
}
