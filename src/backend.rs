use crate::hir::*;
use std::fmt::Write;

fn ctype(ty: Type) -> String {
    match ty {
        Type::Record(id, _) => return format!("BfRecord{id}"),
        Type::Channel => "Channel *",
        Type::Tag(_) => "int32_t",
        Type::I32 => "int32_t",
        Type::I64 => "int64_t",
        Type::F64 => "double",
        Type::Bool => "bool",
        Type::Str | Type::Borrow => "const char *",
        Type::Owned => "char *",
        Type::Bytes | Type::Array(_) | Type::Vector(_) | Type::View(..) => "Array",
        Type::Gc => "Node *",
        Type::Weak => "uint64_t",
        Type::Ref(e, exclusive) => match (e, exclusive) {
            (Elem::I32, true) => "int32_t *",
            (Elem::I32, false) => "const int32_t *",
            (Elem::I64, true) => "int64_t *",
            (Elem::I64, false) => "const int64_t *",
            (Elem::F64, true) => "double *",
            (Elem::F64, false) => "const double *",
            (Elem::Bool, true) => "bool *",
            (Elem::Bool, false) => "const bool *",
        },
        Type::Void => "void",
    }
    .to_owned()
}
fn signature(f: &Function) -> String {
    let args = if f.args.is_empty() {
        "void".into()
    } else {
        f.args
            .iter()
            .map(|(id, ty)| format!("{} v{id}", ctype(*ty)))
            .collect::<Vec<_>>()
            .join(", ")
    };
    format!("static {} f{}({args})", ctype(f.result), f.name.pos)
}
pub fn generate(program: &Program, source: &str) -> String {
    emit(program, source, false)
}
pub fn emit(program: &Program, source: &str, release: bool) -> String {
    emit_impl(program, source, release, false)
}

// Only compare the canonical representation. The compiler and the seed
// generator continue to see the original source-position identifiers.
pub fn selection_product(program: &Program, source: &str, release: bool) -> String {
    emit_impl(program, source, release, true)
}

