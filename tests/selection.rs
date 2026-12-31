#![cfg(target_os = "linux")]
use std::{fs, path::Path, process::Command};

fn run(dir: &Path, args: &[&str], code: i32, contains: &str) -> String {
    let out = Command::new(env!("CARGO_BIN_EXE_bfster"))
        .current_dir(dir)
        .env("BF_LIB_DIR", dir.join("lib"))
        .args(["test", "tests"])
        .args(args)
        .output()
        .unwrap();
    let log = format!(
        "{}\n{}",
        String::from_utf8_lossy(&out.stdout),
        String::from_utf8_lossy(&out.stderr)
    );
    assert_eq!(out.status.code(), Some(code), "{log}");
    assert!(log.contains(contains), "{log}");
    log
}

fn project(dir: &Path) {
    fs::create_dir(dir.join("lib")).unwrap();
    fs::create_dir(dir.join("tests")).unwrap();
    fs::write(
        dir.join("lib/b.bfster"),
        "use local::c\nfn get():i32{ret c::get()}",
    )
    .unwrap();
    fs::write(dir.join("lib/c.bfster"), "fn get():i32{ret 1}").unwrap();
    fs::write(
        dir.join("tests/a.bfster"),
        "use lib::b\nfn main(){assert(b::get()==1)}",
    )
    .unwrap();
    fs::write(dir.join("tests/other.bfster"), "fn main(){assert(true)}").unwrap();
}

#[test]
fn transitive_and_direct_failures_agree_with_an_isolated_full_run() {
    let audit = tempfile::tempdir().unwrap();
    let selected = tempfile::tempdir().unwrap();
    let full = tempfile::tempdir().unwrap();
    for dir in [&audit, &selected, &full] {
        project(dir.path());
    }
    run(audit.path(), &["--audit-selection"], 0, "2 executado(s)");
    run(selected.path(), &["--affected"], 0, "2 executado(s)");
    run(audit.path(), &["--audit-selection"], 0, "seria pulado");
    run(
        selected.path(),
        &["--affected"],
        0,
        "0 executado(s), 2 pulado(s)",
    );
    for (path, src) in [
        ("lib/c.bfster", "fn get():i32{ret 2}"),
        ("tests/other.bfster", "fn main(){assert(false)}"),
    ] {
        for dir in [&audit, &selected, &full] {
            fs::write(dir.path().join(path), src).unwrap();
        }
        let change = if path.starts_with("lib") {
            "tests/a.bfster"
        } else {
            "tests/other.bfster"
        };
        for (dir, args, summary) in [
            (
                &audit,
                &["--audit-selection"][..],
                "2 executado(s), 0 pulado(s), 1 falha(s)",
            ),
            (
                &selected,
                &["--affected"][..],
                "1 executado(s), 1 pulado(s), 1 falha(s)",
            ),
            (&full, &[][..], "2 teste(s), 1 falha(s)"),
        ] {
            let log = run(dir.path(), args, 1, summary);
            assert!(log.contains(&format!("falhou {change}")), "{log}");
            fs::write(
                dir.path().join(path),
                if path.starts_with("lib") {
                    "fn get():i32{ret 1}"
                } else {
                    "fn main(){assert(true)}"
                },
            )
            .unwrap();
            run(dir.path(), args, 0, "0 falha(s)");
        }
    }
}

#[test]
fn incomplete_history_build_flags_and_unknown_effects_force_full_tests() {
    let temp = tempfile::tempdir().unwrap();
    let dir = temp.path();
    project(dir);
    let flags = ["--affected"];
    run(dir, &flags, 0, "2 executado(s)");
    fs::write(dir.join("tests/.bfster/selection-v1"), "invalid").unwrap();
    run(dir, &flags, 0, "2 executado(s)");
    run(dir, &["--affected", "--release"], 0, "2 executado(s)");
    run(dir, &["--affected", "--release"], 0, "0 executado(s)");
    fs::write(dir.join("tests/more.bfster"), "fn main(){}").unwrap();
    run(dir, &["--affected", "--release"], 0, "3 executado(s)");
    fs::write(
        dir.join("tests/more.bfster"),
        "fn main(){val a=@::gc(1);@::out(@::value(a))}",
    )
    .unwrap();
    for _ in 0..2 {
        run(dir, &["--affected", "--release"], 0, "3 executado(s)");
    }
    run(dir, &[], 0, "3 teste(s)");
}

