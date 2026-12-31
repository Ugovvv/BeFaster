//! One interning table for the request. The BeFaster kernel updates name
//! heads on bind and restores all shadowed bindings on scope exit.
use super::{HashMap, Local};
#[derive(Default)]
pub(super) struct Scopes {
    names: HashMap<String, usize>,
    bases: Vec<usize>,
    heads: Vec<i32>,
    links: Vec<i32>,
    locals: Vec<Local>,
}
impl Scopes {
    pub fn push(&mut self) {
        self.bases.push(self.locals.len());
    }
    pub fn pop(&mut self) {
        let base = self.bases.pop().unwrap();
        if self.locals.len() > base {
            crate::native::scope_step(&mut self.heads, &mut self.links, 2, 0, base);
            self.locals.truncate(base);
            self.links.truncate(base * 2);
        }
    }
    pub fn get(&mut self, name: &str) -> Option<Local> {
        let &symbol = self.names.get(name)?;
        let index = crate::native::scope_step(&mut self.heads, &mut self.links, 0, symbol, 0);
        self.locals.get(index as usize).cloned()
    }
    pub fn bind(&mut self, name: &str, v: Local) -> bool {
        let symbol = *self.names.entry(name.to_owned()).or_insert_with(|| {
            self.heads.push(-1);
            self.heads.len() - 1
        });
        self.links.extend([0, 0]);
        if crate::native::scope_step(
            &mut self.heads,
            &mut self.links,
            1,
            symbol,
            *self.bases.last().unwrap(),
        ) < 0
        {
            self.links.truncate(self.locals.len() * 2);
            return false;
        }
        self.locals.push(v);
        true
    }
}
