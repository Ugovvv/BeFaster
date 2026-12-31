// The core consumes only the prefix. Expression parsing and AST allocation
// remain on the host. The longest prefix is x : & mut Vec < T > [ ] = try.
use super::*;

impl Parser {
    pub(super) fn binding(&mut self) -> Result<Stmt> {
        let keyword = self.take();
        let tokens = &self.tokens[self.i..];
        let mut codes = [0; 13];
        for (slot, t) in codes[..12].iter_mut().zip(tokens) {
            *slot = match t.text.as_str() {
                "=" => 17,
                "try" => 18,
                ">=" => 19,
                _ => headers::code(t),
            };
        }
        let mut plan = [0; 4];
        let next = crate::native::binding(&codes, keyword.text == "val", &mut plan);
        let [bad, start, end, propagate] = plan;
        if next < 0 {
            return Err(tokens[bad as usize].err(match next {
                -1 => "esperava identificador",
                -13 => "esperava ']'",
                -15 => "esperava '>'",
                -17 => "esperava '='",
                -18 => "use val nome = try expressão",
                _ => "declaração local inválida",
            }));
        }
        let id = tokens[0].clone();
        self.i += next as usize;
        if propagate == 1 {
            let site = tokens[next as usize - 1].clone();
            return Ok(Stmt::Try(site, id, self.expression()?));
        }
        let annotation = (start != 0).then(|| {
            let span = &tokens[start as usize..end as usize];
            let mut text = String::new();
            for t in span {
                text.push_str(match t.text.as_str() {
                    "mut" => "mut ",
                    ">=" => ">",
                    other => other,
                });
            }
            Token {
                pos: span[0].pos,
                text,
            }
        });
        Ok(Stmt::Let(keyword, id, annotation, self.expression()?))
    }
}
