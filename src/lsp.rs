#[cfg(test)]
use crate::analyze;
use crate::{analyze_at, hir::Program, lexer::Token};
use serde_json::{Value as V, json};
use std::{
    collections::HashMap,
    io::{self, BufRead, Write},
};

fn local_file(uri: &str) -> Option<std::path::PathBuf> {
    let path = uri.strip_prefix("file://")?;
    if !path.starts_with('/') || path.starts_with("//") {
        return None;
    }
    let mut bytes = Vec::new();
    let mut it = path.bytes();
    while let Some(b) = it.next() {
        if b == b'%' {
            let hi = (it.next()? as char).to_digit(16)?;
            let lo = (it.next()? as char).to_digit(16)?;
            bytes.push((16 * hi + lo) as u8)
        } else {
            bytes.push(b)
        }
    }
    let path = String::from_utf8(bytes).ok()?;
    #[cfg(windows)]
    let path = path.strip_prefix('/')?;
    Some(path.into())
}
fn file_uri(path: &std::path::Path) -> String {
    let mut result = "file://".to_owned();
    #[cfg(windows)]
    result.push('/');
    for b in path.to_string_lossy().replace('\\', "/").bytes() {
        if b.is_ascii_alphanumeric() || b":/._~-".contains(&b) {
            result.push(b as char)
        } else {
            result.push_str(&format!("%{b:02X}"))
        }
    }
    result
}
fn analyze_doc(src: &str, uri: &str) -> crate::Result<Program> {
    analyze_at(
        src,
        local_file(uri).as_deref().and_then(std::path::Path::parent),
    )
}

fn position(src: &str, pos: usize) -> V {
    let prefix = &src[..pos];
    json!({"line":prefix.bytes().filter(|b|*b==b'\n').count(),
        "character":prefix.rsplit('\n').next().unwrap().encode_utf16().count()})
}
fn range(src: &str, start: usize, len: usize) -> V {
    let end = (start + len).min(src.len());
    json!({"start":position(src,start),"end":position(src,src.ceil_char_boundary(end))})
}
fn span(src: &str, t: &Token) -> V {
    range(src, t.pos, t.text.len())
}
fn send(out: &mut impl Write, value: V) -> io::Result<()> {
    let bytes = serde_json::to_vec(&value)?;
    write!(out, "Content-Length: {}\r\n\r\n", bytes.len())?;
    out.write_all(&bytes)?;
    out.flush()
}

#[derive(Default)]
struct Document {
    src: String,
    program: Option<Program>,
}
// A rename is valid only if the same declaration owns every original use,
// even when the new text still type checks after capturing a shadowed name.
fn bindings(program: &Program) -> impl Iterator<Item = Option<usize>> + '_ {
    program.symbols.iter().map(|sym| {
        program
            .symbols
            .binary_search_by_key(&sym.def, |s| s.token.pos)
            .ok()
    })
}
fn rename(program: &Program, src: &str, uri: &str, def: usize, name: &str) -> V {
    if !Token::new(0, name).name() || !name.bytes().all(|c| c.is_ascii_alphanumeric() || c == b'_')
    {
        return V::Null;
    }
    let mut edits = vec![];
    let mut candidate = src.to_owned();
    for sym in program.symbols.iter().rev().filter(|s| s.def == def) {
        let t = &sym.token;
        if src.get(t.pos..t.pos + t.text.len()) != Some(t.text.as_str()) {
            return V::Null;
        }
        candidate.replace_range(t.pos..t.pos + t.text.len(), name);
        edits.push(json!({"range":span(src,t),"newText":name}));
    }
    let Ok(new) = analyze_doc(&candidate, uri) else {
        return V::Null;
    };
    if !bindings(program).eq(bindings(&new)) {
        return V::Null;
    }
    json!({"changes":{(uri):edits}})
}

