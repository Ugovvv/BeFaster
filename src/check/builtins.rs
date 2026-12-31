use super::*;
use ast::Kind as K;

pub(super) fn vector_op(e: &ast::Expr) -> bool {
    matches!(e.kind, K::Call(_))
        && matches!(
            e.token.text.as_str(),
            "@::push"
                | "@::pop"
                | "@::reserve"
                | "@::resize"
                | "@::truncate"
                | "@::clear"
                | "@::reverse"
                | "@::insert"
                | "@::remove"
        )
}

impl Checker {
    // A resizing operation is a complete statement, so previously evaluated
    // arguments and assignment destinations cannot outlive a reallocation.
    pub(super) fn vector(
        &mut self,
        e: &ast::Expr,
        dest: Option<(&Token, &Token, Option<Type>)>,
    ) -> Result<Stmt> {
        let t = &e.token;
        let op = &t.text[3..];
        let K::Call(params) = &e.kind else {
            unreachable!()
        };
        let error = || t.err("esperava &mut de um Vec local");
        let Some((first, rest)) = params.split_first() else {
            return Err(error());
        };
        let K::Unary(name) = &first.kind else {
            return Err(error());
        };
        if first.token.text != "&mut" || !matches!(name.kind, K::Atom) {
            return Err(error());
        }
        let local = self.lookup(&name.token)?;
        let Type::Vector(elem) = local.ty else {
            return Err(error());
        };
        if !local.writable {
            return Err(t.err("vetor imutável"));
        }
        let expected: &[Type] = match op {
            "push" => &[elem.ty()],
            "reserve" | "truncate" | "remove" => &[Type::I32],
            "insert" | "resize" => &[Type::I32, elem.ty()],
            _ => &[],
        };
        if rest.len() != expected.len() {
            return Err(t.err("número de argumentos inválido para vetor"));
        }
        let args = rest
            .iter()
            .zip(expected)
            .map(|(a, ty)| self.value(a, Some(*ty)))
            .collect::<Result<_>>()?;
        let result = if let Some((mode, id, ann)) = dest {
            if !matches!(op, "pop" | "remove") || mode.text == "const" {
                return Err(t.err("somente pop e remove produzem valor em val ou mut"));
            }
            if let Some(want) = ann {
                expect(id, want, elem.ty())?
            }
            self.bind(id, elem.ty(), mode.text == "mut", None)?;
            Some(id.pos)
        } else {
            None
        };
        Ok(Stmt::VectorOp {
            owner: local.id,
            elem,
            op: op.into(),
            args,
            pos: t.pos,
            result,
        })
    }

    pub(super) fn managed(
        &mut self,
        mode: &Token,
        id: &Token,
        ann: Option<Type>,
        e: &ast::Expr,
    ) -> Result<Stmt> {
        if mode.text != "val" {
            return Err(mode.err("construção requer val"));
        }
        let t = &e.token;
        let K::Call(args) = &e.kind else {
            unreachable!()
        };
        let (ty, stmt) = match t.text.as_str() {
            "@::adopt" => {
                let err = || t.err("adopt requer move de uma String local");
                let [arg] = args.as_slice() else {
                    return Err(err());
                };
                let K::Unary(src) = &arg.kind else {
                    return Err(err());
                };
                if arg.token.text != "move" || !matches!(src.kind, K::Atom) {
                    return Err(err());
                }
                let local = self.lookup(&src.token)?;
                expect(&src.token, Type::Owned, local.ty)?;
                (Type::Gc, Stmt::Adopt(id.pos, local.id, src.token.pos))
            }
            _ => {
                let expr = self.intrinsic(t, args, true)?;
                if expr.ty == Type::Str {
                    (Type::Owned, Stmt::Allocate(id.pos, expr))
                } else {
                    (expr.ty, Stmt::Let(id.pos, expr))
                }
            }
        };
        if let Some(want) = ann {
            expect(id, want, ty)?
        }
        self.bind(id, ty, false, None)?;
        Ok(stmt)
    }

