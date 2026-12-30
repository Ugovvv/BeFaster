use std::{
    fs,
    path::Path,
    process::{Command, Output},
};
use tempfile::tempdir;
fn cli(dir: &Path, args: &[&str]) -> Output {
    Command::new(env!("CARGO_BIN_EXE_bfster"))
        .current_dir(dir)
        .args(args)
        .output()
        .unwrap()
}
fn ok(out: Output) -> String {
    assert!(out.status.success(), "{out:?}");
    String::from_utf8(out.stdout).unwrap()
}
fn run(src: &str, exit: i32, stdout: &str, stderr: &str) {
    let tmp = tempdir().unwrap();
    fs::write(tmp.path().join("test.bfster"), src).unwrap();
    for flag in [false, true] {
        let mut args = vec!["run", "test.bfster"];
        if flag {
            args.push("--release")
        }
        let out = cli(tmp.path(), &args);
        assert_eq!(out.status.code(), Some(exit), "{out:?}");
        assert_eq!(out.stdout, stdout.as_bytes());
        assert!(
            String::from_utf8_lossy(&out.stderr).contains(stderr),
            "{out:?}"
        );
    }
}
#[test]
fn project() {
    let tmp = tempdir().unwrap();
    let path = tmp.path().join("meu projeto");
    ok(cli(tmp.path(), &["new", "meu projeto"]));
    assert!(!cli(tmp.path(), &["new", "meu projeto"]).status.success());
    ok(cli(&path, &["check"]));
    ok(cli(&path, &["test"]));
    ok(cli(&path, &["build", "-o", "meu programa"]));
    let file = path.join("meu programa");
    assert!(fs::read(&file).unwrap().starts_with(b"\x7fELF"));
    assert_eq!(
        ok(Command::new(&file).output().unwrap()),
        "Olá, BeFaster!\n"
    );
    fs::write(path.join("src/main.bfster"), "fn main(){ret false}").unwrap();
    let out = cli(&path, &["build", "-o", "meu programa"]);
    assert!(!out.status.success());
    assert!(String::from_utf8_lossy(&out.stderr).contains("src/main.bfster:1:15: erro"));
    assert_eq!(
        ok(Command::new(&file).output().unwrap()),
        "Olá, BeFaster!\n"
    );
}
#[test]
fn examples() {
    run(
        include_str!("../examples/hello.bfster"),
        0,
        "Olá, BeFaster!\n",
        "",
    );
    run(
        include_str!("../examples/primes.bfster"),
        0,
        "Primos abaixo de 100\n25\n",
        "",
    );
    run(
        include_str!("../examples/fibonacci.bfster"),
        0,
        "6765\n",
        "",
    );
}
#[test]
fn short_circuit_order_and_strings() {
    run(
        r#"fn main() {
    const A = 6 * 7
    assert(A == 42)
    if false && 1 / 0 > 0 { ret 1 }
    if true || say(0) == 0 { @::out("ação 💡\"%" == "ação 💡\"%") }
    @::out(add(say(1), say(2)))
    @::out(-3.5 * 2.0)
    ret 7
}
fn add(a: i32,b: i32): i32 { ret a + b }
fn say(n: i32): i32 { @::out(n); ret n }"#,
        7,
        "true\n1\n2\n3\n-7\n",
        "",
    );
}
#[test]
fn loop_scope() {
    run(
        "fn main():\n    mut hi = 5\n    for i in 0..hi:\n        hi = 1\n        if i == 0:\n            cont\n        elif i == 4:\n            brk\n        else:\n            @::out(i)\n    loop:\n        brk\n",
        0,
        "1\n2\n3\n",
        "",
    );
}
#[test]
fn traps() {
    for (expr, msg) in [
        ("2147483647 + 1", "overflow"),
        ("-2147483648 / -1", "overflow"),
        ("-2147483648 % -1", "overflow"),
        ("1 / 0", "divisão por zero"),
        ("-(-2147483648)", "overflow"),
        ("50000 * 50000", "overflow"),
    ] {
        run(
            &format!("fn main():\n    @::out({expr})"),
            101,
            "",
            &format!("linha 2: {msg}"),
        )
    }
    run(
        "fn main() { val n: i64 = -9223372036854775808; @::out(n / -1) }",
        101,
        "",
        "overflow",
    );
    run("fn main() { assert(false) }", 101, "", "assert falhou");
}
#[test]
fn bad_inputs() {
    for (src, msg) in [
        ("fn main(){ val x: bool = 1 }", "esperava bool"),
        ("fn main(){ val x = 1; x = 2 }", "imutável"),
        (
            "fn main(){ if true { val x = 1 } @::out(x) }",
            "desconhecido",
        ),
        ("fn main(): i32 { if false {ret 1} }", "faltou ret"),
        ("fn main(){ brk }", "fora de um laço"),
        ("fn main(){ main(1) }", "argumento"),
        ("fn main(){ if 3 {} }", "esperava bool"),
        ("fn main(){ val x = 2147483648 }", "fora de i32"),
        ("fn main(){ val x = 1; const y = x }", "const requer"),
        ("fn main():\n@::out(1)", "indentado"),
        ("fn main() { /*", "comentário"),
        ("fn main(){ @::out(\"a) }", "aspas"),
        ("fn main() {val x = }", "expressão"),
        ("fn main(){ val x = 0; val x = true }", "duplicado"),
        ("fn main() { val x = true + true }", "inválido"),
        ("fn main(){ret 2.0}", "esperava i32"),
        ("fn main(){ val x = f() } fn f(){}", "void"),
        ("fn main() { @::out(\"\\u0000\") }", "NUL"),
        ("fn main() { @::out(1)", "fechamento"),
        ("fn f() {}", "main"),
    ] {
        let e = bfster::analyze(src).err().expect(src);
        assert!(e.msg.contains(msg), "{src} => {e:?}");
    }
}
#[test]
fn format_roundtrip() {
    let s = "fn main() {\n// Olá\nval x = 5   \nif true {\n@::out(x)\n}\n}";
    let formatted = bfster::format(s).unwrap();
    assert!(formatted.contains("\n        @::out(x)\n"));
    assert_eq!(bfster::format(&formatted).unwrap(), formatted);
    bfster::analyze(&formatted).unwrap();
}
#[test]
fn folds_only_safe_expressions() {
    let src = "fn main(){ @::out(5 * 2 + 1); @::out(1 / 0) }";
    let mut p = bfster::analyze(src).unwrap();
    let before = bfster::backend::generate(&p, src);
    bfster::fold::optimize(&mut p.functions[0].body);
    let after = bfster::backend::generate(&p, src);
    assert!(before.contains("mul_i32("));
    assert!(!after.contains("mul_i32("));
    assert!(after.contains("div_i32("));
    assert!(after.len() < before.len());
}
#[test]
fn ownership() {
    run(
        include_str!("../examples/ownership.bfster"),
        0,
        "BeFaster\nBeFaster\n",
        "",
    );
    for (body, msg) in [
        ("val y = move x; @::out(x)", "uso após move"),
        ("val y = x; val z = clone(x)", "uso após move"),
        ("val y = x; @::out(&x)", "uso após move"),
        ("if true { val y = x } @::out(x)", "uso após move"),
        ("val y = &x; val z = x; @::out(y)", "empréstimo"),
        ("mut y = x", "requer val"),
        ("val y: str = x", "esperava str"),
        ("val y = move 42", "requer String"),
    ] {
        let src = format!(r#"fn main() {{ val x = String("texto"); {body} }}"#);
        assert!(
            bfster::analyze(&src).err().unwrap().msg.contains(msg),
            "{body}"
        );
    }
    assert!(bfster::analyze("fn bad(x: &String): str {ret x} fn main(){}").is_err());
    run(include_str!("lifetime.bfster"), 0, "", "");
}
#[test]
fn bounded_expressions_and_floats() {
    let src = format!("fn main(){{ret {}1}}", "1+".repeat(5000));
    assert!(bfster::analyze(&src).err().unwrap().msg.contains("longa"));
    run(
        "fn main(){ @::out(1.0 / -0.0) }",
        101,
        "",
        "divisão por zero",
    );
}
#[test]
fn push() {
    run(
        include_str!("../examples/push.bfster"),
        0,
        "Idade\n15\nMenor de idade\nIdade\n20\nMaior de idade\n",
        "",
    );
    let src = "fn main(){ if true{} if false{ @::out(1) } <<><2if> to <else>{!=toprint(42)} }";
    run(src, 0, "42\n", "");
    for invalid in [
        src.replace("2if", "1if"),
        src.replace("42", "unknown"),
        src.replace("@::out(1)", "val x=1"),
        src.replace("42", "true + 1"),
    ] {
        assert!(bfster::analyze(&invalid).is_err());
    }
}

#[test]
fn flow_sensitive_ownership() {
    run(
        r#"fn show(early: bool){
    val x = String("texto")
    if early {
        val y = move x
        @::out(y)
        ret
    }
    @::out(x)
}
fn main(): i32 {
    show(true)
    show(false)
    val a = String("a")
    loop { val b = move a; @::out(b); brk }
    if true {ret 0}
}"#,
        0,
        "texto\ntexto\na\n",
        "",
    );
    for s in [
        "if flag { val y=x } @::out(x)",
        "while flag { val y=move x; cont }",
        "loop {if flag {val y=x; brk} cont} @::out(x)",
        "for i in 0..3 { @::out(x); val y=x }",
        "if flag { val y=x } else {val z=x} val a=clone(x)",
    ] {
        let src = format!(r#"fn f(flag: bool) {{val x=String("x"); {s} }} fn main(){{}}"#);
        let e = bfster::analyze(&src).err().expect(s);
        assert!(e.msg.contains("uso após move"), "{e:?}");
    }
    let s = "fn f(flag:bool): i32 { if flag {ret 1} } fn main(){}";
    assert!(bfster::analyze(s).err().unwrap().msg.contains("faltou ret"));
    let dir = tempdir().unwrap();
    fs::write(
        dir.path().join("file.bfster"),
        include_str!("lifetime.bfster"),
    )
    .unwrap();
    let graph = ok(cli(dir.path(), &["mir", "file.bfster"]));
    assert!(
        ["Branch", "DropIfLive", "Move", "call", "step"]
            .iter()
            .all(|op| graph.contains(op))
    );
}

#[test]
fn arrays_and_slices() {
    run(include_str!("arrays.bfster"), 0, "", "");
    run(include_str!("branches.bfster"), 0, "", "");
    run(
        include_str!("../examples/sort.bfster"),
        0,
        "-1\n3\n3\n5\n7\n9\nEscritas\n15\n",
        "",
    );
    run(
        include_str!("../examples/merge_sort.bfster"),
        0,
        "355567\n",
        "",
    );
    run(include_str!("../examples/sieve.bfster"), 0, "78498\n", "");
    run(
        include_str!("../examples/flow.bfster"),
        0,
        "Bem-vindo ao projeto\nBeFaster\nBeFaster\n",
        "",
    );
    run(
        r#"fn update(xs:&mut i32[]) {
        for i in 0..@::count(xs){ xs[i] += 1 }
    }
fn main(){
        mut data = [5,10,15,20]
        update(&mut data[1..3])
        update(&mut data[4..4])
        assert(data[0]==5 && data[1]==11 && data[2]==16 && data[3]==20)
        assert(@::count(&data[1..2])==1)
    }"#,
        0,
        "",
        "",
    );
}