fn emit_impl(program: &Program, source: &str, release: bool, canonical: bool) -> String {
    let used = || {
        program
            .functions
            .iter()
            .filter(|f| program.reachable.contains(&f.name.pos))
    };
    let mut c = emitter(
        source,
        release,
        used().any(|f| f.args.iter().any(|(_, ty)| *ty == Type::Gc)),
    );
    for (id, r) in program.records.iter().enumerate() {
        c.line("typedef struct {");
        for (i, (_, ty)) in r.fields.iter().enumerate() {
            if r.tagged && i == 1 {
                c.line("union {");
            }
            c.line(&format!("{} m{i};", ctype(*ty)));
        }
        if r.tagged {
            c.line("};");
        }
        c.line(&format!("}} BfRecord{id};"));
        c.line(&format!("static void drop_record{id}(BfRecord{id} *p) {{"));
        for (i, (_, ty)) in r.fields.iter().enumerate().rev() {
            if let Type::Record(child, true) = ty {
                c.line(&format!("drop_record{child}(&p->m{i});"));
            }
            if *ty == Type::Owned {
                if r.tagged {
                    c.line(&format!("if(p->m0=={})release(p->m{i});", i - 1));
                } else {
                    c.line(&format!("release(p->m{i});"));
                }
            }
        }
        c.line("}");
    }
    for f in used() {
        writeln!(c.out, "{};", signature(f)).unwrap()
    }
    let mut main = String::new();
    if !program.recursive.is_empty() {
        c.line("static _Thread_local unsigned bf_depth;");
    }
    for f in used() {
        writeln!(c.out, "{} {{", signature(f)).unwrap();
        c.function(program, f);
        c.line("}");
        if f.name.text == "main" {
            let call = format!("f{}()", f.name.pos);
            main = if f.result == Type::Void {
                format!("{call}; int result=0;")
            } else {
                format!("int result={call};")
            };
        }
    }
    let mut out = String::from(include_str!("runtime.h"));
    if c.tasks {
        out.push_str(include_str!("tasks.h"));
        main.push_str(" bf_pool_shutdown();");
    }
    if c.matrix {
        out.push_str(include_str!("matrix.h"));
    }
    if c.text {
        out.push_str(include_str!("text.h"));
        if c.words {
            out.push_str(include_str!("words.h"));
        }
    }
    if c.stream {
        out.push_str(include_str!("output.h"));
        main.insert_str(0, "bf_output_init(); ");
        main.push_str(" bf_flush();");
    } else {
        out.push_str("#define bf_flush() ((void)0)\n")
    }
    if !c.parallel.is_empty() {
        out.push_str("#include <pthread.h>\n");
        for f in used().filter(|f| c.parallel.contains(&f.name.pos)) {
            writeln!(out, "{};", signature(f)).unwrap();
            out.push_str(
                &include_str!("parallel.h").replace("CALLBACK", &format!("f{}", f.name.pos)),
            );
        }
    }
    if c.vector || c.gc {
        out.push_str(include_str!(concat!(env!("OUT_DIR"), "/policy.inc")));
    }
    if c.vector {
        out.push_str(include_str!("vector.h"))
    }
    if c.gc {
        out.push_str(include_str!("gc.h"));
        main.push_str(" bf_shutdown();")
    }
    writeln!(c.out,"int main(int argc, char **argv) {{ bf_argc = argc; bf_argv = argv; {main} report_stats(); return result; }}").unwrap();
    if canonical && c.parallel.is_empty() && program.records.is_empty() {
        let names = used()
            .enumerate()
            .map(|(slot, f)| (f.name.pos, slot))
            .collect();
        if let Some(body) = unit_symbols(&c.out, &names) {
            out.push_str(&body);
            return out;
        }
    }
    out.push_str(&c.out);
    out
}
struct Emitter {
    guarded: bool,
    gc: bool,
    tasks: bool,
    matrix: bool,
    vector: bool,
    loops: usize,
    stream: bool,
    text: bool,
    words: bool,
    parallel: std::collections::BTreeSet<Id>,
    out: String,
    temp: usize,
    lines: Vec<usize>,
    release: bool,
    safe_indices: Vec<(Id, Id)>,
}
impl Emitter {
    fn function(&mut self, program: &Program, f: &Function) {
        self.guarded = program.recursive.contains(&f.name.pos);
        if self.guarded {
            let line = program
                .external
                .get(&f.name.pos)
                .map_or_else(|| self.row(f.name.pos), |d| d.line);
            self.line(&format!(
                r#"if (bf_depth >= {}) fail({line}, "limite de recursão");"#,
                crate::hir::RECURSION_LIMIT
            ));
            self.line("++bf_depth;");
        }
        self.block(&f.body);
        if self.guarded && f.result == Type::Void {
            self.line("--bf_depth;");
        }
    }
    fn leave(&mut self) {
        if self.guarded {
            self.line("--bf_depth;");
        }
    }
    fn row(&self, pos: usize) -> usize {
        1 + self.lines.partition_point(|p| *p < pos)
    }
    fn line(&mut self, s: &str) {
        self.out.push_str(s);
        self.out.push('\n')
    }
    fn bind(&mut self, ty: Type, s: &str) -> String {
        if ty == Type::Void {
            self.line(&format!("{s};"));
            return String::new();
        }
        self.temp += 1;
        let name = format!("t{}", self.temp);
        self.line(&format!("{} {name} = {s};", ctype(ty)));
        name
    }
    // Every call and checked operation has a sequence point before its next sibling.
    fn expr(&mut self, e: &Expr) -> String {
        let line = self.row(e.pos);
        let ty = e.ty;
        let s = match &e.kind {
            Kind::Record(items) => {
                let items = items
                    .iter()
                    .map(|x| self.expr(x))
                    .collect::<Vec<_>>()
                    .join(",");
                format!("({}){{{items}}}", ctype(ty))
            }
            Kind::TakeString(id, field) => {
                let tmp = self.bind(Type::Owned, &format!("v{id}.m{field}"));
                self.line(&format!("v{id}.m{field}=NULL;"));
                return tmp;
            }
            Kind::Transfer(id) => {
                if let Type::Record(r, true) = ty {
                    let tmp = self.bind(ty, &format!("v{id}"));
                    self.line(&format!("v{id}=(BfRecord{r}){{0}};"));
                    return tmp;
                }
                let tmp = self.bind(Type::Owned, &format!("v{id}"));
                self.line(&format!("v{id}=NULL;"));
                return tmp;
            }
            Kind::Field(..) => {
                let field = self.place(e);
                if matches!(e.ty, Type::Ref(..)) {
                    format!("&{field}")
                } else {
                    field
                }
            }
            Kind::Variant(i, payload) => {
                let mut init = format!(".m0={i}");
                if let Some(v) = payload {
                    write!(init, ", .m{}={}", i + 1, self.expr(v)).unwrap();
                }
                format!("({}){{{init}}}", ctype(ty))
            }
            Kind::ParseInt(x) => {
                let value = self.expr(x);
                let tmp = self.bind(ty, &format!("({}){{0}}", ctype(ty)));
                self.line(&format!(
                    "int32_t err_{tmp}=bf_parse_i32({value},&{tmp}.m1); if(err_{tmp}){{{tmp}.m0=1; {tmp}.m2=err_{tmp};}}"
                ));
                return tmp;
            }
            Kind::Literal(v) => match v {
                Literal::Int(i) if *i == i64::MIN => "INT64_MIN".into(),
                Literal::Int(i) => format!("(({}){i}LL)", ctype(ty)),
                Literal::Float(n) => format!("{n:?}"),
                Literal::Bool(b) => b.to_string(),
                Literal::Text(t) => {
                    let mut lit = String::from("\"");
                    for byte in t.bytes() {
                        write!(lit, "\\{byte:03o}").unwrap()
                    }
                    lit.push('"');
                    lit
                }
            },
            Kind::Local(id) => format!("v{id}"),
            Kind::Address(id) => format!("&v{id}"),
            Kind::Len(a) => format!("{}.len", self.expr(a)),
            Kind::Slice(id, lo, hi) => {
                let begin = self.expr(lo);
                let end = self.expr(hi);
                let width = ctype(ty.element().unwrap().ty());
                format!("slice_of(v{id}, {begin}, {end}, sizeof({width}), {line})")
            }
            Kind::Deref(_) | Kind::Index(..) => self.place(e),
            Kind::Arg(i, d) => {
                let index = self.expr(i);
                let default = self.expr(d);
                format!("arg_i32({index}, {default}, {line})")
            }
            Kind::Capacity(a) => format!("{}.cap", self.expr(a)),
            Kind::Parallel(f, args, op) => {
                if *op == "spawn" {
                    self.tasks = true;
                    let ch = self.expr(&args[0]);
                    let x = self.expr(&args[1]);
                    return self.bind(Type::Bool, &format!("bf_task_spawn({ch},{x},f{f},{line})"));
                }
                self.parallel.insert(*f);
                let values_parts = args.iter().map(|x| self.expr(x)).collect::<Vec<_>>();
                let values = values_parts.join(", ");
                let reduction = format!("parallel_f{f}({values},{line})");
                match op.as_str() {
                    "sum" => reduction,
                    "any" => format!("({reduction} != 0)"),
                    "all" => format!(
                        "({reduction} == ((int64_t)({}) > ({}) ? (int64_t)({}) - ({}) : 0))",
                        values_parts[1], values_parts[0], values_parts[1], values_parts[0]
                    ),
                    _ => format!("((int32_t){reduction})"),
                }
            }
            Kind::Builtin(name, args) => {
                if name.starts_with("task_") {
                    self.tasks = true
                } else if name.starts_with("text_") {
                    self.words |= *name == "text_words";
                    self.text = true
                } else if matches!(name.as_str(), "matmul" | "matmul_f64") {
                    self.matrix = true
                } else if *name != "scaled_add" {
                    self.gc = true
                }
                let mut values = args.iter().map(|x| self.expr(x)).collect::<Vec<_>>();
                if matches!(ty, Type::Record(..)) {
                    let tmp = self.bind(ty, &format!("({}){{0}}", ctype(ty)));
                    values.push(format!("&{tmp}.m1"));
                    self.line(&format!("int32_t err_{tmp}=bf_{name}({}); if(err_{tmp}){{{tmp}.m0=1; {tmp}.m2=err_{tmp};}}",values.join(", ")));
                    return tmp;
                }
                values.push(line.to_string());
                format!("bf_{name}({})", values.join(", "))
            }
            Kind::Call(id, args) => {
                let args = args
                    .iter()
                    .map(|a| self.expr(a))
                    .collect::<Vec<_>>()
                    .join(", ");
                format!("f{id}({args})")
            }
            Kind::Unary(op, a) => {
                let x = self.expr(a);
                if op == "-" && ty != Type::F64 {
                    format!("sub_{ty}(0, {x}, {line})")
                } else {
                    format!("{op}({x})")
                }
            }
            Kind::Binary(op, a, b) => {
                let x = self.expr(a);
                if op == "&&" || op == "||" {
                    let tmp = self.bind(Type::Bool, &x);
                    let neg = if op == "||" { "!" } else { "" };
                    self.line(&format!("if ({neg}{tmp}) {{"));
                    let y = self.expr(b);
                    self.line(&format!("{tmp} = {y}; }}"));
                    return tmp;
                }
                let y = self.expr(b);
                if matches!(a.ty, Type::Str | Type::Owned | Type::Borrow) {
                    format!("strcmp({x}, {y}) {op} 0")
                } else {
                    operation(ty, op, &x, &y, line)
                }
            }
        };
        // Snapshot scalar reads before evaluating a later mutating argument.
        if matches!(e.kind, Kind::Literal(_))
            || (matches!(e.kind, Kind::Local(_)) && ty.scalar().is_none())
        {
            s
        } else {
            self.bind(ty, &s)
        }
    }
    fn place(&mut self, dest: &Expr) -> String {
        match &dest.kind {
            Kind::Field(id, path) => path
                .iter()
                .fold(format!("v{id}"), |s, i| format!("{s}.m{i}")),
            Kind::Deref(id) => format!("(*v{id})"),
            Kind::Index(id, index) => {
                let i = self.expr(index);
                let proven = matches!(index.kind,Kind::Local(iter) if self.safe_indices.contains(&(*id,iter)));
                let checked = if proven {
                    i
                } else {
                    self.bind(
                        Type::I32,
                        &format!("checked_index({i}, v{id}.len, {})", self.row(dest.pos)),
                    )
                };
                format!("(({} *)v{id}.data)[{checked}]", ctype(dest.ty))
            }
            _ => unreachable!(),
        }
    }
    fn array(&mut self, id: Id, elem: Elem, items: &[Expr], count: Option<&Expr>) {
        let data = ctype(elem.ty());
        let values = items.iter().map(|x| self.expr(x)).collect::<Vec<_>>();
        let len = count
            .map(|n| self.expr(n))
            .unwrap_or_else(|| items.len().to_string());
        self.line(&format!(
            "ARRAY_OWNER v{id} = allocate_array({len}, sizeof({data}), {});",
            self.row(id)
        ));
        if count.is_none()
            && items.len() >= 64
            && items.iter().all(|e| matches!(e.kind, Kind::Literal(_)))
        {
            // Constant initialization has no user-visible effects. Avoid one
            // C statement per literal and keep the initializer off the stack.
            if values.iter().all(|x| x == &values[0]) {
                self.line(&format!("for (int32_t i{id}=0; i{id}<v{id}.len; ++i{id}) (({data} *)v{id}.data)[i{id}] = {};",values[0]));
            } else {
                self.line(&format!("static const {data} init{id}[] = {{"));
                for chunk in values.chunks(32) {
                    self.line(&format!("{},", chunk.join(",")));
                }
                self.line(&format!(
                    "}}; memcpy(v{id}.data, init{id}, sizeof(init{id}));"
                ));
            }
        } else if count.is_some() {
            self.line(&format!("for (int32_t i{id}=0; i{id}<v{id}.len; ++i{id}) (({data} *)v{id}.data)[i{id}] = {};",values[0]))
        } else {
            for (i, x) in values.iter().enumerate() {
                self.line(&format!("(({data} *)v{id}.data)[{i}] = {x};"))
            }
        }
    }
    fn block(&mut self, b: &Block) {
        for stmt in b {
            match stmt {
                Stmt::Adopt(id, from, pos) => {
                    self.gc = true;
                    self.line(&format!(
                        "GC_ROOT v{id}=root(bf_adopt(v{from}, {})); v{from}=NULL;",
                        self.row(*pos)
                    ))
                }
                Stmt::VectorOp {
                    owner,
                    op,
                    elem,
                    args,
                    result,
                    pos,
                } => {
                    self.vector = true;
                    let mut values = vec![format!("&v{owner}")];
                    values.extend(args.iter().map(|x| self.expr(x)));
                    values.push(self.row(*pos).to_string());
                    let lhs = result
                        .map(|id| format!("{} v{id} = ", ctype(elem.ty())))
                        .unwrap_or_default();
                    self.line(&format!("{lhs}{op}_{}({});", elem.ty(), values.join(", ")))
                }
                Stmt::Allocate(id, e) => {
                    let value = self.expr(e);
                    self.line(&format!(
                        "OWNER v{id} = copy_text({value}, {});",
                        self.row(e.pos)
                    ))
                }
                Stmt::Array(id, t, items, count) => self.array(*id, *t, items, count.as_ref()),
                Stmt::Write(dest, op, rhs) => {
                    let place = self.place(dest);
                    let old = (op.text != "=").then(|| self.bind(dest.ty, &place));
                    let x = self.expr(rhs);
                    let value = match old {
                        Some(v) => operation(dest.ty, &op.text[..1], &v, &x, self.row(op.pos)),
                        None => x,
                    };
                    self.line(&format!("{place} = {value};"))
                }
                Stmt::Move(id, from, _, Type::Array(_) | Type::Vector(_)) => self.line(&format!(
                    "ARRAY_OWNER v{id} = v{from}; v{from} = (Array){{NULL, 0, 0}};"
                )),
                Stmt::Move(id,from,_,Type::Record(r,_))=>self.line(&format!("BfRecord{r} v{id} __attribute__((cleanup(drop_record{r})))=v{from}; v{from}=(BfRecord{r}){{0}};")),
                Stmt::Move(id, from, _, _) => {
                    self.line(&format!("OWNER v{id} = v{from}; v{from} = NULL;"))
                }
                Stmt::Let(id, e) => {
                    let v = self.expr(e);
                    if e.ty==Type::Channel{
                        self.line(&format!("Channel *v{id} __attribute__((cleanup(bf_task_drop)))={v};"))
                    }else if let Type::Record(r,_)=e.ty{
                        self.line(&format!("BfRecord{r} v{id} __attribute__((cleanup(drop_record{r})))={v};"))
                    }else if e.ty == Type::Owned {
                        self.line(&format!("OWNER v{id} = {v};"))
                    } else if e.ty == Type::Gc {
                        self.line(&format!("GC_ROOT v{id} = root({v});"))
                    } else {
                        self.line(&format!("{} v{id} = {v};", ctype(e.ty)))
                    }
                }
                Stmt::Store(id, e) => {
                    let v = self.expr(e);
                    self.line(&format!("v{id} = {v};"))
                }
                Stmt::Eval(e) => {
                    self.expr(e);
                }
                Stmt::Out(args, nl) => {
                    let values = args.iter().map(|e| self.expr(e)).collect::<Vec<_>>();
                    if self.release
                        && self.loops > 0
                        && *nl
                        && args.len() == 1
                        && matches!(args[0].ty, Type::I32 | Type::I64)
                    {
                        self.stream = true;
                        self.line(&format!("bf_number_{}({});", args[0].ty, values[0]));
                        continue;
                    }
                    self.line("bf_flush();");
                    for (i, (e, v)) in args.iter().zip(values).enumerate() {
                        if i > 0 && *nl {
                            self.line("putchar(' ');")
                        }
                        self.line(&match e.ty {
                            Type::I32 => format!("printf(\"%\" PRId32, {v});"),
                            Type::I64 => format!("printf(\"%\" PRId64, {v});"),
                            Type::F64 => format!("printf(\"%.17g\", {v});"),
                            Type::Bool => format!("fputs({v} ? \"true\" : \"false\", stdout);"),
                            Type::Str | Type::Owned | Type::Borrow => format!("fputs({v},stdout);"),
                            _ => unreachable!(),
                        })
                    }
                    if *nl {
                        self.line("putchar('\\n');")
                    }
                }
                Stmt::Assert(e) => {
                    let x = self.expr(e);
                    self.line(&format!(
                        "if (!{x}) fail({}, \"assert falhou\");",
                        self.row(e.pos)
                    ))
                }
                Stmt::Return(Some(e)) => {
                    let x = self.expr(e);
                    self.leave();
                    self.line(&format!("return {x};"))
                }
                Stmt::Return(None) => {self.leave();self.line("return;")},
                Stmt::Chain(arms, tail) => {
                    // Keep C nesting bounded and leave loop break/continue untouched.
                    self.temp += 1;
                    let label = self.temp;
                    for (cond, body) in arms {
                        self.line("{");
                        let x = self.expr(cond);
                        self.line(&format!("if ({x}) {{"));
                        self.block(body);
                        self.line(&format!("goto bf_join_{label}; }} }}"));
                    }
                    self.line("{");
                    self.block(tail);
                    self.line(&format!("}} bf_join_{label}: ;"));
                }
                Stmt::If(e, y, n) => {
                    let x = self.expr(e);
                    self.line(&format!("if ({x}) {{"));
                    self.block(y);
                    self.line("} else {");
                    self.block(n);
                    self.line("}");
                }
                Stmt::While(e, b) => {
                    self.line("for (;;) {");
                    let x = self.expr(e);
                    self.line(&format!("if (!({x})) break;"));
                    self.loops += 1;
                    self.block(b);
                    self.loops -= 1;
                    self.line("}");
                }
                Stmt::For(id, a, z, incl, b) => {
                    let start = self.expr(a);
                    let end = self.expr(z);
                    let limit = self.bind(z.ty, &end);
                    if *incl {
                        // A continue on the last element must not overflow MAX.
                        self.line(&format!("bool more{id} = {start} <= {limit}; for ({} v{id}={start}; more{id}; more{id}=(v{id}!={limit}), v{id}+=more{id}) {{",ctype(a.ty)))
                    } else {
                        self.line(&format!(
                            "for ({} v{id} = {start}; v{id} < {limit}; ++v{id}) {{",
                            ctype(a.ty)
                        ))
                    }
                    // The loop variable is immutable, the bound exclusive, and
                    // fixed arrays and views cannot change length.
                    let depth = self.safe_indices.len();
                    if self.release
                        && !incl
                        && matches!(a.kind,Kind::Literal(Literal::Int(n)) if n>=0)
                        && let Kind::Len(bound) = &z.kind
                        && !matches!(bound.ty, Type::Vector(_))
                        && let Kind::Local(array) = bound.kind
                    {
                        self.safe_indices.push((array, *id))
                    }
                    self.loops += 1;
                    self.block(b);
                    self.loops -= 1;
                    self.safe_indices.truncate(depth);

                    self.line("}");
                }
                Stmt::Break => self.line("break;"),
                Stmt::Continue => self.line("continue;"),
            }
        }
    }
}

