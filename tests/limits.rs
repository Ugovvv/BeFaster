use bfster::analyze;
#[test]
fn width_does_not_exhaust_expression_depth() {
    let args = (0..512)
        .map(|n| n.to_string())
        .collect::<Vec<_>>()
        .join(",");
    let p = (0..512)
        .map(|n| format!("p{n}:i32"))
        .collect::<Vec<_>>()
        .join(",");
    analyze(&format!(
        "fn f({p}):i32{{ret p511}} fn main(){{val a=[{args},];@::out(a[511],f({args},))}}"
    ))
    .unwrap();
    analyze(&format!("fn main(){{@::out({args},)}}")).unwrap();
}
#[test]
fn siblings_do_not_reset_the_parents_budget() {
    for s in [
        "1+".repeat(110) + "1",
        "f(1)+".repeat(110) + "1",
        "1+".repeat(100) + "f(1,2)",
    ] {
        let src = format!("fn f(x:i32):i32{{ret x}} fn main(){{val a=[1,{s}]}}");
        let err = analyze(&src).err().unwrap();
        assert_eq!(err.msg, "expressão longa demais");
    }
    for s in ["f(1,,2)", "[1,2;3]", "[1;2,3]", "f(1 2)", "[1,"] {
        assert!(analyze(&format!("fn main(){{val x={s}}}")).is_err());
    }
}

#[test]
fn constant_tables_skip_per_item_stores_without_merging_effects() {
    for (row, needle) in [
        (vec!["7".to_string(); 128], "for (int32_t i"),
        ((0..128).map(|n| n.to_string()).collect(), "memcpy(v"),
        (vec!["value()".to_string(); 128], "[127] = t"),
    ] {
        let source = format!(
            "fn value():i32{{ret 7}} fn main(){{val a=[{}];@::out(a[127])}}",
            row.join(",")
        );
        let program = bfster::analyze(&source).unwrap();
        let code = bfster::backend::generate(&program, &source);
        assert!(code.contains(needle), "{needle}");
    }
}