fn offset(src: &str, p: &V) -> Option<usize> {
    let line = p["line"].as_u64()? as usize;
    let col = p["character"].as_u64()? as usize;
    let start = if line == 0 {
        0
    } else {
        src.match_indices('\n').nth(line - 1)?.0 + 1
    };
    let mut units = 0;
    let row = src[start..].split('\n').next()?;
    let row = row.strip_suffix('\r').unwrap_or(row);
    for (i, c) in row.char_indices() {
        if units == col {
            return Some(start + i);
        }
        units += c.len_utf16()
    }
    (units <= col).then_some(start + row.len())
}
impl Document {
    fn query(&self, method: &str, p: &V) -> V {
        let src = &self.src;
        if method == "textDocument/formatting" {
            return match crate::format(src) {
                Ok(text) if text != *src => {
                    json!([{"range":range(src,0,src.len()),"newText":text}])
                }
                _ => json!([]),
            };
        }
        if method == "textDocument/completion" {
            let mut names = vec![
                "use",
                "std::graph",
                "match",
                "try",
                "Bytes",
                "Result",
                "Option",
                "@::as_bytes",
                "@::octet",
                "@::length",
                "@::try_read_limit",
                "@::try_concat",
                "@::try_substring",
                "@::try_clone",
                "@::try_read_file",
                "@::try_write_file",
                "@::try_append_file",
                "@::cancel",
                "@::receive",
                "@::try_pool",
                "@::spawn",
                "@::channel",
                "std::geometry",
                "std::matrix",
                "std::text",
                "std::signal",
                "std::sequence",
                "std::math",
                "@::scaled_add",
                "@::substring",
                "@::argument",
                "@::read_file",
                "@::write_file",
                "@::append_file",
                "@::words",
                "@::parallel_sum",
                "@::parallel_any",
                "@::parallel_all",
                "@::bytes",
                "@::chars",
                "@::byte",
                "@::contains",
                "@::starts_with",
                "@::ends_with",
                "@::concat",
                "std::stats",
                "std::array",
                "std::search",
                "@::write",
                "<<> else",
                "<<> elif",
                "fn",
                "struct",
                "enum",
                "val",
                "mut",
                "const",
                "if",
                "elif",
                "else",
                "for",
                "in",
                "while",
                "loop",
                "ret",
                "cont",
                "brk",
                "true",
                "false",
                "i32",
                "i64",
                "f64",
                "str",
                "String",
                "clone",
                "move",
                "bool",
                "assert",
                "@::out",
                "@::arg",
                "@::count",
                "Vec",
                "Gc",
                "Weak",
                "@::gc",
                "@::adopt",
                "@::copy_text",
                "@::take_text",
                "@::has_text",
                "@::link",
                "@::unlink",
                "@::clear_links",
                "@::edges",
                "@::edge",
                "@::live",
                "@::collections",
                "@::weak_bytes",
                "@::gc_bytes",
                "@::collect",
                "@::collect_trim",
                "@::reclaimed",
                "@::weak",
                "@::upgrade",
                "@::alive",
                "@::value",
                "@::set",
                "@::capacity",
                "@::reserve",
                "@::resize",
                "@::push",
                "@::pop",
                "@::insert",
                "@::remove",
                "@::reverse",
                "@::truncate",
                "@::clear",
                "@::parallel_count",
            ];
            if let Some(program) = &self.program {
                names.extend(program.functions.iter().map(|f| f.name.text.as_str()))
            }
            return V::Array(names.into_iter().map(|n| json!({"label":n})).collect());
        }
        let Some(program) = &self.program else {
            return V::Null;
        };
        let Some(pos) = offset(src, &p["position"]) else {
            return V::Null;
        };
        let uri = &p["textDocument"]["uri"];
        let end = program.symbols.partition_point(|s| s.token.pos <= pos);
        let Some(sym) = program.symbols[..end].last() else {
            return V::Null;
        };
        if pos > sym.token.pos + sym.token.text.len() {
            return V::Null;
        }
        if matches!(method, "textDocument/rename" | "textDocument/prepareRename") {
            if sym.def >= src.len()
                || program
                    .functions
                    .iter()
                    .any(|f| f.name.pos == sym.def && f.name.text == "main")
            {
                return V::Null;
            }
            if method == "textDocument/prepareRename" {
                return span(src, &sym.token);
            }
            return rename(
                program,
                src,
                uri.as_str().unwrap_or(""),
                sym.def,
                p["newName"].as_str().unwrap_or(""),
            );
        }
        let locations = |defs: bool, refs: bool| {
            V::Array(
                program
                    .symbols
                    .iter()
                    .filter(|s| s.def == sym.def && if s.def == s.token.pos { defs } else { refs })
                    .map(|s| json!({"uri":uri,"range":span(src,&s.token)}))
                    .collect(),
            )
        };
        match method {
            "textDocument/hover" => {
                json!({"contents":{"kind":"plaintext","value":sym.label},"range":span(src,&sym.token)})
            }
            "textDocument/definition" => {
                if let Some(def) = program.external.get(&sym.def) {
                    json!([{"uri":file_uri(&def.path),"range":{"start":{"line":def.line,"character":def.column},"end":{"line":def.line,"character":def.column+def.len}}}])
                } else {
                    locations(true, false)
                }
            }
            "textDocument/references" => {
                locations(p["context"]["includeDeclaration"] == true, true)
            }
            _ => V::Null,
        }
    }
}

