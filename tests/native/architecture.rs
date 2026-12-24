use super::*;
fn invalid(src: &str, reason: &str) {
    let e = bfster::analyze(src).err().expect(src);
    assert!(e.msg.contains(reason), "{e:?}");
}

#[test]
fn nominal_types_and_moves() {
    run(include_str!("../records.bfster"), 0, "", "");
    invalid("enum A{X} enum B{X} fn main(){val a:A=B::X}", "esperava");
    invalid(
        "struct A{x:i32} fn main(){val a=A(7);val b=move a;@::out(a.x)}",
        "após move",
    );
    invalid("struct A{x:i32,x:i32} fn main(){}", "duplicado");
    invalid(
        r#"struct A{x:String} fn main(){val s=String("x");val a:A=A(move s);@::out(s)}"#,
        "após move",
    );
    invalid(
        r#"struct A{x:String,y:String} fn main(){val s=String("x");val a:A=A(move s,move s)}"#,
        "após move",
    );
    invalid(
        r#"struct A{x:String} fn main(){val s=String("x");val b=&s;val a:A=A(move s);@::out(b)}"#,
        "empréstimo",
    );
}
#[test]
fn drop_on_return_and_loop() {
    run(r#"struct T{s:String}
    fn test(k:i32){
        for i in 0..5 {val s=String("abc");val t:T=T(move s);val u=move t;if i==k{ret};assert(@::words(u.s)==1)}
    }
    fn main(){test(3);test(-1)}"#.replace("\n    fn","\nfn").as_str(),0,"","");
}
#[test]
fn checked_matrix_update() {
    run(
        "fn main(){mut a=[-1];val b=[1073741824];@::scaled_add(&mut a,&b,2)}",
        101,
        "",
        "overflow",
    );
    run(
        "fn main(){mut a=[1];val b=[2147483647];@::scaled_add(&mut a,&b,1)}",
        101,
        "",
        "overflow",
    );
    run(
        "fn main(){mut a=[0,0];val b=[1];@::scaled_add(&mut a,&b,1)}",
        101,
        "",
        "tamanhos",
    );
    invalid(
        "fn main(){mut a=[1];@::scaled_add(&mut a,&a,2)}",
        "exclusivo",
    );
    run(include_str!("../graph.bfster"), 0, "", "");
}
#[test]
fn parallel_reductions() {
    run(include_str!("../reduce.bfster"), 0, "", "");
    invalid(
        r#"fn f(i:i32):i32{val t=@::read_file("data");ret @::bytes(t)} fn main(){@::parallel_sum(1,5,2,f)}"#,
        "predicado paralelo",
    );
}
#[test]
fn io_and_unicode() {
    let tmp = tempdir().unwrap();
    let script = r#"fn main(){
        val path=@::argument(0,"fallback")
        assert(@::write_file(path,"Olá "))
        assert(@::append_file(path,"🌍"))
        val s=@::read_file(path)
        val end=@::substring(s,5,9)
        @::out(@::words(s),@::chars(s),end)
    }"#;
    fs::write(tmp.path().join("app.bfster"), script).unwrap();
    assert_eq!(
        ok(cli(
            tmp.path(),
            &["run", "app.bfster", "--release", "--no-gc", "--", "sample"]
        )),
        "2 5 🌍\n"
    );
    assert_eq!(
        fs::read(tmp.path().join("sample")).unwrap(),
        "Olá 🌍".as_bytes()
    );
    run(
        r#"fn main(){val x=@::substring("é",0,1)}"#,
        101,
        "",
        "UTF-8",
    );
    fs::write(
        tmp.path().join("app.bfster"),
        r#"fn main(){val t=@::read_file("sample")}"#,
    )
    .unwrap();
    for data in [
        b"abc\0xyz".as_slice(),
        b"\xc0\x80",
        b"\xf0\x80",
        b"\xed\xa0\x80",
        b"12345678\0",
    ] {
        fs::write(tmp.path().join("sample"), data).unwrap();
        let out = cli(tmp.path(), &["run", "app.bfster"]);
        assert_eq!(out.status.code(), Some(101));
    }
}
#[test]
fn modules_and_rebuilds() {
    let tmp = tempdir().unwrap();
    let main = tmp.path().join("app.bfster");
    let helper = tmp.path().join("helper.bfster");
    fs::write(&main, "use local::helper\nfn main(){@::out(helper::f(10))}").unwrap();
    for n in [1, 2] {
        fs::write(&helper, format!("fn f(x:i32):i32{{ret x+{n}}}")).unwrap();
        ok(cli(tmp.path(), &["build", "app.bfster", "--incremental"]));
        assert_eq!(
            ok(Command::new(tmp.path().join(".bfster/debug/app"))
                .output()
                .unwrap()),
            format!("{}\n", 10 + n)
        );
    }
    fs::write(&main, "use lib::helper\nfn main(){@::out(helper::f(3))}").unwrap();
    assert_eq!(
        ok(Command::new(env!("CARGO_BIN_EXE_bfster"))
            .env("BF_LIB_DIR", tmp.path())
            .current_dir(tmp.path())
            .args(["run", "app.bfster"])
            .output()
            .unwrap()),
        "5\n"
    );
    fs::write(&main, "use local::helper\nfn main(){helper::f(3)}").unwrap();
    fs::write(&helper, "fn f(i:i32){val n=@::gc(i)}").unwrap();
    let err = cli(tmp.path(), &["check", "app.bfster", "--no-gc"]);
    assert!(String::from_utf8_lossy(&err.stderr).contains("proíbe"));
    fs::write(&helper, "fn f(i:i32){val x=undefined}").unwrap();
    let err = cli(tmp.path(), &["check", "app.bfster"]);
    assert!(String::from_utf8_lossy(&err.stderr).contains("helper.bfster:1:"));
}
#[test]
fn precedence_and_lexer() {
    run(
        "fn main(){assert(10-2-3==5 && 2+3*4==14 && 8/4/2==1);@::out(1+2*3-4/2)}",
        0,
        "5\n",
        "",
    );
    for bad in ["/*", "\"x", "0x", "0b3", "1e+", "4_", "€", "\\"] {
        assert!(bfster::lexer::lex(bad).is_err(), "{bad}");
    }
}
