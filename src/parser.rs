use crate::{Result, lexer::Token};

#[derive(Debug)]
pub struct Function {
    pub name: Token,
    pub params: Vec<(Token, Token)>,
    pub result: Option<Token>,
    pub body: Block,
}
pub type Block = Vec<Stmt>;
#[derive(Debug)]
pub struct Arm {
    pub name: Token,
    pub binding: Option<Token>,
    pub body: Block,
}
#[derive(Debug)]
pub enum Stmt {
    Let(Token, Token, Option<Token>, Expr),
    Try(Token, Token, Expr),
    Assign(Token, Token, Expr),
    Write(Expr, Token, Expr),
    Expr(Expr),
    Out(Vec<Expr>, bool),
    Assert(Expr),
    If(Expr, Block, Block),
    While(Expr, Block),
    For(Token, Expr, Expr, bool, Block),
    Return(Token, Option<Expr>),
    Jump(Token),
    Match(Token, Vec<Arm>),
}
#[derive(Debug, Clone)]
pub struct Expr {
    pub token: Token,
    pub kind: Kind,
}
#[derive(Debug, Clone)]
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
pub struct Declaration {
    pub name: Token,
    pub members: Vec<(Token, Option<Token>)>,
    pub enumeration: bool,
}
pub fn parse(tokens: Vec<Token>) -> Result<Unit> {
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
        let name = p.ident()?;
        p.need("{")?;
        let mut members = vec![];
        let mut seen = std::collections::HashSet::new();
        while !p.at("}") {
            let field = p.ident()?;
            if !seen.insert(field.text.clone()) {
                return Err(field.err("membro duplicado"));
            }
            let ty = if enumeration {
                if p.eat("(") {
                    let ty = p.ident()?;
                    p.need(")")?;
                    Some(ty)
                } else {
                    None
                }
            } else {
                p.need(":")?;
                Some(p.ident()?)
            };
            members.push((field, ty));
            if !p.eat(",") && !p.eat(";") {
                break;
            }
            p.eat(";");
        }
        if members.is_empty() {
            return Err(name.err("tipo vazio"));
        }
        p.need("}")?;
        p.eat(";");
        types.push(Declaration {
            name,
            members,
            enumeration,
        });
    }
    while !p.at("") {
        p.need("fn")?;
        let name = p.ident()?;
        p.need("(")?;
        let mut params = vec![];
        while !p.at(")") {
            let id = p.ident()?;
            p.need(":")?;
            let param = p.type_name()?;
            params.push((id, param));
            if !p.eat(",") {
                break;
            }
        }
        p.need(")")?;
        let result = if p.eat(":") { Some(p.ident()?) } else { None };
        let body = p.block()?;
        fns.push(Function {
            name,
            params,
            result,
            body,
        });
    }
    Ok(Unit {
        functions: fns,
        types,
        imports,
    })
}
impl Parser {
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
                Stmt::If(..) | Stmt::While(..) | Stmt::For(..) | Stmt::Match(..)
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
    fn stmt(&mut self) -> Result<Stmt> {
        let t = self.cur().clone();
        match t.text.as_str() {
            "match" => {
                self.take();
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
    fn condition(&mut self, ordinal: Option<usize>) -> Result<Stmt> {
        self.enter()?;
        let cond = self.expression()?;
        let yes = self.block()?;
        let no = if self.eat("elif") {
            vec![self.condition(None)?]
        } else if self.eat("else") {
            if self.eat("if") {
                vec![self.condition(None)?]
            } else {
                self.block()?
            }
        } else if self.at("<<") {
            self.push_branch(ordinal, &yes)?
        } else {
            vec![]
        };
        self.depth -= 1;
        Ok(Stmt::If(cond, yes, no))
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
        let mut result = vec![];
        for stmt in source {
            let Stmt::Out(args, nl) = stmt else {
                return Err(site.err("Push aceita apenas saídas @::out ou @::write"));
            };
            result.push(Stmt::Out(args.clone(), *nl))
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
        let mut replaced = vec![false; source.len()];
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
            if let Some(i) = idx {
                if replaced[i] {
                    return Err(token.err("saída já substituída neste Push"));
                }
                replaced[i] = true;
                result[i] = stmt;
            } else {
                result.push(stmt)
            }
            if !self.at("}") {
                self.need(";")?
            }
        }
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
        let mut args = vec![];
        while !self.at(")") {
            args.push(self.expr(0)?);
            if !self.eat(",") {
                break;
            }
        }
        self.need(")")?;
        Ok(args)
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
        let lhs = if self.eat("(") {
            let e = self.expr(0)?;
            self.need(")")?;
            e
        } else if self.eat("[") {
            let mut values = vec![];
            let mut count = None;
            if !self.at("]") {
                values.push(self.expr(0)?);
                if self.eat(";") {
                    count = Some(Box::new(self.expr(0)?))
                } else {
                    while self.eat(",") && !self.at("]") {
                        values.push(self.expr(0)?)
                    }
                }
            }
            self.need("]")?;
            Expr {
                token,
                kind: Kind::Array(values, count),
            }
        } else if self.eat("-")
            || self.eat("!")
            || self.eat("&")
            || self.eat("move")
            || self.eat("*")
        {
            let mut token = token;
            if token.text == "&" && self.eat("mut") {
                token.text = "&mut".into()
            }
            Expr {
                token,
                kind: Kind::Unary(Box::new(self.expr(7)?)),
            }
        } else if self.eat("@") {
            self.need("::")?;
            let func = self.ident()?;
            self.need("(")?;
            let args = self.arguments()?;
            Expr {
                token: Token::new(token.pos, &format!("@::{}", func.text)),
                kind: Kind::Call(args),
            }
        } else if token.name()
            || matches!(token.text.as_bytes().first(), Some(b'0'..=b'9' | b'"'))
            || self.at("true")
            || self.at("false")
        {
            self.take();
            let mut token = token;
            if token.name() && self.eat("::") {
                let function = self.ident()?;
                if !token.text.contains('<') && function.pos != token.pos + token.text.len() + 2 {
                    return Err(function.err("use módulo::função sem espaços"));
                }
                token.text = format!("{}::{}", token.text, function.text);
            } else if token.name() {
                while self.eat(".") {
                    token.text.push('.');
                    token.text.push_str(&self.ident()?.text);
                }
            }
            let kind = if token.name() && self.eat("(") {
                Kind::Call(self.arguments()?)
            } else if token.name() && self.eat("[") {
                let start = Box::new(self.expr(0)?);
                let kind = if self.eat("..") {
                    Kind::Slice(start, Box::new(self.expr(0)?))
                } else {
                    Kind::Index(start)
                };
                self.need("]")?;
                kind
            } else {
                Kind::Atom
            };
            Expr { token, kind }
        } else {
            return Err(token.err("esperava expressão"));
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
        let mut stack = vec![lhs];
        for &item in &crate::native::postfix(&powers)[1..] {
            if item > 0 {
                stack.push(values[item as usize - 1].take().unwrap());
            } else {
                let right = stack.pop().unwrap();
                let left = stack.pop().unwrap();
                stack.push(Expr {
                    token: operators[(-item - 1) as usize].take().unwrap(),
                    kind: Kind::Binary(Box::new(left), Box::new(right)),
                });
            }
        }
        Ok(stack.pop().unwrap())
    }
}