#[derive(Default)]
struct Opened {
    document: Document,
    version: V,
    syntax: crate::parser::Cache,
    needs_snapshot: bool,
}

const MAX_DOCUMENT: usize = 32 * 1024 * 1024;

// Ranges refer to the result of the preceding edit. Stage the batch so
// an invalid UTF-16 boundary cannot leave a half-updated syntax cache.
fn apply_edits(previous: Option<&str>, changes: &V) -> Option<String> {
    let changes = changes.as_array()?;
    let mut text = if changes.first()?["range"].is_null() {
        String::new()
    } else {
        previous?.to_owned()
    };
    for change in changes {
        let replacement = change["text"].as_str()?;
        let range = &change["range"];
        if range.is_null() {
            if replacement.len() > MAX_DOCUMENT {
                return None;
            }
            text.clear();
            text.push_str(replacement);
        } else {
            let start = offset(&text, &range["start"])?;
            let end = offset(&text, &range["end"])?;
            let removed = text.get(start..end)?;
            if text.len() - removed.len() + replacement.len() > MAX_DOCUMENT {
                return None;
            }
            text.replace_range(start..end, replacement);
        }
    }
    Some(text)
}

impl Opened {
    fn change(&mut self, uri: &str, version: &V, changes: &V) -> Option<V> {
        if let (Some(prev), Some(now)) = (self.version.as_i64(), version.as_i64())
            && now <= prev
        {
            return None;
        }
        let previous = (!self.needs_snapshot).then_some(self.document.src.as_str());
        self.version = version.clone();
        if let Some(text) = apply_edits(previous, changes) {
            self.document.src = text;
            self.needs_snapshot = false;
        } else {
            self.needs_snapshot = true;
            self.document.program = None;
        }
        Some(self.refresh(uri))
    }

    fn refresh(&mut self, uri: &str) -> V {
        if self.needs_snapshot {
            return json!({"jsonrpc":"2.0","method":"textDocument/publishDiagnostics",
                "params":{"uri":uri,"version":self.version,"diagnostics":[{
                    "range":range("",0,0),"severity":1,"source":"bfster",
                    "message":"edição inválida, reabra o arquivo para sincronizar"}]}});
        }
        let src = &self.document.src;
        let path = local_file(uri);
        let mut diagnostics = vec![];
        self.document.program = match crate::analyze_cached(
            src,
            path.as_deref().and_then(std::path::Path::parent),
            Some(&mut self.syntax),
        ) {
            Ok(program) => Some(program),
            Err(e) => {
                diagnostics.push(json!({"range":range(src,e.pos,e.len),"message":e.msg,"severity":1,"source":"bfster"}));
                None
            }
        };
        json!({"jsonrpc":"2.0","method":"textDocument/publishDiagnostics",
            "params":{"uri":uri,"diagnostics":diagnostics,"version":self.version}})
    }

    fn affected(&self, changes: &V) -> bool {
        // A previously invalid or missing module can become valid. Deletion,
        // alias redirection and package changes may affect resolution itself.
        if self.document.program.is_none() {
            return true;
        }
        let Some(events) = changes.as_array() else {
            return true;
        };
        events.iter().any(|change| {
            if change["type"] != 2 {
                return true;
            }
            let Some(path) = change["uri"].as_str().and_then(local_file) else {
                return true;
            };
            if path.file_name().is_some_and(|n| n == "bfster.lock") {
                return true;
            }
            path.canonicalize()
                .map_or(true, |p| self.syntax.depends_on(&p))
        })
    }
}

