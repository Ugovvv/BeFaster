use bfster::{analyze, lexer::lex, parser::parse};

#[test]
fn header_types_and_positions() {
    let src = "struct Point{x:i32,y:i64}\nenum E{None, Value(Point)}\nfn f(a:&mut i32[],b:&String,c:f64,):bool{ret true}\nfn main(){}";
    let unit = parse(lex(src).unwrap()).unwrap();
    assert_eq!(unit.types[1].members[1].1.as_ref().unwrap().text, "Point");
    let f = &unit.functions[0];
    assert_eq!(f.result.as_ref().unwrap().text, "bool");
    assert_eq!(f.params[0].1.pos, src.find("&mut").unwrap());
    assert_eq!(
        f.params
            .iter()
            .map(|(_, t)| t.text.as_str())
            .collect::<Vec<_>>(),
        ["&mut i32[]", "&String", "f64"]
    );
    analyze(src).unwrap();
}

#[test]
fn every_truncated_header_fails_cleanly() {
    for src in [
        "fn example(a:&mut i32[], b:&String):bool{ret false}",
        "struct A{a:i32,b:str}",
        "enum A{X,Y(str)}",
    ] {
        for i in 1..src.len() {
            let err = lex(&src[..i])
                .and_then(parse)
                .err()
                .expect("prefixo aceito");
            assert!(err.pos <= i, "{err:?}");
        }
    }
}

#[test]
fn diagnostics_retain_source_positions() {
    for (src, at) in [
        ("fn f(x &i32){}", "&"),
        ("fn f(a:&mut i32[){}", ")"),
        ("enum T{A(i32}", "}"),
        ("struct T{a:bool,a:f64}", "a:f64"),
        ("fn f():{}", "{"),
    ] {
        let err = analyze(src).err().expect(src);
        assert_eq!(err.pos, src.find(at).unwrap(), "{src}: {err:?}");
    }
}
