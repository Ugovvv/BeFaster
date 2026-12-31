use crate::{Result, hir::*, lexer::Token, parser as ast};
mod builtins;
mod order;
mod patterns;
mod scopes;
use patterns::Enum;
use std::collections::HashMap;

#[derive(Clone)]
struct Local {
    id: Id,
    ty: Type,
    writable: bool,

    value: Option<Literal>,
}
#[derive(Clone)]
struct Signature {
    id: Id,
    params: Vec<Type>,
    result: Type,
    label: String,
}
struct Checker {
    named: HashMap<String, Type>,
    tags: HashMap<String, (Type, i64)>,
    records: Vec<Record>,
    enums: Vec<Enum>,
    sigs: HashMap<String, Signature>,
    scopes: scopes::Scopes,
    symbols: Vec<Symbol>,
    result: Type,
    loops: usize,
    loans: Vec<(Id, bool, Region)>,
}
fn ty(t: &Token) -> Result<Type> {
    match t.text.as_str() {
        "i32" => Ok(Type::I32),
        "i64" => Ok(Type::I64),
        "bool" => Ok(Type::Bool),
        "str" => Ok(Type::Str),
        "Bytes" => Ok(Type::Bytes),
        "Weak" => Ok(Type::Weak),
        "f64" => Ok(Type::F64),
        _ => Err(t.err(format!("tipo desconhecido ou inválido '{}'", t.text))),
    }
}
fn element(t: &Token, base: &str) -> Result<Elem> {
    match base {
        "i32" => Ok(Elem::I32),
        "i64" => Ok(Elem::I64),
        "f64" => Ok(Elem::F64),
        "bool" => Ok(Elem::Bool),
        _ => Err(t.err("esperava i32, i64, f64 ou bool")),
    }
}
fn parameter_type(t: &Token) -> Result<Type> {
    if t.text == "Gc" {
        return Ok(Type::Gc);
    }
    if t.text == "Weak" {
        return Ok(Type::Weak);
    }
    if t.text == "&String" {
        return Ok(Type::Borrow);
    }
    if let Some(name) = t.text.strip_prefix('&') {
        let exclusive = name.starts_with("mut ");
        let name = name.strip_prefix("mut ").unwrap_or(name);
        return if let Some(base) = name.strip_suffix("[]") {
            Ok(Type::View(element(t, base)?, exclusive))
        } else {
            Ok(Type::Ref(element(t, name)?, exclusive))
        };
    }
    if t.text.ends_with("[]") {
        return Err(t.err("passe arrays por &T[] ou &mut T[]"));
    }
    ty(t)
}
fn expect(t: &Token, want: Type, got: Type) -> Result<()> {
    if want != got {
        Err(t.err(format!("esperava {want}, encontrei {got}")))
    } else {
        Ok(())
    }
}
pub fn check(unit: ast::Unit) -> Result<Program> {
    check_traced(unit, &mut crate::profile::Trace::default(), false)
}
pub(crate) fn check_traced(
    unit: ast::Unit,
    trace: &mut crate::profile::Trace,
    summary: bool,
) -> Result<Program> {
    let mut cache = crate::semantic::Cache::open(&unit, trace, summary);
    let ast = unit.functions;
    let mut c = Checker {
        named: HashMap::new(),
        tags: HashMap::new(),
        records: vec![],
        enums: vec![],
        sigs: HashMap::new(),
        scopes: Default::default(),
        symbols: vec![],
        result: Type::Void,
        loops: 0,
        loans: vec![],
    };
    let ordered = order::resolve(unit.types)?;
    for (number, d) in ordered.into_iter().enumerate() {
        let name = d.name;
        if c.named.contains_key(&name.text)
            || parameter_type(&name).is_ok()
            || matches!(
                name.text.as_str(),
                "String" | "void" | "Vec" | "main" | "clone"
            )
        {
            return Err(name.err("tipo duplicado ou reservado"));
        }
        let value = if d.enumeration {
            c.register_enum(&name, number, d.members)?
        } else {
            let mut fields = vec![];
            let mut owned = false;
            for (field, t) in d.members {
                let t = t.unwrap();
                let v = if t.text == "String" {
                    owned = true;
                    Type::Owned
                } else {
                    c.named
                        .get(&t.text)
                        .copied()
                        .map(Ok)
                        .unwrap_or_else(|| ty(&t))?
                };
                if matches!(v, Type::Record(_, true)) {
                    owned = true;
                }
                if !matches!(v, Type::Owned | Type::Record(..) | Type::Tag(_) | Type::Str)
                    && v.scalar().is_none()
                {
                    return Err(t.err("campo inválido"));
                }
                fields.push((field.text, v));
            }
            c.records.push(Record {
                fields,
                tagged: false,
            });
            Type::Record(c.records.len() - 1, owned)
        };
        c.named.insert(name.text, value);
    }
    let named = c.named.clone();
    let tagged = c.records.iter().map(|r| r.tagged).collect::<Vec<_>>();
    let signature_type = |t: &Token, parameter: bool| match named.get(&t.text) {
        Some(Type::Record(r, true)) if parameter || !tagged[*r] => {
            Err(t.err("struct com String requer proprietário local"))
        }
        Some(v) => Ok(*v),
        None if parameter => parameter_type(t),
        None => ty(t),
    };
    for f in &ast {
        let name = &f.name;
        if c.named.contains_key(&name.text)
            || c.sigs.contains_key(&name.text)
            || matches!(name.text.as_str(), "assert" | "String" | "clone")
        {
            return Err(name.err("função duplicada ou reservada"));
        }
        let params = f
            .params
            .iter()
            .map(|(_, t)| signature_type(t, true))
            .collect::<Result<Vec<_>>>()?;
        let result = match &f.result {
            Some(t) if t.text != "void" => signature_type(t, false)?,
            None if name.text == "main" => Type::I32,
            _ => Type::Void,
        };
        if name.text == "main" && (!params.is_empty() || !matches!(result, Type::Void | Type::I32))
        {
            return Err(name.err("main deve ser sem parâmetros e retornar i32 ou void"));
        }
        let label = format!(
            "fn {}({}): {result}",
            name.text,
            params
                .iter()
                .map(Type::to_string)
                .collect::<Vec<_>>()
                .join(", ")
        );
        c.symbol(name, name.pos, label.clone());
        c.sigs.insert(
            name.text.clone(),
            Signature {
                id: name.pos,
                params,
                result,
                label,
            },
        );
    }
    if !c.sigs.contains_key("main") {
        return Err(Token::new(0, "").err("faltou fn main()"));
    }
    let mut effects = crate::mir::Effects::default();
    let mut gc_site = None;
    let mut functions = vec![];
    for f in ast {
        trace.enter("analysis_lookup");
        let key = cache.as_ref().and_then(|c| c.key(&f));
        let sig = c.sigs[&f.name.text].clone();
        if summary
            && let Some(row) = cache
                .as_mut()
                .and_then(|cache| cache.take::<crate::semantic::Summary>(&key))
        {
            gc_site = gc_site.or(row.gc_site);
            effects.merge(row.effects);
            // Never expose a partially populated program to a backend or policy check.
            continue;
        }
        let (args, body, graph) = if !summary
            && let Some(entry) = cache
                .as_mut()
                .and_then(|cache| cache.take::<crate::semantic::Entry>(&key))
        {
            c.symbols.extend(entry.symbols);
            (entry.args, entry.body, entry.graph)
        } else {
            let start = c.symbols.len();
            trace.enter("typing");
            c.result = sig.result;
            c.scopes.push();
            let mut args = vec![];
            for ((id, _), ty) in f.params.iter().zip(sig.params) {
                c.bind(id, ty, false, None)?;
                args.push((id.pos, ty));
            }
            let mut body = c.statements(&f.body)?;
            trace.enter("mir");
            let graph = crate::mir::Graph::lower(&body);
            trace.enter("ownership");
            let falls_through = graph.verify(&args, &c.symbols)?;
            if falls_through && sig.result != Type::Void {
                if f.name.text == "main" && f.result.is_none() {
                    body.push(Stmt::Return(Some(Expr {
                        pos: f.name.pos,
                        ty: Type::I32,
                        kind: Kind::Literal(Literal::Int(0)),
                    })))
                } else {
                    return Err(f
                        .name
                        .err(format!("faltou ret em algum caminho de '{}'", f.name.text)));
                }
            }
            c.scopes.pop();
            if let (Some(cache), Some(key)) = (&mut cache, key) {
                trace.enter("analysis_store");
                if !summary {
                    cache.put(key, &args, &body, &graph, &c.symbols[start..]);
                }
            }
            (args, body, graph)
        };
        let mut local_gc = graph.gc_site;
        if matches!(sig.result, Type::Weak)
            || args
                .iter()
                .any(|(_, ty)| matches!(ty, Type::Gc | Type::Weak))
        {
            local_gc = Some(f.name.pos);
        }
        if summary && let (Some(cache), Some(key)) = (&mut cache, key) {
            trace.enter("analysis_store");
            cache.save_summary(key, local_gc, &graph, f.name.pos);
        }
        gc_site = gc_site.or(local_gc);
        trace.enter("effects");
        effects.record(f.name.pos, &graph);
        functions.push(Function {
            name: f.name,
            args,
            result: sig.result,
            body,
        });
    }
    trace.enter("effects");
    let (reachable, recursive) = effects.verify(c.sigs["main"].id)?;
    if let Some(cache) = cache {
        cache.publish(trace);
    }
    c.symbols.sort_unstable_by_key(|s| s.token.pos);
    c.symbols.dedup_by_key(|s| s.token.pos);
    Ok(Program {
        external: Default::default(),
        records: c.records,
        gc_site,
        reachable,
        recursive,
        functions,
        symbols: c.symbols,
    })
}

