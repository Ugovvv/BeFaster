//! Reuse only syntax. Check every specialized token, including the signature,
//! inserted delimiters and byte offsets. Resolution and typing run afresh.
use super::*;
use std::{
    collections::HashMap,
    path::{Path, PathBuf},
};

struct Entry {
    tokens: Vec<Token>,
    function: Function,
}
type Module = HashMap<usize, Entry>;
type Modules = HashMap<PathBuf, Module>;

#[derive(Default)]
pub(crate) struct Cache {
    current: Modules,
    previous: Modules,
    #[cfg(test)]
    pub hits: usize,
}

impl Cache {
    pub fn begin(&mut self) {
        self.previous = std::mem::take(&mut self.current);
        #[cfg(test)]
        {
            self.hits = 0;
        }
    }

    pub(super) fn module(&mut self, path: &Path) {
        // Keep dependencies even when a valid intermediate module has no functions.
        self.current.entry(path.to_owned()).or_default();
    }

    pub fn depends_on(&self, path: &Path) -> bool {
        self.current.contains_key(path)
    }

    pub(super) fn function(&mut self, p: &mut Parser, path: &Path) -> Result<Function> {
        let start = p.i;
        let offset = p.cur().pos;
        let entry = if let Some(entry) = self.previous.get_mut(path).and_then(|m| m.remove(&offset))
            && p.tokens[start..].starts_with(&entry.tokens)
        {
            p.i += entry.tokens.len();
            #[cfg(test)]
            {
                self.hits += 1;
            }
            entry
        } else {
            let function = p.function()?;
            Entry {
                tokens: p.tokens[start..p.i].to_vec(),
                function,
            }
        };
        // Qualification and generic ID disambiguation mutate the returned AST.
        // Keep a pristine copy in the cache.
        let function = entry.function.clone();
        self.current.get_mut(path).unwrap().insert(offset, entry);
        Ok(function)
    }
}