pub fn serve() -> io::Result<()> {
    let mut input = io::stdin().lock();
    let mut out = io::stdout().lock();
    let mut docs = HashMap::<String, Opened>::new();
    let mut shutdown = false;
    loop {
        let mut len = None;
        loop {
            let mut line = String::new();
            if input.read_line(&mut line)? == 0 {
                return Ok(());
            }
            if line.trim().is_empty() {
                break;
            }
            if let Some((key, v)) = line.split_once(':')
                && key.eq_ignore_ascii_case("content-length")
            {
                len = v.trim().parse::<usize>().ok();
            }
        }
        let mut data = vec![
            0;
            len.filter(|n| *n <= MAX_DOCUMENT)
                .ok_or(io::ErrorKind::InvalidData)?
        ];
        std::io::Read::read_exact(&mut input, &mut data)?;
        let msg: V = serde_json::from_slice(&data)?;
        let method = msg["method"].as_str().unwrap_or("");
        let p = &msg["params"];
        let doc = &p["textDocument"];
        let uri = doc["uri"].as_str().unwrap_or("");
        let id = &msg["id"];
        let result = match method {
            "initialize" => {
                json!({"capabilities":{"textDocumentSync":2,"hoverProvider":true,"definitionProvider":true,
                "renameProvider":{"prepareProvider":true},"referencesProvider":true,"documentFormattingProvider":true,"completionProvider":{}}})
            }
            "shutdown" => {
                shutdown = true;
                V::Null
            }
            "exit" => return Ok(()),
            _ if shutdown => V::Null,
            "textDocument/didOpen" | "textDocument/didChange" | "textDocument/didClose" => {
                let message = if method.ends_with("Close") {
                    docs.remove(uri);
                    json!({"jsonrpc":"2.0","method":"textDocument/publishDiagnostics",
                        "params":{"uri":uri,"diagnostics":[],"version":doc["version"]}})
                } else if method.ends_with("Change") {
                    let Some(open) = docs.get_mut(uri) else {
                        continue;
                    };
                    let Some(message) = open.change(uri, &doc["version"], &p["contentChanges"])
                    else {
                        continue;
                    };
                    message
                } else {
                    let open = docs.entry(uri.to_owned()).or_default();
                    open.needs_snapshot = false;
                    open.document.src = doc["text"].as_str().unwrap_or("").to_owned();
                    open.version = doc["version"].clone();
                    open.refresh(uri)
                };
                send(&mut out, message)?;
                continue;
            }
            "workspace/didChangeWatchedFiles" => {
                for (uri, open) in &mut docs {
                    if open.affected(&p["changes"]) {
                        send(&mut out, open.refresh(uri))?;
                    }
                }
                continue;
            }
            "textDocument/hover"
            | "textDocument/rename"
            | "textDocument/prepareRename"
            | "textDocument/references"
            | "textDocument/definition"
            | "textDocument/completion"
            | "textDocument/formatting" => docs
                .get(uri)
                .filter(|d| !d.needs_snapshot)
                .map(|d| d.document.query(method, p))
                .unwrap_or(V::Null),
            _ => {
                if !id.is_null() {
                    send(
                        &mut out,
                        json!({"jsonrpc":"2.0","id":id,"error":{"code":-32601,"message":"Método desconhecido"}}),
                    )?
                }
                continue;
            }
        };
        if !id.is_null() {
            send(&mut out, json!({"jsonrpc":"2.0","id":id,"result":result}))?
        }
    }
}