fn operation(ty: Type, op: &str, x: &str, y: &str, line: usize) -> String {
    if ty == Type::F64 && op == "/" {
        format!("div_f64({x}, {y}, {line})")
    } else if matches!(ty, Type::I32 | Type::I64) {
        crate::generated::checked(op, &ty.to_string(), x, y, line)
    } else {
        format!("{x} {op} {y}")
    }
}

fn emitter(source: &str, release: bool, gc: bool) -> Emitter {
    Emitter {
        guarded: false,
        release,
        safe_indices: vec![],
        out: String::new(),
        gc,
        tasks: false,
        matrix: false,
        vector: false,
        loops: 0,
        stream: false,
        text: false,
        words: false,
        parallel: Default::default(),
        temp: 0,
        lines: source.match_indices('\n').map(|(p, _)| p).collect(),
    }
}

// Position-derived symbols are useful in --emit-c, but shifting one byte
// would invalidate every later object. Only rewrite complete identifiers in
// compiler-generated unit bodies. Leave literals and diagnostic lines intact.
// Unknown function IDs disable the split instead of guessing a binding.
fn unit_symbols(body: &str, functions: &std::collections::BTreeMap<Id, usize>) -> Option<String> {
    let mut locals = std::collections::BTreeMap::new();
    let mut out = String::with_capacity(body.len());
    let bytes = body.as_bytes();
    let mut i = 0;
    let mut start = 0;
    while i < bytes.len() {
        let first = bytes[i];
        if matches!(first, b'"' | b'\'') {
            i += 1;
            while *bytes.get(i)? != first {
                if bytes[i] == b'\\' {
                    i += 1;
                }
                i += 1;
            }
            i += 1;
            continue;
        }
        if !(first.is_ascii_alphanumeric() || first == b'_') {
            i += 1;
            continue;
        }
        let left = i;
        while i < bytes.len() && (bytes[i].is_ascii_alphanumeric() || bytes[i] == b'_') {
            i += 1;
        }
        let token = &body[left..i];
        let prefix = token.trim_end_matches(|c: char| c.is_ascii_digit());
        if prefix.len() == token.len() || !matches!(prefix, "f" | "v" | "init" | "more" | "i") {
            continue;
        }
        let id = token[prefix.len()..].parse::<Id>().ok()?;
        let slot = if prefix == "f" {
            *functions.get(&id)?
        } else {
            let next = locals.len();
            *locals.entry(id).or_insert(next)
        };
        out.push_str(&body[start..left]);
        write!(out, "bf_unit_{prefix}{slot}").unwrap();
        start = i;
    }
    out.push_str(&body[start..]);
    Some(out)
}

