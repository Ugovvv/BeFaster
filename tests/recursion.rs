use std::{fs, process::Command};
const MUTUAL: &str = "fn a(x:i32){if x==0{ret};b(x-1)}
fn b(x:i32){if x>0{a(x-1)}}
fn main(){for i in 0..4{a(@::arg(0,511))};@::out(7)}";
#[test]
fn only_cycle_members_use_the_counter() {
    let s = "fn a(){b()} fn b(){a();c()} fn c(){} fn main(){a()}";
    let p = bfster::analyze(s).unwrap();
    assert_eq!(p.recursive.len(), 2);
    let c = bfster::backend::generate(&p, s);
    assert_eq!(c.matches("++bf_depth").count(), 2);
    let simple = "fn main(){@::out(1)}";
    assert!(
        !bfster::backend::generate(&bfster::analyze(simple).unwrap(), simple).contains("bf_depth")
    );
}
#[test]
fn direct_and_mutual_recursion_share_limits_and_restore_depth() {
    let tmp = tempfile::tempdir().unwrap();
    fs::write(tmp.path().join("t.bfster"), MUTUAL).unwrap();
    for mode in [&["interpret"][..], &["run"], &["run", "--release"]] {
        for (n, code) in [("511", 0), ("512", 101)] {
            let output = Command::new(env!("CARGO_BIN_EXE_bfster"))
                .current_dir(tmp.path())
                .args(mode)
                .args(["t.bfster", "--", n])
                .output()
                .unwrap();
            assert_eq!(output.status.code(), Some(code), "{output:?}");
            if code == 0 {
                assert_eq!(output.stdout, b"7\n");
            } else {
                assert!(
                    String::from_utf8_lossy(&output.stderr).contains("linha 1: limite de recursão"),
                    "{output:?}"
                );
            }
        }
    }
}
