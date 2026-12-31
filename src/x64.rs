use super::{Options, Result};
use bfster::{
    hir::Program,
    mir::executable::{LowerError, lower},
    profile::Trace,
};
use std::{
    fs,
    io::Write,
    path::Path,
    process::{Command, Stdio},
};

pub fn build(
    p: &Program,
    src: &str,
    output: &Path,
    opts: &Options,
    trace: &mut Trace,
) -> Result<u8> {
    trace.enter("executable_mir");
    let image = match lower(p, src) {
        Ok(img) => img,
        Err(LowerError::Unsupported(msg)) => {
            eprintln!("x64 indisponível: {msg}");
            return Ok(2);
        }
        Err(LowerError::Invalid(msg)) => return Err(msg.into()),
    };
    trace.enter("assembly");
    let code = match image.emit_linux_x64(opts.release) {
        Ok(code) => code,
        Err(e) => {
            eprintln!("x64 indisponível: {e}");
            return Ok(2);
        }
    };
    trace.count("assembly_bytes", code.len());
    if opts.assembly {
        print!("{code}");
        return Ok(0);
    }
    let run = output.as_os_str().is_empty();
    let tmp = if run {
        tempfile::tempdir()?
    } else {
        if output.extension().is_some_and(|s| s == "bfster") || output.is_dir() {
            return Err("destino inválido para binário".into());
        }
        let parent = output
            .parent()
            .filter(|p| !p.as_os_str().is_empty())
            .unwrap_or(Path::new("."));
        fs::create_dir_all(parent)?;
        tempfile::tempdir_in(parent)?
    };
    let obj = tmp.path().join("code.o");
    let bin = tmp.path().join("app");
    assemble(&code, &obj, &bin, trace)?;
    if run {
        return Ok(Command::new(bin)
            .args(&opts.args)
            .status()?
            .code()
            .ok_or("programa interrompido por sinal")? as u8);
    }
    trace.enter("publish");
    fs::rename(bin, output)?;
    println!("{}", output.display());
    Ok(0)
}

pub(super) fn assemble(code: &str, obj: &Path, bin: &Path, trace: &mut Trace) -> Result<()> {
    trace.enter("assemble");
    let mut assembler = Command::new("as")
        .args(["--64", "-o"])
        .arg(obj)
        .arg("-")
        .stdin(Stdio::piped())
        .spawn()?;
    let write = assembler.stdin.take().unwrap().write_all(code.as_bytes());
    if !assembler.wait()?.success() {
        return Err("falha de montagem x64".into());
    }
    write?;
    trace.enter("link");
    if !Command::new("ld")
        .args(["-m", "elf_x86_64", "-static", "-z", "noexecstack", "-o"])
        .arg(bin)
        .arg(obj)
        .status()?
        .success()
    {
        return Err("link x64 falhou".into());
    }
    Ok(())
}
