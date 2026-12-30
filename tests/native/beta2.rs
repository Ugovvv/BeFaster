use super::*;

#[test]
fn text_recovery_and_weak_epochs() {
    run(include_str!("../recovery14.bfster"), 0, "", "");
    run(include_str!("../trim14.bfster"), 0, "", "");
}

#[test]
fn limits_apply_to_bytes_before_decoding() {
    let tmp = tempdir().unwrap();
    let dir = tmp.path();
    fs::write(
        dir.join("test.bfster"),
        r#"
fn expect(path:str,limit:i32,code:i32){
    val r=@::try_read_limit(path,limit)
    match r{
        Ok(t){ assert(code==0 && @::bytes(t)==limit) }
        Err(e){ assert(code!=0 && e==code) }
    }
}
fn main(){
    expect("empty",0,0)
    expect("bad",0,17)
    expect("bad",1,14)
    expect("valid",2,17)
    expect("valid",3,0)
    expect("absent",10,10)
    expect("absent",-1,17)
}"#,
    )
    .unwrap();
    fs::write(dir.join("empty"), []).unwrap();
    fs::write(dir.join("bad"), [0xff]).unwrap();
    fs::write(dir.join("valid"), "aç").unwrap();
    for mode in ["--release", "--stats"] {
        ok(cli(dir, &["run", "test.bfster", "--no-gc", mode]));
    }
}

#[test]
fn gc_accounting_is_optional() {
    let tmp = tempdir().unwrap();
    let dir = tmp.path();
    fs::write(
        dir.join("weak.bfster"),
        "fn main(){@::out(@::weak_bytes())}",
    )
    .unwrap();
    let out = cli(dir, &["check", "weak.bfster", "--no-gc"]);
    assert!(!out.status.success() && String::from_utf8_lossy(&out.stderr).contains("--no-gc"));
    fs::write(dir.join("stress.bfster"), include_str!("../trim14.bfster")).unwrap();
    let out = cli(dir, &["run", "stress.bfster", "--stats", "--release"]);
    assert!(out.status.success(), "{out:?}");
    let report: serde_json::Value = serde_json::from_slice(&out.stderr).unwrap();
    assert_eq!(report["allocations"], report["drops"]);
    assert_eq!(report["live_bytes"], 0);
    assert_eq!(report["reclaimed"], 4609);
    assert!(report["peak_weak_bytes"].as_u64().unwrap() > 0);
    assert!(
        report["trimmed_bytes"].as_u64().unwrap() > report["peak_weak_bytes"].as_u64().unwrap()
    );
    assert!(report["pause_total_ns"].as_u64().unwrap() >= report["pause_max_ns"].as_u64().unwrap());
}

#[test]
fn legacy_slice_still_fails_fast() {
    run(
        r#"fn main(){val s=@::substring("ç",0,1)}"#,
        101,
        "",
        "fatia UTF-8 inválida",
    );
}

#[test]
fn signature_errors_are_diagnostics() {
    for expr in [
        r#"@::try_substring("x",1)"#,
        r#"@::try_concat("x",42)"#,
        r#"@::try_read_limit("x",true)"#,
        "@::weak_bytes(1)",
    ] {
        let source = format!("fn main(){{val x={expr}}}");
        assert!(bfster::analyze(&source).is_err(), "{expr}");
    }
}
