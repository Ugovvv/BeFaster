use super::*;

#[derive(Clone)]
pub(super) struct Enum {
    pub ty: Type,
    variants: Vec<(String, Option<Type>)>,
}

impl Checker {
    pub(super) fn register_enum(
        &mut self,
        name: &Token,
        number: usize,
        members: Vec<(Token, Option<Token>)>,
    ) -> Result<Type> {
        let data = members.iter().any(|(_, p)| p.is_some());
        let ty = if data {
            Type::Record(
                self.records.len(),
                members
                    .iter()
                    .any(|(_, p)| p.as_ref().is_some_and(|t| t.text == "String")),
            )
        } else {
            Type::Tag(number)
        };
        let mut variants = vec![];
        let mut fields = vec![("tag".to_owned(), Type::I32)];
        for (i, (key, payload)) in members.into_iter().enumerate() {
            if key.text == "_" {
                return Err(key.err("variante reservada para o padrão geral"));
            }
            let arg = if let Some(t) = payload {
                let v = match self.named.get(&t.text) {
                    Some(v) => *v,
                    None if t.text == "String" => Type::Owned,
                    None => super::ty(&t)?,
                };
                if matches!(v, Type::Record(_, true) | Type::Weak) {
                    return Err(t.err("variante requer um valor copiável"));
                }
                Some(v)
            } else {
                None
            };
            self.tags
                .insert(format!("{}::{}", name.text, key.text), (ty, i as i64));
            fields.push((key.text.clone(), arg.unwrap_or(Type::Bool)));
            variants.push((key.text, arg));
        }
        if data {
            self.records.push(Record {
                fields,
                tagged: true,
            })
        }
        self.enums.push(Enum { ty, variants });
        Ok(ty)
    }
    pub(super) fn variant(&mut self, e: &ast::Expr) -> Result<(Type, Kind)> {
        let (ty, i) = self.tags[&e.token.text];
        let want = self.enums.iter().find(|d| d.ty == ty).unwrap().variants[i as usize].1;
        let data = match (want, &e.kind) {
            (None, ast::Kind::Atom) => None,
            (Some(Type::Owned), ast::Kind::Call(args)) if args.len() == 1 => {
                let arg = &args[0];
                let ast::Kind::Unary(inner) = &arg.kind else {
                    return Err(arg.token.err("variante String requer move"));
                };
                if arg.token.text != "move" || !matches!(inner.kind, ast::Kind::Atom) {
                    return Err(arg.token.err("variante String requer move"));
                }
                let src = self.lookup(&inner.token)?;
                expect(&inner.token, Type::Owned, src.ty)?;
                Some(Box::new(Expr {
                    pos: inner.token.pos,
                    ty: src.ty,
                    kind: Kind::Transfer(src.id),
                }))
            }
            (Some(v), ast::Kind::Call(args)) if args.len() == 1 => {
                Some(Box::new(self.value(&args[0], Some(v))?))
            }
            _ => return Err(e.token.err("argumentos incompatíveis com a variante")),
        };
        Ok((ty, Kind::Variant(i as usize, data)))
    }
    /// Desugar an early return before MIR so moves, cleanups and
    /// reachability use exactly the same rules as explicit branches.
    pub(super) fn propagate_result(
        &mut self,
        site: &Token,
        id: &Token,
        source: &ast::Expr,
        out: &mut Block,
    ) -> Result<()> {
        let init = self.value(source, None)?;
        let carrier = |ty: Type| {
            self.named.iter().find_map(|(key, value)| {
                if *value != ty {
                    return None;
                }
                if key.starts_with("Result<") {
                    Some(true)
                } else if key.starts_with("Option<") {
                    Some(false)
                } else {
                    None
                }
            })
        };
        let Some(is_result) = carrier(init.ty) else {
            return Err(site.err("try requer Result ou Option"));
        };
        if carrier(self.result) != Some(is_result) {
            return Err(site.err("try requer retorno da mesma família Result ou Option"));
        }
        let variants = |ty: Type| &self.enums.iter().find(|e| e.ty == ty).unwrap().variants;
        let value = variants(init.ty)[0].1.unwrap();
        let error = variants(init.ty)[1].1;
        if variants(self.result)[1].1 != error {
            return Err(site.err("try requer o mesmo tipo de erro no retorno"));
        }
        let pos = site.pos;
        let field = |index, ty| Expr {
            pos,
            ty,
            kind: Kind::Field(pos, vec![index]),
        };
        let failure = Expr {
            pos,
            ty: self.result,
            kind: Kind::Variant(
                1,
                error.map(|t| {
                    let mut err = field(2, t);
                    if t == Type::Owned {
                        err.kind = Kind::TakeString(pos, 2);
                    }
                    Box::new(err)
                }),
            ),
        };
        let condition = binary(
            &Token::new(pos, "!="),
            field(0, Type::I32),
            Expr {
                pos,
                ty: Type::I32,
                kind: Kind::Literal(Literal::Int(0)),
            },
        )?;
        self.bind(id, value, false, None)?;
        if let Kind::Local(from) = init.kind
            && matches!(init.ty, Type::Record(_, true))
        {
            out.push(Stmt::Move(pos, from, source.token.pos, init.ty));
        } else {
            out.push(Stmt::Let(pos, init));
        }
        out.push(Stmt::If(
            condition,
            vec![Stmt::Return(Some(failure))],
            vec![],
        ));
        let mut payload = field(1, value);
        if value == Type::Owned {
            payload.kind = Kind::TakeString(pos, 1);
        }
        out.push(Stmt::Let(id.pos, payload));
        Ok(())
    }

