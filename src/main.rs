mod bench;
mod incremental;
mod selection;
#[cfg(target_os = "linux")]
mod units;
mod validate;
mod validate_native;
mod x64;
use bfster::{analyze_traced, backend, diagnostic, fold};
use std::{
    env, fs,
    io::Write,
    path::{Path, PathBuf},
    process::{Command, ExitCode, Stdio},
};
type Result<T> = std::result::Result<T, Box<dyn std::error::Error>>;
const HELP: &str = "bfster — BeFaster
  bfster pkg add NOME ARQUIVO.bfster | remove NOME | list | verify | vendor DIR
  bfster doc ARQUIVO.bfster
  bfster new DIRETÓRIO
  bfster deps [ARQUIVO.bfster]
  bfster mir | mir-exec | expand [ARQUIVO.bfster]
  bfster std [MÓDULO]
  --no-gc em check, build, run, test ou bench proíbe recursos do GC
  --cache em Linux reutiliza análise por função em check, build, run, interpret, validate, mir e deps
  bfster check [ARQUIVO.bfster] [--cache] [--no-files] [--json] [--timings]
  bfster build [ARQUIVO.bfster] [-o BINÁRIO] [--release] [--emit-c | --incremental | --units [--batch N] [--jobs N] | --x64 | --emit-asm] [--timings]
  bfster smt [ARQUIVO.bfster] [--function NOME] [--range MIN MAX] [--returns MIN MAX]
  bfster validate [ARQUIVO.bfster] [--range INÍCIO FIM] [--steps N] [--native] [--x64]
  bfster interpret [ARQUIVO.bfster] [--stats] [--steps N] [-- ARG...]
  bfster run [ARQUIVO.bfster] [--release] [--x64] [--stats] [-- ARG...]
  bfster bench [ARQUIVO.bfster] [--runs N] [--goal-ms MS] [--expect LINHA] [--json] [-- ARG...]
  bfster fmt [ARQUIVO.bfster] [--check]
  bfster test [DIRETÓRIO|ARQUIVO.bfster] [--release] [--affected | --audit-selection]
  bfster doctor | version | lsp