#[test]
fn unrelated_helper_in_shared_module_does_not_force_a_rerun() {
    let root = tempfile::tempdir().unwrap();
    let dir = root.path();
    project(dir);
    let leaf = dir.join("lib/c.bfster");
    fs::write(&leaf, "fn get():i32{ret 1} fn unused():i32{ret 7}").unwrap();
    run(dir, &["--affected"], 0, "2 executado(s)");
    fs::write(&leaf, "fn get():i32{ret 1} fn unused():i32{ret 8}").unwrap();
    run(dir, &["--affected"], 0, "0 executado(s), 2 pulado(s)");
    // Type errors are observed even when the invalid function is never called.
    fs::write(&leaf, "fn get():i32{ret 1} fn unused():i32{ret false}").unwrap();
    run(
        dir,
        &["--affected"],
        1,
        "2 executado(s), 0 pulado(s), 1 falha(s)",
    );
}

#[test]
fn pure_text_and_float_edits_agree_with_full_execution() {
    let tmp = tempfile::tempdir().unwrap();
    let dir = tmp.path();
    project(dir);
    let text = dir.join("tests/text.bfster");
    let passed = r#"fn main(){val t=@::concat("a","b");val y=@::substring(t,1,2);assert(@::starts_with(y,"b"))}"#;
    fs::write(&text, passed).unwrap();
    fs::write(
        dir.join("tests/floats.bfster"),
        "fn main(){val a=[1.0,2.0];assert(a[1]==2.0)}",
    )
    .unwrap();
    run(dir, &["--affected"], 0, "4 executado(s)");
    run(dir, &["--audit-selection"], 0, "seria pulado");
    run(dir, &["--affected"], 0, "0 executado(s), 4 pulado(s)");
    fs::write(text, passed.replace("1,2", "1,3")).unwrap();
    for (args, summary) in [
        (
            &["--affected"][..],
            "1 executado(s), 3 pulado(s), 1 falha(s)",
        ),
        (&[][..], "4 teste(s), 1 falha(s)"),
    ] {
        let log = run(dir, args, 1, summary);
        assert!(log.contains("falhou tests/text.bfster"), "{log}");
    }
}

#[test]
fn pinned_packages_distinguish_invalid_locks_from_changes_in_a_diamond() {
    let tmp = tempfile::tempdir().unwrap();
    let dir = tmp.path();
    project(dir);
    let pin = |name: &str, source: &str| {
        let file = format!("{name}.bfster");
        fs::write(dir.join(&file), source).unwrap();
        let out = Command::new(env!("CARGO_BIN_EXE_bfster"))
            .current_dir(dir)
            .args(["pkg", "add", name, &file])
            .output()
            .unwrap();
        assert!(out.status.success(), "{out:?}");
    };
    let initial = "fn value():i32{ret 7}";
    pin("base", initial);
    for name in ["left", "right"] {
        pin(name, "use pkg::base\nfn get():i32{ret base::value()}");
    }
    for (name, source) in [
        (
            "diamond",
            "use pkg::left\nuse pkg::right\nfn main(){assert(left::get()+right::get()==14)}",
        ),
        ("one", "use pkg::right\nfn main(){assert(right::get()==7)}"),
    ] {
        fs::write(dir.join(format!("tests/{name}.bfster")), source).unwrap();
    }
    let affected = ["--affected"];
    run(dir, &affected, 0, "4 executado(s)");
    run(dir, &affected, 0, "0 executado(s), 4 pulado(s)");
    // Never trust a dependency when the pin no longer matches its bytes.
    fs::write(dir.join("base.bfster"), "fn value():i32{ret 8}").unwrap();
    run(dir, &affected, 1, "4 executado(s), 0 pulado(s), 2 falha(s)");
    pin("base", initial);
    run(dir, &affected, 0, "4 executado(s)");
    run(dir, &["--audit-selection"], 0, "seria pulado");
    // Once pinned, the same change must reach both tests and only them.
    pin("base", "fn value():i32{ret 8}");
    for (flags, counts) in [
        (&affected[..], "2 executado(s), 2 pulado(s), 2 falha(s)"),
        (&[][..], "4 teste(s), 2 falha(s)"),
    ] {
        let log = run(dir, flags, 1, counts);
        for name in ["diamond", "one"] {
            assert!(
                log.contains(&format!("falhou tests/{name}.bfster")),
                "{log}"
            );
        }
    }
}