#[test]
fn reject_aliasing_escape_and_moved_arrays() {
    let funcs = r#"
fn both(a:&mut i32, b:&mut i32){}
fn mix(a:&i32, b:&mut i32){}
fn use(a:&mut i32, b:i32){}
fn read(a:&i32):i32{ret *a}
fn change(a:&mut i32):i32{*a+=1;ret *a}
fn nested(a:&i32, b:i32){}
fn arrays(a:&mut i32[],b:&i32[]){}
fn fill(a:&mut i32[]){}
"#;
    for (body, msg) in [
        ("both(&mut x,&mut x)", "exclusivo"),
        ("mix(&x,&mut x)", "exclusivo"),
        ("use(&mut x,read(&x))", "exclusivo"),
        ("use(&mut x,x)", "exclusivo"),
        ("nested(&x,change(&mut x))", "exclusivo"),
        ("val y = &mut x; x=0; @::out(*y)", "empréstimo"),
        ("val y=1; change(&mut y)", "requer mut"),
        ("val b=[1]; b[0]=0", "imutável"),
        ("val b=[1]; fill(&mut b)", "requer mut"),
        ("val b=move xs; fill(&mut xs)", "uso após move"),
        ("val b=move xs; xs[0]=1", "uso após move"),
        ("val b=move xs; @::out(@::count(xs))", "uso após move"),
        ("val b=move xs; fill(&mut xs[0..1])", "uso após move"),
        ("val b=&xs[0..1]; xs[0]=2; @::out(b[0])", "empréstimo"),
        ("arrays(&mut xs[0..2],&xs[1..2])", "exclusivo"),
        ("val b=[true,0]", "esperava bool"),
        ("val b=[]", "tipo explícito"),
        ("xs[false]=1", "esperava i32"),
        ("xs[0]=true", "esperava i32"),
        ("@::out(xs)", "saída requer"),
    ] {
        let src = format!("{funcs}fn main(){{mut x=1; mut xs=[1,2]; {body} }}");
        let err = bfster::analyze(&src).err().expect(body);
        assert!(err.msg.contains(msg), "{body}: {err:?}");
    }
    for invalid in [
        "fn f(x:&i32){*x=1}",
        "fn f(x:&i32[]){x[0]=1}",
        "fn f(x:&mut i32):i32{ret x}",
    ] {
        assert!(bfster::analyze(&format!("{invalid} fn main(){{}}")).is_err());
    }
}
#[test]
fn bounds_and_proofs() {
    for (op, msg) in [
        ("@::out(a[-1])", "índice"),
        ("a[3] = 1", "índice"),
        ("a[0] += 2147483647", "overflow"),
        ("val y=[0;-1]", "tamanho"),
        ("@::out(@::count(&a[2..1]))", "fatia"),
        ("@::out(@::count(&a[0..4]))", "fatia"),
        ("@::out(@::count(&a[-1..2]))", "fatia"),
        ("for i in -1..@::count(a){a[i]=2}", "índice"),
        ("for i in 0..@::count(a){a[i+1]=2}", "índice"),
        (
            "val b=[1]; for i in 0..@::count(a){@::out(b[i+1])}",
            "índice",
        ),
        ("for i in 0..@::count(a){val i=3; a[i]=2}", "duplicado"),
    ] {
        let src = format!("fn main(){{mut a=[1,2,3]; {op} }}");
        if msg == "duplicado" {
            assert!(bfster::analyze(&src).err().unwrap().msg.contains(msg))
        } else {
            run(&src, 101, "", msg)
        }
    }
    let src = "fn main(){mut a=[0;10]; for i in 0..@::count(a){ a[i] += 1 }}";
    let p = bfster::analyze(src).unwrap();
    assert_eq!(
        bfster::backend::emit(&p, src, false)
            .matches("checked_index(")
            .count(),
        2
    );
    assert_eq!(
        bfster::backend::emit(&p, src, true)
            .matches("checked_index(")
            .count(),
        1
    );
}
#[test]
fn left_to_right_with_mutation() {
    run(
        r#"fn bump(x:&mut i32):i32{ *x+=1; ret *x }
fn add(a:i32,b:i32):i32{ret a+b}
fn forward(y:&mut i32){ *y+=1; bump(y) }
fn main(){
        mut x=10
        assert(add(x,bump(&mut x)) == 21)
        assert(x + bump(&mut x) == 23)
        forward(&mut x)
        assert(x==14)
        mut a=[x,bump(&mut x)]
        assert(a[0]==14 && a[1]==15)
        a[0] += bump(&mut x)
        assert(a[0]==30)
    }"#,
        0,
        "",
        "",
    );
}
#[test]
fn arguments_and_bench() {
    let dir = tempdir().unwrap();
    let d = dir.path();
    fs::write(d.join("a.bfster"), "fn main(){@::out(@::arg(0,42))}").unwrap();
    assert_eq!(ok(cli(d, &["run", "a.bfster", "--", "-99"])), "-99\n");
    for v in ["3x", "2147483648", "-2147483649", ""] {
        assert_eq!(
            cli(d, &["run", "a.bfster", "--", v]).status.code(),
            Some(101)
        )
    }
    let json = ok(cli(
        d,
        &[
            "bench", "a.bfster", "--expect", "12", "--runs", "3", "--json", "--", "12",
        ],
    ));
    let data: serde_json::Value = serde_json::from_str(&json).unwrap();
    assert_eq!(data["stdout"], "12\n");
    assert_eq!(data["raw_ms"].as_array().unwrap().len(), 3);
    assert!(data["median_ms"].as_f64().unwrap() <= data["p95_ms"].as_f64().unwrap());
    assert_eq!(
        cli(
            d,
            &["bench", "a.bfster", "--runs", "1", "--goal-ms", "0.000001"]
        )
        .status
        .code(),
        Some(2)
    );
    assert_eq!(
        cli(d, &["bench", "a.bfster", "--expect", "0"])
            .status
            .code(),
        Some(1)
    );
}