    pub(super) fn match_value(&mut self, name: &Token, arms: &[ast::Arm]) -> Result<Stmt> {
        let var = self.lookup(name)?;
        let def = self
            .enums
            .iter()
            .find(|v| v.ty == var.ty)
            .ok_or_else(|| name.err("match requer enum"))?
            .clone();
        let mut seen = std::collections::HashSet::new();
        let mut branches = vec![];
        let mut wildcard = false;
        if arms.len() > 96 {
            return Err(name.err("match excede 96 braços"));
        }
        for arm in arms {
            let pat = &arm.name;
            if wildcard || seen.len() == def.variants.len() {
                return Err(pat.err("padrão inalcançável"));
            }
            let (index, payload) = if pat.text == "_" {
                wildcard = true;
                (0, None)
            } else {
                let i = def
                    .variants
                    .iter()
                    .position(|(v, _)| *v == pat.text)
                    .ok_or_else(|| pat.err("variante desconhecida"))?;
                if !seen.insert(i) {
                    return Err(pat.err("variante duplicada"));
                }
                (i, def.variants[i].1)
            };
            let mut body = vec![];
            self.scopes.push(HashMap::new());
            if let Some(binding) = &arm.binding {
                let ty = payload.ok_or_else(|| pat.err("variante sem dados"))?;
                if binding.text != "_" {
                    let ty = if ty == Type::Owned { Type::Borrow } else { ty };
                    self.bind(binding, ty, false, None)?;
                    body.push(Stmt::Let(
                        binding.pos,
                        Expr {
                            pos: pat.pos,
                            ty,
                            kind: Kind::Field(var.id, vec![index + 1]),
                        },
                    ));
                }
            }
            body.extend(self.statements(&arm.body)?);
            self.scopes.pop();
            branches.push((index, body));
        }
        if !wildcard && seen.len() != def.variants.len() {
            let missing = def
                .variants
                .iter()
                .enumerate()
                .filter(|(i, _)| !seen.contains(i))
                .map(|(_, v)| v.0.clone())
                .collect::<Vec<_>>();
            return Err(name.err(format!(
                "match não exaustivo, faltam {}",
                missing.join(", ")
            )));
        }
        let pos = name.pos;
        let mut tail = vec![];
        for (i, body) in branches.into_iter().rev() {
            let tag = if matches!(var.ty, Type::Tag(_)) {
                Expr {
                    ty: var.ty,
                    pos,
                    kind: Kind::Local(var.id),
                }
            } else {
                Expr {
                    ty: Type::I32,
                    pos,
                    kind: Kind::Field(var.id, vec![0]),
                }
            };
            let expected = Expr {
                ty: tag.ty,
                pos,
                kind: Kind::Literal(Literal::Int(i as i64)),
            };
            let condition = if tail.is_empty() {
                Expr {
                    ty: Type::Bool,
                    pos,
                    kind: Kind::Literal(Literal::Bool(true)),
                }
            } else {
                binary(&Token::new(pos, "=="), tag, expected)?
            };
            tail = vec![Stmt::If(condition, body, tail)];
        }
        // Reading the discriminant is required even for a sole wildcard arm.
        tail.insert(
            0,
            Stmt::Eval(Expr {
                ty: var.ty,
                pos,
                kind: Kind::Local(var.id),
            }),
        );
        Ok(Stmt::If(
            Expr {
                ty: Type::Bool,
                pos,
                kind: Kind::Literal(Literal::Bool(true)),
            },
            tail,
            vec![],
        ))
    }
}
