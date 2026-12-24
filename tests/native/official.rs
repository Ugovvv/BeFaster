use super::*;
fn reject(source: &str, expected: &str) {
    let e = bfster::analyze(source).err().expect(source);
    assert!(e.msg.contains(expected), "{e:?} {source}")
}

#[test]
fn push_replaces_multiple_lines_and_appends() {
    let src = include_str!("../../examples/classify.bfster");
    let expected = "Idade 20\nAdulto\nIdade 15\nAdolescente\nPrecisa de autorização\nIdade da criança 10\nCriança\n";
    run(src, 0, expected, "");
    let expanded = bfster::expand::listing(src).unwrap();
    assert!(!expanded.contains("<<>"));
    run(&expanded, 0, expected, "")
}
#[test]
fn push_overrides_do_not_evaluate_replaced_expressions() {
    run(
        r#"fn main(){
        if false { @::out(1/0); @::out("keep") }
        <<> else { @::write[1]("prefix "); @::out("extra", 42) }
    }"#,
        0,
        "prefix keep\nextra 42\n",
        "",
    )
}
#[test]
fn push_alternatives_share_original_template() {
    run(
        r#"fn main(){
        if false { @::out(1); @::out(2) }
        <<> elif false { @::out[2](3); @::out(4) }
        <<> else { @::out[1](5) }
    }"#,
        0,
        "5\n2\n",
        "",
    )
}
#[test]
fn push_legacy_accepts_indexed_output() {
    run(
        "fn main(){if false{@::out(0)} <<><1if> to <else>{@::out[1](1);@::out(2)}}",
        0,
        "1\n2\n",
        "",
    )
}
#[test]
fn invalid_push_substitutions() {
    for (body, msg) in [
        ("@::out[0](1)", "posição"),
        ("@::out[2](2)", "posição"),
        ("@::out[1](1); @::write[1](2)", "já substituída"),
    ] {
        reject(
            &format!("fn main(){{if false{{@::out(1)}} <<> else {{{body}}}}}"),
            msg,
        );
    }
    reject("fn main(){@::out[1](2)}", "Push");
    reject(
        "fn main(){if false{val x=1} <<> else {@::out(2)}}",
        "apenas saídas",
    )
}
#[test]
fn ordinary_else_after_push_elif_can_contain_statements() {
    run(
        "fn main(){if false{@::out(1)} <<> elif false {@::out[1](2)} else {val n=3; @::out(n)}}",
        0,
        "3\n",
        "",
    )
}
#[test]
fn output_arguments_are_evaluated_before_emission() {
    run(
        r#"fn bump(x:&mut i32):i32{*x+=1; @::out("side"); ret *x}
fn main(){mut x=1; @::out(x,bump(&mut x),x); @::write("a",true); @::out(); @::out << 5 << 6}"#,
        0,
        "side\n1 2 2\natrue\n5 6\n",
        "",
    )
}
#[test]
fn buffered_output_decimal_boundaries() {
    let mut values = vec![i32::MIN, -1, 0, i32::MAX];
    for exp in 1..=9 {
        for d in -1..=1 {
            let n = 10_i32.pow(exp) + d;
            values.extend([n, -n]);
        }
    }
    let input = values
        .iter()
        .map(i32::to_string)
        .collect::<Vec<_>>()
        .join(",");
    let src = format!("fn main(){{val xs=[{input}]; for i in 0..@::count(xs){{@::out(xs[i])}}}}");
    run(&src, 0, &(input.replace(',', "\n") + "\n"), "")
}
#[test]
fn buffered_output_flushes_across_writes_and_errors() {
    let src = r#"fn main(){
        val nums:i64[]=[-9223372036854775808,9223372036854775807]
        for i in 0..2 { @::out(nums[i]) }
        @::write("next ")
        for j in 0..20000 { @::out(j) }
        assert(false)
    }"#;
    let mut expected = String::from("-9223372036854775808\n9223372036854775807\nnext ");
    for i in 0..20000 {
        expected.push_str(&format!("{i}\n"))
    }
    run(src, 101, &expected, "assert falhou")
}
#[test]
fn numeric_grammar_and_inclusive_max() {
    run(include_str!("../ranges.bfster"), 0, "", "")
}
#[test]
fn invalid_numeric_literals() {
    for literal in [
        "1_",
        "1__2",
        "0b2",
        "0o9",
        "0x_12",
        "0x",
        "1e+",
        "1e999",
        "0x80000000",
    ] {
        let input = format!("fn main(){{val x={literal}}}");
        assert!(bfster::analyze(&input).is_err(), "{literal}")
    }
}
#[test]
fn inclusive_loop_keeps_bounds_checks() {
    run(
        "fn main(){val a=[0,1]; for i in 0..=@::count(a){assert(a[i]==i)}}",
        101,
        "",
        "índice",
    )
}
#[test]
fn library_code_and_expansion() {
    let src = include_str!("../stdlib.bfster");
    run(src, 0, "", "");
    run(&bfster::expand::listing(src).unwrap(), 0, "", "")
}
#[test]
fn module_names_do_not_capture_locals() {
    run(
        "use std::math; fn min(x:i32):i32{ret x} fn use():i32{ret 2} fn main(){val math=4; @::out(min(9),math::min(math,use()))}",
        0,
        "9 2\n",
        "",
    )
}
#[test]
fn library_lookup_diagnostics() {
    reject("fn main(){math::abs(3)}", "use std::math");
    reject("use std::other; fn main(){}", "biblioteca desconhecida");
    reject("use std::math; use std::math; fn main(){}", "já importada");
    reject("use std::math; fn main(){math::abs(true)}", "esperava i32")
}
#[test]
fn unreachable_code_is_checked_but_not_emitted() {
    reject("fn unused(){val x:bool=1} fn main(){}", "esperava bool");
    let src = "fn unused(){val x=@::gc(1)} fn main(){}";
    let c = bfster::backend::generate(&bfster::analyze(src).unwrap(), src);
    assert!(!c.contains("struct Node") && !c.contains("static void f3("));
}
#[test]
fn weak_slots_recycle_without_aba() {
    run(include_str!("../weak_slots.bfster"), 0, "", "")
}
#[test]
fn explicit_no_gc_checks_before_codegen() {
    let tmp = tempdir().unwrap();
    let file = tmp.path().join("x.bfster");
    fs::write(&file, "fn main(){val x=@::gc(1)}").unwrap();
    for cmd in ["check", "build", "run", "bench", "test"] {
        let out = cli(tmp.path(), &[cmd, "x.bfster", "--no-gc"]);
        assert!(!out.status.success() && String::from_utf8_lossy(&out.stderr).contains("--no-gc"));
    }
    fs::write(file, include_str!("../stdlib.bfster")).unwrap();
    ok(cli(tmp.path(), &["run", "x.bfster", "--no-gc"]));
}
#[test]
fn pause_stats_are_ordered_and_bounded() {
    let tmp = tempdir().unwrap();
    fs::write(
        tmp.path().join("x.bfster"),
        "fn main(){for i in 0..9000 {@::collect()}}",
    )
    .unwrap();
    let out = cli(tmp.path(), &["run", "x.bfster", "--stats"]);
    assert!(out.status.success());
    let j: serde_json::Value = serde_json::from_slice(&out.stderr).unwrap();
    assert_eq!(j["pause_samples"], 8192);
    assert_eq!(j["collections"], 9000);
    let ns = [
        "pause_p50_ns",
        "pause_p95_ns",
        "pause_p99_ns",
        "pause_max_ns",
    ]
    .map(|k| j[k].as_u64().unwrap());
    assert!(ns.is_sorted());
}
