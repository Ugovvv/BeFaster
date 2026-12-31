#[cfg(feature = "body-parser")]
mod binding;
#[cfg(feature = "body-parser")]
mod body;
mod cache;
mod headers;
use crate::{Result, lexer::Token};
pub(crate) use cache::Cache;
use headers::{Header, Mode};

#[derive(Debug, Clone, serde::Serialize)]
pub struct Function {
    pub name: Token,
    pub params: Vec<(Token, Token)>,
    pub result: Option<Token>,
    pub body: Block,
}
pub type Block = Vec<Stmt>;
#[derive(Debug, Clone, serde::Serialize)]
pub struct Arm {
    pub name: Token,
    pub binding: Option<Token>,
    pub body: Block,
}
#[derive(Debug, Clone, serde::Serialize)]
pub enum Stmt {
    Let(Token, Token, Option<Token>, Expr),
    Try(Token, Token, Expr),
    Assign(Token, Token, Expr),
    Write(Expr, Token, Expr),
    Expr(Expr),
    Out(Vec<Expr>, bool),
    Assert(Expr),
    If(Expr, Block, Block),
    Chain(Vec<(Expr, Block)>, Block),
    While(Expr, Block),
    For(Token, Expr, Expr, bool, Block),
    Return(Token, Option<Expr>),
    Jump(Token),
    Match(Token, Vec<Arm>),
}
#[derive(Debug, Clone, serde::Serialize)]
pub struct Expr {
    pub token: Token,
    pub kind: Kind,
}
#[derive(Debug, Clone, serde::Serialize)]
pub enum Kind {
    Atom,
    Array(Vec<Expr>, Option<Box<Expr>>),
    Index(Box<Expr>),
    Slice(Box<Expr>, Box<Expr>),
    Call(Vec<Expr>),
    Unary(Box<Expr>),
    Binary(Box<Expr>, Box<Expr>),
}

