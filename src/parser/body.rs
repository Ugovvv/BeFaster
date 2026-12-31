//! Host callbacks for the resumable block parser in compiler/core.bfster.
//! The host owns the AST and token spans. A nested block has a fresh cursor.
use super::*;

fn code(t: &Token) -> i32 {
    match t.text.as_str() {
        "if" => 20,
        "match" => 21,
        "val" => 22,
        "const" => 23,
        "ret" => 24,
        "brk" => 25,
        "cont" => 26,
        "loop" => 28,
        "while" => 29,
        "for" => 30,
        "in" => 31,
        "@" => 32,
        "::" => 33,
        "out" => 34,
        "write" => 35,
        "assert" => 36,
        "=" | "+=" | "-=" | "*=" | "/=" | "%=" => 38,
        ".." => 39,
        "..=" => 40,
        "elif" => 41,
        "else" => 42,
        "<<" => 43,
        _ => headers::code(t),
    }
}

impl Parser {
    fn match_arms(&mut self) -> Result<Stmt> {
        let value = self.ident()?;
        self.need("{")?;
        let mut arms = vec![];
        loop {
            let tokens = &self.tokens[self.i..];
            let mut codes = [0; 7];
            for (dst, t) in codes[..6].iter_mut().zip(tokens) {
                *dst = headers::code(t);
            }
            let mut plan = [0; 3];
            let action = crate::native::match_head(&codes, !arms.is_empty(), &mut plan);
            let [next, name, binding] = plan;
            if action < 0 {
                return Err(tokens[next as usize].err(if action == -5 {
                    "esperava ')'"
                } else {
                    "esperava identificador"
                }));
            }
            self.i += next as usize;
            if action == 0 {
                break;
            }
            arms.push(Arm {
                name: tokens[name as usize].clone(),
                binding: (action == 2).then(|| tokens[binding as usize].clone()),
                body: self.block()?,
            });
        }
        Ok(Stmt::Match(value, arms))
    }
    fn step(&mut self, state: &mut [i32; 3]) -> Result<i32> {
        let tokens = &self.tokens[self.i..];
        let mut codes = [0; 3];
        for (dst, t) in codes.iter_mut().zip(tokens) {
            *dst = code(t);
        }
        let action = crate::native::body_step(codes, state);
        if action < 0 {
            let (i, msg) = match action {
                -1 => (1, "esperava identificador"),
                -4 => (1, "esperava '('"),
                -6 => (0, "esperava '{'"),
                -7 => (0, "bloco sem fechamento"),
                -10 => (0, "esperava fim da instrução"),
                -31 => (2, "esperava 'in'"),
                -33 => (1, "esperava '::'"),
                -39 => (0, "esperava '..'"),
                _ => (0, "estado inválido do parser"),
            };
            return Err(tokens[i].err(msg));
        }
        self.i += state[2] as usize;
        Ok(action)
    }

    pub(super) fn block(&mut self) -> Result<Block> {
        self.enter()?;
        let mut state = [0; 3];
        let mut stmts = vec![];
        loop {
            let start = self.i;
            let action = self.step(&mut state)?;
            let stmt = match action {
                0 => break,
                1 => continue,
                2 => self.condition(Some(state[1] as usize))?,
                3 => self.match_arms()?,
                4 => self.binding()?,
                5 => Stmt::Return(self.tokens[start].clone(), None),
                6 => Stmt::Return(self.tokens[start].clone(), Some(self.expression()?)),
                7 => Stmt::Jump(self.tokens[start].clone()),
                8 | 9 => {
                    let cond = if action == 8 {
                        Expr {
                            token: Token::new(self.tokens[start].pos, "true"),
                            kind: Kind::Atom,
                        }
                    } else {
                        self.expression()?
                    };
                    Stmt::While(cond, self.block()?)
                }
                10 => {
                    let id = self.tokens[start + 1].clone();
                    let lo = self.expression()?;
                    let inclusive = self.step(&mut state)? == 21;
                    Stmt::For(id, lo, self.expression()?, inclusive, self.block()?)
                }
                11 | 12 => self.output(action == 11)?,
                13 => {
                    let cond = self.expression()?;
                    self.need(")")?;
                    Stmt::Assert(cond)
                }
                14 => Stmt::Assign(
                    self.tokens[start].clone(),
                    self.tokens[start + 1].clone(),
                    self.expression()?,
                ),
                15 => {
                    let e = self.expression()?;
                    let op = self.i;
                    match self.step(&mut state)? {
                        18 => Stmt::Write(e, self.tokens[op].clone(), self.expression()?),
                        19 if matches!(e.kind, Kind::Call(_)) => Stmt::Expr(e),
                        _ => return Err(self.tokens[start].err("esperava chamada ou atribuição")),
                    }
                }
                _ => return Err(self.tokens[start].err("ação inválida no bloco")),
            };
            stmts.push(stmt);
        }
        self.depth -= 1;
        Ok(stmts)
    }

    pub(super) fn condition(&mut self, ordinal: Option<usize>) -> Result<Stmt> {
        self.enter()?;
        let cond = self.expression()?;
        let yes = self.block()?;
        let no = match self.step(&mut [5, 0, 0])? {
            22 => vec![self.condition(None)?],
            23 => self.block()?,
            24 => self.push_branch(ordinal, &yes)?,
            25 => vec![],
            _ => return Err(self.cur().err("ação inválida após if")),
        };
        self.depth -= 1;
        Ok(Stmt::If(cond, yes, no))
    }
}
