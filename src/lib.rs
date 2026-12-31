mod generic;
mod modules;
pub mod native;
pub mod packages;
mod generated {
    include!(concat!(env!("OUT_DIR"), "/generated.rs"));
}
pub mod backend;
pub mod check;
pub mod expand;
pub mod fold;
pub mod hir;
pub mod lexer;
pub mod lsp;
pub mod mir;
pub mod parser;
pub mod profile;
mod replace;
mod semantic;
pub use replace::replace;

#[derive(Debug)]
pub struct Error {
    pub pos: usize,
    pub len: usize,
    pub msg: String,
}
pub type Result<T> = std::result::Result<T, Error>;

pub fn analyze(source: &str) -> Result<hir::Program> {
    analyze_at(source, None)
}
pub fn analyze_at(source: &str, dir: Option<&std::path::Path>) -> Result<hir::Program> {
    analyze_cached(source, dir, None)
}
fn analyze_cached(
    source: &str,
    dir: Option<&std::path::Path>,
    cache: Option<&mut parser::Cache>,
) -> Result<hir::Program> {
    analyze_request(source, dir, cache, &mut profile::Trace::default(), None)
}
pub fn analyze_traced(
    source: &str,
    dir: Option<&std::path::Path>,
    trace: &mut profile::Trace,
) -> Result<hir::Program> {
    analyze_request(source, dir, None, trace, None)
}
pub struct CheckReport {
    pub functions: usize,
    pub reachable: usize,
    pub gc_site: Option<usize>,
}
/// This API deliberately cannot return HIR. Full analysis, including
/// --no-files, always uses a separate cache namespace.
pub fn check_report(
    source: &str,
    dir: Option<&std::path::Path>,
    trace: &mut profile::Trace,
) -> Result<CheckReport> {
    let mut functions = 0;
    let p = analyze_request(source, dir, None, trace, Some(&mut functions))?;
    Ok(CheckReport {
        functions,
        reachable: p.reachable.len(),
        gc_site: p.gc_site,
    })
}
fn analyze_request(
    source: &str,
    dir: Option<&std::path::Path>,
    mut cache: Option<&mut parser::Cache>,
    trace: &mut profile::Trace,
    summary: Option<&mut usize>,
) -> Result<hir::Program> {
    if let Some(c) = cache.as_deref_mut() {
        c.begin();
    }
    trace.enter("lex");
    let tokens = lexer::lex(source)?;
    trace.count("tokens", tokens.len());
    trace.enter("parse");
    let mut ast = parser::parse_with_cache(tokens, cache.as_deref_mut(), std::path::Path::new(""))?;
    trace.enter("modules");
    let offset = source.len() + 1 + parser::STD.iter().map(|(_, s)| s.len() + 1).sum::<usize>();
    let mut files = modules::load(&mut ast, dir, offset, cache)?;
    // Nested generic calls can share their original source position in
    // several specializations. Keep emitted function IDs globally unique.
    let mut ids = std::collections::HashSet::new();
    for (i, f) in ast.functions.iter_mut().enumerate() {
        if !ids.insert(f.name.pos) {
            f.name.pos = usize::MAX - i;
        }
    }
    trace.count("functions", ast.functions.len());
    trace.count("modules", files.len());
    trace.enter("signatures");
    let quick = summary.is_some();
    if let Some(size) = summary {
        *size = ast.functions.len();
    }
    let mut program = check::check_traced(ast, trace, quick).map_err(|e| {
        if let Some((span, name, path, src)) = files.iter().find(|(r, ..)| r.contains(&e.pos)) {
            let mut error = e;
            error.pos -= span.start;
            return name.err(diagnostic(&path.to_string_lossy(), src, &error));
        }
        if e.pos > source.len() {
            lexer::Token::new(0, "").err(format!("biblioteca: {}", e.msg))
        } else {
            e
        }
    })?;
    if let Some(site) = program.gc_site
        && site > source.len()
    {
        program.gc_site = Some(
            files
                .iter()
                .find(|(r, ..)| r.contains(&site))
                .map_or(0, |(_, name, ..)| name.pos),
        );
    }
    trace.enter("locations");
    trace.count("reachable", program.reachable.len());
    if quick {
        return Ok(program);
    }
    // Imports are completed in postorder, specializations can reorder names.
    // Walk the two sorted sets once, without rescanning every source prefix.
    if !files.is_empty() {
        files.sort_unstable_by_key(|(span, ..)| span.start);
        let mut names: Vec<_> = program
            .functions
            .iter()
            .map(|f| &f.name)
            .filter(|t| t.pos >= offset)
            .collect();
        names.sort_unstable_by_key(|t| t.pos);
        let mut names = names.into_iter().peekable();
        for (span, _, path, src) in files {
            let (mut start, mut line, mut column) = (0, 0, 0);
            while let Some(&name) = names.peek() {
                if name.pos >= span.end {
                    break;
                }
                names.next();
                if name.pos < span.start {
                    continue;
                }
                let end = name.pos - span.start;
                for ch in src[start..end].chars() {
                    if ch == '\n' {
                        line += 1;
                        column = 0;
                    } else {
                        column += ch.len_utf16();
                    }
                }
                start = end;
                program.external.insert(
                    name.pos,
                    hir::Definition {
                        path: path.clone(),
                        line,
                        column,
                        len: name.text.rsplit("::").next().unwrap().len(),
                    },
                );
            }
        }
    }
    program.symbols.retain(|s| s.token.pos < source.len());
    trace.enter("dispatch");
    Ok(program)
}
pub fn line_col(source: &str, pos: usize) -> (usize, usize) {
    let prefix = &source[..pos];
    (
        prefix.bytes().filter(|b| *b == b'\n').count() + 1,
        prefix.rsplit('\n').next().unwrap().chars().count() + 1,
    )
}
pub fn diagnostic(path: &str, source: &str, e: &Error) -> String {
    let (line, col) = line_col(source, e.pos);
    let excerpt = source.split('\n').nth(line - 1).unwrap_or("");
    let pad: String = excerpt
        .chars()
        .take(col - 1)
        .map(|c| if c == '\t' { c } else { ' ' })
        .collect();
    format!("{path}:{line}:{col}: erro: {}\n{excerpt}\n{pad}^", e.msg)
}

