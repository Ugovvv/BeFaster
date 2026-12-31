//! Skip the native build only for an exact match of a local output and its
//! build inputs. Never restore or execute binaries from the cache.
use crate::{Result, cc};
use std::{
    env, fs,
    io::Write,
    path::{Path, PathBuf},
};

#[cfg(target_os = "linux")]
fn identity(path: &Path) -> Result<String> {
    use std::os::unix::fs::MetadataExt;
    let m = fs::metadata(path)?;
    Ok(format!(
        "{}:{}:{}:{}:{}:{}",
        m.dev(),
        m.ino(),
        m.len(),
        m.ctime(),
        m.ctime_nsec(),
        m.mode()
    ))
}
#[cfg(target_os = "linux")]
fn toolchain() -> Result<Vec<u8>> {
    use std::os::unix::fs::PermissionsExt;
    let cmd = cc();
    let program = Path::new(cmd.get_program());
    let path = if program.components().count() > 1 {
        program.to_owned()
    } else {
        env::split_paths(&env::var_os("PATH").unwrap_or_default())
            .map(|d| d.join(program))
            .find(|p| {
                p.metadata()
                    .is_ok_and(|m| m.is_file() && m.permissions().mode() & 0o111 != 0)
            })
            .ok_or("CC ausente")?
    };
    Ok(format!("{}|{}", identity(&env::current_exe()?)?, identity(&path)?).into_bytes())
}
#[cfg(not(target_os = "linux"))]
fn toolchain() -> Result<Vec<u8>> {
    let compiler = cc().arg("--version").output()?;
    if !compiler.status.success() {
        return Err("CC --version falhou".into());
    }
    Ok([compiler.stdout, compiler.stderr].concat())
}
pub struct Snapshot {
    file: PathBuf,
    key: Vec<u8>,
}
impl Snapshot {
    pub fn new(output: &Path, source: &str, release: bool, flags: &[&str]) -> Result<Self> {
        let mut key = Vec::new();
        // Compiler output and raw path components are
        // length-prefixed to avoid assumptions about UTF-8 in the environment.
        let mut field = |s: &[u8]| {
            key.extend_from_slice(&s.len().to_le_bytes());
            key.extend_from_slice(s)
        };
        field(env!("CARGO_PKG_VERSION").as_bytes());
        // An experimental compiler can have the same release number as the
        // stable parser. Never let the early hit skip a different frontend.
        #[cfg(feature = "body-parser")]
        field(b"body-parser:blocks-v3");
        #[cfg(feature = "reference-core")]
        field(b"reference-core");
        field(&toolchain()?);
        field(env::current_dir()?.as_os_str().as_encoded_bytes());
        field(&[release as u8]);
        for flag in flags {
            field(flag.as_bytes())
        }
        for name in [
            "CC",
            "PATH",
            "CPATH",
            "C_INCLUDE_PATH",
            "LIBRARY_PATH",
            "GCC_EXEC_PREFIX",
            "COMPILER_PATH",
            "SOURCE_DATE_EPOCH",
            "LD_LIBRARY_PATH",
        ] {
            if let Some(value) = env::var_os(name) {
                field(name.as_bytes());
                field(value.as_encoded_bytes());
            }
        }
        field(source.as_bytes());
        if source.contains("void bf_matmul(") || source.contains("int32_t bf_text_words(") {
            field(include_bytes!(concat!(env!("OUT_DIR"), "/matrix.o")));
        }
        if source.contains("bf_shutdown();") {
            field(include_bytes!(concat!(env!("OUT_DIR"), "/gc.o")));
        }
        let file = output
            .parent()
            .unwrap()
            .join(if flags.first() == Some(&"frontend") {
                ".source-cache"
            } else {
                ".cache"
            })
            .join(output.file_name().unwrap());
        Ok(Self { file, key })
    }
    pub fn fingerprint(&self) -> String {
        use sha2::{Digest, Sha256};
        format!("{:x}", Sha256::digest(&self.key))
    }
    pub fn matches(&self, output: &Path) -> bool {
        #[cfg(unix)]
        use std::os::unix::fs::PermissionsExt;
        let Ok(meta) = output.symlink_metadata() else {
            return false;
        };
        if !meta.is_file() {
            return false;
        }
        #[cfg(unix)]
        if meta.permissions().mode() & 0o100 == 0 {
            return false;
        }
        let Ok(snapshot) = fs::read(&self.file) else {
            return false;
        };
        let Some(previous) = snapshot.strip_prefix(self.key.as_slice()) else {
            return false;
        };
        !previous.is_empty() && fs::read(output).is_ok_and(|bin| bin == previous)
    }
    pub fn save(&self, bin: &Path) -> Result<()> {
        let dir = self.file.parent().unwrap();
        fs::create_dir_all(dir)?;
        let mut tmp = tempfile::NamedTempFile::new_in(dir)?;
        tmp.write_all(&self.key)?;
        std::io::copy(&mut fs::File::open(bin)?, &mut tmp)?;
        tmp.persist(&self.file)?;
        Ok(())
    }
}

// Only a standalone keyword can start an import. Keep ambiguous comments
// and strings conservative, but identifiers like "unused" are not imports.
fn possible_import(source: &str) -> bool {
    let ident = |b: &u8| b.is_ascii_alphanumeric() || *b == b'_';
    let bytes = source.as_bytes();
    source
        .match_indices("use")
        .any(|(i, _)| (i == 0 || !ident(&bytes[i - 1])) && !bytes.get(i + 3).is_some_and(ident))
}

// Fast path for the canonical one-import-per-line syntax. When the
// preamble is ambiguous, fall back to the parser and the emitted-C cache.
pub fn source_key(file: &Path, source: &str) -> Option<String> {
    use std::collections::BTreeSet;
    use std::fmt::Write as _;
    let project = file.parent()?;
    let mut visited = BTreeSet::new();
    let mut key = String::new();
    let mut pending = vec![(file.to_owned(), source.to_owned(), 0)];
    while let Some((file, body, level)) = pending.pop() {
        if level > 64 {
            return None;
        }
        let path = file.canonicalize().ok()?;
        let name = path.to_str()?;
        write!(&mut key, "{}:{}{}:{}", name.len(), name, body.len(), body).ok()?;
        if !possible_import(&body) {
            continue;
        }
        let mut rest = body.as_str();
        while let Some(line) = rest.strip_prefix("use ") {
            let (name, next) = line.split_once('\n')?;
            rest = next;
            let (namespace, id) = name.trim_end().split_once("::")?;
            if id.is_empty() || !id.bytes().all(|c| c.is_ascii_alphanumeric() || c == b'_') {
                return None;
            }
            if namespace == "std" {
                continue;
            }
            let (path, src) = if namespace == "pkg" {
                bfster::packages::resolve(project, id).ok()?
            } else {
                let dir = match namespace {
                    "lib" => PathBuf::from(env::var_os("BF_LIB_DIR")?),
                    "local" => file.parent()?.to_owned(),
                    _ => return None,
                };
                let path = dir.join(format!("{id}.bfster")).canonicalize().ok()?;
                let src = fs::read_to_string(&path).ok()?;
                (path, src)
            };
            let path = path.canonicalize().ok()?;
            // Record every edge: a redirected symlink in a diamond can
            // introduce an ambiguity even if both targets were visited.
            let dest = path.to_str()?;
            write!(&mut key, "{}:{}", dest.len(), dest).ok()?;
            if visited.insert(path.clone()) {
                pending.push((path, src, level + 1));
            }
        }
        if possible_import(rest) {
            return None;
        }
    }
    Some(key)
}