Entrada padrão do projeto: src/main.bfster
Saída padrão em .bfster/ por perfil e origem. Use -o para escolher o destino.";
const START: &str = "fn main():\n    @::out(\"Olá, BeFaster!\")\n";
fn main() -> ExitCode {
    match cli() {
        Ok(code) => ExitCode::from(code),
        Err(e) => {
            eprintln!("{e}");
            ExitCode::FAILURE
        }
    }
}
fn cc() -> Command {
    Command::new(env::var_os("CC").unwrap_or_else(|| {
        if cfg!(windows) {
            "gcc".into()
        } else {
            "cc".into()
        }
    }))
}
#[derive(Default)]
struct Options {
    release: bool,
    emit: bool,
    stats: bool,
    steps: Option<u64>,
    no_gc: bool,
    incremental: bool,
    selection: Option<selection::Mode>,
    function: Option<String>,
    returns: Option<(i32, i32)>,
    range: Option<(i32, i32)>,
    no_files: bool,
    json: bool,
    timings: bool,
    units: bool,
    batch: Option<usize>,
    jobs: Option<usize>,
    cache: bool,
    native: bool,
    x64: bool,
    assembly: bool,
    verify: bool,
    args: Vec<String>,
    bench: bench::Options,
}
fn cli() -> Result<u8> {
    let mut args = env::args().skip(1);
    let action = args.next().unwrap_or_default();
    let cmd = action.as_str();
    if cmd == "pkg" {
        return bfster::packages::command(&args.collect::<Vec<_>>());
    }
    let mut options = Options {
        release: cmd == "bench",
        ..Default::default()
    };
    let mut input = None;

    let mut output = None;
    while let Some(a) = args.next() {
        match a.as_str() {
            "--steps" if matches!(cmd, "interpret" | "validate") => {
                let steps = args.next().ok_or("faltou limite")?.parse()?;
                if !(1..=1_000_000_000).contains(&steps) {
                    return Err("use de 1 a 1000000000 passos".into());
                }
                options.steps = Some(steps);
            }
            "--runs" if cmd == "bench" => {
                options.bench.runs = Some(args.next().ok_or("faltou quantidade")?.parse()?)
            }
            "--goal-ms" if cmd == "bench" => {
                options.bench.goal = Some(args.next().ok_or("faltou meta")?.parse()?)
            }
            "--expect" if cmd == "bench" => {
                options.bench.expect = Some(args.next().ok_or("faltou saída esperada")?)
            }
            "--function" if cmd == "smt" => {
                options.function = Some(args.next().ok_or("faltou nome")?)
            }
            "--range" | "--returns" if cmd == "smt" || (cmd == "validate" && a == "--range") => {
                let lo = args.next().ok_or("faltou início")?.parse()?;
                let hi = args.next().ok_or("faltou fim")?.parse()?;
                if a == "--range" {
                    options.range = Some((lo, hi));
                } else {
                    options.returns = Some((lo, hi));
                }
            }
            "--cache"
                if matches!(
                    cmd,
                    "check" | "build" | "run" | "interpret" | "validate" | "mir" | "deps"
                ) =>
            {
                options.cache = true
            }
            "--no-files" if cmd == "check" => options.no_files = true,
            "--json" if cmd == "check" => options.json = true,
            "--timings" if matches!(cmd, "build" | "check" | "interpret") => options.timings = true,
            "--json" if cmd == "bench" => options.bench.json = true,
            "--" if matches!(cmd, "run" | "interpret" | "bench") => {
                options.args.extend(args);
                break;
            }
            "--release" if matches!(cmd, "run" | "build" | "test") => options.release = true,
            flag @ ("--affected" | "--audit-selection")
                if cmd == "test" && options.selection.is_none() =>
            {
                options.selection = Some(if flag == "--affected" {
                    selection::Mode::Affected
                } else {
                    selection::Mode::Audit
                });
            }
            "--native" if cmd == "validate" => options.native = true,
            "--x64" if matches!(cmd, "build" | "run" | "validate") => options.x64 = true,
            "--emit-asm" if cmd == "build" => {
                options.x64 = true;
                options.assembly = true;
            }
            flag @ ("--batch" | "--jobs") if cmd == "build" => {
                let n = args.next().ok_or("faltou tamanho")?.parse::<usize>()?;
                let max = if flag == "--batch" { 128 } else { 16 };
                if !(1..=max).contains(&n) {
                    return Err(format!("{flag} exige 1..={max}").into());
                }
                if flag == "--batch" {
                    options.batch = Some(n);
                } else {
                    options.jobs = Some(n);
                }
            }
            "--units" if cmd == "build" => options.units = true,
            "--incremental" if cmd == "build" => options.incremental = true,
            "--no-gc" if matches!(cmd, "check" | "build" | "test" | "run" | "bench") => {
                options.no_gc = true
            }
            "--stats" if matches!(cmd, "run" | "interpret") => options.stats = true,
            "--emit-c" if cmd == "build" => options.emit = true,
            "--check" if cmd == "fmt" => options.verify = true,
            "-o" if cmd == "build" && output.is_none() => {
                output = Some(PathBuf::from(args.next().ok_or("faltou destino de -o")?))
            }
            s if !s.starts_with('-')
                && input.is_none()
                && matches!(
                    cmd,
                    "std"
                        | "doc"
                        | "expand"
                        | "run"
                        | "build"
                        | "check"
                        | "interpret"
                        | "smt"
                        | "validate"
                        | "deps"
                        | "mir-exec"
                        | "mir"
                        | "bench"
                        | "new"
                        | "test"
                        | "fmt"
                ) =>
            {
                input = Some(PathBuf::from(s))
            }
            _ => return Err(format!("argumento inválido: {a}\n{HELP}").into()),
        }
    }
    match cmd {
        "help" | "--help" | "-h" | "" => println!("{HELP}"),
        "version" | "--version" | "-V" => println!("bfster {}", env!("CARGO_PKG_VERSION")),
        "doc" => {
            let file = input.ok_or("informe o arquivo para documentar")?;
            let source = fs::read_to_string(&file)?;
            let signatures = bfster::native::signatures(&source)
                .map_err(|e| diagnostic(&file.to_string_lossy(), &source, &e))?;
            println!("# {}\n", file.file_name().unwrap().to_string_lossy());
            for sig in signatures {
                println!("```bfster\n{sig}\n```\n");
            }
        }
        "std" => {
            let modules = bfster::parser::STD;
            if let Some(name) = input {
                let (_, src) = modules
                    .iter()
                    .find(|(module, _)| Path::new(module) == name)
                    .ok_or("módulo desconhecido")?;
                print!("{src}")
            } else {
                for (module, _) in modules {
                    println!("use std::{module}")
                }
            }
        }
        "doctor" => {
            println!("{}-{}", env::consts::OS, env::consts::ARCH);
            let version = cc().arg("--version").output()?;
            if !version.status.success() {
                return Err("backend indisponível".into());
            }
            println!(
                "{}",
                String::from_utf8_lossy(&version.stdout)
                    .lines()
                    .next()
                    .unwrap_or_default()
            );
            let dir = tempfile::tempdir()?;
            let file = dir.path().join("doctor.bfster");
            fs::write(&file, "fn main() { assert(6 * 7 == 42) }")?;
            return process("run", &file, None, &options);
        }
        "lsp" => bfster::lsp::serve()?,
        "new" => {
            let dir = input.ok_or("informe um diretório novo")?;
            fs::create_dir(&dir)?;
            fs::create_dir(dir.join("src"))?;
            fs::create_dir(dir.join("tests"))?;
            fs::write(dir.join("src/main.bfster"), START)?;
            fs::write(
                dir.join("tests/basic.bfster"),
                "fn main():\n    assert(2 + 2 == 4)\n",
            )?;
            fs::write(dir.join(".gitignore"), ".bfster/\n")?;
            println!("Criado {}", dir.display());
        }
        "test" => {
            let dir = input.unwrap_or_else(|| "tests".into());
            let mut paths = if dir.is_dir() {
                fs::read_dir(&dir)?
                    .map(|x| x.map(|v| v.path()))
                    .collect::<std::io::Result<Vec<_>>>()?
            } else {
                vec![dir]
            };
            paths.retain(|p| p.extension().is_some_and(|e| e == "bfster"));
            paths.sort();
            if paths.is_empty() {
                return Err("nenhum teste .bfster".into());
            }
            let plan = options
                .selection
                .map(|mode| selection::Plan::new(&paths, &options, mode))
                .transpose()?;
            let mut failures = 0;
            let mut skipped = 0;
            for path in &paths {
                let unchanged = plan.as_ref().is_some_and(|plan| plan.unchanged(path));
                if unchanged && options.selection == Some(selection::Mode::Affected) {
                    skipped += 1;
                    continue;
                }
                match process("run", path, None, &options) {
                    Ok(0) => println!("ok {}", path.display()),
                    result => {
                        failures += 1;
                        if unchanged {
                            eprintln!("divergência da seleção: falha somente na suíte completa");
                        }
                        eprintln!(
                            "falhou {}: {}",
                            path.display(),
                            match result {
                                Ok(n) => format!("saída {n}"),
                                Err(e) => e.to_string(),
                            }
                        )
                    }
                }
            }
            if let Some(plan) = plan {
                println!(
                    "{} executado(s), {skipped} pulado(s), {failures} falha(s)",
                    paths.len() - skipped
                );
                if failures == 0 {
                    plan.save(&paths, &options)?;
                }
            } else {
                println!("{} teste(s), {failures} falha(s)", paths.len());
            }
            return Ok(u8::from(failures > 0));
        }
        "expand" | "bench" | "interpret" | "smt" | "validate" | "deps" | "mir-exec" | "mir"
        | "check" | "build" | "run" | "fmt" => {
            return process(
                cmd,
                &input.unwrap_or_else(|| "src/main.bfster".into()),
                output,
                &options,
            );
        }
        _ => return Err(format!("comando desconhecido: {cmd}\n{HELP}").into()),
    }
    Ok(0)
}
fn default_destination(file: &Path, release: bool) -> Result<PathBuf> {
    use sha2::{Digest, Sha256};
    // Hash the parent, never append untrusted absolute paths or ".." to .bfster.
    let parent = file
        .parent()
        .filter(|p| !p.as_os_str().is_empty())
        .unwrap_or(Path::new("."))
        .canonicalize()?;
    let root = Path::new(".").canonicalize()?;
    let mut name = file
        .file_stem()
        .ok_or("nome de entrada inválido")?
        .to_owned();
    let project_entry = parent == root.join("src") && name == "main";
    let mut dir = PathBuf::from(".bfster");
    if !project_entry && (parent != root || name.eq_ignore_ascii_case("main")) {
        let id = Sha256::digest(parent.as_os_str().as_encoded_bytes());
        dir = dir.join("sources").join(format!("{id:x}"));
    }
    name.push(env::consts::EXE_SUFFIX);
    Ok(dir
        .join(if release { "release" } else { "debug" })
        .join(name))
}

