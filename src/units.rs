//! Linux-only, opt-in local cache. Preprocess the common header once, then
//! compile one translation unit per function and always link fresh.
use super::{Result, cc, incremental::Snapshot};
use bfster::{backend::Units, profile::Trace};
use sha2::{Digest, Sha256};
use std::{
    env, fs,
    io::Write,
    os::unix::fs::{DirBuilderExt, MetadataExt},
    path::{Path, PathBuf},
    process::Stdio,
};

const FLAGS: &[&str] = &["-O3", "-ffp-contract=off", "-std=c11", "-DNDEBUG", "-pipe"];
const MARK: &str = "#pragma bfster_unit_v1";

fn directory() -> Result<PathBuf> {
    let base = env::var_os("XDG_CACHE_HOME")
        .map(PathBuf::from)
        .filter(|p| p.is_absolute())
        .or_else(|| {
            env::var_os("HOME")
                .map(|p| PathBuf::from(p).join(".cache"))
                .filter(|p| p.is_absolute())
        })
        .ok_or("diretório de cache ausente")?;
    let root = base.join("bfster-objects-v1");
    fs::DirBuilder::new()
        .recursive(true)
        .mode(0o700)
        .create(&root)?;
    let meta = root.symlink_metadata()?;
    if !meta.is_dir() || meta.uid() != fs::metadata("/proc/self")?.uid() || meta.mode() & 0o077 != 0
    {
        return Err("cache de objetos requer pasta privada do usuário (0700)".into());
    }
    Ok(root)
}

fn load(file: &Path, key: &str) -> Option<Vec<u8>> {
    let bytes = fs::read(file).ok()?;
    let (tag, object) = bytes.split_at_checked(32)?;
    let expected = Sha256::new()
        .chain_update(key)
        .chain_update(object)
        .finalize();
    if object.is_empty() || &expected[..] != tag {
        return None;
    }
    Some(object.to_vec())
}

pub fn build(units: Units, output: &Path, trace: &mut Trace) -> Result<()> {
    let dir = output
        .parent()
        .filter(|p| !p.as_os_str().is_empty())
        .unwrap_or(Path::new("."));
    fs::create_dir_all(dir)?;
    let scratch = tempfile::tempdir_in(dir)?;
    let root = directory()?;
    trace.enter("preprocess");
    let mut source = units.header;
    let total = units.bodies.len();
    for body in units.bodies {
        source.push_str(MARK);
        source.push('\n');
        source.push_str(&body);
    }
    // File input prevents pipe deadlock for headers larger than a pipe buffer.
    let input = scratch.path().join("program.c");
    fs::write(&input, source)?;
    let pp = cc()
        .args(FLAGS)
        .args(["-E", "-P"])
        .arg(&input)
        .stderr(Stdio::inherit())
        .output()?;
    if !pp.status.success() {
        return Err("pré-processamento de unidades falhou".into());
    }
    let pp = String::from_utf8(pp.stdout)?;
    let mut parts = pp.split(MARK);
    let header = parts.next().unwrap();
    let bodies: Vec<_> = parts.collect();
    if bodies.len() != total {
        return Err("delimitadores de unidades não preservados".into());
    }
    let recipe = Snapshot::new(output, header, true, FLAGS)?.fingerprint();
    let mut hits = 0;
    let mut objects = vec![];
    trace.enter("object_lookup");
    for (index, body) in bodies.iter().enumerate() {
        let key = format!(
            "{:x}",
            Sha256::new()
                .chain_update(&recipe)
                .chain_update(body)
                .finalize()
        );
        let cache = root.join(&key);
        let object = scratch.path().join(format!("{index}.o"));
        if let Some(data) = load(&cache, &key) {
            fs::write(&object, data)?;
            hits += 1;
        } else {
            trace.enter("object_compile");
            let mut child = cc()
                .args(FLAGS)
                .args(["-x", "cpp-output", "-c", "-", "-o"])
                .arg(&object)
                .stdin(Stdio::piped())
                .spawn()?;
            let mut stdin = child.stdin.take().unwrap();
            let write = stdin
                .write_all(header.as_bytes())
                .and_then(|_| stdin.write_all(body.as_bytes()));
            drop(stdin);
            if !child.wait()?.success() {
                return Err("compilação da unidade falhou".into());
            }
            write?;
            let data = fs::read(&object)?;
            let tag = Sha256::new()
                .chain_update(&key)
                .chain_update(&data)
                .finalize();
            let mut temp = tempfile::NamedTempFile::new_in(&root)?;
            temp.write_all(&tag)?;
            temp.write_all(&data)?;
            temp.persist(cache)?;
            trace.enter("object_lookup");
        }
        objects.push(object);
    }
    trace.count("object_hits", hits);
    trace.count("object_misses", total - hits);
    trace.enter("link");
    let bin = scratch.path().join("program");
    if !cc().args(&objects).arg("-o").arg(&bin).status()?.success() {
        return Err("link das unidades falhou".into());
    }
    trace.enter("publish");
    fs::rename(bin, output)?;
    Ok(())
}