#[cfg(test)]
mod tests {
    use super::*;
    #[test]
    fn module_definition_in_unicode_directory() {
        let tmp = tempfile::tempdir().unwrap();
        let dir = tmp.path().join("módulos locais");
        std::fs::create_dir(&dir).unwrap();
        let file = dir.join("util.bfster");
        std::fs::write(&file, "// header\nfn value():i32{ret 4}").unwrap();
        let uri = file_uri(&dir.join("app.bfster"));
        let src = "use local::util\nfn main(){@::out(util::value())}";
        let doc = Document {
            src: src.into(),
            program: Some(analyze_doc(src, &uri).unwrap()),
        };
        let p = json!({"position":{"line":1,"character":24},"textDocument":{"uri":uri}});
        let loc = doc.query("textDocument/definition", &p);
        assert_eq!(loc[0]["uri"], file_uri(&file.canonicalize().unwrap()));
        assert_eq!(loc[0]["range"]["start"], json!({"line":1,"character":3}));
    }
    #[test]
    fn utf16_columns() {
        assert_eq!(position("a\n🧪á", 8), json!({"line":1,"character":3}));
    }
    #[test]
    fn references_respect_shadowing() {
        let src = "fn main(){val x=1; if true{val x=3; @::out(x)} @::out(x)}";
        let doc = Document {
            src: src.into(),
            program: Some(analyze(src).unwrap()),
        };
        let p = json!({"position":{"line":0,"character":14},"context":{"includeDeclaration":true}});
        let refs = doc.query("textDocument/references", &p);
        assert_eq!(refs.as_array().unwrap().len(), 2);
        assert_eq!(
            refs[1]["range"]["start"]["character"],
            src.rfind('x').unwrap()
        );
    }

    #[test]
    fn rename_rejects_captures_and_preserves_shadowing() {
        let src = "fn main(){val x=1; if true{val y=2; @::out(x)} @::out(x)}";
        let p = analyze(src).unwrap();
        for invalid in ["a+b", "true", "y", ""] {
            assert!(rename(&p, src, "uri", 14, invalid).is_null())
        }
        let edits = rename(&p, src, "uri", 14, "amount");
        assert_eq!(edits["changes"]["uri"].as_array().unwrap().len(), 3);
        let s = "hello\n🧪x";
        assert_eq!(offset(s, &json!({"line":1,"character":2})), Some(10));
    }

    #[test]
    fn function_reuse_matches_clean_analysis_after_each_edit() {
        let mut open = Opened::default();
        let uri = "file:///tmp/app.bfster";
        for (source, hits) in [
            ("fn f():i32{ret 1} fn main(){@::out(f()+1)}", 0),
            ("fn f():i32{ret 2} fn main(){@::out(f()+1)}", 1),
            ("fn f():i32{ret 2} fn main(){@::out(f()+1)}", 2),
            ("fn f():i64{ret 2} fn main(){@::out(f()+1)}", 1),
            ("fn f():i64{ret 2} fn main(){@::out(f()+)}", 1),
            ("fn f():i64{ret 2} fn main(){@::out(f()+1)}", 1),
            ("// 🧪\nfn f():i64{ret 2} fn main(){@::out(f()+1)}", 0),
            ("// 🧪\nfn f():i64{ret 2} fn main(){@::out(g()+1)}", 1),
        ] {
            open.document.src = source.to_owned();
            let msg = open.refresh(uri);
            assert_eq!(open.syntax.hits, hits, "{source}");
            let diagnostics = &msg["params"]["diagnostics"];
            match analyze(source) {
                Ok(clean) => {
                    assert_eq!(*diagnostics, json!([]));
                    let warm = open.document.program.as_ref().unwrap();
                    assert_eq!(
                        crate::backend::generate(warm, source),
                        crate::backend::generate(&clean, source)
                    );
                }
                Err(e) => {
                    assert!(open.document.program.is_none());
                    assert_eq!(diagnostics[0]["message"], e.msg);
                    assert_eq!(diagnostics[0]["range"], range(source, e.pos, e.len));
                }
            }
        }
    }

