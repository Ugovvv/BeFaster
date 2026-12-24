//! Build-time host tools. Only these executables run during a cross build.
//! The target C compiler never produces a program that we run here.
use std::{
    env, fs,
    path::{Path, PathBuf},
    process::Command,
};

fn host_tool(dir: &Path, name: &str, input: &Path) -> PathBuf {
    let dest = dir.join(format!("{name}{}", env::consts::EXE_SUFFIX));
    let cc =
        env::var_os("HOST_CC").unwrap_or_else(|| if cfg!(windows) { "gcc" } else { "cc" }.into());
    let status = Command::new(cc)
        .args(["-std=gnu11", "-O1", "-ftrapv", "-Icompiler"])
        .arg(input)
        .arg("-o")
        .arg(&dest)
        .status()
        .expect("compilador C do host");
    assert!(status.success(), "falha ao compilar {}", input.display());
    dest
}

fn generate(tool: &Path, args: &[&str]) -> String {
    let output = Command::new(tool)
        .args(args)
        .output()
        .expect("executar bootstrap");
    assert!(
        output.status.success(),
        "{} {args:?}: {}",
        tool.display(),
        String::from_utf8_lossy(&output.stderr)
    );
    let text = String::from_utf8(output.stdout).expect("UTF-8 no bootstrap");
    assert!(!text.is_empty(), "bootstrap sem saída: {args:?}");
    text.replace("\r\n", "\n")
}

pub fn bootstrap(dir: &Path) {
    println!("cargo:rerun-if-env-changed=HOST_CC");
    for path in [
        "compiler/seed.c",
        "compiler/seed.h",
        "compiler/seed.bfster",
        "compiler/grammar.bfster",
        "compiler/core.bfster",
        "compiler/bfup.bfster",
        "compiler/policy.bfster",
        "src/text.h",
    ] {
        println!("cargo:rerun-if-changed={path}");
    }
    let stage0 = host_tool(dir, "stage0", Path::new("compiler/seed.c"));
    let source = ["compiler/seed.bfster"];
    let c = generate(&stage0, &source);
    fs::write(dir.join("stage1.c"), &c).unwrap();
    let seed = host_tool(dir, "bfseed", &dir.join("stage1.c"));
    assert!(
        generate(&seed, &source) == c,
        "o seed não atingiu ponto fixo"
    );
    for name in ["core", "bfup"] {
        let input = format!("compiler/{name}.bfster");
        let layout = generate(&seed, &[&input, "layout"]);
        let path = dir.join(format!("{name}.explicit"));
        fs::write(&path, layout).unwrap();
        let native = generate(&seed, &[path.to_str().expect("OUT_DIR UTF-8"), "library"]);
        fs::write(dir.join(format!("{name}.seed.inc")), native).unwrap();
    }
    fs::write(
        dir.join("policy.inc"),
        generate(&seed, &["compiler/policy.bfster", "policy"]),
    )
    .unwrap();
    fs::write(
        dir.join("grammar.c"),
        generate(&seed, &["compiler/grammar.bfster"]),
    )
    .unwrap();
    let grammar = host_tool(dir, "grammar", &dir.join("grammar.c"));
    fs::write(dir.join("generated.rs"), generate(&grammar, &[])).unwrap();
}
