#[test]
fn grammar_matches_bootstrap() {
    let out = std::process::Command::new(env!("CARGO_BIN_EXE_bfster"))
        .args(["run", "compiler/grammar.bfster", "--release"])
        .output()
        .unwrap();
    assert!(
        out.status.success(),
        "{}",
        String::from_utf8_lossy(&out.stderr)
    );
    assert_eq!(
        String::from_utf8(out.stdout).unwrap().replace("\r\n", "\n"),
        include_str!("../compiler/generated.rs").replace("\r\n", "\n")
    );
}

#[test]
fn host_build_matches_trusted_snapshots() {
    macro_rules! snapshot {
        ($file:literal) => {
            assert_eq!(
                include_str!(concat!(env!("OUT_DIR"), "/", $file)),
                include_str!(concat!("../compiler/", $file)).replace("\r\n", "\n"),
                "atualize e revise {} com scripts/selfhost.sh",
                $file
            );
        };
    }
    snapshot!("generated.rs");
    snapshot!("policy.inc");
    snapshot!("core.seed.inc");
    snapshot!("bfup.seed.inc");
    assert_eq!(
        include_str!(concat!(env!("OUT_DIR"), "/stage1.c")),
        include_str!("../compiler/seed.c").replace("\r\n", "\n")
    );
}
