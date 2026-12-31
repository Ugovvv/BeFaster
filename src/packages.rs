//! Project-local, content-pinned BeFaster source packages.
use serde_json::{Value, json};
use sha2::{Digest, Sha256};
use std::{
    collections::BTreeMap,
    fs,
    path::{Path, PathBuf},
};
type Packages = BTreeMap<String, Value>;
type Result<T> = std::result::Result<T, Box<dyn std::error::Error>>;
const LOCK: &str = "bfster.lock";
fn read(lock: &Path) -> Result<Packages> {
    Ok(serde_json::from_slice(&fs::read(lock)?)?)
}
fn hash(data: &[u8]) -> String {
    format!("{:x}", Sha256::digest(data))
}
pub fn resolve(project: &Path, name: &str) -> Result<(PathBuf, String)> {
    let cwd = project.join(".").canonicalize()?;
    let file = cwd
        .ancestors()
        .map(|p| p.join(LOCK))
        .find(|p| p.is_file())
        .ok_or("bfster.lock ausente")?;
    let entries = read(&file)?;
    let entry = entries.get(name).ok_or("pacote não registrado")?;
    let path = file
        .parent()
        .unwrap()
        .join(entry["path"].as_str().ok_or("caminho inválido")?);
    let bytes = fs::read(&path)?;
    if entry["sha256"] != hash(&bytes) {
        return Err(format!("conteúdo de {name} mudou, revise e execute pkg add novamente").into());
    }
    Ok((path, String::from_utf8(bytes)?))
}
pub fn command(args: &[String]) -> Result<u8> {
    let lock = Path::new(LOCK);
    let original = match fs::read(lock) {
        Ok(bytes) => Some(bytes),
        Err(e) if e.kind() == std::io::ErrorKind::NotFound => None,
        Err(e) => return Err(e.into()),
    };
    let mut entries: Packages = if let Some(bytes) = &original {
        serde_json::from_slice(bytes)?
    } else {
        Packages::new()
    };
    match args {
        [cmd, dir] if cmd == "vendor" => {
            let dest = Path::new(dir);
            if dest.exists() {
                return Err("destino de vendor já existe".into());
            }
            if !lock.exists() {
                return Err("bfster.lock ausente".into());
            }
            let staging = tempfile::tempdir_in(
                dest.parent()
                    .filter(|d| !d.as_os_str().is_empty())
                    .unwrap_or(Path::new(".")),
            )?;
            for (name, v) in &mut entries {
                if !crate::lexer::Token::new(0, name).name()
                    || !name.bytes().all(|b| b.is_ascii_alphanumeric() || b == b'_')
                {
                    return Err("nome de pacote inválido".into());
                }
                let (_, src) = resolve(Path::new("."), name)?;
                let file = format!("{name}.bfster");
                fs::write(staging.path().join(&file), src)?;
                v["path"] = json!(file);
            }
            fs::write(
                staging.path().join(LOCK),
                serde_json::to_vec_pretty(&entries)?,
            )?;
            fs::rename(staging.path(), dest)?;
            return Ok(0);
        }
        [cmd] if cmd == "list" || cmd == "verify" => {
            for (name, v) in entries {
                if cmd == "verify" {
                    resolve(Path::new("."), &name)?;
                }
                println!("{} {} {}", name, v["path"], v["sha256"]);
            }
            return Ok(0);
        }
        [cmd, name, file] if cmd == "add" => {
            let token = crate::lexer::Token::new(0, name);
            if !token.name()
                || !name.bytes().all(|b| b.is_ascii_alphanumeric() || b == b'_')
                || !file.ends_with(".bfster")
            {
                return Err("nome de pacote ou extensão inválida".into());
            }
            let src = fs::read_to_string(file)?;
            let unit = crate::lexer::lex(&src)
                .and_then(crate::parser::parse)
                .map_err(|e| crate::diagnostic(file, &src, &e))?;
            if !unit.types.is_empty()
                || unit
                    .imports
                    .iter()
                    .any(|(k, _)| k.text == "local" || k.text == "lib")
            {
                return Err("pacote deve exportar funções e importar apenas std ou pkg".into());
            }
            entries.insert(
                name.clone(),
                json!({"path":file,"sha256":hash(src.as_bytes())}),
            );
        }
        [cmd, name] if cmd == "remove" => {
            entries.remove(name).ok_or("pacote não registrado")?;
        }
        _ => {
            return Err(
                "bfster pkg add NOME ARQUIVO.bfster | remove NOME | list | verify | vendor DIR"
                    .into(),
            );
        }
    }
    let mut bytes = serde_json::to_vec_pretty(&entries)?;
    bytes.push(b'\n');
    crate::replace(lock, original.as_deref(), &bytes)?;
    Ok(0)
}
