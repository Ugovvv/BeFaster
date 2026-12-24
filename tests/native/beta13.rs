use super::*;

#[test]
fn cache_after_unreachable_change_and_std_diamond() {
    let tmp = tempdir().unwrap();
    let d = tmp.path();
    let args = ["build", "main.bfster", "--incremental", "--release"];
    for value in [1, 2, 2] {
        fs::write(
            d.join("main.bfster"),
            format!("fn unused():i32{{ret {value}}} fn main(){{ret 0}}"),
        )
        .unwrap();
        let out = cli(d, &args);
        assert_eq!(
            String::from_utf8_lossy(&out.stderr).contains("reutilizado"),
            value == 2
        );
        ok(out);
    }
    fs::write(
        d.join("a.bfster"),
        "use std::math\nfn f():i32{ret math::abs(-3)}",
    )
    .unwrap();
    fs::write(
        d.join("main.bfster"),
        "use local::a\nuse std::math\nfn main(){@::out(a::f()+math::abs(-2))}",
    )
    .unwrap();
    assert_eq!(ok(cli(d, &["run", "main.bfster"])), "5\n");
}

#[test]
fn specialize_and_match() {
    run(include_str!("../patterns.bfster"), 0, "", "");
    run(
        "fn id<T>(x:T):T{ret x} fn wrap<U>(x:U):U{ret id<U>(x)} fn main(){assert(wrap<i32>(3)==3 && wrap<f64>(1.5)==1.5)}",
        0,
        "",
        "",
    );
    run(
        "enum Maybe<T>{Yes(T),No} fn main(){val a=Maybe<i32>::No;match a { Yes(n){assert(false)} _ {@::out(42)} }}",
        0,
        "42\n",
        "",
    );
}

#[test]
fn errors_before_codegen() {
    for (source, expected) in [
        (
            "enum E{A(i32),B} fn main(){val a=E::B; match a { A(n){@::out(n)} }}",
            "não exaustivo",
        ),
        (
            "enum E{A(i32),B} fn main(){val a=E::B; match a { A(n){} A(x){} }}",
            "duplicada",
        ),
        (
            "fn id<T>(a:T):T{ret a} fn main(){val a=id<i32,f64>(10)}",
            "quantidade incorreta",
        ),
        ("fn main(){val v=Option<i32>::Some(true)}", "i32"),
        (
            "struct Inner{s:String} struct Outer{i:Inner} fn main(){val x=String(\"hello\");val i:Inner=Inner(move x);val o:Outer=Outer(move i);@::out(i.s)}",
            "após move",
        ),
        (
            "struct Inner{s:String} struct Outer{i:Inner} fn main(){val x=String(\"hello\");val i:Inner=Inner(move x);val o:Outer=Outer(move i); val bad=o.i}",
            "parcialmente",
        ),
        (
            "fn io(i:i32):i32{@::out(i);ret i} fn task(i:i32):i32{ret io(i)} fn main(){val c=@::channel(1);assert(@::spawn(c,1,task))}",
            "sem E/S",
        ),
        ("fn main(){val c=@::channel(1);val d=c}", "canal"),
    ] {
        let e = bfster::analyze(source).err().expect(source);
        assert!(e.msg.contains(expected), "{source} => {}", e.msg);
    }
}

#[test]
fn pool_and_channel() {
    run(include_str!("../tasks.bfster"), 0, "", "");
    run(
        "fn main(){val c=@::channel(2); @::out(@::await(c))}",
        101,
        "",
        "canal vazio",
    );
    run("fn main(){@::pool(0)}", 101, "", "pool requer");
}

#[test]
fn modules_packages_and_build_invalidation() {
    let tmp = tempdir().unwrap();
    let dir = tmp.path();
    let write = |name: &str, src: &str| fs::write(dir.join(name), src).unwrap();
    write("base.bfster", "fn answer():i32{ret 42}");
    write(
        "dep.bfster",
        "use pkg::base\nfn f():i32{ret base::answer()}",
    );
    for name in ["base", "dep"] {
        ok(cli(dir, &["pkg", "add", name, &format!("{name}.bfster")]));
    }
    ok(cli(dir, &["pkg", "verify"]));
    write("m.bfster", "use pkg::dep\nfn value():i32{ret dep::f()}");
    write(
        "main.bfster",
        "use local::m\nuse pkg::base\nfn main(){@::out(m::value()+base::answer())}",
    );
    let args = ["build", "main.bfster", "--incremental", "--release"];
    let build = || {
        let bin = ok(cli(dir, &args));
        ok(Command::new(dir.join(bin.trim())).output().unwrap())
    };
    assert_eq!(build(), "84\n");
    assert!(String::from_utf8_lossy(&cli(dir, &args).stderr).contains("reutilizado"));
    write("base.bfster", "fn answer():i32{ret 3}");
    assert!(!cli(dir, &["pkg", "verify"]).status.success());
    assert!(!cli(dir, &args).status.success());
    ok(cli(dir, &["pkg", "add", "base", "base.bfster"]));
    assert_eq!(build(), "6\n");
    ok(cli(dir, &["pkg", "remove", "base"]));
    assert!(!cli(dir, &args).status.success());
    write("m.bfster", "use local::a\nfn value():i32{ret 1}");
    write("a.bfster", "use local::m\nfn f(){}");
    assert!(String::from_utf8_lossy(&cli(dir, &args).stderr).contains("ciclo"));
}

#[test]
fn early_returns_are_typed_and_drop_owners() {
    for (src, reason) in [
        ("fn main(){val x=try 1}", "Result ou Option"),
        (
            "fn main(){val n=try @::parse_i32(\"1\")}",
            "retorno da mesma família",
        ),
        (
            "fn f():Result<i32,bool>{val n=try @::parse_i32(\"1\");ret Result<i32,bool>::Ok(n)} fn main(){}",
            "mesmo tipo de erro",
        ),
        ("struct Loop { next:Loop } fn main(){}", "recursivo"),
    ] {
        let e = bfster::analyze(src).err().expect(src);
        assert!(e.msg.contains(reason), "{}", e.msg);
    }
    run(include_str!("../recover.bfster"), 0, "", "");
}

#[test]
fn variant_storage_is_shared() {
    let src = "enum E{A(i64),B(i64),C(i64)} fn main(){val x=E::B(23);match x{B(n){assert(n==23)} _{assert(false)}}}";
    let p = bfster::analyze(src).unwrap();
    let c = bfster::backend::generate(&p, src);
    assert!(c.contains("union {"));
    run(src, 0, "", "");
}
