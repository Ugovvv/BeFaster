use crate::{
    Result,
    lexer::{self, Token},
    parser,
};
use std::{
    collections::{HashMap, HashSet},
    fs,
    ops::Range,
    path::{Path, PathBuf},
};

pub type Source = (Range<usize>, Token, PathBuf, String);
pub fn load(
    ast: &mut parser::Unit,
    dir: Option<&Path>,
    start: usize,
    cache: Option<&mut parser::Cache>,
) -> Result<Vec<Source>> {
    let mut loader = Loader {
        cache,
        project: dir,
        offset: start,
        files: vec![],
        active: vec![],
        bindings: vec![],
        paths: HashMap::new(),
        depth: 0,
        names: HashMap::new(),
        std: ast
            .imports
            .iter()
            .filter(|(ns, _)| ns.text == "std")
            .map(|(_, n)| n.text.clone())
            .collect(),
    };
    for (ns, name) in ast.imports.clone() {
        if ns.text == "std" {
            continue;
        }
        loader.import(ast, &ns, &name, dir, &name)?;
    }
    Ok(loader.files)
}
struct Loader<'a> {
    cache: Option<&'a mut parser::Cache>,
    project: Option<&'a Path>,
    offset: usize,
    files: Vec<Source>,
    paths: HashMap<PathBuf, usize>,
    names: HashMap<String, usize>,
    active: Vec<i32>,
    bindings: Vec<i32>,
    depth: usize,
    std: HashSet<String>,
}
impl Loader<'_> {
    fn import(
        &mut self,
        ast: &mut parser::Unit,
        ns: &Token,
        name: &Token,
        dir: Option<&Path>,
        root: &Token,
    ) -> Result<()> {
        if self.depth >= 64 {
            return Err(root.err("profundidade de módulos excedida"));
        }
        let (path, src) = if ns.text == "pkg" {
            crate::packages::resolve(
                self.project
                    .ok_or_else(|| root.err("pacote requer projeto"))?,
                &name.text,
            )
            .map_err(|e| root.err(e.to_string()))?
        } else {
            let folder = if ns.text == "lib" {
                std::env::var_os("BF_LIB_DIR")
                    .map(PathBuf::from)
                    .ok_or_else(|| root.err("defina BF_LIB_DIR para use lib"))?
            } else {
                dir.ok_or_else(|| root.err("use local requer arquivo de entrada"))?
                    .to_owned()
            };
            let path = folder.join(format!("{}.bfster", name.text));
            let src = fs::read_to_string(&path)
                .map_err(|e| root.err(format!("{}: {e}", path.display())))?;
            (path, src)
        };
        let path = path.canonicalize().map_err(|e| root.err(e.to_string()))?;
        let p = *self.paths.entry(path.clone()).or_insert_with(|| {
            self.active.push(0);
            self.active.len() - 1
        });
        let sym = *self.names.entry(name.text.clone()).or_insert_with(|| {
            self.bindings.push(-1);
            self.bindings.len() - 1
        });
        let reserved = parser::STD.iter().any(|(k, _)| *k == name.text);
        match crate::native::module_visit(
            &mut self.active,
            &mut self.bindings,
            p,
            sym,
            if reserved { 2 } else { 0 },
        ) {
            -1 => return Err(root.err(format!("ciclo de módulos em {}", path.display()))),
            -2 => return Err(root.err(format!("módulo ambíguo '{}'", name.text))),
            -3 => return Err(root.err("nome reservado pela biblioteca padrão")),
            0 => return Ok(()),
            1 => self.depth += 1,
            _ => unreachable!(),
        }
        let start = self.offset;
        let wrap = |e: crate::Error| root.err(crate::diagnostic(&path.to_string_lossy(), &src, &e));
        let mut tokens = lexer::lex(&src).map_err(wrap)?;
        for t in &mut tokens {
            t.pos += start
        }
        let unit = parser::parse_with_cache(tokens, self.cache.as_deref_mut(), &path).map_err(
            |mut e| {
                e.pos = e.pos.saturating_sub(start).min(src.len());
                wrap(e)
            },
        )?;
        if !unit.types.is_empty() {
            return Err(root.err("módulo externo aceita apenas funções"));
        }
        let end = start + src.len() + 1;
        self.offset = end + parser::STD.iter().map(|(_, s)| s.len() + 1).sum::<usize>();
        for (child, alias) in &unit.imports {
            if child.text != "std" {
                if ns.text == "pkg" && child.text != "pkg" {
                    return Err(root.err("pacote requer dependência fixada por pkg"));
                }
                self.import(ast, child, alias, path.parent(), root)?;
            }
        }
        let mut added = HashSet::new();
        for mut f in unit.functions {
            if let Some((std, _)) = f.name.text.split_once("::") {
                if self.std.contains(std) {
                    continue;
                }
                added.insert(std.to_owned());
            } else {
                f.name.text = format!("{}::{}", name.text, f.name.text)
            }
            ast.functions.push(f);
        }
        self.std.extend(added);
        crate::native::module_visit(&mut self.active, &mut self.bindings, p, sym, 1);
        self.depth -= 1;
        self.files.push((start..end, root.clone(), path, src));
        Ok(())
    }
}
