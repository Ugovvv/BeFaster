// Observable parser contracts captured before migrating bodies from beta2.
// Keep lexer failures separate. These tests never invoke type checking or C.
use bfster::lexer::lex;
use bfster::parser::{Block, Expr, Kind, Stmt, parse};

fn body(src: &str) -> Block {
    let mut unit = parse(lex(src).unwrap()).unwrap();
    assert_eq!(unit.functions.len(), 1);
    unit.functions.pop().unwrap().body
}

fn shape(expr: &Expr) -> String {
    let token = &expr.token;
    let head = format!("{}@{}", token.text, token.pos);
    match &expr.kind {
        Kind::Atom => head,
        Kind::Unary(a) => format!("({head} {})", shape(a)),
        Kind::Binary(a, b) => format!("({head} {} {})", shape(a), shape(b)),
        other => panic!("expressão inesperada: {other:?}"),
    }
}

#[test]
fn precedence_associativity_and_byte_offsets() {
    let src = "fn main(){val a=8-3-2* -1}";
    let stmts = body(src);
    let [Stmt::Let(keyword, name, None, value)] = &stmts[..] else {
        panic!("{stmts:?}");
    };
    assert_eq!((keyword.pos, name.pos), (10, 14));
    assert_eq!(
        shape(value),
        "(-@19 (-@17 8@16 3@18) (*@21 2@20 (-@23 1@24)))"
    );
}

#[test]
fn layout_and_braces_keep_the_same_branch_structure() {
    for src in [
        "fn main(){if true{@::out(1)}else{@::write(2)}}",
        "fn main():\n    if true:\n        @::out(1)\n    else:\n        @::write(2)\n",
    ] {
        let stmts = body(src);
        let [Stmt::If(cond, yes, no)] = &stmts[..] else {
            panic!("{stmts:?}")
        };
        assert_eq!(cond.token.pos, src.find("true").unwrap());
        for (block, newline, literal) in [(yes, true, "1"), (no, false, "2")] {
            let [Stmt::Out(args, nl)] = &block[..] else {
                panic!("{block:?}")
            };
            assert_eq!(*nl, newline);
            assert_eq!(args.len(), 1);
            assert_eq!(args[0].token.text, literal);
            assert_eq!(args[0].token.pos, src.find(literal).unwrap());
        }
    }
}

#[test]
fn push_preserves_origins_of_inherited_and_replaced_outputs() {
    let src = r#"fn main(){if true{@::write("ação");@::out(1)} <<> else {@::out[2](2)}}"#;
    let stmts = body(src);
    let [Stmt::If(_, yes, no)] = &stmts[..] else {
        panic!("{stmts:?}")
    };
    for (block, literal) in [(yes, "1"), (no, "2)")] {
        let [Stmt::Out(a, false), Stmt::Out(b, true)] = &block[..] else {
            panic!("{block:?}")
        };
        assert_eq!(a[0].token.pos, src.find('"').unwrap());
        assert_eq!(b[0].token.pos, src.find(literal).unwrap());
    }
}

#[test]
fn invalid_bodies_preserve_message_position_and_length() {
    // The marker is removed before lexing. Its byte offset is the expected position.
    for (marked, len, msg) in [
        ("fn main(){val |=1}", 1, "esperava identificador"),
        ("fn main(){val x |1}", 1, "esperava '='"),
        ("fn main(){val x=1+|}", 1, "esperava expressão"),
        ("fn main(){val x=(1|]}", 1, "esperava ')'"),
        ("fn main(){val a=1 |ret}", 3, "esperava fim da instrução"),
        (
            "fn main(){mut x=|try f()}",
            3,
            "use val nome = try expressão",
        ),
        ("fn main(){for i |0..4{}}", 1, "esperava 'in'"),
        ("fn main(){val x=a[1..|]}", 1, "esperava expressão"),
        ("fn main(){match x{Some(y|{}}}", 1, "esperava ')'"),
        (
            "fn main(){if true{} |<<> else{}}",
            2,
            "Push requer um bloco com saídas",
        ),
        (
            "fn main(){if true{@::out(1)} <<> else{@::out[|2](3)}}",
            1,
            "posição de saída fora de 1..=1",
        ),
        (
            r#"fn main(){@::out("ç🙂");val x=|;}"#,
            1,
            "esperava expressão",
        ),
    ] {
        let src = marked.replace('|', "");
        let tokens = lex(&src).unwrap_or_else(|e| panic!("{src}: lexer {e:?}"));
        let e = parse(tokens).err().expect(&src);
        assert_eq!(
            (e.pos, e.len, e.msg.as_str()),
            (marked.find('|').unwrap(), len, msg),
            "{src}"
        );
    }
}

#[test]
fn local_type_boundaries_and_try_sites() {
    for (annotation, equals) in [
        ("Vec<i32>", "="),
        ("Vec<i32>", " = "),
        ("&mut Vec<i32>[]", "="),
        ("&String", "="),
        ("i32[]", "="),
    ] {
        let src = format!("fn main(){{mut item:{annotation}{equals}bind(9)}}");
        let stmts = body(&src);
        let [Stmt::Let(_, id, Some(ty), expr)] = &stmts[..] else {
            panic!("{stmts:?}")
        };
        assert_eq!(
            (ty.pos, ty.text.as_str()),
            (src.find(':').unwrap() + 1, annotation)
        );
        assert_eq!(id.text, "item");
        assert_eq!(expr.token.pos, src.find("bind").unwrap());
    }
    let src = "fn main(){val x=try f()}";
    let stmts = body(src);
    let [Stmt::Try(site, id, expr)] = &stmts[..] else {
        panic!("{stmts:?}")
    };
    assert_eq!((site.pos, id.pos, expr.token.pos), (16, 14, 20));
}

#[test]
fn local_type_prefixes_never_read_past_eof() {
    for text in [
        "val x=try f()",
        "mut v:&mut Vec<i32>[]=values",
        "const n:i32=4",
    ] {
        for end in 1..=text.len() {
            let src = format!("fn main(){{{}", &text[..end]);
            let err = lex(&src).and_then(parse).err().expect(&src);
            assert!(err.pos <= src.len(), "{src} {err:?}");
        }
    }
}

#[test]
fn disambiguate_ranges_writes_and_early_returns() {
    let src = "fn main(){;;for write in 0..=2{x[write]+=1;cont}while true{brk}out=2;ret}";
    let stmts = body(src);
    let [
        Stmt::For(id, _, _, true, inner),
        Stmt::While(_, b),
        Stmt::Assign(name, _, _),
        Stmt::Return(_, None),
    ] = &stmts[..]
    else {
        panic!("{stmts:?}")
    };
    assert_eq!(id.text, "write");
    assert_eq!(name.text, "out");
    assert!(
        matches!(&inner[..],[Stmt::Write(_,op,_),Stmt::Jump(t)] if op.text=="+=" && t.text=="cont")
    );
    assert!(matches!(&b[..],[Stmt::Jump(t)] if t.text=="brk"));
}

#[test]
fn nested_if_ordinal_is_local_to_its_block() {
    let src = "fn main(){if true{if false{@::out(0)} <<><1if> to <else>{!=toprint(1)}} if false{@::out(2)} <<><2if> to <else>{!=toprint(3)}}";
    let stmts = body(src);
    assert!(matches!(&stmts[..],[Stmt::If(_,a,_),Stmt::If(_,_,b)] if a.len()==1 && b.len()==1));
}