struct Parser {
    tokens: Vec<Token>,
    i: usize,
    depth: usize,
    expr_nodes: usize,
}
pub const STD: &[(&str, &str)] = &[
    ("graph", include_str!("../std/graph.bfster")),
    ("geometry", include_str!("../std/geometry.bfster")),
    ("matrix", include_str!("../std/matrix.bfster")),
    ("text", include_str!("../std/text.bfster")),
    ("signal", include_str!("../std/signal.bfster")),
    ("sequence", include_str!("../std/sequence.bfster")),
    ("array", include_str!("../std/array.bfster")),
    ("math", include_str!("../std/math.bfster")),
    ("stats", include_str!("../std/stats.bfster")),
    ("search", include_str!("../std/search.bfster")),
];
pub struct Unit {
    pub functions: Vec<Function>,
    pub types: Vec<Declaration>,
    pub imports: Vec<(Token, Token)>,
}
#[derive(serde::Serialize)]
pub struct Declaration {
    pub name: Token,
    pub members: Vec<(Token, Option<Token>)>,
    pub enumeration: bool,
}
pub fn parse(tokens: Vec<Token>) -> Result<Unit> {
    parse_with_cache(tokens, None, std::path::Path::new(""))
}
pub(crate) fn parse_with_cache(
    tokens: Vec<Token>,
    mut cache: Option<&mut Cache>,
    path: &std::path::Path,
) -> Result<Unit> {
    if let Some(cache) = cache.as_deref_mut() {
        cache.module(path);
    }
    let tokens = crate::generic::specialize(tokens)?;
    let mut types = vec![];
    let mut imports = vec![];
    let mut offset = tokens.last().unwrap().pos + 1;
    let mut p = Parser {
        tokens,
        i: 0,
        depth: 0,
        expr_nodes: 0,
    };
    let mut fns = vec![];
    let mut modules = std::collections::HashSet::new();
    while p.eat("use") {
        let namespace = p.ident()?;
        if !matches!(namespace.text.as_str(), "std" | "local" | "lib" | "pkg") {
            return Err(namespace.err("esperava std, local, lib ou pkg"));
        }
        p.need("::")?;
        let name = p.ident()?;
        if !modules.insert(name.text.clone()) {
            return Err(name.err("biblioteca já importada"));
        }
        if !p.at("") {
            p.need(";")?
        }
        imports.push((namespace.clone(), name.clone()));
        if namespace.text != "std" {
            continue;
        }
        let (_, source) = STD
            .iter()
            .find(|(k, _)| *k == name.text)
            .ok_or_else(|| name.err("biblioteca desconhecida, consulte bfster std"))?;
        let mut library = crate::lexer::lex(source)?;
        // Built-in modules are leaves. IDs outside the user's file are reserved
        // for library symbols and never become editable ranges in the LSP.
        for token in &mut library {
            token.pos += offset
        }
        offset += source.len() + 1;
        for mut f in parse(library)?.functions {
            f.name.text = format!("{}::{}", name.text, f.name.text);
            fns.push(f);
        }
    }
    while p.at("struct") || p.at("enum") {
        let enumeration = p.take().text == "enum";
        let Header { name, members, .. } = p.header(if enumeration {
            Mode::Enum
        } else {
            Mode::Struct
        })?;
        if members.is_empty() {
            return Err(name.err("tipo vazio"));
        }
        p.eat(";");
        types.push(Declaration {
            name,
            members,
            enumeration,
        });
    }
    while !p.at("") {
        fns.push(match cache.as_deref_mut() {
            Some(cache) => cache.function(&mut p, path)?,
            None => p.function()?,
        });
    }
    Ok(Unit {
        functions: fns,
        types,
        imports,
    })
}
impl Parser {
    fn function(&mut self) -> Result<Function> {
        self.need("fn")?;
        let Header {
            name,
            members,
            result,
        } = self.header(Mode::Function)?;
        let params = members
            .into_iter()
            .map(|(id, t)| (id, t.expect("parâmetro tipado pelo núcleo")))
            .collect();
        let body = self.block()?;
        Ok(Function {
            name,
            params,
            result,
            body,
        })
    }
    fn cur(&self) -> &Token {
        &self.tokens[self.i]
    }
    fn at(&self, s: &str) -> bool {
        self.cur().text == s
    }
    fn take(&mut self) -> Token {
        let t = self.cur().clone();
        self.i += 1;
        t
    }
    fn eat(&mut self, s: &str) -> bool {
        if self.at(s) {
            self.i += 1;
            true
        } else {
            false
        }
    }
    fn need(&mut self, s: &str) -> Result<()> {
        if self.eat(s) {
            Ok(())
        } else {
            Err(self.cur().err(format!("esperava '{s}'")))
        }
    }
    fn ident(&mut self) -> Result<Token> {
        if self.cur().name() {
            Ok(self.take())
        } else {
            Err(self.cur().err("esperava identificador"))
        }
    }
    #[cfg(not(feature = "body-parser"))]
    fn type_name(&mut self) -> Result<Token> {
        let pos = self.cur().pos;
        let prefix = if self.eat("&") {
            if self.eat("mut") { "&mut " } else { "&" }
        } else {
            ""
        };
        let mut base = self.ident()?;
        if base.text == "Vec" && self.eat("<") {
            let elem = self.ident()?;
            if self.cur().text == ">=" {
                let pos = self.cur().pos;
                self.tokens[self.i] = Token::new(pos + 1, "=");
            } else {
                self.need(">")?;
            }
            base.text = format!("Vec<{}>", elem.text);
        }
        let suffix = if self.eat("[") {
            self.need("]")?;
            "[]"
        } else {
            ""
        };
        Ok(Token::new(pos, &format!("{prefix}{}{suffix}", base.text)))
    }
    fn enter(&mut self) -> Result<()> {
        self.depth += 1;
        if self.depth > 80 {
            Err(self.cur().err("aninhamento excessivo"))
        } else {
            Ok(())
        }
    }
    #[cfg(not(feature = "body-parser"))]
    fn block(&mut self) -> Result<Block> {
        self.enter()?;
        self.need("{")?;
        let mut stmts = vec![];
        let mut ordinal = 0;
        while !self.eat("}") {
            if self.at("") {
                return Err(self.cur().err("bloco sem fechamento"));
            }
            if self.eat(";") {
                continue;
            }
            let stmt = if self.eat("if") {
                ordinal += 1;
                self.condition(Some(ordinal))?
            } else {
                self.stmt()?
            };
            if !matches!(
                stmt,
                Stmt::If(..) | Stmt::Chain(..) | Stmt::While(..) | Stmt::For(..) | Stmt::Match(..)
            ) && !self.at("}")
                && !self.eat(";")
            {
                return Err(self.cur().err("esperava fim da instrução"));
            }
            stmts.push(stmt);
        }
        self.depth -= 1;
        Ok(stmts)
    }
    #[cfg(not(feature = "body-parser"))]
    fn match_arms(&mut self) -> Result<Stmt> {
        let value = self.ident()?;
        self.need("{")?;
        let mut arms = vec![];
        while !self.eat("}") {
            let name = self.ident()?;
            let binding = if self.eat("(") {
                let id = self.ident()?;
                self.need(")")?;
                Some(id)
            } else {
                None
            };
            arms.push(Arm {
                name,
                binding,
                body: self.block()?,
            });
            self.eat(",");
            self.eat(";");
        }
        Ok(Stmt::Match(value, arms))
    }
    #[cfg(not(feature = "body-parser"))]
    fn stmt(&mut self) -> Result<Stmt> {
        let t = self.cur().clone();
        match t.text.as_str() {
            "match" => {
                self.take();
                self.match_arms()
            }
            "val" | "mut" | "const" => {
                self.take();
                let id = self.ident()?;
                let ty = if self.eat(":") {
                    Some(self.type_name()?)
                } else {
                    None
                };
                self.need("=")?;
                if self.at("try") {
                    let site = self.take();
                    if t.text != "val" || ty.is_some() {
                        return Err(site.err("use val nome = try expressão"));
                    }
                    return Ok(Stmt::Try(site, id, self.expression()?));
                }
                Ok(Stmt::Let(t, id, ty, self.expression()?))
            }
            "ret" => {
                self.take();
                Ok(Stmt::Return(
                    t,
                    if self.at("}") || self.at(";") {
                        None
                    } else {
                        Some(self.expression()?)
                    },
                ))
            }
            "brk" | "cont" => Ok(Stmt::Jump(self.take())),
            "loop" | "while" => {
                self.take();
                let cond = if t.text == "loop" {
                    Expr {
                        token: Token::new(t.pos, "true"),
                        kind: Kind::Atom,
                    }
                } else {
                    self.expression()?
                };
                Ok(Stmt::While(cond, self.block()?))
            }
            "for" => {
                self.take();
                let id = self.ident()?;
                self.need("in")?;
                let start = self.expression()?;
                let incl = self.eat("..=");
                if !incl {
                    self.need("..")?
                }
                Ok(Stmt::For(
                    id,
                    start,
                    self.expression()?,
                    incl,
                    self.block()?,
                ))
            }
            "@" if self
                .tokens
                .get(self.i + 2)
                .is_some_and(|v| matches!(v.text.as_str(), "out" | "write")) =>
            {
                self.take();
                self.need("::")?;
                let newline = self.take().text == "out";
                self.output(newline)
            }
            "assert" => {
                self.take();
                self.need("(")?;
                let e = self.expression()?;
                self.need(")")?;
                Ok(Stmt::Assert(e))
            }
            _ if t.name()
                && matches!(
                    self.tokens[self.i + 1].text.as_str(),
                    "=" | "+=" | "-=" | "*=" | "/=" | "%="
                ) =>
            {
                self.take();
                Ok(Stmt::Assign(t, self.take(), self.expression()?))
            }
            _ => {
                let e = self.expression()?;
                if matches!(
                    self.cur().text.as_str(),
                    "=" | "+=" | "-=" | "*=" | "/=" | "%="
                ) {
                    let op = self.take();
                    return Ok(Stmt::Write(e, op, self.expression()?));
                }
                if !matches!(e.kind, Kind::Call(_)) {
                    return Err(t.err("esperava chamada ou atribuição"));
                }
                Ok(Stmt::Expr(e))
            }
        }
    }
    fn condition(&mut self, mut ordinal: Option<usize>) -> Result<Stmt> {
        self.enter()?;
        let mut arms = Vec::new();
        let tail = loop {
            let cond = self.expression()?;
            let yes = self.block()?;
            #[cfg(feature = "body-parser")]
            let next = self.step(&mut [5, 0, 0])?;
            #[cfg(not(feature = "body-parser"))]
            let next = if self.eat("elif") {
                22
            } else if self.eat("else") {
                if self.eat("if") { 22 } else { 23 }
            } else if self.at("<<") {
                24
            } else {
                25
            };
            arms.push((cond, yes));
            match next {
                22 => ordinal = None,
                23 => break self.block()?,
                24 => break self.push_branch(ordinal, &arms.last().unwrap().1)?,
                25 => break vec![],
                _ => return Err(self.cur().err("ação inválida após if")),
            }
        };
        self.depth -= 1;
        if arms.len() == 1 {
            let (cond, yes) = arms.pop().unwrap();
            Ok(Stmt::If(cond, yes, tail))
        } else {
            Ok(Stmt::Chain(arms, tail))
        }
    }
    fn output(&mut self, newline: bool) -> Result<Stmt> {
        if self.at("[") {
            return Err(self
                .cur()
                .err("@::out[n] só substitui uma saída dentro de Push"));
        }
        let args = if self.at("<<") {
            let mut args = vec![];
            while self.eat("<<") {
                args.push(self.expression()?)
            }
            args
        } else {
            self.need("(")?;
            self.expr_nodes = 0;
            self.arguments()?
        };
        Ok(Stmt::Out(args, newline))
    }
    // Each pushed branch starts from the same template. Only output statements
    // can be cloned. Their token positions still refer to the source expressions.
    fn push_branch(&mut self, ordinal: Option<usize>, source: &Block) -> Result<Block> {
        self.enter()?;
        let site = self.take();
        self.need(">")?;
        if source.is_empty() {
            return Err(site.err("Push requer um bloco com saídas"));
        }
        if source.iter().any(|s| !matches!(s, Stmt::Out(..))) {
            return Err(site.err("Push aceita apenas saídas @::out ou @::write"));
        }
        let legacy = self.eat("<");
        let condition = if legacy {
            let n = ordinal
                .ok_or_else(|| site.err("Push numerado exige o if imediatamente anterior"))?;
            if self.cur().text.parse::<usize>() != Ok(n) {
                return Err(self
                    .cur()
                    .err(format!("Push requer o if imediatamente anterior <{n}if>")));
            }
            self.take();
            for s in ["if", ">", "to", "<", "else", ">"] {
                self.need(s)?
            }
            None
        } else if self.eat("elif") {
            Some(self.expression()?)
        } else {
            self.need("else")?;
            None
        };
        self.need("{")?;
        let mut slots = vec![-1; source.len()];
        let mut edits = vec![];
        let mut appended = vec![];
        while !self.eat("}") {
            if self.eat(";") {
                continue;
            }
            let token = self.cur().clone();
            let (idx, stmt) = if legacy && self.eat("!=") {
                self.need("toprint")?;
                (Some(source.len() - 1), self.output(true)?)
            } else {
                self.need("@")?;
                self.need("::")?;
                let nl = if self.eat("write") {
                    false
                } else {
                    self.need("out")?;
                    true
                };
                let idx = if self.eat("[") {
                    let n = self
                        .cur()
                        .text
                        .parse::<usize>()
                        .ok()
                        .filter(|n| (1..=source.len()).contains(n))
                        .ok_or_else(|| {
                            self.cur()
                                .err(format!("posição de saída fora de 1..={}", source.len()))
                        })?;
                    self.take();
                    self.need("]")?;
                    Some(n - 1)
                } else {
                    None
                };
                (idx, self.output(nl)?)
            };
            match crate::native::push_slot(&mut slots, idx.map_or(0, |n| n + 1), edits.len()) {
                0 => appended.push(stmt),
                1 => edits.push(Some(stmt)),
                _ => return Err(token.err("saída já substituída neste Push")),
            }
            if !self.at("}") {
                self.need(";")?
            }
        }
        let result = source
            .iter()
            .zip(slots)
            .map(|(old, slot)| {
                if slot < 0 {
                    old.clone()
                } else {
                    edits[slot as usize].take().unwrap()
                }
            })
            .chain(appended)
            .collect();
        let expanded = if let Some(cond) = condition {
            let no = if self.at("<<") {
                self.push_branch(None, source)?
            } else if self.eat("else") {
                self.block()?
            } else if self.eat("elif") {
                vec![self.condition(None)?]
            } else {
                vec![]
            };
            vec![Stmt::If(cond, result, no)]
        } else {
            result
        };
        self.depth -= 1;
        Ok(expanded)
    }
    fn arguments(&mut self) -> Result<Vec<Expr>> {
        Ok(self.sequence(false)?.0)
    }

