// Copied only into the two disposable checkouts by tests/parser_diff.py.
use bfster::{Result, lexer, parser};
use serde_json::{Value, json};
#[path = "../../src/generic.rs"]
mod generic;

fn failure(phase: &str, e: bfster::Error) -> Value {
    json!([phase, e.pos, e.len, e.msg])
}

fn probe(source: &str) -> Value {
    let tokens = match lexer::lex(source) {
        Err(e) => return failure("lexer", e),
        Ok(t) => t,
    };
    let specialized = match generic::specialize(tokens.clone()) {
        Err(e) => return failure("specialize", e),
        Ok(t) => t.into_iter().map(|v| (v.pos, v.text)).collect::<Vec<_>>(),
    };
    let ast = match parser::parse(tokens) {
        Err(e) => return json!(["parser", specialized, failure("parser", e)]),
        Ok(unit) => {
            let declarations = unit
                .types
                .iter()
                .map(|d| {
                    (
                        &d.name.text,
                        d.name.pos,
                        d.enumeration,
                        format!("{:?}", d.members),
                    )
                })
                .collect::<Vec<_>>();
            // Debug includes every Stmt/Expr variant and Token's text and byte offset.
            json!([
                declarations,
                format!("{:?}", unit.imports),
                format!("{:?}", unit.functions)
            ])
        }
    };
    let analysis = match bfster::analyze(source) {
        Ok(_) => json!(["accepted"]),
        Err(e) => failure("analysis", e),
    };
    json!([analysis[0], specialized, ast, analysis])
}

fn main() {
    let cases: Vec<String> = serde_json::from_reader(std::io::stdin().lock()).unwrap();
    for case in cases {
        println!("{}", probe(&case));
    }
}
