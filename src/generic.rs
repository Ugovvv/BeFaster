//! Monomorphization before AST construction. Only named, explicitly supplied
//! types are accepted. The work list interns each specialization once.
use crate::{Result, lexer::Token};
use std::collections::{HashMap, HashSet};

fn arguments(ts: &[Token], i: usize) -> Result<(Vec<String>, usize)> {
    let mut names = vec![];
    let mut j = i + 2;
    loop {
        let Some(t) = ts.get(j).filter(|t| t.name()) else {
            return Err(ts[i].err("esperava parâmetro de tipo"));
        };
        names.push(t.text.clone());
        j += 1;
        match ts.get(j).map(|t| t.text.as_str()) {
            Some(">") => return Ok((names, j + 1)),
            Some(",") => j += 1,
            _ => return Err(t.err("esperava ',' ou '>' na lista de tipos")),
        }
    }
}

struct Template {
    params: Vec<String>,
    body: Vec<Token>,
}
#[derive(Default)]
struct Registry {
    templates: HashMap<String, Template>,
    seen: HashSet<String>,
    work: Vec<(Token, Vec<String>, String)>,
}
impl Registry {
    fn intern(&mut self, t: &Token, params: Vec<String>) -> Result<String> {
        let key = format!("{}<{}>", t.text, params.join(","));
        if key.len() > 4096 || self.work.len() >= 512 && !self.seen.contains(&key) {
            return Err(t.err("limite de especializações excedido"));
        }
        if self.seen.insert(key.clone()) {
            self.work.push((t.clone(), params, key.clone()));
        }
        Ok(key)
    }
    fn instance(&mut self, ts: &[Token], i: usize, depth: usize) -> Result<(String, usize)> {
        if depth > 32 {
            return Err(ts[i].err("tipos genéricos muito profundos"));
        }
        let mut j = i + 2;
        let mut params = vec![];
        loop {
            let Some(arg) = ts.get(j).filter(|t| t.name()) else {
                return Err(ts[i].err("esperava argumento de tipo"));
            };
            if ts.get(j + 1).is_some_and(|t| t.text == "<") {
                let (key, end) = self.instance(ts, j, depth + 1)?;
                params.push(key);
                j = end;
            } else {
                params.push(arg.text.clone());
                j += 1;
            }
            match ts.get(j).map(|t| t.text.as_str()) {
                Some(">") => return Ok((self.intern(&ts[i], params)?, j + 1)),
                Some(",") => j += 1,
                _ => return Err(arg.err("esperava ',' ou '>' na lista de tipos")),
            }
        }
    }
    fn expand(&mut self, ts: Vec<Token>) -> Result<Vec<Token>> {
        let mut out = Vec::with_capacity(ts.len());
        let mut i = 0;
        while i < ts.len() {
            let t = &ts[i];
            if (self.templates.contains_key(&t.text)
                || matches!(t.text.as_str(), "Option" | "Result"))
                && ts
                    .get(i + 1)
                    .is_some_and(|v| v.text == "<" && v.pos == t.pos + t.text.len())
            {
                let (key, end) = self.instance(&ts, i, 0)?;
                out.push(Token::new(t.pos, &key));
                i = end;
            } else {
                out.push(t.clone());
                i += 1;
            }
        }
        Ok(out)
    }
}

pub fn specialize(tokens: Vec<Token>) -> Result<Vec<Token>> {
    let mut registry = Registry::default();
    for w in tokens.windows(3) {
        if w[0].text != "@" || w[1].text != "::" {
            continue;
        }
        let t = &w[2];
        let payload = match t.text.as_str() {
            "try_read_file" | "try_read_limit" | "try_concat" | "try_substring" | "try_clone" => {
                "String"
            }
            "parse_i32" | "try_write_file" | "try_append_file" | "receive" | "try_pool" => "i32",
            _ => continue,
        };
        registry.intern(
            &Token::new(t.pos, "Result"),
            vec![payload.into(), "i32".into()],
        )?;
    }
    if registry.work.is_empty() && !tokens.windows(2).any(|w| w[1].text == "<" && w[0].name()) {
        return Ok(tokens);
    }
    let mut plain = vec![];
    let mut i = 0;
    while i < tokens.len() {
        if matches!(tokens[i].text.as_str(), "fn" | "struct" | "enum")
            && tokens.get(i + 2).is_some_and(|v| v.text == "<")
        {
            let name = &tokens[i + 1];
            let (params, j) = arguments(&tokens, i + 1)?;
            if params.iter().collect::<HashSet<_>>().len() != params.len()
                || params.iter().any(|p| !p.as_bytes()[0].is_ascii_uppercase())
                || matches!(name.text.as_str(), "Option" | "Result" | "Vec" | "main")
            {
                return Err(
                    name.err("parâmetros de tipo duplicados, reservados ou sem inicial maiúscula")
                );
            }
            let mut end = j;
            let mut depth = 0;
            loop {
                let Some(t) = tokens.get(end) else {
                    return Err(name.err("declaração genérica incompleta"));
                };
                end += 1;
                if t.text == "{" {
                    depth += 1;
                }
                if t.text == "}" {
                    if depth == 0 {
                        return Err(t.err("bloco genérico inválido"));
                    }
                    depth -= 1;
                    if depth == 0 {
                        break;
                    }
                }
            }
            let mut body = tokens[i..i + 2].to_vec();
            body.extend_from_slice(&tokens[j..end]);
            if registry
                .templates
                .insert(name.text.clone(), Template { params, body })
                .is_some()
            {
                return Err(name.err("declaração genérica duplicada"));
            }
            i = end;
            if tokens.get(i).is_some_and(|t| t.text == ";") {
                i += 1;
            }
        } else {
            plain.push(tokens[i].clone());
            i += 1;
        }
    }
    let mut result = registry.expand(plain)?;
    let mut types = vec![];
    let mut functions = vec![];
    let mut index = 0;
    while index < registry.work.len() {
        let (name, args, key) = registry.work[index].clone();
        index += 1;
        let bad = || name.err("quantidade incorreta de argumentos de tipo");
        if let Some(template) = registry.templates.get(&name.text) {
            if template.params.len() != args.len() {
                return Err(bad());
            }
            let mut body = template.body.clone();
            body[1].text = key;
            for t in &mut body[2..] {
                if let Some(p) = template.params.iter().position(|v| v == &t.text) {
                    t.text = args[p].clone();
                }
            }
            if body[0].text == "fn" {
                body[1].pos = name.pos;
                functions.extend(registry.expand(body)?);
            } else {
                types.extend(registry.expand(body)?);
            }
        } else {
            let fields = match (name.text.as_str(), args.as_slice()) {
                ("Option", [a]) => vec!["Some", "(", a, ")", ",", "None"],
                ("Result", [a, b]) => vec!["Ok", "(", a, ")", ",", "Err", "(", b, ")"],
                _ => return Err(bad()),
            };
            for w in ["enum", key.as_str(), "{"]
                .into_iter()
                .chain(fields)
                .chain(["}"])
            {
                types.push(Token::new(name.pos, w));
            }
        }
    }
    let j = result
        .iter()
        .position(|t| t.text == "fn")
        .unwrap_or(result.len() - 1);
    result.splice(j..j, types.into_iter().chain(functions));
    Ok(result)
}