    // Siblings share a parent but never nest inside one another. Charge
    // the largest child back to the parent, including nested calls.
    fn sequence(&mut self, array: bool) -> Result<(Vec<Expr>, Option<Box<Expr>>)> {
        let close = if array { "]" } else { ")" };
        let mut values = Vec::new();
        if self.eat(close) {
            return Ok((values, None));
        }
        let parent = self.expr_nodes;
        let mut peak = parent;
        let mut count = None;
        loop {
            self.expr_nodes = parent;
            values.push(self.expr(0)?);
            peak = peak.max(self.expr_nodes);
            #[cfg(feature = "body-parser")]
            let action =
                self.step(&mut [if array { 7 } else { 6 }, values.len().min(2) as i32, 0])?;
            #[cfg(not(feature = "body-parser"))]
            let action = if self.eat(close) {
                27
            } else if self.eat(",") {
                if self.eat(close) { 27 } else { 28 }
            } else if array && values.len() == 1 && self.eat(";") {
                29
            } else {
                30
            };
            match action {
                27 => break,
                28 => continue,
                29 => {
                    self.expr_nodes = parent;
                    count = Some(Box::new(self.expr(0)?));
                    peak = peak.max(self.expr_nodes);
                    self.need(close)?;
                    break;
                }
                _ => return Err(self.cur().err(format!("esperava '{close}'"))),
            }
        }
        self.expr_nodes = peak;
        Ok((values, count))
    }
    fn expression(&mut self) -> Result<Expr> {
        self.expr_nodes = 0;
        self.expr(0)
    }
    fn expr(&mut self, min: u8) -> Result<Expr> {
        self.enter()?;
        self.expr_nodes += 1;
        if self.expr_nodes > 96 {
            return Err(self.cur().err("expressão longa demais"));
        }
        let token = self.cur().clone();
        #[cfg(feature = "body-parser")]
        let action = self.step(&mut [8, 0, 0])?;
        #[cfg(not(feature = "body-parser"))]
        let action = if self.eat("(") {
            31
        } else if self.eat("[") {
            32
        } else if self.eat("-")
            || self.eat("!")
            || self.eat("&")
            || self.eat("move")
            || self.eat("*")
        {
            if token.text == "&" && self.eat("mut") {
                34
            } else {
                33
            }
        } else if self.eat("@") {
            self.need("::")?;
            self.ident()?;
            35
        } else if token.name()
            || self.at("true")
            || self.at("false")
            || matches!(token.text.as_bytes().first(), Some(b'0'..=b'9' | b'"'))
        {
            self.take();
            36
        } else {
            return Err(token.err("esperava expressão"));
        };
        let lhs = match action {
            31 => {
                let e = self.expr(0)?;
                self.need(")")?;
                e
            }
            32 => {
                let (values, count) = self.sequence(true)?;
                Expr {
                    token,
                    kind: Kind::Array(values, count),
                }
            }
            33 | 34 => {
                let mut token = token;
                if action == 34 {
                    token.text = "&mut".into();
                }
                Expr {
                    token,
                    kind: Kind::Unary(Box::new(self.expr(7)?)),
                }
            }
            35 => {
                let func = self.tokens[self.i - 1].clone();
                self.need("(")?;
                let args = self.arguments()?;
                Expr {
                    token: Token::new(token.pos, &format!("@::{}", func.text)),
                    kind: Kind::Call(args),
                }
            }
            36 => {
                let mut token = token;
                #[cfg(feature = "body-parser")]
                if token.name() {
                    let mut state = [11, 0, 0];
                    loop {
                        let action = self.step(&mut state)?;
                        if action == 44 {
                            break;
                        }
                        let part = &self.tokens[self.i - 1];
                        if action == 42
                            && !token.text.contains('<')
                            && part.pos != token.pos + token.text.len() + 2
                        {
                            return Err(part.err("use módulo::função sem espaços"));
                        }
                        token.text.push_str(if action == 42 { "::" } else { "." });
                        token.text.push_str(&part.text);
                    }
                }
                #[cfg(not(feature = "body-parser"))]
                if token.name() && self.eat("::") {
                    let function = self.ident()?;
                    if !token.text.contains('<') && function.pos != token.pos + token.text.len() + 2
                    {
                        return Err(function.err("use módulo::função sem espaços"));
                    }
                    token.text = format!("{}::{}", token.text, function.text);
                } else if token.name() {
                    while self.eat(".") {
                        token.text.push('.');
                        token.text.push_str(&self.ident()?.text);
                    }
                }
                #[cfg(feature = "body-parser")]
                let suffix = if token.name() {
                    self.step(&mut [9, 0, 0])?
                } else {
                    39
                };
                #[cfg(not(feature = "body-parser"))]
                let suffix = if token.name() && self.eat("(") {
                    37
                } else if token.name() && self.eat("[") {
                    38
                } else {
                    39
                };
                let kind = match suffix {
                    37 => Kind::Call(self.arguments()?),
                    38 => {
                        let start = Box::new(self.expr(0)?);
                        #[cfg(feature = "body-parser")]
                        let slice = self.step(&mut [10, 0, 0])? == 40;
                        #[cfg(not(feature = "body-parser"))]
                        let slice = self.eat("..");
                        let kind = if slice {
                            Kind::Slice(start, Box::new(self.expr(0)?))
                        } else {
                            Kind::Index(start)
                        };
                        self.need("]")?;
                        kind
                    }
                    39 => Kind::Atom,
                    _ => return Err(token.err("sufixo inválido")),
                };
                Expr { token, kind }
            }
            _ => return Err(token.err("expressão inválida")),
        };

        let mut values = vec![];
        let mut operators = vec![];
        let mut powers = vec![];
        loop {
            let power = crate::generated::precedence(&self.cur().text);
            if power == 0 || power < min {
                break;
            }
            operators.push(Some(self.take()));
            powers.push(i32::from(power));
            values.push(Some(self.expr(7)?));
        }
        self.depth -= 1;
        if operators.is_empty() {
            return Ok(lhs);
        }
        values.insert(0, Some(lhs));
        for [operator, left, right] in crate::native::reductions(&powers) {
            let l = values[left as usize].take().unwrap();
            let r = values[right as usize].take().unwrap();
            values[left as usize] = Some(Expr {
                token: operators[operator as usize].take().unwrap(),
                kind: Kind::Binary(Box::new(l), Box::new(r)),
            });
        }
        Ok(values[0].take().unwrap())
    }
}