#[test]
fn differential_dynamic_inputs() {
    let tmp = tempdir().unwrap();
    for (name, src) in [
        ("sieve", include_str!("../examples/sieve.bfster")),
        ("merge", include_str!("../examples/merge_sort.bfster")),
    ] {
        let file = format!("{name}.bfster");
        fs::write(tmp.path().join(&file), src).unwrap();
        for release in [false, true] {
            let mut args = vec!["build", &file, "-o", name];
            if release {
                args.push("--release")
            }
            ok(cli(tmp.path(), &args));
            for n in [
                0, 1, 2, 3, 4, 5, 8, 16, 31, 47, 49, 50, 123, 200, 997, 1000, 2001, 4096,
            ] {
                let expected = if name == "sieve" {
                    (2..n)
                        .filter(|x| (2..).take_while(|d| d * d <= *x).all(|d| x % d != 0))
                        .count() as i32
                } else {
                    let mut data = (0..n).map(|i| i * 97 % 65521).collect::<Vec<_>>();
                    data.sort();
                    data.iter().fold(0, |acc, v| (acc * 31 + v) % 1000003)
                };
                let out = Command::new(tmp.path().join(name))
                    .arg(n.to_string())
                    .output()
                    .unwrap();
                assert_eq!(
                    ok(out),
                    format!("{expected}\n"),
                    "{name} input {n}, release={release}"
                );
            }
        }
    }
}

#[path = "native/beta.rs"]
mod beta;

#[path = "native/official.rs"]
mod official;

#[test]
fn text_bounds_and_ownership() {
    run(
        r#"fn main(){@::out(@::byte("a",1))}"#,
        101,
        "",
        "índice fora dos limites",
    );
    run(
        r#"fn main(){val a=@::concat("a","ç");val n=@::adopt(move a); val b=@::take_text(n); @::out(@::chars(b))}"#,
        0,
        "2\n",
        "",
    );
    run(
        r#"fn main(){val a=@::concat("",""); @::out(@::ends_with(&a,"longer"))}"#,
        0,
        "false\n",
        "",
    );
}

#[path = "native/architecture.rs"]
mod architecture;

#[path = "native/beta13.rs"]
mod beta13;
#[path = "native/stable.rs"]
mod stable;

#[path = "native/beta2.rs"]
mod beta2;
