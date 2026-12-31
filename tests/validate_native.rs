#![cfg(all(target_os = "linux", target_arch = "x86_64"))]
use serde_json::{Value, json};
use std::{fs, os::unix::fs::PermissionsExt, path::Path, process::Command};
fn report(source: &str, flags: &[&str], cc: Option<&Path>, status: i32) -> Value {
    let tmp = tempfile::tempdir().unwrap();
    fs::write(tmp.path().join("p.bfster"), source).unwrap();
    let mut cmd = Command::new(env!("CARGO_BIN_EXE_bfster"));
    if let Some(tool) = cc {
        cmd.env("CC", tool);
    }
    let out = cmd
        .current_dir(tmp.path())
        .args(["validate", "p.bfster", "--range", "-1", "2"])
        .args(flags)
        .output()
        .unwrap();
    assert_eq!(out.status.code(), Some(status), "{out:?}");
    serde_json::from_slice(&out.stdout).unwrap()
}
#[test]
fn six_variants_keep_output_before_traps() {
    let r = report(
        r#"fn main(){val i=@::arg(0,0);val a=[10,20];@::write("x");@::out(a[i])}"#,
        &["--native", "--x64"],
        None,
        0,
    );
    assert_eq!(
        r["engines"],
        json!([
            "mir",
            "mir-fold",
            "x64-debug",
            "x64-release",
            "c-debug",
            "c-release"
        ])
    );
    assert_eq!(r["traps"], 2);
    assert_eq!(r["first_trap"]["observed"]["stdout"], "x");
}
#[test]
fn native_floats_stop_at_the_boundary_of_the_direct_backend() {
    let src = "fn main(){@::out(1.0/3.0)}";
    let r = report(src, &["--native"], None, 0);
    assert_eq!(r["cases"], 4);
    assert_eq!(report(src, &["--x64"], None, 2)["status"], "unsupported");
    assert_eq!(
        report(src, &["--steps", "1", "--native"], None, 3)["status"],
        "inconclusive"
    );
}
#[test]
fn reports_the_first_bad_binary_and_input() {
    let root = tempfile::tempdir().unwrap();
    let tool = root.path().join("test-cc");
    fs::write(
        &tool,
        r#"#!/bin/sh
cat >/dev/null
for dest do :; done
printf '#!/bin/sh\necho wrong\n' > "$dest"
chmod +x "$dest"
"#,
    )
    .unwrap();
    fs::set_permissions(&tool, fs::Permissions::from_mode(0o700)).unwrap();
    let r = report("fn main(){@::out(1)}", &["--native"], Some(&tool), 1);
    assert_eq!(r["status"], "diverged");
    assert_eq!(r["engine"], "c-debug");
    assert_eq!(r["arg0"], -1);
    assert_eq!(r["actual"]["stdout"], "wrong\n");
    assert_eq!(r["expected"]["stdout"], "1\n");
}
#[test]
fn byte_views_check_both_ends_without_cc() {
    let r = report(
        r#"fn main(){val b=@::as_bytes("á");@::out(@::length(b),@::octet(b,@::arg(0,0)))}"#,
        &["--x64", "--native"],
        None,
        0,
    );
    assert_eq!(r["traps"], 2);
    let src = r#"fn main(){@::out(@::byte("á",@::arg(0,0)))}"#;
    assert_eq!(
        report(src, &["--x64"], Some(Path::new("missing-cc")), 0)["traps"],
        2
    );
}
#[test]
fn compiler_kernel_works_without_cc_and_reproduces_grammar() {
    for name in ["core", "policy", "grammar", "bfup"] {
        let run = |flags: &[&str]| {
            Command::new(env!("CARGO_BIN_EXE_bfster"))
                .env("CC", "missing-cc")
                .args(flags)
                .arg(format!("compiler/{name}.bfster"))
                .output()
                .unwrap()
        };
        let out = run(&["validate", "--x64", "--range", "0", "0"]);
        assert!(out.status.success(), "{name}: {out:?}");
        let r: Value = serde_json::from_slice(&out.stdout).unwrap();
        assert_eq!(r["traps"], 0);
        let out = run(&["run", "--x64", "--release"]);
        assert!(out.status.success(), "{name}: {out:?}");
        if name == "grammar" {
            assert_eq!(
                out.stdout,
                include_bytes!("../compiler/generated.rs").as_slice()
            );
        }
    }
}

#[test]
fn utf8_edges_and_concat_agree_across_all_engines() {
    let r = report(
        r#"fn main(){
        val x=@::concat("á","🌱")
        @::out(@::starts_with(x,"á"),@::ends_with(x,"🌱"),@::starts_with("",""),@::ends_with("","long"))
        val y=@::substring(x,@::arg(0,0),6)
        val z=@::substring(x,6,6)
        @::out(y,z)
    }"#,
        &["--native", "--x64"],
        None,
        0,
    );
    assert_eq!(r["traps"], 2);
}

#[test]
fn promoted_temporaries_respect_aliases_calls_and_joins() {
    let src = r#"fn bump(x:&mut i32):i32{*x+=1;ret *x}
fn pair(x:i32,y:i32):i32{ret x*10+y}
fn main(){
    mut x=@::arg(0,0)
    val before=x
    val v=pair(x+1,bump(&mut x))
    val seen=(x>1 && bump(&mut x)>0) || x==0
    @::out(before,x,v,seen)
}"#;
    assert_eq!(report(src, &["--native", "--x64"], None, 0)["traps"], 0);
    let image = bfster::mir::executable::lower(&bfster::analyze(src).unwrap(), src).unwrap();
    let accesses = |s: String| s.matches("QWORD PTR [rbp-").count();
    assert!(accesses(image.emit_linux_x64(true).unwrap()) < accesses(image.linux_x64().unwrap()));
}
