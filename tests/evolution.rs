use serde_json::Value;
use std::process::{Command, Output};

fn cli(cmd: &str, src: &str, args: &[&str]) -> Output {
    let d = tempfile::tempdir().unwrap();
    std::fs::write(d.path().join("p.bfster"), src).unwrap();
    Command::new(env!("CARGO_BIN_EXE_bfster"))
        .current_dir(d.path())
        .env("CC", "missing-cc")
        .args([cmd, "p.bfster"])
        .args(args)
        .output()
        .unwrap()
}

#[test]
fn diagnostics_distinguish_byte_character_and_utf16_offsets() {
    let src = "fn main(){@::out(\"🙂\"); val x=missing}";
    let r = cli("check", src, &["--json", "--timings"]);
    assert_eq!(r.status.code(), Some(1));
    let obj: Value = serde_json::from_slice(&r.stdout).unwrap();
    let e = &obj["result"];
    let start = src.find("missing").unwrap();
    assert_eq!(e["start_byte"], start);
    assert_eq!(e["end_byte"], start + 7);
    assert_eq!(e["column"], src[..start].chars().count() + 1);
    assert_eq!(e["utf16_column"], src[..start].encode_utf16().count());
    assert_eq!(e["phase"], "typing");
    let t: Value = serde_json::from_slice(&r.stderr).unwrap();
    assert!(t["ns"]["parse"].is_number());
    for (s, phase) in [
        ("fn main(){val x=0x}", "lex"),
        ("fn main(){val x=}", "parse"),
        ("use local::missing\nfn main(){}", "modules"),
    ] {
        let r = cli("check", s, &["--json"]);
        let obj: Value = serde_json::from_slice(&r.stdout).unwrap();
        assert_eq!(obj["result"]["phase"], phase, "{obj}");
    }
}

#[test]
fn validate_records_traps_instead_of_claiming_safety() {
    let r = cli(
        "validate",
        "fn main(){val x=@::arg(0,0);@::out((2+3)/x)}",
        &["--range", "-2", "2"],
    );
    assert!(r.status.success());
    let result: Value = serde_json::from_slice(&r.stdout).unwrap();
    assert_eq!(result["cases"], 5);
    assert_eq!(result["traps"], 1);
    assert_eq!(result["first_trap"]["arg0"], 0);
    let r = cli("validate", "fn main(){loop{}}", &[]);
    assert_eq!(r.status.code(), Some(3));
    assert!(
        !cli("validate", "fn main(){}", &["--range", "2", "1"])
            .status
            .success()
    );
}

#[test]
fn smt_refuses_partial_queries() {
    let r = cli("smt", include_str!("cases/guard.bfster"), &[]);
    let query = String::from_utf8(r.stdout).unwrap();
    assert!(
        query.contains("bvmul") && query.contains("overflow") && query.ends_with("(check-sat)\n")
    );
    for src in [
        "fn main(){loop{}}",
        "fn f(){f()} fn main(){f()}",
        "fn main(){@::out(1.0)}",
    ] {
        let r = cli("smt", src, &[]);
        assert_eq!(r.status.code(), Some(2));
        assert!(r.stdout.is_empty());
    }
}

#[test]
fn file_policy_explains_transitive_use_but_accepts_dead_helper() {
    let defs = "fn file(){val x=@::read_file(\"missing\");@::out(x)} fn mid(){file()}";
    let src = format!("{defs} fn main(){{mid()}}");
    let output = cli("deps", &src, &[]);
    let report: Value = serde_json::from_slice(&output.stdout).unwrap();
    assert_eq!(
        report["file_access"][0]["path"],
        serde_json::json!(["main", "mid", "file"])
    );
    let denied = cli("check", &src, &["--no-files", "--json"]);
    assert_eq!(denied.status.code(), Some(1));
    let msg: Value = serde_json::from_slice(&denied.stdout).unwrap();
    assert_eq!(msg["result"]["phase"], "policy");
    assert!(
        msg["result"]["message"]
            .as_str()
            .unwrap()
            .contains("main → mid → file")
    );
    assert!(
        cli("check", &format!("{defs} fn main(){{}}"), &["--no-files"])
            .status
            .success()
    );
}

#[test]
fn symbolic_contracts_check_each_return() {
    let src =
        "fn g(x:i32):i32{if x<0{ret -x} ret x} fn f(x:i32):i32{ret g(x)+1} fn main(){@::out(f(0))}";
    let r = cli(
        "smt",
        src,
        &[
            "--function",
            "f",
            "--range",
            "-4",
            "5",
            "--returns",
            "1",
            "6",
        ],
    );
    assert!(r.status.success(), "{r:?}");
    assert_eq!(
        String::from_utf8(r.stdout)
            .unwrap()
            .matches("postcondition")
            .count(),
        6
    );
    for args in [
        vec!["--range", "1", "0"],
        vec!["--returns", "0", "2"],
        vec!["--function", "main"],
        vec!["--function", "absent"],
    ] {
        let r = cli("smt", src, &args);
        assert!(!r.status.success() && r.stdout.is_empty());
    }
}
