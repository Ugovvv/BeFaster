use crate::{Error, Result};

#[derive(Debug, Clone, PartialEq, Eq, serde::Serialize, serde::Deserialize)]
pub struct Token {
    pub pos: usize, // UTF-8 byte offset in the original source
    pub text: String,
}
impl Token {
    pub fn new(pos: usize, text: &str) -> Self {
        Self {
            pos,
            text: text.into(),
        }
    }
    pub fn err(&self, msg: impl Into<String>) -> Error {
        Error {
            pos: self.pos,
            len: self.text.len(),
            msg: msg.into(),
        }
    }
    pub fn name(&self) -> bool {
        matches!(
            self.text.as_bytes().first(),
            Some(b'a'..=b'z' | b'A'..=b'Z' | b'_')
        ) && !matches!(
            self.text.as_str(),
            "fn" | "if"
                | "match"
                | "try"
                | "elif"
                | "else"
                | "val"
                | "mut"
                | "const"
                | "while"
                | "for"
                | "in"
                | "loop"
                | "brk"
                | "cont"
                | "ret"
                | "true"
                | "false"
                | "move"
                | "assert"
        )
    }
}

pub fn lex(source: &str) -> Result<Vec<Token>> {
    lex_comments(source, None)
}

// Only inspect gaps left by the scanner. Quotes in a string are opaque,
// and // consumes the rest of its line even when it contains /*.
pub(crate) fn lex_comments(
    source: &str,
    comments: Option<&mut Vec<std::ops::Range<usize>>>,
) -> Result<Vec<Token>> {
    if source.len() > ((i32::MAX - 6) / 6) as usize {
        return Err(Token::new(0, "").err("fonte grande demais"));
    }
    let bytes = source.as_bytes();
    let mut ranges = vec![0; bytes.len() * 2];
    let n = crate::native::scan(bytes, &mut ranges);
    if n < 0 {
        let i = ranges[0] as usize;
        let message = match n {
            -1 => "comentário sem fechamento",
            -2 => "dígito inválido para a base",
            -3 => "esperava dígito no literal numérico",
            -4 => "texto sem aspas de fechamento",
            -6 | -7 => {
                return Err(
                    Token::new(i, &source[i..ranges[1] as usize]).err(if n == -6 {
                        "escape inválido em texto"
                    } else {
                        "NUL não permitido em str"
                    }),
                );
            }
            _ => "caractere inesperado",
        };
        return Err(Token::new(
            i,
            source[i..]
                .chars()
                .next()
                .map_or("", |c| &source[i..i + c.len_utf8()]),
        )
        .err(message));
    }
    ranges.truncate(n as usize);
    if let Some(spans) = comments {
        let mut start = 0;
        for (end, next) in ranges
            .as_chunks::<2>()
            .0
            .iter()
            .map(|pair| (pair[0] as usize, pair[1] as usize))
            .chain(std::iter::once((source.len(), source.len())))
        {
            while start < end {
                let gap = &source[start..end];
                if gap.starts_with("//") {
                    start += gap.find('\n').unwrap_or(gap.len());
                } else if let Some(rest) = gap.strip_prefix("/*") {
                    let close = rest
                        .find("*/")
                        .ok_or_else(|| Token::new(start, "/*").err("comentário sem fechamento"))?;
                    let after = start + 4 + close;
                    if source[start..after].contains('\n') {
                        spans.push(start..after);
                    }
                    start = after;
                } else {
                    start += gap.chars().next().unwrap().len_utf8();
                }
            }
            start = next;
        }
    }
    let count = ranges.len() / 2 + 1;
    let mut metadata = vec![0; count * 2];
    let suites = crate::native::token_info(bytes, &ranges, &mut metadata);
    if !(0..=i32::MAX / 3).contains(&suites) {
        return Err(Token::new(0, "").err("recuo grande demais"));
    }
    let mut events = vec![0; count];
    let code = crate::native::layout(&metadata, &mut events, &mut vec![0; 3 * suites as usize]);
    if code != 0 {
        let token = match ranges.get(events[0] as usize * 2..) {
            Some([start, end, ..]) => {
                Token::new(*start as usize, &source[*start as usize..*end as usize])
            }
            _ => Token::new(source.len(), ""),
        };
        return Err(token.err(match code {
            1 => "esperava bloco indentado",
            2 => "recuo inconsistente",
            3 => "indentação inesperada",
            _ => "feche o bloco indentado com recuo",
        }));
    }
    // Reuse layout storage. Each original token can add one separator,
    // and each colon can introduce at most one closing brace.
    metadata.resize(2 * (2 * count + suites as usize), 0);
    let len = crate::native::assemble(&ranges, &events, bytes.len() as i32, &mut metadata);
    Ok(metadata[..len]
        .as_chunks::<2>()
        .0
        .iter()
        .map(|&[a, b]| {
            let start = a as usize;
            Token::new(
                start,
                match b {
                    -1 => "{",
                    -2 => ";",
                    -3 => "}",
                    _ => &source[start..b as usize],
                },
            )
        })
        .collect())
}
