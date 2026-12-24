use std::{env, fs, path::PathBuf, process::Command};

#[path = "compiler/host.rs"]
mod host;

fn main() {
    println!("cargo:rerun-if-changed=src/gc.h");
    println!("cargo:rerun-if-changed=src/runtime.h");
    let dir = PathBuf::from(env::var_os("OUT_DIR").unwrap());
    let target = env::var("TARGET").unwrap();
    let cc = if target == "x86_64-pc-windows-gnu" && target != env::var("HOST").unwrap() {
        "x86_64-w64-mingw32-gcc"
    } else {
        "cc"
    };
    // Export just the runtime entry points. Keep the standalone header for
    // --emit-c, tracing, stats and sanitizer instrumentation.
    let gc = fs::read_to_string("src/gc.h").unwrap();
    let api = gc.split_once("// GC implementation").unwrap().0;
    println!("cargo:rerun-if-changed=compiler/core.inc");
    println!("cargo:rerun-if-changed=compiler/bfup.inc");
    host::bootstrap(&dir);
    let rt = fs::read_to_string("src/runtime.h").unwrap();
    println!("cargo:rerun-if-changed=src/matrix.h");
    let matrix = fs::read_to_string("src/matrix.h")
        .unwrap()
        .replace("static void bf_matmul", "void bf_matmul");
    println!("cargo:rerun-if-changed=src/words.h");
    let words = fs::read_to_string("src/words.h")
        .unwrap()
        .replace("static int32_t bf_text_words(", "int32_t bf_text_words(");
    fs::write(
        dir.join("matrix.c"),
        rt.clone() + &fs::read_to_string("src/text.h").unwrap() + &matrix + &words,
    )
    .unwrap();
    let mut matrix_cc = Command::new(cc);
    matrix_cc.current_dir(&dir).args([
        "-std=c11",
        "-O3",
        "-ffp-contract=off",
        "-c",
        "matrix.c",
        "-o",
        "matrix.o",
    ]);
    if target.contains("linux") {
        matrix_cc.arg("-fPIC");
    }
    assert!(matrix_cc.status().unwrap().success());
    let unit = rt.clone() + &fs::read_to_string(dir.join("policy.inc")).unwrap() + &gc;
    let reference = env::var_os("CARGO_FEATURE_REFERENCE_CORE").is_some();
    let module = |name: &str| {
        let path = if reference {
            PathBuf::from(format!("compiler/{name}.inc"))
        } else {
            dir.join(format!("{name}.seed.inc"))
        };
        fs::read_to_string(path).unwrap()
    };
    let primitives = r#"
#define seed_count(a) ((a).len)
#define seed_at(a,i) (((int32_t *)(a).data)[checked_index((i),(a).len,__LINE__)])
"#;
    let core = rt + primitives + &module("core") + &module("bfup");
    fs::write(dir.join("core.c"), core).unwrap();
    let mut compile = Command::new(cc);
    if !reference {
        compile.arg("-ftrapv");
    }
    compile
        .current_dir(&dir)
        .args(["-std=c11", "-O3", "-c", "core.c", "-o", "core.o"]);
    if target.contains("linux") {
        compile.arg("-fPIC");
    }
    assert!(compile.status().unwrap().success());
    let ar = if cc.ends_with("-gcc") {
        "x86_64-w64-mingw32-ar"
    } else {
        "ar"
    };
    assert!(
        Command::new(ar)
            .current_dir(&dir)
            .args(["rcs", "libbfcore.a", "core.o"])
            .status()
            .unwrap()
            .success()
    );
    println!("cargo:rustc-link-search=native={}", dir.display());
    println!("cargo:rustc-link-lib=static=bfcore");
    fs::write(dir.join("gc_api.h"), api).unwrap();
    fs::write(dir.join("gc.c"), unit).unwrap();
    let mut cmd = Command::new(cc);
    cmd.current_dir(dir).args([
        "-std=c11",
        "-O3",
        "-ffunction-sections",
        "-fdata-sections",
        "-c",
        "gc.c",
        "-o",
        "gc.o",
    ]);
    if target.contains("linux") {
        cmd.arg("-fPIC");
    }
    assert!(cmd.status().expect("compilador C do alvo").success());
}
