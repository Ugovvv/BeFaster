//! Opt-in differential execution. Use the exact program already analyzed by
//! the CLI, never re-open its imports between variants. No compiler fallback.
use super::Result;
use serde_json::{Value, json};
use std::{
    io::{Read, Write},
    path::{Path, PathBuf},
    process::{Command, Stdio},
    time::{Duration, Instant},
};

pub struct Engines {
    _temp: tempfile::TempDir,
    binaries: Vec<(&'static str, PathBuf)>,
}
impl Engines {
    pub fn new() -> Result<Self> {
        Ok(Self {
            _temp: tempfile::tempdir()?,
            binaries: Vec::new(),
        })
    }
    pub fn add_c(&mut self, code: &str, release: bool) -> Result<()> {
        let name = if release { "c-release" } else { "c-debug" };
        let path = self
            ._temp
            .path()
            .join(format!("{name}{}", std::env::consts::EXE_SUFFIX));
        let mut cc = super::cc();
        cc.args(["-pipe", "-std=c11", "-ffp-contract=off", "-x", "c"]);
        if release {
            cc.args(["-O3", "-DNDEBUG"]);
        } else {
            cc.args(["-O0", "-g"]);
        }
        if code.contains("#include <pthread.h>") {
            cc.arg("-pthread");
        }
        let mut child = cc
            .args(["-", "-o"])
            .arg(&path)
            .stdin(Stdio::piped())
            .spawn()?;
        let written = child.stdin.take().unwrap().write_all(code.as_bytes());
        if !child.wait()?.success() {
            return Err(format!("falha ao compilar {name}").into());
        }
        written?;
        self.binaries.push((name, path));
        Ok(())
    }
    pub fn add_asm(&mut self, name: &'static str, assembly: &str) -> Result<()> {
        let path = self._temp.path().join(name);
        super::x64::assemble(
            assembly,
            &self._temp.path().join("x64.o"),
            &path,
            &mut Default::default(),
        )?;
        self.binaries.push((name, path));
        Ok(())
    }
    pub fn names(&self) -> Vec<&str> {
        self.binaries.iter().map(|(name, _)| *name).collect()
    }
    pub fn compare(&self, arg: i32, mir: &Value) -> Result<Option<Value>> {
        let result = &mir["result"];
        let (exit, error) = if let Some(trap) = result["trap"].as_str() {
            (101, format!("BeFaster: linha {}: {trap}\n", result["line"]))
        } else {
            (
                result["exit"].as_i64().ok_or("resultado inválido")?,
                String::new(),
            )
        };
        let expected = json!({"exit":exit,"stdout":mir["stdout"],"stderr":error});
        for (name, path) in &self.binaries {
            let actual = execute(path, arg).map_err(|err| format!("{name}: {err}"))?;
            if actual != expected {
                return Ok(Some(
                    json!({"status":"diverged","arg0":arg,"engine":name,"expected":expected,"actual":actual}),
                ));
            }
        }
        Ok(None)
    }
}
fn bounded(stream: impl Read) -> std::io::Result<Vec<u8>> {
    let mut data = Vec::new();
    stream.take(65537).read_to_end(&mut data)?;
    Ok(data)
}
fn execute(path: &Path, arg: i32) -> Result<Value> {
    let mut child = Command::new(path)
        .arg(arg.to_string())
        .stdin(Stdio::null())
        .stdout(Stdio::piped())
        .stderr(Stdio::piped())
        .spawn()?;
    let stdout = child.stdout.take().unwrap();
    let stderr = child.stderr.take().unwrap();
    std::thread::scope(|s| -> Result<Value> {
        let out = s.spawn(|| bounded(stdout));
        let err = s.spawn(|| bounded(stderr));
        let start = Instant::now();
        let status = loop {
            if let Some(status) = child.try_wait()? {
                break status;
            }
            if start.elapsed() > Duration::from_secs(5) {
                let _ = child.kill();
                child.wait()?;
                return Err("tempo de execução esgotado".into());
            }
            std::thread::sleep(Duration::from_millis(1));
        };
        let decode = |data: Vec<u8>| -> Result<String> {
            if data.len() > 65536 {
                return Err("limite de saída".into());
            }
            let text = String::from_utf8(data)?;
            Ok(if cfg!(windows) {
                text.replace("\r\n", "\n")
            } else {
                text
            })
        };
        let stdout = decode(out.join().map_err(|_| "leitura de stdout")??)?;
        let stderr = decode(err.join().map_err(|_| "leitura de stderr")??)?;
        Ok(json!({"exit":status.code(),"stdout":stdout,"stderr":stderr}))
    })
}