/// Isolate scalar functions while preserving the normal checked-C lowering.
/// The program is rechecked before lookup. No caller embeds a callee's body.
pub struct Units {
    pub header: String,
    pub bodies: Vec<String>,
}
pub fn units(program: &Program, source: &str) -> Option<Units> {
    if !program.records.is_empty() || program.reachable.len() > 1024 {
        return None;
    }
    let image = crate::mir::executable::lower(program, source).ok()?;
    let used = program
        .functions
        .iter()
        .filter(|f| program.reachable.contains(&f.name.pos));
    let prototypes: std::collections::BTreeMap<_, _> = used
        .clone()
        .map(|f| {
            (
                f.name.pos,
                signature(f).trim_start_matches("static ").to_owned(),
            )
        })
        .collect();
    let names = used
        .clone()
        .enumerate()
        .map(|(slot, f)| (f.name.pos, slot))
        .collect();
    let header = concat!(
        "#define BF_SEPARATE 1\n",
        include_str!("runtime.h"),
        "\n#define bf_flush() ((void)0)\n"
    )
    .to_owned();
    let mut c = emitter(source, true, false);
    let mut bodies = Vec::new();
    for f in used {
        let id = f.name.pos;
        c.temp = 0;
        if program.recursive.contains(&id) {
            c.line("extern _Thread_local unsigned bf_depth;");
        }
        for callee in image.callees(id) {
            writeln!(c.out, "{};", prototypes.get(&callee)?).unwrap();
        }
        writeln!(c.out, "{} {{", prototypes[&id]).unwrap();
        c.function(program, f);
        c.line("}");
        // These runtime services keep additional TU-local state.
        if c.gc || c.tasks || c.matrix || c.vector || c.stream || c.text || !c.parallel.is_empty() {
            return None;
        }
        if f.name.text == "main" {
            if !program.recursive.is_empty() {
                c.line("_Thread_local unsigned bf_depth;");
            }
            let result = if f.result == Type::Void {
                format!("f{id}(); return 0;")
            } else {
                format!("return f{id}();")
            };
            writeln!(c.out,"int bf_argc; char **bf_argv;\nint main(int argc,char **argv){{bf_argc=argc;bf_argv=argv;{result}}}").unwrap();
        }
        bodies.push(unit_symbols(&c.out, &names)?);
        c.out.clear();
    }
    Some(Units { header, bodies })
}
