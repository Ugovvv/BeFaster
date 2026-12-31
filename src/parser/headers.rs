//! Bridge for the top-level AST produced by compiler/core.bfster.
//! The native parser consumes a sentinel-terminated token stream and
//! returns token indices. Source coordinates always belong to the host.
use super::*;

#[derive(Clone, Copy, PartialEq)]
pub(super) enum Mode {
    Function,
    Struct,
    Enum,
}

pub(super) struct Header {
    pub name: Token,
    pub members: Vec<(Token, Option<Token>)>,
    pub result: Option<Token>,
}
pub(super) fn code(t: &Token) -> i32 {
    match t.text.as_str() {
        "" => 0,
        "Vec" => 2,
        "mut" => 3,
        "(" => 4,
        ")" => 5,
        "{" => 6,
        "}" => 7,
        ":" => 8,
        "," => 9,
        ";" => 10,
        "&" => 11,
        "[" => 12,
        "]" => 13,
        "<" => 14,
        ">" => 15,
        _ if t.name() => 1,
        _ => 16,
    }
}

impl Parser {
    pub(super) fn header(&mut self, mode: Mode) -> Result<Header> {
        let tokens = &self.tokens[self.i..];
        // Only classify the header. A delimiter inside a malformed
        // header remains visible for an error at the original token.
        let end = if mode == Mode::Function { "{" } else { "}" };
        let mut codes = Vec::new();
        for t in tokens {
            if t.text.is_empty() {
                break;
            }
            codes.push(code(t));
            if t.text == end {
                break;
            }
        }
        codes.push(0);
        if codes.len() > (i32::MAX as usize - 2) / 3 {
            return Err(tokens[0].err("declaração grande demais"));
        }
        let mut rows = vec![0; 2 + 3 * codes.len()];
        let n = crate::native::declaration(&codes, mode as i32, &mut rows);
        let next = rows[0] as usize;
        if n < 0 {
            let message = match n {
                -1 => "esperava identificador",
                -4 => "esperava '('",
                -5 => "esperava ')'",
                -6 => "esperava '{'",
                -7 => "esperava '}'",
                -8 => "esperava ':'",
                -13 => "esperava ']'",
                -15 => "esperava '>'",
                _ => "declaração inválida",
            };
            return Err(tokens[next].err(message));
        }
        let name = tokens[0].clone();
        let result = (rows[1] >= 0).then(|| tokens[rows[1] as usize].clone());
        let mut members = Vec::with_capacity((n as usize - 2) / 3);
        let mut seen = std::collections::HashSet::new();
        for &[id, a, b] in rows[2..n as usize].as_chunks::<3>().0 {
            let field = &tokens[id as usize];
            if mode != Mode::Function && !seen.insert(&field.text) {
                return Err(field.err("membro duplicado"));
            }
            let ty = (a >= 0).then(|| {
                let span = &tokens[a as usize..b as usize];
                let mut text = String::new();
                for t in span {
                    text.push_str(&t.text);
                    if t.text == "mut" {
                        text.push(' ')
                    }
                }
                Token {
                    pos: span[0].pos,
                    text,
                }
            });
            members.push((field.clone(), ty));
        }
        self.i += next;
        Ok(Header {
            name,
            members,
            result,
        })
    }
}
