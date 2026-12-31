#![cfg(all(target_os = "linux", target_arch = "x86_64"))]
use std::{fs, process::Command};
fn compare(source: &str, args: &[&str]) {
    let tmp = tempfile::tempdir().unwrap();
    fs::write(tmp.path().join("p.bfster"), source).unwrap();
    let mut expected = None;
    for flags in [
        &["interpret"][..],
        &["run"],
        &["run", "--x64"],
        &["run", "--x64", "--release"],
    ] {
        let mut cmd = Command::new(env!("CARGO_BIN_EXE_bfster"));
        if flags.contains(&"--x64") {
            cmd.env("CC", "missing-cc");
        }
        let r = cmd
            .current_dir(tmp.path())
            .args(flags)
            .args(["p.bfster", "--"])
            .args(args)
            .output()
            .unwrap();
        assert!(
            matches!(r.status.code(), Some(0 | 101 | 120)),
            "{flags:?} {r:?}"
        );
        let observed = (r.status, r.stdout, r.stderr);
        assert_eq!(
            expected.get_or_insert_with(|| observed.clone()),
            &observed,
            "{flags:?} {source}"
        );
    }
}
#[test]
fn signed_arithmetic() {
    for e in [
        "x+1", "x-1", "x * -1", "x % -1", "x / -1", "x/0", "x%0", "-x", "x<=0", "x!=1",
    ] {
        compare(
            &format!("fn main(){{val x:i64=-9223372036854775808;@::out({e})}}"),
            &[],
        );
    }
}
#[test]
fn argument_boundaries_and_fallback() {
    for s in [
        "2147483647",
        "-2147483648",
        "2147483648",
        "-2147483649",
        " -09",
        "\t+007",
        "0",
        "+",
        "",
        "2 ",
        "1_2",
    ] {
        compare("fn main(){@::out(@::arg(0,5),@::arg(1,-3))}", &[s]);
    }
    compare("fn main(){@::out(@::arg(-1,0))}", &[]);
}
#[test]
fn blocks_calls_traps() {
    compare(
        "fn f(n:i32):i32{if n<2{ret 1};ret n*f(n-1)} fn main(){ret f(5)}",
        &[],
    );
    compare(include_str!("cases/depth.bfster"), &["512"]);
    compare(
        "fn main(){for i in 0..=8{if i%2==0{cont};@::out(i)};assert(false)}",
        &[],
    );
    compare(
        "fn main(){val n=@::arg(0,0);@::out(n==0 || 8/n>2);@::write(3);@::out(1/n)}",
        &[],
    );
}
#[test]
fn unicode_text_and_boolean_outputs() {
    compare(
        r#"fn test(a:str,b:str){@::out(a,b,a==b,a!=b,@::chars(a),@::bytes(b))} fn main(){test("á🙂","abc");test("","");@::write("a\n.ascii #","b")}"#,
        &[],
    );
}
#[test]
fn elf_no_loader_and_no_silent_fallback() {
    let tmp = tempfile::tempdir().unwrap();
    let p = tmp.path().join("p.bfster");
    let build = || {
        Command::new(env!("CARGO_BIN_EXE_bfster"))
            .current_dir(tmp.path())
            .env("CC", "missing")
            .args(["build", "p.bfster", "--x64", "-o", "app"])
            .output()
            .unwrap()
    };
    fs::write(&p, "fn main(){@::out(42)}").unwrap();
    assert!(build().status.success());
    let app = tmp.path().join("app");
    let headers = Command::new("readelf")
        .arg("-lW")
        .arg(&app)
        .output()
        .unwrap();
    assert!(headers.status.success());
    let headers = String::from_utf8(headers.stdout).unwrap();
    assert!(
        !headers.contains("INTERP") && !headers.contains("DYNAMIC") && !headers.contains("RWE")
    );
    let before = fs::read(&app).unwrap();
    fs::write(&p, "fn main(){@::out(2.5)}").unwrap();
    assert_eq!(build().status.code(), Some(2));
    assert_eq!(fs::read(&app).unwrap(), before);
}
#[test]
fn large_recursive_frames_stop_before_a_signal() {
    let tmp = tempfile::tempdir().unwrap();
    let mut src = "fn f(n:i32):i32{".to_string();
    for i in 0..640 {
        src.push_str(&format!("val local{i}=n;"));
    }
    src.push_str("if n==0{ret 1} ret f(n-1)} fn main(){@::out(f(500))}");
    fs::write(tmp.path().join("p.bfster"), src).unwrap();
    let r = Command::new(env!("CARGO_BIN_EXE_bfster"))
        .current_dir(tmp.path())
        .args(["run", "p.bfster", "--x64"])
        .output()
        .unwrap();
    assert_eq!(r.status.code(), Some(101), "{r:?}");
    assert!(
        String::from_utf8(r.stderr)
            .unwrap()
            .contains("limite de pilha x64")
    );
}
