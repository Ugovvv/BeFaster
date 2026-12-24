//! The seed and reference frontends run these exact same programs. Every
//! rejection must have the expected cause; a parser error isn't a move error.
use bfster::analyze;
fn accepted(s: &str) {
    if let Err(e) = analyze(s) {
        panic!("{s} => {e:?}")
    }
}
fn rejected(s: &str, reason: &str) {
    let e = analyze(s).err().unwrap_or_else(|| panic!("accepted {s}"));
    assert!(
        e.pos <= s.len() && s.is_char_boundary(e.pos) && e.msg.contains(reason),
        "{s}: {e:?}"
    );
}

#[test]
fn histories() {
    // Check all binary histories of 1..7 transitions. Bit 0 moves the
    // left value; bit 1 moves the right. The final read is independently
    // selected from the two live owners or any of the relinquished names.
    let mut cases = 0;
    for code in 2..256_u32 {
        let mut s = String::from("fn main(){val a=String(\"a\");val b=String(\"b\");");
        let mut live = ["a".to_owned(), "b".to_owned()];
        let mut dead = vec![];
        for step in 0..code.ilog2() {
            let side = ((code >> step) & 1) as usize;
            let var = format!("s{step}");
            s.push_str(&format!("val {var}=move {};", live[side]));
            dead.push(std::mem::replace(&mut live[side], var));
        }
        accepted(&format!("{s}@::out({},{})}}", live[0], live[1]));
        for old in &dead {
            rejected(&format!("{s}@::out({old})}}"), "após move")
        }
        cases += dead.len() + 1;
    }
    assert_eq!(cases, 1792);
    println!("{cases} complete move histories");
}

#[test]
fn joins() {
    for mask in 0..64 {
        let mut body = String::new();
        for i in 0..6 {
            if mask & (1 << i) != 0 {
                body += &format!("if @::arg({i},0)>0{{val t=move x}}");
            } else {
                body += &format!("if @::arg({i},0)>0{{val t=clone(x)}}");
            }
        }
        let s = format!("fn main(){{val x=String(\"x\");{body}@::out(x)}}");
        if mask == 0 {
            accepted(&s)
        } else {
            rejected(&s, "após move")
        }
    }
}
#[test]
fn variant_coverage() {
    for mask in 0..64 {
        let mut body = String::new();
        for i in 0..6 {
            if mask & (1 << i) != 0 {
                body += &format!("V{i}(n){{assert(n>=0)}}")
            }
        }
        let program = |tail: &str| {
            format!(
                "enum E{{V0(i32),V1(i32),V2(i32),V3(i32),V4(i32),V5(i32)}} fn main(){{val x=E::V4(1);match x{{{body}{tail}}}}}"
            )
        };
        if mask == 63 {
            accepted(&program(""));
            rejected(&program("_{}"), "inalcançável")
        } else {
            rejected(&program(""), "não exaustivo");
            accepted(&program("_{}"))
        }
    }
}
#[test]
fn numeric_scanner() {
    for (base, prefix, invalid) in [(2, "0b", "2"), (8, "0o", "8"), (16, "0x", "g")] {
        for i in 0..128 {
            let digits = match base {
                2 => format!("{i:b}"),
                8 => format!("{i:o}"),
                _ => format!("{i:x}"),
            };
            accepted(&format!("fn main(){{assert({prefix}{digits}=={i})}}"));
            rejected(
                &format!("fn main(){{val n={prefix}{digits}{invalid}}}"),
                "dígito inválido",
            );
        }
    }
}
#[test]
fn named_field_lifetime() {
    let prefix = "struct Inner{s:String} struct Outer{child:Inner} fn main(){val x=String(\"a\");val i:Inner=Inner(move x);val o:Outer=Outer(move i);val v=&o.child.s;";
    accepted(&format!(
        "{prefix}@::out(v);val z=move o;@::out(z.child.s)}}"
    ));
    rejected(&format!("{prefix}val z=move o;@::out(v)}}"), "empréstimo");
    rejected(
        "fn main(){val x=String(\"a\");val b=@::as_bytes(x)}",
        "esperava str",
    );
    rejected(
        "enum M{A(String),B} fn main(){val x=String(\"x\");val a=M::A(move x);@::out(x)}",
        "após move",
    );
    rejected(
        "enum M{A(String),B} fn main(){val x=String(\"x\");val a=M::A(x)}",
        "requer move",
    );
}
#[test]
fn checked_decimal_bounds() {
    for i in 0..64_i64 {
        let v = 2147483647 - i;
        accepted(&format!("fn main(){{val a:i32={v};val b:i32=-{}}}", v + 1));
        rejected(
            &format!("fn main(){{val n:i32={}}}", 2147483648 + i),
            "fora",
        );
        rejected(
            &format!("fn main(){{val n:i32=-{}}}", 2147483649 + i),
            "fora",
        );
    }
}

#[test]
fn unicode_literals_match_independent_decoder() {
    let compare = |s: &str| {
        let valid = serde_json::from_str::<String>(s).is_ok_and(|s| !s.contains('\0'));
        let lexed = bfster::lexer::lex(s);
        assert_eq!(lexed.is_ok(), valid, "{s:?} {lexed:?}");
    };
    for code in 0..=65535_u32 {
        compare(&format!(r#""\u{code:04x}""#));
    }
    for first in [0xd7ff, 0xd800, 0xdbff, 0xdc00, 0xdfff, 0xe000] {
        for last in [0xd7ff, 0xd800, 0xdbff, 0xdc00, 0xdfff, 0xe000] {
            compare(&format!(r#""\u{first:04x}\u{last:04x}""#));
        }
    }
    for code in 1..=127_u8 {
        compare(&format!("\"\\{}\"", code as char));
    }
}