impl Checker {
    fn symbol(&mut self, t: &Token, def: Id, label: String) {
        self.symbols.push(Symbol {
            token: t.clone(),
            def,
            label,
        })
    }
    fn bind(&mut self, id: &Token, ty: Type, writable: bool, value: Option<Literal>) -> Result<()> {
        if !self.scopes.bind(
            &id.text,
            Local {
                id: id.pos,
                ty,
                writable,
                value,
            },
        ) {
            return Err(id.err("nome duplicado no mesmo escopo"));
        }
        self.symbol(id, id.pos, format!("{}: {ty}", id.text));
        Ok(())
    }
    fn lookup(&mut self, t: &Token) -> Result<Local> {
        let v = self.resolve(t)?;
        self.access(t, v.id, false, &Region::default())?;
        Ok(v)
    }
    fn access(&self, t: &Token, id: Id, write: bool, part: &Region) -> Result<()> {
        if self.loans.iter().any(|(root, exclusive, region)| {
            *root == id && (write || *exclusive) && region.overlaps(part)
        }) {
            return Err(t.err("acesso durante empréstimo exclusivo"));
        }
        Ok(())
    }
    fn reserve(&mut self, site: &Token, value: &Expr) -> Result<()> {
        let owner = value.origin();
        let area = value.region();
        self.access(site, owner, value.ty.exclusive(), &area)?;
        self.loans.push((owner, value.ty.exclusive(), area));
        Ok(())
    }
    fn resolve(&mut self, t: &Token) -> Result<Local> {
        let var = self
            .scopes
            .get(&t.text)
            .ok_or_else(|| t.err(format!("nome desconhecido '{}'", t.text)))?;
        self.symbol(t, var.id, format!("{}: {}", t.text, var.ty));
        Ok(var)
    }
    fn block(&mut self, b: &ast::Block) -> Result<Block> {
        self.scopes.push();
        let result = self.statements(b)?;
        self.scopes.pop();
        Ok(result)
    }
    fn declaration(
        &mut self,
        mode: &Token,
        id: &Token,
        ann: Option<&Token>,
        e: &ast::Expr,
    ) -> Result<Stmt> {
        use ast::Kind as K;
        let annotation = ann
            .map(|t| {
                if let Some(base) = t
                    .text
                    .strip_prefix("Vec<")
                    .and_then(|v| v.strip_suffix('>'))
                {
                    Ok(Type::Vector(element(t, base)?))
                } else if t.text.starts_with('&') || matches!(t.text.as_str(), "Gc" | "Weak") {
                    parameter_type(t)
                } else if let Some(base) = t.text.strip_suffix("[]") {
                    Ok(Type::Array(element(t, base)?))
                } else if t.text == "String" {
                    Ok(Type::Owned)
                } else {
                    self.named
                        .get(&t.text)
                        .copied()
                        .map(Ok)
                        .unwrap_or_else(|| ty(t))
                }
            })
            .transpose()?;
        if e.token.text == "@::channel"
            && let K::Call(args) = &e.kind
        {
            if mode.text != "val" || annotation.is_some() || args.len() != 1 {
                return Err(e.token.err("use val nome = @::channel(capacidade)"));
            }
            let n = self.value(&args[0], Some(Type::I32))?;
            self.bind(id, Type::Channel, false, None)?;
            return Ok(Stmt::Let(
                id.pos,
                Expr {
                    ty: Type::Channel,
                    pos: e.token.pos,
                    kind: Kind::Builtin("task_channel".into(), vec![n]),
                },
            ));
        }
        if builtins::vector_op(e) {
            return self.vector(e, Some((mode, id, annotation)));
        }
        if matches!(e.kind, K::Call(_))
            && matches!(
                e.token.text.as_str(),
                "@::read_file"
                    | "@::argument"
                    | "@::substring"
                    | "@::concat"
                    | "@::adopt"
                    | "@::gc"
                    | "@::edge"
                    | "@::upgrade"
                    | "@::copy_text"
                    | "@::take_text"
            )
        {
            return self.managed(mode, id, annotation, e);
        }
        if let K::Array(values, count) = &e.kind {
            if mode.text == "const" {
                return Err(mode.err("array requer val ou mut"));
            }
            let mut items = Vec::with_capacity(values.len());
            let mut element_type = annotation.and_then(Type::element);
            for item in values {
                let value = self.value(item, element_type.map(Elem::ty))?;
                element_type = Some(
                    value
                        .ty
                        .scalar()
                        .ok_or_else(|| item.token.err("array requer elementos escalares"))?,
                );
                items.push(value)
            }
            let elem =
                element_type.ok_or_else(|| e.token.err("array vazio requer tipo explícito"))?;
            let array = if matches!(annotation, Some(Type::Vector(_))) {
                Type::Vector(elem)
            } else {
                Type::Array(elem)
            };
            if let Some(want) = annotation {
                expect(id, want, array)?
            }
            let size = count
                .as_ref()
                .map(|n| self.value(n, Some(Type::I32)))
                .transpose()?;
            self.bind(id, array, mode.text == "mut", None)?;
            return Ok(Stmt::Array(id.pos, elem, items, size));
        }
        let stmt = match (&e.kind, e.token.text.as_str()) {
            (K::Call(args), op @ ("String" | "clone")) => {
                let [arg] = args.as_slice() else {
                    return Err(e.token.err("esperava um argumento"));
                };
                let x = self.value(arg, None)?;
                if op == "String" {
                    expect(&arg.token, Type::Str, x.ty)?
                } else if !matches!(x.ty, Type::Owned | Type::Borrow) {
                    return Err(arg.token.err("clone requer String"));
                }
                Stmt::Allocate(id.pos, x)
            }
            _ => {
                let explicit = matches!(e.kind, K::Unary(_)) && e.token.text == "move";
                let source = match &e.kind {
                    K::Unary(inner) if explicit => inner.as_ref(),
                    _ => e,
                };
                let mut init = self.value(source, annotation)?;
                if init.ty.borrowed() {
                    let K::Unary(inner) = &e.kind else {
                        return Err(id.err("não copie um empréstimo nomeado"));
                    };
                    if mode.text != "val"
                        || !matches!(e.token.text.as_str(), "&" | "&mut")
                        || (!matches!(init.kind, Kind::Field(..))
                            && self.lookup(&inner.token)?.ty.borrowed())
                    {
                        return Err(id.err("empréstimo nomeado requer val e proprietário direto"));
                    }
                }
                if init.ty == Type::Gc && mode.text != "val" {
                    return Err(mode.err("raiz do GC requer val"));
                }
                if let Type::Record(r, owns) = init.ty {
                    let mutable = mode.text == "mut" && !self.records[r].tagged;
                    if mode.text != "val" && !mutable {
                        return Err(mode.err("use val para enum e val ou mut para struct"));
                    }
                    self.bind(id, init.ty, mutable, None)?;
                    if let Kind::Local(from) = init.kind {
                        return Ok(Stmt::Move(id.pos, from, source.token.pos, init.ty));
                    }
                    if explicit
                        || (owns
                            && !matches!(
                                init.kind,
                                Kind::Record(_)
                                    | Kind::Variant(..)
                                    | Kind::Builtin(..)
                                    | Kind::Call(..)
                            ))
                    {
                        return Err(id.err("esperava construtor ou proprietário local"));
                    }
                    return Ok(Stmt::Let(id.pos, init));
                }
                if init.ty != Type::Owned && !matches!(init.ty, Type::Array(_) | Type::Vector(_)) {
                    if explicit {
                        return Err(id.err("move requer String ou array"));
                    }
                    let constant = if mode.text == "const" {
                        crate::fold::fold(&mut init);
                        let Kind::Literal(v) = &init.kind else {
                            return Err(e.token.err("const requer expressão constante válida"));
                        };
                        Some(v.clone())
                    } else {
                        None
                    };
                    self.bind(id, init.ty, mode.text == "mut", constant)?;
                    return Ok(Stmt::Let(id.pos, init));
                }
                let Kind::Local(from) = init.kind else {
                    return Err(id.err("esperava proprietário local"));
                };
                if matches!(init.ty, Type::Array(_) | Type::Vector(_)) {
                    if mode.text == "const" {
                        return Err(mode.err("array requer val ou mut"));
                    }
                    self.bind(id, init.ty, mode.text == "mut", None)?;
                    return Ok(Stmt::Move(id.pos, from, source.token.pos, init.ty));
                }
                Stmt::Move(id.pos, from, source.token.pos, Type::Owned)
            }
        };
        if mode.text != "val" {
            return Err(mode.err("String requer val"));
        }
        if let Some(want) = annotation {
            expect(id, want, Type::Owned)?
        }
        self.bind(id, Type::Owned, false, None)?;
        Ok(stmt)
    }
    fn statements(&mut self, b: &ast::Block) -> Result<Block> {
        use ast::Stmt as S;
        let mut block = vec![];

        for s in b {
            let op = match s {
                S::Try(site, id, expr) => {
                    self.propagate_result(site, id, expr, &mut block)?;
                    continue;
                }
                S::Let(mode, id, ann, e) => self.declaration(mode, id, ann.as_ref(), e)?,
                S::Assign(t, op, e) => {
                    let var = self.lookup(t)?;
                    if matches!(var.ty, Type::Record(..)) {
                        return Err(t.err("atribua apenas a um campo escalar da struct"));
                    }
                    if var.ty.element().is_some() {
                        return Err(t.err("atribua a um índice do array"));
                    }
                    if !var.writable {
                        return Err(t.err(format!("'{}' é imutável", t.text)));
                    }
                    let mut rhs = self.value(e, Some(var.ty))?;
                    if op.text != "=" {
                        let left = Expr {
                            ty: var.ty,
                            pos: t.pos,
                            kind: Kind::Local(var.id),
                        };
                        rhs = binary(&Token::new(op.pos, &op.text[..1]), left, rhs)?;
                    }
                    Stmt::Store(var.id, rhs)
                }
                S::Write(target, op, rhs) => {
                    let dest = self.place(target, true)?;
                    let value = self.value(rhs, Some(dest.ty))?;
                    if op.text != "="
                        && (!dest.ty.numeric() || (op.text == "%=" && dest.ty == Type::F64))
                    {
                        return Err(op.err("atribuição composta inválida"));
                    }
                    Stmt::Write(dest, op.clone(), value)
                }
                S::Expr(e) if builtins::vector_op(e) => self.vector(e, None)?,
                S::Expr(e) => {
                    let value = self.expr(e, None)?;
                    if matches!(value.ty, Type::Record(_, true)) {
                        return Err(e.token.err("valor proprietário requer val ou try"));
                    }
                    Stmt::Eval(value)
                }
                S::Assert(e) => Stmt::Assert(self.value(e, Some(Type::Bool))?),
                S::Out(args, nl) => {
                    let values = args
                        .iter()
                        .map(|e| {
                            let value = self.value(e, None)?;
                            if value.ty.element().is_some()
                                || matches!(
                                    value.ty,
                                    Type::Ref(..)
                                        | Type::Gc
                                        | Type::Weak
                                        | Type::Record(..)
                                        | Type::Bytes
                                        | Type::Tag(_)
                                )
                            {
                                return Err(e.token.err("saída requer um valor, use índice ou *"));
                            }
                            Ok(value)
                        })
                        .collect::<Result<_>>()?;
                    Stmt::Out(values, *nl)
                }
                S::Chain(arms, tail) => {
                    let mut cases = Vec::with_capacity(arms.len());
                    for (cond, body) in arms {
                        cases.push((self.value(cond, Some(Type::Bool))?, self.block(body)?));
                    }
                    Stmt::Chain(cases, self.block(tail)?)
                }
                S::If(e, y, n) => {
                    let cond = self.value(e, Some(Type::Bool))?;
                    let yes = self.block(y)?;
                    let no = self.block(n)?;

                    Stmt::If(cond, yes, no)
                }
                S::While(e, b) => {
                    let cond = self.value(e, Some(Type::Bool))?;
                    self.loops += 1;
                    let body = self.block(b)?;
                    self.loops -= 1;
                    Stmt::While(cond, body)
                }
                S::For(t, a, z, incl, b) => {
                    let start = self.value(a, None)?;
                    if !matches!(start.ty, Type::I32 | Type::I64) {
                        return Err(a.token.err("intervalo requer inteiros"));
                    }
                    let end = self.value(z, Some(start.ty))?;
                    self.loops += 1;
                    self.scopes.push();
                    self.bind(t, start.ty, false, None)?;
                    let body = self.statements(b)?;
                    self.scopes.pop();
                    self.loops -= 1;
                    Stmt::For(t.pos, start, end, *incl, body)
                }
                S::Return(t, v) => {
                    let value = match v {
                        None => {
                            expect(t, self.result, Type::Void)?;
                            None
                        }
                        Some(e) => {
                            let mut result = self.value(e, Some(self.result))?;
                            if matches!(result.ty, Type::Record(_, true))
                                && let Kind::Local(from) = result.kind
                            {
                                result.kind = Kind::Transfer(from);
                            }
                            Some(result)
                        }
                    };
                    Stmt::Return(value)
                }
                S::Match(id, arms) => self.match_value(id, arms)?,
                S::Jump(t) => {
                    if self.loops == 0 {
                        return Err(t.err("salto fora de um laço"));
                    }
                    if t.text == "brk" {
                        Stmt::Break
                    } else {
                        Stmt::Continue
                    }
                }
            };
            block.push(op);
        }
        Ok(block)
    }
    fn value(&mut self, e: &ast::Expr, hint: Option<Type>) -> Result<Expr> {
        let val = self.expr(e, hint)?;
        if val.ty == Type::Channel && hint != Some(Type::Channel) {
            return Err(e.token.err("canal exige uso direto, sem cópia"));
        }
        if val.ty == Type::Void {
            return Err(e.token.err("chamada void não produz valor"));
        }
        if let Some(want) = hint {
            expect(&e.token, want, val.ty)?
        }
        Ok(val)
    }
    fn place(&mut self, e: &ast::Expr, writing: bool) -> Result<Expr> {
        let t = &e.token;
        match &e.kind {
            ast::Kind::Atom if t.text.contains('.') => {
                let (var, field) = self.field(t, writing)?;
                if !var.writable || field.ty.scalar().is_none() {
                    return Err(t.err("atribuição requer campo escalar de struct mut"));
                }
                Ok(field)
            }
            ast::Kind::Index(index) => {
                let var = self.resolve(t)?;
                let elem = var
                    .ty
                    .element()
                    .ok_or_else(|| t.err("índice requer array"))?;
                if writing && !(var.writable || var.ty.exclusive()) {
                    return Err(t.err("array imutável"));
                }
                let i = self.value(index, Some(Type::I32))?;
                self.access(t, var.id, writing, &Region::index(&i))?;
                Ok(Expr {
                    pos: t.pos,
                    ty: elem.ty(),
                    kind: Kind::Index(var.id, Box::new(i)),
                })
            }
            ast::Kind::Unary(a) if t.text == "*" && matches!(a.kind, ast::Kind::Atom) => {
                let var = self.lookup(&a.token)?;
                let Type::Ref(elem, exclusive) = var.ty else {
                    return Err(t.err("* requer referência escalar"));
                };
                if writing && !exclusive {
                    return Err(t.err("referência imutável"));
                }
                Ok(Expr {
                    pos: a.token.pos,
                    ty: elem.ty(),
                    kind: Kind::Deref(var.id),
                })
            }
            _ => Err(t.err("destino de atribuição inválido")),
        }
    }
    fn field(&mut self, t: &Token, write: bool) -> Result<(Local, Expr)> {
        let mut names = t.text.split('.');
        let var = self.resolve(&Token::new(t.pos, names.next().unwrap()))?;
        let mut ty = var.ty;
        let mut path = vec![];
        for name in names {
            let Type::Record(id, _) = ty else {
                return Err(t.err("esperava struct"));
            };
            if self.enums.iter().any(|v| v.ty == ty) {
                return Err(t.err("use match para acessar a variante"));
            }
            let (i, (_, field)) = self.records[id]
                .fields
                .iter()
                .enumerate()
                .find(|(_, v)| v.0 == name)
                .ok_or_else(|| t.err("campo desconhecido"))?;
            path.push(i);
            ty = *field;
        }
        if matches!(ty, Type::Record(_, true)) {
            return Err(t.err("não extraia parcialmente uma struct proprietária"));
        }
        self.access(t, var.id, write, &Region::field(&path))?;
        let kind = Kind::Field(var.id, path);
        Ok((
            var,
            Expr {
                pos: t.pos,
                ty: if ty == Type::Owned { Type::Borrow } else { ty },
                kind,
            },
        ))
    }
    fn borrow(&mut self, a: &ast::Expr, exclusive: bool) -> Result<(Type, Kind)> {
        let t = &a.token;
        if !matches!(a.kind, ast::Kind::Atom | ast::Kind::Slice(..)) {
            return Err(t.err("empréstimo requer nome local"));
        }
        if t.text.contains('.') {
            if !matches!(a.kind, ast::Kind::Atom) {
                return Err(t.err("fatia requer array, o campo não é um array"));
            }
            let (root, field) = self.field(t, exclusive)?;
            if field.ty == Type::Borrow && !exclusive {
                return Ok((field.ty, field.kind));
            }
            let elem = field
                .ty
                .scalar()
                .ok_or_else(|| t.err("empréstimo requer campo escalar ou String compartilhada"))?;
            if exclusive && !root.writable {
                return Err(t.err("empréstimo exclusivo requer mut"));
            }
            return Ok((Type::Ref(elem, exclusive), field.kind));
        }
        let var = self.resolve(t)?;
        if exclusive && !(var.writable || var.ty.exclusive()) {
            return Err(t.err("empréstimo exclusivo requer mut"));
        }
        if let ast::Kind::Slice(lo, hi) = &a.kind {
            let elem = var
                .ty
                .element()
                .ok_or_else(|| t.err("fatia requer array"))?;
            let begin = self.value(lo, Some(Type::I32))?;
            let end = self.value(hi, Some(Type::I32))?;
            self.access(t, var.id, exclusive, &Region::slice(&begin, &end))?;
            return Ok((
                Type::View(elem, exclusive),
                Kind::Slice(var.id, Box::new(begin), Box::new(end)),
            ));
        }
        self.access(t, var.id, exclusive, &Region::default())?;
        if let Some(elem) = var.ty.element() {
            return Ok((Type::View(elem, exclusive), Kind::Local(var.id)));
        }
        if let Type::Ref(elem, _) = var.ty {
            return Ok((Type::Ref(elem, exclusive), Kind::Local(var.id)));
        }
        if var.ty == Type::Owned {
            return Ok((Type::Borrow, Kind::Local(var.id)));
        }
        if let Some(elem) = var.ty.scalar() {
            return Ok((Type::Ref(elem, exclusive), Kind::Address(var.id)));
        }
        Err(t.err("tipo não admite empréstimo"))
    }
    fn expr(&mut self, e: &ast::Expr, hint: Option<Type>) -> Result<Expr> {
        use ast::Kind as K;
        let t = &e.token;
        let s = t.text.as_str();
        let pos = t.pos;
        let (ty, kind) = match &e.kind {
            K::Atom if s.starts_with('"') => (
                Type::Str,
                Kind::Literal(Literal::Text(serde_json::from_str(s).unwrap())),
            ),
            K::Atom if matches!(s, "true" | "false") => {
                (Type::Bool, Kind::Literal(Literal::Bool(s == "true")))
            }
            K::Atom if floating(s) => {
                let n = s
                    .replace('_', "")
                    .parse::<f64>()
                    .map_err(|_| t.err("decimal inválido"))?;
                if !n.is_finite() {
                    return Err(t.err("literal fora de f64"));
                }
                (Type::F64, Kind::Literal(Literal::Float(n)))
            }
            K::Atom if s.as_bytes()[0].is_ascii_digit() => integer(t, hint, false)?,
            K::Atom | K::Call(_)
                if self
                    .tags
                    .get(s)
                    .is_some_and(|(ty, _)| matches!(ty, Type::Record(..))) =>
            {
                self.variant(e)?
            }
            K::Call(args) if s == "@::parse_i32" => {
                let [a] = args.as_slice() else {
                    return Err(t.err("parse_i32 requer texto"));
                };
                let text = self.value(a, None)?;
                if !matches!(text.ty, Type::Str | Type::Owned | Type::Borrow) {
                    return Err(t.err("esperava texto"));
                }
                let Some(ty) = self.named.get("Result<i32,i32>").copied() else {
                    return Err(t.err("declare o resultado como Result<i32,i32>"));
                };
                (ty, Kind::ParseInt(Box::new(text)))
            }
            K::Atom if self.tags.contains_key(s) => {
                let (ty, n) = self.tags[s];
                (ty, Kind::Literal(Literal::Int(n)))
            }
            K::Atom if s.contains('.') => return Ok(self.field(t, false)?.1),
            K::Atom => {
                let var = self.lookup(t)?;
                (
                    var.ty,
                    var.value.map(Kind::Literal).unwrap_or(Kind::Local(var.id)),
                )
            }
            K::Array(..) => return Err(t.err("inicialize o array em uma declaração")),
            K::Slice(..) => return Err(t.err("use & ou &mut para emprestar uma fatia")),
            K::Index(_) => return self.place(e, false),
            K::Call(args) if matches!(self.named.get(s), Some(Type::Record(..))) => {
                let ty = self.named[s];
                if self.enums.iter().any(|v| v.ty == ty) {
                    return Err(t.err("use uma variante do enum"));
                }
                let Type::Record(id, owns) = ty else {
                    unreachable!()
                };
                if owns && hint != Some(ty) {
                    return Err(t.err("construtor com String requer val com tipo explícito"));
                }
                let fields = self.records[id].fields.clone();
                if fields.len() != args.len() {
                    return Err(t.err("número de campos inválido"));
                }
                let mut items = vec![];
                for (arg, (_, want)) in args.iter().zip(fields) {
                    if matches!(want, Type::Owned | Type::Record(_, true)) {
                        let K::Unary(inner) = &arg.kind else {
                            return Err(arg.token.err("campo String requer move"));
                        };
                        if arg.token.text != "move" || !matches!(inner.kind, K::Atom) {
                            return Err(arg.token.err("campo String requer move"));
                        }
                        let src = self.lookup(&inner.token)?;
                        expect(&inner.token, want, src.ty)?;
                        items.push(Expr {
                            ty: want,
                            pos: inner.token.pos,
                            kind: Kind::Transfer(src.id),
                        });
                    } else {
                        items.push(self.value(arg, Some(want))?)
                    }
                }
                (ty, Kind::Record(items))
            }
            K::Call(args) if s == "@::count" => {
                let [a] = args.as_slice() else {
                    return Err(t.err("@::count espera um array"));
                };
                let arr = self.value(a, None)?;
                if arr.ty.element().is_none() {
                    return Err(t.err("@::count espera um array"));
                }
                (Type::I32, Kind::Len(Box::new(arr)))
            }
            K::Call(args) if s == "@::arg" => {
                let [index, default] = args.as_slice() else {
                    return Err(t.err("@::arg espera índice e padrão i32"));
                };
                let i = self.value(index, Some(Type::I32))?;
                let d = self.value(default, Some(Type::I32))?;
                (Type::I32, Kind::Arg(Box::new(i), Box::new(d)))
            }
            K::Call(args)
                if matches!(
                    s,
                    "@::parallel_count" | "@::parallel_sum" | "@::parallel_any" | "@::parallel_all"
                ) =>
            {
                let sum = s == "@::parallel_sum";
                let err = || {
                    t.err(format!(
                        "{s} espera início, fim, threads e função fn(i32): {}",
                        if sum { "i32" } else { "bool" }
                    ))
                };
                let [a, z, n, pred] = args.as_slice() else {
                    return Err(err());
                };
                if !matches!(pred.kind, K::Atom) {
                    return Err(err());
                }
                let sig = self.sigs.get(&pred.token.text).cloned().ok_or_else(err)?;
                if sig.params != [Type::I32]
                    || sig.result != if sum { Type::I32 } else { Type::Bool }
                {
                    return Err(err());
                }
                self.symbol(&pred.token, sig.id, sig.label);
                let args = [a, z, n]
                    .into_iter()
                    .map(|arg| self.value(arg, Some(Type::I32)))
                    .collect::<Result<_>>()?;
                let (ty, op) = match s {
                    "@::parallel_sum" => (Type::I64, "sum"),
                    "@::parallel_any" => (Type::Bool, "any"),
                    "@::parallel_all" => (Type::Bool, "all"),
                    _ => (Type::I32, "count"),
                };
                (ty, Kind::Parallel(sig.id, args, op.into()))
            }
            K::Call(args) if s == "@::spawn" => {
                let [ch, x, callback] = args.as_slice() else {
                    return Err(t.err("spawn requer canal, argumento e função"));
                };
                let sig = self
                    .sigs
                    .get(&callback.token.text)
                    .cloned()
                    .ok_or_else(|| t.err("função de tarefa desconhecida"))?;
                if !matches!(callback.kind, K::Atom)
                    || sig.params != [Type::I32]
                    || sig.result != Type::I32
                {
                    return Err(t.err("tarefa requer fn(i32): i32"));
                }
                self.symbol(&callback.token, sig.id, sig.label);
                let values = vec![
                    self.value(ch, Some(Type::Channel))?,
                    self.value(x, Some(Type::I32))?,
                ];
                (Type::Bool, Kind::Parallel(sig.id, values, "spawn".into()))
            }
            K::Call(args) if s == "@::capacity" => {
                let [a] = args.as_slice() else {
                    return Err(t.err("capacity espera um Vec"));
                };
                let v = self.value(a, None)?;
                if !matches!(v.ty, Type::Vector(_)) {
                    return Err(t.err("capacity espera um Vec"));
                }
                (Type::I32, Kind::Capacity(Box::new(v)))
            }
            K::Call(args) if matches!(s, "@::matmul" | "@::matmul_f64") => {
                let (elem, op) = if s == "@::matmul" {
                    (Elem::I32, "matmul")
                } else {
                    (Elem::F64, "matmul_f64")
                };
                if args.len() != 6 {
                    return Err(t.err("matmul espera destino, a, b, m, k, n"));
                }
                let dst = self.value(&args[0], Some(Type::View(elem, true)))?;
                let depth = self.loans.len();
                self.reserve(t, &dst)?;
                let mut values = vec![dst];
                for (i, arg) in args[1..].iter().enumerate() {
                    values.push(self.value(
                        arg,
                        Some(if i < 2 {
                            Type::View(elem, false)
                        } else {
                            Type::I32
                        }),
                    )?);
                    if i < 2 {
                        self.reserve(&arg.token, &values[i + 1])?;
                    }
                }
                self.loans.truncate(depth);
                (Type::Void, Kind::Builtin(op.into(), values))
            }
            K::Call(args) if s == "@::scaled_add" => {
                let [dest, src, factor] = args.as_slice() else {
                    return Err(t.err("scaled_add espera destino, fonte e fator"));
                };
                let dst = self.value(dest, Some(Type::View(Elem::I32, true)))?;
                let depth = self.loans.len();
                self.reserve(t, &dst)?;
                let src = self.value(src, Some(Type::View(Elem::I32, false)))?;
                self.reserve(t, &src)?;
                let factor = self.value(factor, Some(Type::I32))?;
                self.loans.truncate(depth);
                (
                    Type::Void,
                    Kind::Builtin("scaled_add".into(), vec![dst, src, factor]),
                )
            }
            K::Call(args) if s.starts_with("@::") => return self.intrinsic(t, args, false),
            K::Call(args) => {
                let sig = self.sigs.get(s).cloned().ok_or_else(|| {
                    if let Some((module, _)) = s.split_once("::") {
                        t.err(format!(
                            "função desconhecida '{s}', confira use std::{module}"
                        ))
                    } else {
                        t.err(format!("função desconhecida '{s}'"))
                    }
                })?;
                if sig.params.len() != args.len() {
                    return Err(t.err(format!(
                        "esperava {} argumento(s), recebi {}",
                        sig.params.len(),
                        args.len()
                    )));
                }
                // Keep earlier reference arguments live during later arguments,
                // including all nested calls. No reference can escape the callee.
                let depth = self.loans.len();
                let mut actuals = vec![];
                for (arg, param) in args.iter().zip(sig.params) {
                    let value = self.value(arg, Some(param))?;
                    if param.borrowed() {
                        self.reserve(&arg.token, &value)?;
                    }
                    actuals.push(value);
                }
                self.loans.truncate(depth);
                let args = actuals;
                self.symbol(t, sig.id, sig.label);
                (sig.result, Kind::Call(sig.id, args))
            }
            K::Unary(a)
                if s == "-"
                    && matches!(a.kind, K::Atom)
                    && a.token.text.as_bytes()[0].is_ascii_digit()
                    && !floating(&a.token.text) =>
            {
                integer(&a.token, hint, true)?
            }
            K::Unary(a) if matches!(s, "&" | "&mut") => {
                let (ty, kind) = self.borrow(a, s == "&mut")?;
                return Ok(Expr {
                    pos: a.token.pos,
                    ty,
                    kind,
                });
            }
            K::Unary(_) if s == "*" => return self.place(e, false),
            K::Unary(_) if s == "move" => return Err(t.err("move requer declaração val")),
            K::Unary(a) => {
                let x = self.value(a, hint)?;
                if s == "!" {
                    expect(t, Type::Bool, x.ty)?
                } else if !x.ty.numeric() {
                    return Err(t.err("negação requer número"));
                }
                (x.ty, Kind::Unary(s.into(), Box::new(x)))
            }
            K::Binary(a, b) => {
                let context = if matches!(s, "+" | "-" | "*" | "/" | "%") {
                    hint
                } else {
                    None
                };
                let lhs = self.value(a, context)?;
                let rhs = self.value(b, Some(lhs.ty))?;
                return binary(t, lhs, rhs);
            }
        };
        Ok(Expr { pos, ty, kind })
    }
}
fn floating(s: &str) -> bool {
    s.as_bytes()[0].is_ascii_digit() && !s.starts_with("0x") && s.contains(['.', 'e', 'E'])
}
fn integer(t: &Token, hint: Option<Type>, neg: bool) -> Result<(Type, Kind)> {
    let ty = if hint == Some(Type::I64) {
        Type::I64
    } else {
        Type::I32
    };
    let bad = || t.err(format!("literal fora de {ty}"));
    let clean = t.text.replace('_', "");
    let (base, digits) = [("0x", 16), ("0o", 8), ("0b", 2)]
        .into_iter()
        .find_map(|(p, b)| clean.strip_prefix(p).map(|rest| (b, rest)))
        .unwrap_or((10, clean.as_str()));
    let n = i64::from_str_radix(&format!("{}{}", if neg { "-" } else { "" }, digits), base)
        .map_err(|_| bad())?;
    if ty == Type::I32 && i32::try_from(n).is_err() {
        return Err(bad());
    }
    Ok((ty, Kind::Literal(Literal::Int(n))))
}
fn binary(t: &Token, a: Expr, b: Expr) -> Result<Expr> {
    let class = match a.ty {
        Type::I32 | Type::I64 => 1,
        Type::F64 => 2,
        Type::Bool => 3,
        Type::Bytes
        | Type::Record(..)
        | Type::Ref(..)
        | Type::Array(_)
        | Type::View(..)
        | Type::Vector(_) => 5,
        _ => 4,
    };
    let ty = match crate::native::binary(&t.text, class) {
        1 => Type::Bool,
        2 => a.ty,
        _ => return Err(t.err(format!("operador '{}' inválido para {}", t.text, a.ty))),
    };
    Ok(Expr {
        pos: t.pos,
        ty,
        kind: Kind::Binary(t.text.clone(), Box::new(a), Box::new(b)),
    })
}