    pub(super) fn intrinsic(&mut self, t: &Token, args: &[ast::Expr], init: bool) -> Result<Expr> {
        use Type::*;
        let (name, params, ty): (&'static str, &[Type], Type) = match t.text.as_str() {
            "@::try_read_file" => ("text_try_read", &[Str], self.named["Result<String,i32>"]),
            "@::try_read_limit" => (
                "text_try_read_limit",
                &[Str, I32],
                self.named["Result<String,i32>"],
            ),
            "@::try_concat" => (
                "text_try_concat",
                &[Str, Str],
                self.named["Result<String,i32>"],
            ),
            "@::try_substring" => (
                "text_try_substring",
                &[Str, I32, I32],
                self.named["Result<String,i32>"],
            ),
            "@::try_clone" => ("text_try_clone", &[Str], self.named["Result<String,i32>"]),
            "@::try_write_file" => ("text_try_write", &[Str, Str], self.named["Result<i32,i32>"]),
            "@::try_append_file" => (
                "text_try_append",
                &[Str, Str],
                self.named["Result<i32,i32>"],
            ),
            "@::receive" => (
                "task_receive",
                &[Channel, I32],
                self.named["Result<i32,i32>"],
            ),
            "@::cancel" => ("task_cancel", &[Channel], I32),
            "@::try_pool" => ("task_try_pool", &[I32], self.named["Result<i32,i32>"]),
            "@::as_bytes" => ("text_as_bytes", &[Str], Bytes),
            "@::octet" => ("text_octet", &[Bytes, I32], I32),
            "@::length" => ("text_length", &[Bytes], I32),
            "@::argument" => ("text_argument", &[I32, Str], Owned),
            "@::read_file" => ("text_read", &[Str], Owned),
            "@::write_file" => ("text_write", &[Str, Str], Bool),
            "@::append_file" => ("text_append", &[Str, Str], Bool),
            "@::substring" => ("text_substring", &[Str, I32, I32], Owned),
            "@::words" => ("text_words", &[Str], I32),
            "@::pool" => ("task_pool", &[I32], Void),
            "@::send" => ("task_send", &[Channel, I32], Bool),
            "@::await" => ("task_await", &[Channel], I32),
            "@::pending" => ("task_pending", &[Channel], I32),
            "@::bytes" => ("text_bytes", &[Str], I32),
            "@::chars" => ("text_chars", &[Str], I32),
            "@::byte" => ("text_byte", &[Str, I32], I32),
            "@::contains" => ("text_contains", &[Str, Str], Bool),
            "@::starts_with" => ("text_starts", &[Str, Str], Bool),
            "@::ends_with" => ("text_ends", &[Str, Str], Bool),
            "@::concat" => ("text_concat", &[Str, Str], Owned),
            "@::gc" => ("gc", &[I32], Gc),
            "@::take_text" => ("take_text", &[Gc], Owned),
            "@::has_text" => ("has_text", &[Gc], Bool),
            "@::copy_text" => ("copy_text", &[Gc], Str),
            "@::upgrade" => ("upgrade", &[Weak], Gc),
            "@::weak" => ("weak", &[Gc], Weak),
            "@::alive" => ("alive", &[Weak], Bool),
            "@::edge" => ("edge", &[Gc, I32], Gc),
            "@::edges" => ("edges", &[Gc], I32),
            "@::link" => ("link", &[Gc, Gc], Void),
            "@::unlink" => ("unlink", &[Gc, I32], Void),
            "@::clear_links" => ("clear_links", &[Gc], Void),
            "@::value" => ("value", &[Gc], I32),
            "@::set" => ("set", &[Gc, I32], Void),
            "@::collect_trim" => ("collect_trim", &[], I32),
            "@::collect" => ("collect", &[], I32),
            "@::live" => ("live", &[], I32),
            "@::weak_bytes" => ("weak_bytes", &[], I64),
            "@::gc_bytes" => ("gc_bytes", &[], I64),
            "@::collections" => ("collections", &[], I64),
            "@::reclaimed" => ("reclaimed", &[], I64),
            _ => {
                return Err(t.err(format!(
                    "operação desconhecida ou fora de declaração '{}'",
                    t.text
                )));
            }
        };
        if matches!(ty, Gc | Str | Owned) && !init {
            return Err(t.err("use uma declaração val para criar uma raiz ou copiar texto"));
        }
        if args.len() != params.len() {
            return Err(t.err(format!("esperava {} argumento(s)", params.len())));
        }
        let values = args
            .iter()
            .zip(params)
            .map(|(a, p)| {
                if *p == Str && ty != Bytes {
                    let value = self.value(a, None)?;
                    if !matches!(value.ty, Str | Owned | Borrow) {
                        return Err(a.token.err("esperava texto"));
                    }
                    Ok(value)
                } else {
                    self.value(a, Some(*p))
                }
            })
            .collect::<Result<_>>()?;
        Ok(Expr {
            ty,
            pos: t.pos,
            kind: Kind::Builtin(name.into(), values),
        })
    }
}