fn process(cmd: &str, file: &Path, output: Option<PathBuf>, options: &Options) -> Result<u8> {
    let mut trace = bfster::profile::Trace::new(options.timings);
    let Options {
        release,
        emit,
        verify,
        ..
    } = *options;
    if !file.extension().is_some_and(|s| s == "bfster") {
        return Err("esperava arquivo .bfster".into());
    }
    let src = fs::read_to_string(file).map_err(|e| format!("{}: {e}", file.display()))?;
    let err = |e| diagnostic(&file.to_string_lossy(), &src, &e);
    if cmd == "fmt" {
        let formatted = bfster::format(&src).map_err(err)?;
        if formatted != src {
            if verify {
                return Err(format!("{} precisa de formatação", file.display()).into());
            }
            bfster::replace(file, Some(src.as_bytes()), formatted.as_bytes())?;
        }
        return Ok(0);
    }
    if options.x64
        && (options.incremental
            || options.units
            || emit
            || options.stats
            || (options.assembly && output.is_some())
            || (!options.assembly && !cfg!(all(target_arch = "x86_64", target_os = "linux"))))
    {
        return Err(
            "use --x64 em Linux x86-64 sem --incremental, --units, --emit-c ou --stats, ou --emit-asm sem -o".into(),
        );
    }
    if !options.units && (options.batch.is_some() || options.jobs.is_some()) {
        return Err("--batch e --jobs requerem --units".into());
    }
    if options.units && (options.incremental || emit || !release || !cfg!(target_os = "linux")) {
        return Err("--units requer Linux e build --release sem --incremental ou --emit-c".into());
    }
    if options.incremental && (emit || output.is_some()) {
        return Err("use --incremental com a saída padrão, sem --emit-c e sem -o".into());
    }
    let path = if let Some(dest) = &output {
        dest.clone()
    } else if cmd == "build" && !emit {
        default_destination(file, release)?
    } else {
        PathBuf::new()
    };
    trace.enter("source_cache");
    let source_key = if cfg!(target_os = "linux") && options.incremental {
        incremental::source_key(file, &src)
    } else {
        None
    };
    let early = if let Some(key) = &source_key {
        let opts = ["frontend", if options.no_gc { "no-gc" } else { "gc" }];
        let entry = incremental::Snapshot::new(&path, key, release, &opts)?;
        if entry.matches(&path) {
            trace.count("source_hit", 1);
            eprintln!("sem alterações, build reutilizado");
            println!("{}", path.display());
            return Ok(0);
        }
        Some(entry)
    } else {
        None
    };
    if options.cache {
        if !cfg!(target_os = "linux") {
            return Err("--cache requer Linux".into());
        }
        trace.cache_analysis(file);
    }
    let checked = if cmd == "check" && options.cache && !options.no_files {
        bfster::check_report(&src, file.parent(), &mut trace).and_then(|report| {
            if options.no_gc
                && let Some(site) = report.gc_site
            {
                trace.enter("policy");
                return Err(bfster::lexer::Token::new(site, " ")
                    .err("--no-gc proíbe operações e tipos gerenciados"));
            }
            Ok((report.functions, report.reachable, None))
        })
    } else {
        analyze_traced(&src, file.parent(), &mut trace).and_then(|program| {
            if options.no_gc
                && let Some(site) = program.gc_site
            {
                trace.enter("policy");
                return Err(bfster::lexer::Token::new(site, " ")
                    .err("--no-gc proíbe operações e tipos gerenciados"));
            }
            if options.no_files {
                let report = bfster::mir::dependencies(&program);
                if let Some(route) = report["file_access"][0].as_object() {
                    trace.enter("policy");
                    let token = &program
                        .functions
                        .iter()
                        .find(|f| f.name.text == "main")
                        .unwrap()
                        .name;
                    let path = route["path"]
                        .as_array()
                        .unwrap()
                        .iter()
                        .filter_map(|s| s.as_str())
                        .collect::<Vec<_>>()
                        .join(" → ");
                    return Err(
                        token.err(format!("--no-files: {path} usa {}", route["primitives"]))
                    );
                }
            }
            Ok((
                program.functions.len(),
                program.reachable.len(),
                Some(program),
            ))
        })
    };
    if options.json {
        let response = match &checked {
            Ok(p) => {
                serde_json::json!({"ok":true,"functions":p.0,"reachable":p.1})
            }
            Err(e) => {
                let start = src.floor_char_boundary(e.pos.min(src.len()));
                let end = src.ceil_char_boundary(start.saturating_add(e.len).min(src.len()));
                let (line, column) = bfster::line_col(&src, start);
                let utf16 = src[..start]
                    .rsplit('\n')
                    .next()
                    .unwrap()
                    .encode_utf16()
                    .count();
                serde_json::json!({"ok":false,"phase":trace.phase,"message":e.msg,"start_byte":start,"end_byte":end,"line":line,"column":column,"utf16_column":utf16})
            }
        };
        println!(
            "{}",
            serde_json::json!({"schema":"bfster.check.v1","file":file,"result":response})
        );
        return Ok(u8::from(checked.is_err()));
    }
    let (_, _, program) = checked.map_err(err)?;
    if cmd == "check" {
        println!("ok {}", file.display());
        return Ok(0);
    }
    let mut program = program.ok_or("análise incompleta")?;
    if cmd == "deps" {
        println!("{}", bfster::mir::dependencies(&program));
        return Ok(0);
    }
    if cmd == "expand" {
        print!("{}", bfster::expand::listing(&src).map_err(err)?);
        return Ok(0);
    }
    if matches!(cmd, "interpret" | "smt" | "validate" | "mir-exec") {
        use bfster::mir::executable::{Failure, LowerError, lower};
        trace.enter("executable_mir");
        let image = match lower(&program, &src) {
            Ok(image) => image,
            Err(LowerError::Invalid(e)) => return Err(e.into()),
            Err(LowerError::Unsupported(e)) => {
                eprintln!("MIR não executável: {e}");
                return Ok(2);
            }
        };
        if cmd == "validate" {
            return validate::run(&image, &mut program, &src, options);
        }
        if cmd == "smt" {
            let root = if let Some(name) = &options.function {
                let mut ids = program
                    .functions
                    .iter()
                    .filter(|f| &f.name.text == name)
                    .map(|f| f.name.pos);
                let id = ids.next().ok_or("função desconhecida")?;
                if ids.next().is_some() {
                    return Err("função ambígua".into());
                }
                Some(id)
            } else {
                None
            };
            match image.contract_query(root, options.range, options.returns) {
                Ok(query) => {
                    print!("{query}");
                    return Ok(0);
                }
                Err(reason) => {
                    eprintln!("SMT indisponível: {reason}");
                    return Ok(2);
                }
            }
        }
        if cmd == "mir-exec" {
            println!("{image:#?}");
            return Ok(0);
        }
        trace.enter("interpret");
        return match image.run(
            &options.args,
            &mut std::io::stdout().lock(),
            options.steps.unwrap_or(1_000_000),
        ) {
            Ok(report) => {
                if options.stats {
                    eprintln!(
                        r#"{{"engine":"mir","steps":{},"allocations":{},"drops":{},"live_bytes":{},"collections":{},"reclaimed":{}}}"#,
                        report.steps,
                        report.allocations,
                        report.drops,
                        report.live_bytes,
                        report.collections,
                        report.reclaimed
                    );
                }
                Ok(report.status)
            }
            Err(Failure::Trap(line, msg)) => {
                eprintln!("BeFaster: linha {line}: {msg}");
                Ok(101)
            }
            Err(Failure::Limit(what)) => {
                eprintln!("MIR: limite de {what}");
                Ok(3)
            }
            Err(Failure::Invalid(e)) => Err(format!("MIR inválido: {e}").into()),
            Err(Failure::Io(e)) => Err(e.into()),
        };
    }
    if cmd == "mir" {
        print!("{}", bfster::mir::dump(&program).map_err(err)?);
        return Ok(0);
    }
    trace.enter("fold");
    if release {
        for f in &mut program.functions {
            fold::optimize(&mut f.body)
        }
    }
    if options.x64 {
        return x64::build(&program, &src, &path, options, &mut trace);
    }
    trace.enter("emit");
    #[cfg(target_os = "linux")]
    if options.units {
        if let Some(parts) = backend::units(&program, &src) {
            if path.extension().is_some_and(|s| s == "bfster") || path.is_dir() {
                return Err("destino inválido para binário".into());
            }
            units::build(
                parts,
                &path,
                &mut trace,
                options.batch.unwrap_or(1),
                options.jobs.unwrap_or(1),
            )?;
            println!("{}", path.display());
            return Ok(0);
        }
        trace.count("units_fallback", 1);
        eprintln!("--units: programa fora do subconjunto, compilação completa");
    }
    let c = backend::emit(&program, &src, release);
    if emit {
        if output.is_some() {
            return Err("use --emit-c sem -o".into());
        }
        print!("{c}");
        return Ok(0);
    }
    let shared_matrix = release
        && !options.stats
        && (c.contains(include_str!("matrix.h")) || c.contains(include_str!("words.h")));
    let c = if shared_matrix {
        c.replacen(
            include_str!("matrix.h"),
            "void bf_matmul(Array,Array,Array,int,int,int,int);\nvoid bf_matmul_f64(Array,Array,Array,int,int,int,int);\n",
            1,
        ).replacen(include_str!("words.h"),"int32_t bf_text_words(const char*,int);\n",1)
    } else {
        c
    };
    let shared_gc = release && !options.stats && c.contains(include_str!("gc.h"));
    let c = if shared_gc {
        c.replacen(
            include_str!("gc.h"),
            include_str!(concat!(env!("OUT_DIR"), "/gc_api.h")),
            1,
        )
    } else {
        c
    };
    if cmd == "build" && (path.extension().is_some_and(|s| s == "bfster") || path.is_dir()) {
        return Err("destino inválido para binário".into());
    }
    let parent = path
        .parent()
        .filter(|p| !p.as_os_str().is_empty())
        .unwrap_or(Path::new("."));
    if cmd == "build" {
        fs::create_dir_all(parent)?;
    }
    let mut flags = vec!["-pipe", "-std=c11", "-ffp-contract=off", "-x", "c"];
    flags.extend(if release {
        ["-O3", "-DNDEBUG"]
    } else {
        ["-O0", "-g"]
    });
    if options.stats {
        flags.push("-DBF_STATS")
    }
    if c.contains("#include <pthread.h>") {
        flags.push("-pthread")
    }
    // A source miss may still emit identical C (e.g. an unused helper).
    trace.enter("native_cache");
    let snapshot = if options.incremental {
        let entry = incremental::Snapshot::new(&path, &c, release, &flags)?;
        if entry.matches(&path) {
            if let Some(source) = early
                && incremental::source_key(file, &src) == source_key
            {
                source.save(&path)?;
            }
            trace.count("native_hit", 1);
            eprintln!("sem alterações, build reutilizado");
            println!("{}", path.display());
            return Ok(0);
        }
        Some(entry)
    } else {
        None
    };
    let tmp = if cmd == "build" {
        tempfile::tempdir_in(parent)?
    } else {
        tempfile::tempdir()?
    };
    let bin = tmp
        .path()
        .join(format!("program{}", env::consts::EXE_SUFFIX));
    let obj = tmp.path().join("gc.o");
    if shared_gc {
        fs::write(&obj, include_bytes!(concat!(env!("OUT_DIR"), "/gc.o")))?;
    }
    let matrix_obj = tmp.path().join("matrix.o");
    if shared_matrix {
        fs::write(
            &matrix_obj,
            include_bytes!(concat!(env!("OUT_DIR"), "/matrix.o")),
        )?;
    }
    trace.enter("cc_link");
    let mut child = cc()
        .args(flags)
        .args(["-", "-o"])
        .arg(&bin)
        .args(if shared_gc && !cfg!(target_os = "macos") {
            vec!["-x", "none", "-Wl,--gc-sections"]
        } else if shared_gc || shared_matrix {
            vec!["-x", "none"]
        } else {
            vec![]
        })
        .args(shared_gc.then_some(&obj))
        .args(shared_matrix.then_some(&matrix_obj))
        .stdin(Stdio::piped())
        .spawn()
        .map_err(|e| format!("falha ao iniciar backend C (CC): {e}"))?;
    let written = child.stdin.take().unwrap().write_all(c.as_bytes());
    if !child.wait()?.success() {
        return Err("backend C falhou".into());
    }
    written?;
    trace.enter("publish");
    if cmd == "bench" {
        return bench::run(&bin, file, &options.args, &options.bench);
    }
    if cmd == "run" {
        let status = Command::new(&bin).args(&options.args).status()?;
        return Ok(status.code().ok_or("programa interrompido por sinal")? as u8);
    }
    if let Some(entry) = snapshot {
        entry.save(&bin)?;
    }
    if let Some(source) = early
        && incremental::source_key(file, &src) == source_key
    {
        source.save(&bin)?;
    }
    fs::rename(bin, &path)?;
    println!("{}", path.display());
    Ok(0)
}
