use sha2::{Digest, Sha256};
use std::{
    env, fs,
    io::{self, Write},
    path::{Path, PathBuf},
    process::{Command, ExitCode},
};
use tempfile::NamedTempFile;

type Result<T> = std::result::Result<T, Box<dyn std::error::Error>>;
const HELP: &str =
    "bfup list | fetch <versão> | install [versão] | use <versão> | rollback | verify | path | run <argumentos...>
BFUP_SOURCE: diretório releases ou endereço HTTPS. BFUP_HOME: diretório das instalações.";

fn verify(path: &Path, expected: &str) -> Result<()> {
    let mut hash = Sha256::new();
    io::copy(&mut fs::File::open(path)?, &mut hash)?;
    if format!("{:x}", hash.finalize()) != expected {
        return Err("SHA-256 incorreto. Instalação recusada.".into());
    }
    Ok(())
}

fn fetch(source: &str, relative: &str, dest: &mut NamedTempFile) -> Result<()> {
    if source.starts_with("https://") {
        let url = format!("{}/{relative}", source.trim_end_matches('/'));
        let mut child = Command::new(if cfg!(windows) { "curl.exe" } else { "curl" })
            .args([
                "-q",
                "--fail",
                "--silent",
                "--show-error",
                "--location",
                "--proto",
                "=https",
                "--proto-redir",
                "=https",
                "--max-time",
                "180",
                "--max-filesize",
                "67108864",
                "--",
                &url,
            ])
            .stdout(dest.reopen()?)
            .spawn()
            .map_err(|e| format!("curl necessário para HTTPS: {e}"))?;
        if !child.wait()?.success() {
            return Err("download falhou".into());
        }
    } else {
        if source.contains("://") {
            return Err("use HTTPS ou diretório local".into());
        }
        io::copy(&mut fs::File::open(Path::new(source).join(relative))?, dest)?;
    }
    dest.as_file().sync_all()?;
    Ok(())
}

fn main() -> ExitCode {
    match run() {
        Ok(code) => ExitCode::from(code),
        Err(e) => {
            eprintln!("bfup: {e}");
            ExitCode::FAILURE
        }
    }
}
fn run() -> Result<u8> {
    let args: Vec<_> = env::args().skip(1).collect();
    let cmd = args.first().map(String::as_str).unwrap_or("help");
    let mut steps = [0; 5];
    let mode = bfster::native::plan(cmd, args.len(), &mut steps);
    match mode {
        0 => {
            println!("{HELP}");
            return Ok(0);
        }
        -1 => return Err(HELP.into()),
        _ => (),
    }
    let platform = format!(
        "{}-{}{}",
        env::consts::OS,
        env::consts::ARCH,
        env::consts::EXE_SUFFIX
    );
    let filename = format!("bfster-{platform}");
    let catalog: std::collections::BTreeMap<String, std::collections::BTreeMap<String, String>> =
        serde_json::from_str(include_str!("../../releases.json"))?;
    let home = match env::var_os("BFUP_HOME") {
        Some(dir) => PathBuf::from(dir),
        None => PathBuf::from(
            env::var_os(if cfg!(windows) { "USERPROFILE" } else { "HOME" })
                .ok_or("defina BFUP_HOME")?,
        )
        .join(".befaster"),
    };
    let selector = home.join("current");
    let current = match fs::read_to_string(&selector) {
        Ok(s) => s,
        Err(e) if e.kind() == io::ErrorKind::NotFound => String::new(),
        Err(e) => return Err(e.into()),
    };
    let path_for = |v: &str| {
        home.join("versions")
            .join(v)
            .join(format!("bfster{}", env::consts::EXE_SUFFIX))
    };
    if mode == 1 {
        for (v, files) in &catalog {
            if files.contains_key(&filename) {
                let status = match bfster::native::version_status(
                    v == current.trim(),
                    path_for(v).is_file(),
                ) {
                    1 => "instalada",
                    2 => "ativa",
                    3 => "ativa ausente",
                    _ => "disponível",
                };
                println!("{v}  {status}")
            }
        }
        return Ok(0);
    }
    let previous = home.join("previous");
    let rollback = if mode == 5 {
        fs::read_to_string(&previous).map_err(|_| "nenhuma versão anterior")?
    } else {
        String::new()
    };
    let version = match mode {
        5 => rollback.trim(),
        2 if catalog.contains_key(env!("CARGO_PKG_VERSION")) => env!("CARGO_PKG_VERSION"),
        // Development builds can precede the distribution of the new catalog.
        2 => "0.1.4-beta3",
        3 => args[1].as_str(),
        4 if current.trim().is_empty() => return Err("execute bfup install primeiro".into()),
        4 => current.trim(),
        _ => return Err(HELP.into()),
    };
    let expected = catalog
        .get(version)
        .and_then(|m| m.get(&filename))
        .ok_or("versão indisponível neste sistema, consulte bfup list")?;
    let path = path_for(version);
    // The BeFaster driver orders actions. The host checks the binary before
    // persistence and before activation or execution, including after fetch.
    for step in steps {
        if step == 0 {
            break;
        }
        if step == 1 {
            let dir = path.parent().unwrap();
            fs::create_dir_all(dir)?;
            let src = env::var("BFUP_SOURCE").unwrap_or(
                env::current_exe()?
                    .with_file_name("releases")
                    .to_string_lossy()
                    .into_owned(),
            );
            let mut tmp = NamedTempFile::new_in(dir)?;
            fetch(&src, &format!("{version}/{filename}"), &mut tmp)?;
            verify(tmp.path(), expected)?;
            #[cfg(unix)]
            {
                use std::os::unix::fs::PermissionsExt;
                tmp.as_file()
                    .set_permissions(fs::Permissions::from_mode(0o755))?;
            }
            tmp.persist(&path)?;
            continue;
        }
        verify(&path, expected)?;
        match step {
            2 => {
                if !current.trim().is_empty()
                    && current.trim() != version
                    && catalog.contains_key(current.trim())
                {
                    let mut old = NamedTempFile::new_in(&home)?;
                    write!(old, "{}", current.trim())?;
                    old.as_file().sync_all()?;
                    old.persist(&previous)?;
                }
                let mut tmp = NamedTempFile::new_in(&home)?;
                write!(tmp, "{version}")?;
                tmp.as_file().sync_all()?;
                tmp.persist(&selector)?;
                println!("BeFaster {version} ativo em {}", path.display())
            }
            3 => {
                return Ok(Command::new(path)
                    .args(&args[1..])
                    .status()?
                    .code()
                    .unwrap_or(1) as u8);
            }
            4 => println!("{}", path.display()),
            5 => println!("BeFaster {version} SHA-256 OK"),
            _ => return Err("operação inválida".into()),
        }
    }
    Ok(0)
}