pub fn format(source: &str) -> Result<String> {
    let mut comments = vec![];
    let tokens = lexer::lex_comments(source, Some(&mut comments))?;
    let mut spans = comments.iter().peekable();
    parser::parse(tokens.clone())?;
    let mut depth = 0usize;
    let mut i = 0;
    let mut start = 0;
    let mut out = String::new();
    for line in source.split_inclusive('\n') {
        let end = start + line.len();
        let mut first = true;
        let mut padding = depth;
        while i < tokens.len() && tokens[i].pos < end {
            let tok = &tokens[i];
            if tok.text == "}" {
                depth = depth.saturating_sub(1)
            }
            if first {
                padding = depth
            }
            if tok.text == "{" {
                depth += 1
            }
            if tok.text != "}" || source[tok.pos..].starts_with('}') {
                first = false
            }
            i += 1;
        }
        // A block can contain a drawing or a table. Keep entire touched
        // lines, including their original CRLF and significant trailing spaces.
        while spans.peek().is_some_and(|span| span.end <= start) {
            spans.next();
        }
        if spans.peek().is_some_and(|span| span.start < end) {
            out.push_str(line);
            start = end;
            continue;
        }
        if !line.trim().is_empty() {
            out.push_str(&"    ".repeat(padding));
            out.push_str(line.trim())
        }
        out.push('\n');
        start = end;
    }
    let after = lexer::lex(&out)?;
    if tokens
        .iter()
        .map(|t| &t.text)
        .ne(after.iter().map(|t| &t.text))
    {
        return Err(lexer::Token::new(0, "").err("formatação alteraria os blocos"));
    }
    Ok(out)
}
