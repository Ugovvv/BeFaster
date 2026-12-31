//! A normalized BeFaster listing after structural Push expansion.
use crate::{
    Result, lexer,
    parser::{self, Block, Expr, Kind, Stmt},
};
use std::fmt::Write;

fn arguments(args: &[Expr]) -> String {
    args.iter().map(expression).collect::<Vec<_>>().join(", ")
}
fn expression(e: &Expr) -> String {
    let t = &e.token.text;
    match &e.kind {
        Kind::Atom => t.clone(),
        Kind::Array(v, n) => match n {
            Some(n) => format!("[{}; {}]", arguments(v), expression(n)),
            None => format!("[{}]", arguments(v)),
        },
        Kind::Call(v) => format!("{t}({})", arguments(v)),
        Kind::Unary(a) => format!("{t} {}", expression(a)),
        Kind::Binary(l, r) => format!("({} {t} {})", expression(l), expression(r)),
        Kind::Index(i) => format!("{t}[{}]", expression(i)),
        Kind::Slice(a, z) => format!("{t}[{}..{}]", expression(a), expression(z)),
    }
}
fn block(out: &mut String, body: &Block, level: usize) {
    let pad = "    ".repeat(level);
    out.push_str(" {\n");
    for stmt in body {
        write!(out, "{pad}    ").unwrap();
        match stmt {
            Stmt::Try(_, id, e) => write!(out, "val {} = try {}", id.text, expression(e)).unwrap(),
            Stmt::Let(mode, id, ty, e) => {
                write!(out, "{} {}", mode.text, id.text).unwrap();
                if let Some(t) = ty {
                    write!(out, ": {}", t.text).unwrap()
                }
                write!(out, " = {}", expression(e)).unwrap()
            }
            Stmt::Assign(id, op, e) => {
                write!(out, "{} {} {}", id.text, op.text, expression(e)).unwrap()
            }
            Stmt::Write(target, op, e) => {
                write!(out, "{} {} {}", expression(target), op.text, expression(e)).unwrap()
            }
            Stmt::Out(args, nl) => write!(
                out,
                "@::{}({})",
                if *nl { "out" } else { "write" },
                arguments(args)
            )
            .unwrap(),
            Stmt::Expr(e) => out.push_str(&expression(e)),
            Stmt::Assert(e) => write!(out, "assert({})", expression(e)).unwrap(),
            Stmt::Chain(arms, tail) => {
                for (i, (cond, body)) in arms.iter().enumerate() {
                    write!(
                        out,
                        "{} {}",
                        if i == 0 { "if" } else { " elif" },
                        expression(cond)
                    )
                    .unwrap();
                    block(out, body, level + 1);
                }
                if !tail.is_empty() {
                    out.push_str(" else");
                    block(out, tail, level + 1);
                }
            }
            Stmt::If(cond, yes, no) => {
                write!(out, "if {}", expression(cond)).unwrap();
                block(out, yes, level + 1);
                if !no.is_empty() {
                    out.push_str(" else");
                    block(out, no, level + 1)
                }
            }
            Stmt::While(cond, b) => {
                write!(out, "while {}", expression(cond)).unwrap();
                block(out, b, level + 1)
            }
            Stmt::For(id, a, z, incl, b) => {
                write!(
                    out,
                    "for {} in {}..{}{}",
                    id.text,
                    expression(a),
                    if *incl { "=" } else { "" },
                    expression(z)
                )
                .unwrap();
                block(out, b, level + 1)
            }
            Stmt::Return(_, e) => {
                out.push_str("ret");
                if let Some(e) = e {
                    write!(out, " {}", expression(e)).unwrap()
                }
            }
            Stmt::Match(id, arms) => {
                writeln!(out, "match {} {{", id.text).unwrap();
                for arm in arms {
                    write!(out, "{pad}        {}", arm.name.text).unwrap();
                    if let Some(v) = &arm.binding {
                        write!(out, "({})", v.text).unwrap();
                    }
                    block(out, &arm.body, level + 2);
                    out.push('\n');
                }
                write!(out, "{pad}    }}").unwrap();
            }
            Stmt::Jump(t) => out.push_str(&t.text),
        }
        out.push('\n')
    }
    write!(out, "{pad}}}").unwrap()
}

pub fn listing(src: &str) -> Result<String> {
    let tokens = lexer::lex(src)?;
    let ast = parser::parse(tokens)?;
    let mut out = String::new();
    for (source, module) in ast.imports {
        writeln!(out, "use {}::{}", source.text, module.text).unwrap();
    }
    for d in ast.types {
        let keyword = if d.enumeration { "enum" } else { "struct" };
        let members = d
            .members
            .iter()
            .map(|(n, t)| match t {
                Some(t) if d.enumeration => format!("{}({})", n.text, t.text),
                Some(t) => format!("{}: {}", n.text, t.text),
                None => n.text.clone(),
            })
            .collect::<Vec<_>>()
            .join(", ");
        writeln!(out, "{keyword} {} {{ {members} }}", d.name.text).unwrap();
    }
    for f in ast.functions {
        if f.name.pos > src.len() {
            if let Some((module, _)) = f.name.text.split_once("::") {
                let import = format!("use std::{module}\n");
                if !out.contains(&import) {
                    out.push_str(&import)
                }
            }
            continue;
        }
        let params = f
            .params
            .iter()
            .map(|(id, t)| format!("{}: {}", id.text, t.text))
            .collect::<Vec<_>>()
            .join(", ");
        write!(out, "fn {}({params})", f.name.text).unwrap();
        if let Some(ty) = f.result {
            write!(out, ": {}", ty.text).unwrap()
        }
        block(&mut out, &f.body, 0);
        out.push('\n');
    }
    Ok(out)
}
