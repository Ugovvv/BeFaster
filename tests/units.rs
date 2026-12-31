#![cfg(target_os = "linux")]
use serde_json::Value;
use std::{fs, path::Path, process::Command};

fn build(dir: &Path, extra: &[&str]) -> std::process::Output {
    Command::new(env!("CARGO_BIN_EXE_bfster"))
        .current_dir(dir)
        .env("XDG_CACHE_HOME", dir)
        .args(["build", "app.bfster", "--release"])
        .args(extra)
        .output()
        .unwrap()
}

fn compare(dir: &Path, expected: &str, hits: usize, misses: usize) {
    let result = build(dir, &["--units", "--timings"]);
    assert!(result.status.success(), "{result:?}");
    let stats: Value = serde_json::from_slice(&result.stderr).unwrap();
    assert_eq!(stats["counts"]["object_hits"], hits, "{stats}");
    assert_eq!(stats["counts"]["object_misses"], misses, "{stats}");
    assert!(build(dir, &["-o", "clean"]).status.success());
    for executable in [".bfster/release/app", "clean"] {
        let output = Command::new(dir.join(executable))
            .arg("39")
            .output()
            .unwrap();
        assert!(output.status.success(), "{output:?}");
        assert_eq!(String::from_utf8(output.stdout).unwrap(), expected);
    }
}

#[test]
fn object_cache_rechecks_signatures_and_repairs_corruption() {
    let tmp = tempfile::tempdir().unwrap();
    let d = tmp.path();
    fs::write(
        d.join("app.bfster"),
        "use local::middle\nfn main(){@::out(middle::calc(),@::arg(0,0))}",
    )
    .unwrap();
    fs::write(
        d.join("middle.bfster"),
        "use local::leaf\nfn calc():i32{ret leaf::num(40)}",
    )
    .unwrap();
    let leaf = d.join("leaf.bfster");
    fs::write(&leaf, "fn num(x:i32):i32{ret x+1}").unwrap();
    compare(d, "41 39\n", 0, 3);
    compare(d, "41 39\n", 3, 0);
    fs::write(&leaf, "fn num(x:i32):i32{ret x+2}").unwrap();
    compare(d, "42 39\n", 2, 1);
    fs::write(&leaf, "fn num(x:i64):i32{ret 43}").unwrap();
    compare(d, "43 39\n", 1, 2);
    for item in fs::read_dir(d.join("bfster-objects-v1")).unwrap() {
        fs::write(item.unwrap().path(), "damaged").unwrap();
    }
    compare(d, "43 39\n", 0, 3);
    for mut body in [
        "fn num(x:i32):bool{ret true}",
        "fn gone():i32{ret 1}",
        "fn num(",
    ]
    .map(String::from)
    {
        body.push('\n');
        fs::write(&leaf, body).unwrap();
        let cached = build(d, &["--units"]);
        let clean = build(d, &["-o", "clean"]);
        assert!(!cached.status.success());
        assert_eq!(cached.stderr, clean.stderr);
    }
}

#[test]
fn unsupported_program_builds_whole_and_flags_are_exclusive() {
    let tmp = tempfile::tempdir().unwrap();
    fs::write(
        tmp.path().join("app.bfster"),
        "fn main(){val a=@::gc(1);@::out(@::value(a))}",
    )
    .unwrap();
    let out = build(tmp.path(), &["--units"]);
    assert!(out.status.success());
    assert!(String::from_utf8_lossy(&out.stderr).contains("compilação completa"));
    assert!(
        !build(tmp.path(), &["--units", "--incremental"])
            .status
            .success()
    );
}
#[test]
fn grouped_objects_only_invalidate_the_edited_group() {
    let dir = tempfile::tempdir().unwrap();
    let d = dir.path();
    for (i, expected, misses) in [(1, "4\n", 2), (2, "5\n", 1), (2, "5\n", 0)] {
        fs::write(d.join("app.bfster"),format!("fn a():i32{{ret {i}}} fn b():i32{{ret a()+1}} fn c():i32{{ret b()+2}} fn main(){{@::out(c())}}")).unwrap();
        let out = build(
            d,
            &[
                "--units",
                "--batch",
                "2",
                "--jobs",
                "2",
                "--timings",
                "--cache",
            ],
        );
        assert!(out.status.success(), "{out:?}");
        let report: Value = serde_json::from_slice(&out.stderr).unwrap();
        assert_eq!(report["counts"]["object_misses"], misses);
        assert_eq!(report["counts"]["object_hits"], 2 - misses);
        assert_eq!(
            Command::new(d.join(".bfster/release/app"))
                .output()
                .unwrap()
                .stdout,
            expected.as_bytes()
        );
    }
    for flags in [
        &["--batch", "3"][..],
        &["--units", "--batch", "0"],
        &["--units", "--jobs", "17"],
    ] {
        assert!(!build(d, flags).status.success());
    }
}

#[test]
fn shifting_bytes_preserves_unrelated_objects_but_moving_a_trap_updates_lines() {
    let tmp = tempfile::tempdir().unwrap();
    let d = tmp.path();
    let code = |x: &str, pad: &str| {
        format!(
            r#"fn delta():i32{{ret {x}}}
{pad}fn calc(x:i32):i32{{val y=x+delta();ret 42/y}}
fn main(){{@::out("v12 init9 f3 more8 i4",calc(@::arg(0,0)))}}"#
        )
    };
    for (x, hits, result) in [("3", 0, "1"), ("100", 2, "0"), ("3", 3, "1")] {
        fs::write(d.join("app.bfster"), code(x, "")).unwrap();
        compare(
            d,
            &format!("v12 init9 f3 more8 i4 {result}\n"),
            hits,
            3 - hits,
        );
    }
    for (pad, line) in [("", 2), ("\n\n", 4)] {
        fs::write(d.join("app.bfster"), code("3", pad)).unwrap();
        assert!(build(d, &["--units"]).status.success());
        let r = Command::new(d.join(".bfster/release/app"))
            .arg("-3")
            .output()
            .unwrap();
        assert_eq!(r.status.code(), Some(101));
        assert_eq!(
            String::from_utf8(r.stderr).unwrap(),
            format!("BeFaster: linha {line}: divisão por zero\n")
        );
    }
}
