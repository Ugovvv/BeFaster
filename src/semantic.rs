//! Opt-in snapshots of verified, typed functions and ownership MIR. Names,
//! positions, record layouts and the complete signature environment are
//! part of the key. Recompute cross-function effects and recursion every time.
use crate::{
    hir::{Block, Id, Symbol, Type},
    mir::Graph,
    parser,
    profile::Trace,
};
use sha2::{Digest, Sha256};
use std::{
    collections::BTreeMap,
    fs,
    io::Write,
    path::{Path, PathBuf},
};

#[derive(serde::Deserialize)]
pub(crate) struct Entry {
    pub args: Vec<(Id, Type)>,
    pub body: Block,
    pub graph: Graph,
    pub symbols: Vec<Symbol>,
}
#[derive(serde::Serialize)]
struct Borrowed<'a> {
    args: &'a [(Id, Type)],
    body: &'a Block,
    graph: &'a Graph,
    symbols: &'a [Symbol],
}
type Key = [u8; 32];
const MAX: u64 = 64 * 1024 * 1024;
#[derive(serde::Serialize, serde::Deserialize)]
pub(crate) struct Summary {
    pub gc_site: Option<usize>,
    pub effects: crate::mir::Effects,
}
pub(crate) struct Cache {
    path: PathBuf,
    context: Sha256,
    index: BTreeMap<Key, Vec<u8>>,
    retained: std::collections::BTreeSet<Key>,
    hits: usize,
    count: usize,
    dirty: bool,
    writable: bool,
}
#[cfg(target_os = "linux")]
fn location(file: &Path) -> Option<(PathBuf, Sha256)> {
    use std::{
        env,
        os::unix::fs::{DirBuilderExt, MetadataExt},
    };
    let root = env::var_os("XDG_CACHE_HOME")
        .map(PathBuf::from)
        .filter(|p| p.is_absolute())
        .or_else(|| {
            env::var_os("HOME")
                .map(|p| PathBuf::from(p).join(".cache"))
                .filter(|p| p.is_absolute())
        })?
        .join("bfster-analysis-v1");
    fs::DirBuilder::new()
        .recursive(true)
        .mode(0o700)
        .create(&root)
        .ok()?;
    let meta = root.symlink_metadata().ok()?;
    if !meta.is_dir()
        || meta.uid() != fs::metadata("/proc/self").ok()?.uid()
        || meta.mode() & 0o077 != 0
    {
        return None;
    }
    let exe = fs::metadata("/proc/self/exe").ok()?;
    let name = Sha256::digest(file.canonicalize().ok()?.as_os_str().as_encoded_bytes());
    let mut h = Sha256::new();
    h.update(b"bfster-semantic-2");
    for n in [
        exe.dev(),
        exe.ino(),
        exe.ctime() as u64,
        exe.ctime_nsec() as u64,
        exe.len(),
    ] {
        h.update(n.to_le_bytes());
    }
    Some((root.join(format!("{name:x}")), h))
}
#[cfg(not(target_os = "linux"))]
fn location(_: &Path) -> Option<(PathBuf, Sha256)> {
    None
}

fn load(path: &Path, context: &Sha256) -> Option<BTreeMap<Key, Vec<u8>>> {
    let meta = path.symlink_metadata().ok()?;
    if !meta.is_file() || meta.len() > MAX {
        return None;
    }
    let data = fs::read(path).ok()?;
    let (digest, mut rest) = data.split_at_checked(32)?;
    if &context.clone().chain_update(rest).finalize()[..] != digest {
        return None;
    }
    let mut index = BTreeMap::new();
    while !rest.is_empty() {
        let (key, r) = rest.split_at_checked(32)?;
        let (len, r) = r.split_at_checked(4)?;
        let (payload, r) = r.split_at_checked(u32::from_le_bytes(len.try_into().ok()?) as usize)?;
        index.insert(key.try_into().ok()?, payload.to_vec());
        rest = r;
    }
    Some(index)
}
impl Cache {
    pub fn open(unit: &parser::Unit, trace: &mut Trace, summary: bool) -> Option<Self> {
        let file = trace.analysis_file.clone()?;
        trace.enter("analysis_open");
        let Some((mut path, mut context)) = location(&file) else {
            trace.count("analysis_unavailable", 1);
            trace.enter("signatures");
            return None;
        };
        if summary {
            context.update(b"check-only-v1");
            path.set_extension("check");
        }
        let signatures = unit
            .functions
            .iter()
            .map(|f| (&f.name, &f.params, &f.result))
            .collect::<Vec<_>>();
        context.update(postcard::to_allocvec(&(&unit.types, signatures)).ok()?);
        let index = load(&path, &context).unwrap_or_default();
        trace.count("analysis_read_bytes", index.values().map(Vec::len).sum());
        trace.enter("signatures");
        Some(Self {
            path,
            context,
            index,
            retained: Default::default(),
            hits: 0,
            count: unit.functions.len(),
            dirty: false,
            writable: true,
        })
    }
    pub fn key(&self, f: &parser::Function) -> Option<Key> {
        Some(Sha256::digest(postcard::to_allocvec(f).ok()?).into())
    }
    pub fn take<T: serde::de::DeserializeOwned>(&mut self, key: &Option<Key>) -> Option<T> {
        let bytes = self.index.get(key.as_ref()?)?;
        let e = postcard::from_bytes(bytes).ok()?;
        self.retained.insert((*key)?);
        self.hits += 1;
        Some(e)
    }
    pub fn save_summary(&mut self, key: Key, site: Option<usize>, graph: &Graph, id: Id) {
        let mut effects = crate::mir::Effects::default();
        effects.record(id, graph);
        self.store(
            key,
            &Summary {
                gc_site: site,
                effects,
            },
        );
    }
    pub fn put(
        &mut self,
        key: Key,
        args: &[(Id, Type)],
        body: &Block,
        graph: &Graph,
        symbols: &[Symbol],
    ) {
        self.store(
            key,
            &Borrowed {
                args,
                body,
                graph,
                symbols,
            },
        );
    }
    fn store(&mut self, key: Key, value: &impl serde::Serialize) {
        if let Ok(data) = postcard::to_allocvec(value) {
            self.retained.insert(key);
            self.dirty = true;
            self.index.insert(key, data);
        } else {
            self.writable = false;
        }
    }
    pub fn publish(mut self, trace: &mut Trace) {
        trace.enter("analysis_save");
        trace.count("analysis_hits", self.hits);
        trace.count("analysis_misses", self.count - self.hits);
        if !self.dirty || !self.writable {
            return;
        }
        self.index.retain(|key, _| self.retained.contains(key));
        trace.count(
            "analysis_write_bytes",
            self.index.values().map(Vec::len).sum(),
        );
        if self.write().is_err() {
            trace.count("analysis_not_saved", 1);
        }
    }
    fn write(&self) -> std::io::Result<()> {
        let mut data = vec![];
        for (key, body) in &self.index {
            if data.len() + body.len() + 68 > MAX as usize {
                return Err(std::io::Error::other("cache grande demais"));
            }
            data.extend(key);
            data.extend((body.len() as u32).to_le_bytes());
            data.extend(body);
        }
        let mut tmp = tempfile::NamedTempFile::new_in(self.path.parent().unwrap())?;
        tmp.write_all(&self.context.clone().chain_update(&data).finalize())?;
        tmp.write_all(&data)?;
        tmp.persist(&self.path)?;
        Ok(())
    }
}
