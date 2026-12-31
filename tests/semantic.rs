#![cfg(target_os = "linux")]
use std::{
    fs,
    path::Path,
    process::{Command, Output},
};
fn cli(dir: &Path, cmd: &str, params: &[&str]) -> Output {
    Command::new(env!("CARGO_BIN_EXE_bfster"))
        .current_dir(dir)
        .env("XDG_CACHE_HOME", dir)
        .arg(cmd)
        .arg("app.bfster")
        .args(params)
        .output()
        .unwrap()
}
fn check(dir: &Path, hits: usize) {
    let out = cli(dir, "check", &["--cache", "--timings"]);
    assert!(out.status.success(), "{out:?}");
    let report: serde_json::Value = serde_json::from_slice(&out.stderr).unwrap();
    assert_eq!(report["counts"]["analysis_hits"], hits, "{report}");
    for cmd in ["mir", "deps"] {
        let fresh = cli(dir, cmd, &[]);
        let cached = cli(dir, cmd, &["--cache"]);
        assert_eq!(fresh.stdout, cached.stdout);
        assert_eq!(fresh.stderr, cached.stderr);
        assert!(cached.status.success());
    }
}
#[test]
fn reuse_dependencies_and_damage() {
    let tmp = tempfile::tempdir().unwrap();
    let d = tmp.path();
    fs::write(
        d.join("app.bfster"),
        "use local::middle\nfn main(){@::out(middle::value())}",
    )
    .unwrap();
    fs::write(
        d.join("middle.bfster"),
        "use local::leaf\nfn value():i32{ret leaf::pick()}",
    )
    .unwrap();
    let leaf = d.join("leaf.bfster");
    fs::write(&leaf, "fn pick():i32{ret 1}").unwrap();
    check(d, 0);
    check(d, 3);
    fs::write(&leaf, "fn pick():i32{ret 2}").unwrap();
    check(d, 2);
    assert_eq!(cli(d, "interpret", &["--cache"]).stdout, b"2\n");
    for item in fs::read_dir(d.join("bfster-analysis-v1")).unwrap() {
        fs::write(item.unwrap().path(), b"broken").unwrap();
    }
    check(d, 0);
    for bad in [
        "fn pick():bool{ret true}",
        "fn gone():i32{ret 3}",
        "fn pick():i32{val a=String(\"a\");val b=move a;@::out(a);ret 1}",
    ] {
        fs::write(&leaf, bad).unwrap();
        let clean = cli(d, "check", &["--json"]);
        assert!(!clean.status.success());
        assert_eq!(clean.stdout, cli(d, "check", &["--json", "--cache"]).stdout);
    }
}
#[test]
fn cached_callers_cannot_hide_effect_changes_or_new_cycles() {
    let tmp = tempfile::tempdir().unwrap();
    let d = tmp.path();
    let file = d.join("app.bfster");
    let program = |tail: &str| format!("fn main(){{f()}} fn f(){{g()}} fn g(){{{tail}}}");
    fs::write(&file, program("")).unwrap();
    check(d, 0);
    fs::write(&file, program("val t=@::read_file(\"a\")")).unwrap();
    check(d, 2);
    assert!(!cli(d, "check", &["--cache", "--no-files"]).status.success());
    fs::write(&file, program("f()")).unwrap();
    check(d, 2);
    assert_eq!(cli(d, "interpret", &["--cache"]).status.code(), Some(101));
}
#[test]
fn type_layout_and_ownership_survive_hits() {
    let tmp = tempfile::tempdir().unwrap();
    let d = tmp.path();
    let p = d.join("app.bfster");
    let src =
        "struct S{a:i32} fn main(){val s=S(1);val t=String(\"á\");val u=move t;@::out(s.a,u)}";
    fs::write(&p, src).unwrap();
    check(d, 0);
    check(d, 1);
    let r = cli(d, "run", &["--cache"]);
    assert_eq!(String::from_utf8(r.stdout).unwrap(), "1 á\n");
    fs::write(p, src.replace("a:i32", "a:bool")).unwrap();
    assert!(!cli(d, "check", &["--cache"]).status.success());
}

#[test]
fn concurrent_check_summaries_preserve_policies_and_recheck_shifted_bodies() {
    let tmp = tempfile::tempdir().unwrap();
    let d = tmp.path();
    let p = d.join("app.bfster");
    let src = "fn main(){f()} fn f(){val g=@::gc(4);@::out(@::value(g))}";
    fs::write(&p, src).unwrap();
    std::thread::scope(|s| {
        for _ in 0..8 {
            s.spawn(|| {
                let r = cli(d, "check", &["--cache", "--json"]);
                assert!(r.status.success());
                let json: serde_json::Value = serde_json::from_slice(&r.stdout).unwrap();
                assert_eq!(json["result"]["reachable"], 2);
            });
        }
    });
    check(d, 2);
    let clean = cli(d, "check", &["--no-gc", "--json"]);
    let cached = cli(d, "check", &["--cache", "--no-gc", "--json"]);
    assert!(!cached.status.success());
    assert_eq!(clean.stdout, cached.stdout);
    fs::write(&p, format!("\n{src}")).unwrap();
    check(d, 0);
    check(d, 2);
    fs::write(
        &p,
        "fn main(){val c=@::channel(1);assert(@::spawn(c,1,f))} fn f(i:i32):i32{ret i}",
    )
    .unwrap();
    check(d, 0);
    fs::write(
        &p,
        "fn main(){val c=@::channel(1);assert(@::spawn(c,1,f))} fn f(i:i32):i32{@::out(i);ret i}",
    )
    .unwrap();
    let bad = cli(d, "check", &["--cache", "--json"]);
    assert!(!bad.status.success());
    assert_eq!(bad.stdout, cli(d, "check", &["--json"]).stdout);
}