    #[test]
    fn watch_transitive_module_rechecks_types_and_refreshes_navigation() {
        let tmp = tempfile::tempdir().unwrap();
        let root = tmp.path().canonicalize().unwrap();
        let uri = file_uri(&root.join("main.bfster"));
        let mid = root.join("middle.bfster");
        let leaf = root.join("leaf.bfster");
        std::fs::write(&mid, "use local::leaf\nfn get():i32{ret leaf::n()}").unwrap();
        std::fs::write(&leaf, "fn n():i32{ret 1}").unwrap();
        let mut open = Opened::default();
        open.document.src = "use local::middle\nfn main(){@::out(middle::get())}".into();
        open.version = json!(7);
        let msg = open.refresh(&uri);
        assert_eq!(msg["params"]["diagnostics"], json!([]));
        assert!(open.affected(&json!([{"uri":file_uri(&leaf),"type":2}])));
        assert!(open.affected(&json!([{"uri":file_uri(&mid),"type":2}])));
        let other = root.join("other.bfster");
        std::fs::write(&other, "").unwrap();
        assert!(!open.affected(&json!([{"uri":file_uri(&other),"type":2}])));
        std::fs::write(&leaf, "fn n():i64{ret 2}").unwrap();
        let msg = open.refresh(&uri);
        assert_eq!(open.syntax.hits, 2);
        assert!(open.document.program.is_none());
        let err = analyze_doc(&open.document.src, &uri).err().unwrap();
        assert_eq!(msg["params"]["diagnostics"][0]["message"], err.msg);
        assert_eq!(msg["params"]["version"], 7);
        std::fs::write(&leaf, "fn n():i32{ret 7}").unwrap();
        std::fs::write(
            &mid,
            "use local::leaf\n// novo\nfn get():i32{ret leaf::n()}",
        )
        .unwrap();
        assert_eq!(open.refresh(&uri)["params"]["diagnostics"], json!([]));
        let p = json!({"position":{"line":1,"character":26},"textDocument":{"uri":uri}});
        let loc = open.document.query("textDocument/definition", &p);
        assert_eq!(loc[0]["uri"], file_uri(&mid));
        assert_eq!(loc[0]["range"]["start"], json!({"line":2,"character":3}));
        std::fs::remove_file(&leaf).unwrap();
        assert!(open.affected(&json!([{"uri":file_uri(&leaf),"type":3}])));
        open.refresh(&uri);
        assert!(open.document.program.is_none());
    }

    fn edit(line: usize, start: usize, end: usize, text: &str) -> V {
        json!({"range":{"start":{"line":line,"character":start},"end":{"line":line,"character":end}},"text":text})
    }
    #[test]
    fn ranges_follow_previous_edits_and_utf16_boundaries() {
        let src = "🌱a\r\ntexto";
        let changes = json!([edit(0, 2, 3, "xyz"), edit(0, 5, 5, "!"), edit(1, 1, 5, "á")]);
        assert_eq!(apply_edits(Some(src), &changes).unwrap(), "🌱xyz!\r\ntá");
        let join = json!([{"range":{"start":{"line":0,"character":3},"end":{"line":1,"character":2}},"text":" " }]);
        assert_eq!(apply_edits(Some(src), &join).unwrap(), "🌱a xto");
        assert!(apply_edits(Some(src), &json!([edit(0, 1, 2, "x")])).is_none());
        assert!(apply_edits(Some(src), &json!([edit(0, 3, 2, "x")])).is_none());
        assert!(apply_edits(Some(src), &json!([edit(3, 0, 1, "x")])).is_none());
    }

    #[test]
    fn stale_versions_and_invalid_batches_cannot_replace_the_last_valid_snapshot() {
        let uri = "file:///main.bfster";
        let mut open = Opened::default();
        let valid = json!([{"text":"fn main(){}"}]);
        open.change(uri, &json!(1), &valid).unwrap();
        let bad = json!([edit(0, 0, 1, "g"), edit(3, 0, 1, "")]);
        open.change(uri, &json!(3), &bad).unwrap();
        assert!(open.needs_snapshot && open.document.program.is_none());
        assert_eq!(open.document.src, "fn main(){}");
        assert!(open.change(uri, &json!(2), &valid).is_none());
        open.change(uri, &json!(4), &json!([edit(0, 0, 1, "a")]))
            .unwrap();
        assert!(open.needs_snapshot);
        let msg = open
            .change(
                uri,
                &json!(5),
                &json!([{"text":"fn bad(){}"},{"text":"fn main(){}"}]),
            )
            .unwrap();
        assert_eq!(msg["params"]["diagnostics"], json!([]));
        assert!(open.document.program.is_some());
        assert!(!open.needs_snapshot);
    }
}
