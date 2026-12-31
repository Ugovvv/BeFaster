//! Opt-in selection for deterministic tests. Unknown effects, partial dependency
//! information, or an incomplete history require the full suite.
use super::{
    Options, Result,
    incremental::{Snapshot, source_key},
};
use sha2::{Digest, Sha256};
use std::{
    collections::BTreeMap,
    fs,
    io::Write,
    path::{Path, PathBuf},
};

#[derive(Clone, Copy, PartialEq)]
pub enum Mode {
    Audit,
    Affected,
}

type Keys = BTreeMap<String, String>;

fn inspect(paths: &[PathBuf], options: &Options) -> Option<Keys> {
    if !cfg!(target_os = "linux") {
        return None;
    }
    let mut keys = Keys::new();
    for path in paths {
        let src = fs::read_to_string(path).ok()?;
        // Re-read and resolve every dependency. No hit bypasses diagnostics.
        source_key(path, &src)?;
        let mut p = bfster::analyze_at(&src, path.parent()).ok()?;
        // An allowlist: everything the reference machine currently supports
        // depends only on source and argv. Never assume a new primitive is pure.
        let image = bfster::mir::executable::lower(&p, &src).ok()?;
        if !image.deterministic() {
            return None;
        }
        let gc = if options.no_gc { "no-gc" } else { "gc" };
        if options.no_gc && p.gc_site.is_some() {
            return None;
        }
        // A dependency edit matters only if its reachable product changed.
        // Keep the test itself in the key, including edits to its assertions.
        if options.release {
            for f in &mut p.functions {
                bfster::fold::optimize(&mut f.body);
            }
        }
        let generated = bfster::backend::selection_product(&p, &src, options.release);
        let product = format!("{}:{}{}", src.len(), src, generated);
        let snap = Snapshot::new(path, &product, options.release, &["test-product-v3", gc]).ok()?;
        keys.insert(path.to_str()?.to_owned(), snap.fingerprint());
    }
    Some(keys)
}

fn read(path: &Path) -> Option<Keys> {
    let bytes = fs::read(path).ok()?;
    let (digest, data) = bytes.split_at_checked(32)?;
    if digest != &Sha256::digest(data)[..] {
        return None;
    }
    serde_json::from_slice(data).ok()
}

pub struct Plan {
    file: PathBuf,
    keys: Option<Keys>,
    old: Option<Keys>,
    mode: Mode,
}
impl Plan {
    pub fn new(paths: &[PathBuf], options: &Options, mode: Mode) -> Result<Self> {
        let file = paths[0].parent().unwrap().join(".bfster/selection-v1");
        let keys = inspect(paths, options);
        let old = read(&file).filter(|prev| {
            keys.as_ref()
                .is_some_and(|next| prev.keys().eq(next.keys()))
        });
        // A failed or interrupted run must not become a passing baseline.
        match fs::remove_file(&file) {
            Ok(()) => (),
            Err(e) if e.kind() == std::io::ErrorKind::NotFound => (),
            Err(e) => return Err(e.into()),
        }
        if keys.is_none() {
            eprintln!("seleção: suíte completa por efeito, plataforma ou dependência sem suporte");
        } else if old.is_none() {
            eprintln!("seleção: suíte completa sem histórico válido para estes testes");
        }
        Ok(Self {
            file,
            keys,
            old,
            mode,
        })
    }
    pub fn unchanged(&self, path: &Path) -> bool {
        let unchanged = match (&self.keys, &self.old, path.to_str()) {
            (Some(now), Some(old), Some(name)) => now[name] == old[name],
            _ => false,
        };
        let decision = match (unchanged, self.mode) {
            (true, Mode::Affected) => "pulado, teste e produto normalizado idênticos",
            (true, Mode::Audit) => "auditoria, seria pulado",
            (false, _) if self.old.is_some() => {
                "selecionado, teste, dependência ou configuração mudou"
            }
            _ => "selecionado, suíte completa",
        };
        eprintln!("{} {decision}", path.display());
        unchanged
    }
    pub fn save(self, paths: &[PathBuf], options: &Options) -> Result<()> {
        let Some(keys) = self.keys else { return Ok(()) };
        if inspect(paths, options).as_ref() != Some(&keys) {
            return Err("entradas alteradas durante a suíte, histórico descartado".into());
        }
        let dir = self.file.parent().unwrap();
        fs::create_dir_all(dir)?;
        let mut temp = tempfile::NamedTempFile::new_in(dir)?;
        let data = serde_json::to_vec(&keys)?;
        temp.write_all(&Sha256::digest(&data))?;
        temp.write_all(&data)?;
        temp.persist(self.file)?;
        Ok(())
    }
}
