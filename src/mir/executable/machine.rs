//! Iterative dispatch, checked arithmetic and logical String lifetimes.
//! No native runtime, constant folder or C generator is called here.
use super::*;
use std::io::Write;

#[derive(Debug, Default)]
pub struct Report {
    pub status: u8,
    pub steps: u64,
    pub allocations: usize,
    pub drops: usize,
    pub live_bytes: usize,
}
#[derive(Debug)]
pub enum Failure {
    Trap(usize, &'static str),
    Limit(&'static str),
    Invalid(&'static str),
    Io(std::io::Error),
}
impl From<std::io::Error> for Failure {
    fn from(e: std::io::Error) -> Self {
        Self::Io(e)
    }
}
use Failure::*;

impl Value {
    fn int(&self) -> Result<i64, Failure> {
        match self {
            Self::Int(n) => Ok(*n),
            _ => Err(Invalid("inteiro esperado")),
        }
    }
    fn boolean(&self) -> Result<bool, Failure> {
        match self {
            Self::Bool(b) => Ok(*b),
            _ => Err(Invalid("bool esperado")),
        }
    }
}
fn binary(op: &str, a: &Value, b: &Value, t: Ty, line: usize) -> Result<Value, Failure> {
    let v = match op {
        "==" => a == b,
        "!=" => a != b,
        "<" => a < b,
        "<=" => a <= b,
        ">" => a > b,
        ">=" => a >= b,
        _ => {
            let (a, b) = (a.int()?, b.int()?);
            let minimum = if t == Ty::I32 {
                i32::MIN as i64
            } else {
                i64::MIN
            };
            let n = match op {
                "+" => a.checked_add(b),
                "-" => a.checked_sub(b),
                "*" => a.checked_mul(b),
                "/" | "%" if b == 0 => return Err(Trap(line, "divisão por zero")),
                "/" | "%" if a == minimum && b == -1 => None,
                "/" => a.checked_div(b),
                "%" => a.checked_rem(b),
                _ => return Err(Invalid("operação desconhecida")),
            }
            .filter(|n| t == Ty::I64 || i32::try_from(*n).is_ok())
            .ok_or(Trap(line, "overflow"))?;
            return Ok(Value::Int(n));
        }
    };
    Ok(Value::Bool(v))
}

struct Frame<'a> {
    f: &'a Function,
    pc: Pc,
    values: Vec<Value>,
    sizes: Vec<usize>,
    dest: Reg,
}
impl<'a> Frame<'a> {
    fn new(f: &'a Function, dest: Reg) -> Self {
        Self {
            f,
            pc: 0,
            values: vec![Value::Unit; f.types.len()],
            sizes: vec![0; f.types.len()],
            dest,
        }
    }
}

impl Image {
    pub fn run(
        &self,
        args: &[String],
        out: &mut impl Write,
        budget: u64,
    ) -> Result<Report, Failure> {
        let mut report = Report::default();
        let mut frames = vec![Frame::new(&self.functions[&self.main], 0)];
        let mut slots = frames[0].values.len();
        loop {
            if report.steps >= budget {
                return Err(Limit("passos"));
            }
            report.steps += 1;
            let depth = frames.len();
            let frame = frames.last_mut().unwrap();
            let Inst { line, op } = &frame.f.code[frame.pc];
            frame.pc += 1;
            let v = &mut frame.values;
            let sizes = &mut frame.sizes;
            match op {
                Op::Const(d, x) => v[*d] = x.clone(),
                Op::Copy(d, s) => v[*d] = v[*s].clone(),
                Op::Not(d, s) => v[*d] = Value::Bool(!v[*s].boolean()?),
                Op::Binary(d, op, a, b) => {
                    v[*d] = binary(op, &v[*a], &v[*b], frame.f.types[*d], *line)?
                }
                Op::Arg(d, i, s) => {
                    let index = usize::try_from(v[*i].int()?)
                        .map_err(|_| Trap(*line, "índice de argumento negativo"))?;
                    v[*d] = if let Some(text) = args.get(index) {
                        let n = text
                            .trim_start_matches([' ', '\t', '\r', '\n', '\x0b', '\x0c'])
                            .parse::<i32>()
                            .map_err(|_| Trap(*line, "argumento inválido para i32"))?;
                        Value::Int(n.into())
                    } else {
                        v[*s].clone()
                    };
                }
                Op::Branch(r, when, target) => {
                    if v[*r].boolean()? == *when {
                        frame.pc = *target
                    }
                }
                Op::Jump(target) => frame.pc = *target,
                Op::Call(d, id, args) => {
                    let f = &self.functions[id];
                    slots += f.types.len();
                    if depth >= 1024 || slots > 1_000_000 {
                        return Err(Limit("pilha"));
                    }
                    let mut next = Frame::new(f, *d);
                    for (i, r) in args.iter().enumerate() {
                        next.values[i] = v[*r].clone();
                    }
                    frames.push(next);
                }
                Op::Ret(r) => {
                    if sizes.iter().any(|n| *n != 0) {
                        return Err(Invalid("String viva no retorno"));
                    }
                    let result = r.map_or(Value::Unit, |r| v[r].clone());
                    let dest = frame.dest;
                    slots -= v.len();
                    frames.pop();
                    if let Some(caller) = frames.last_mut() {
                        caller.values[dest] = result;
                    } else {
                        report.status = if result == Value::Unit {
                            0
                        } else {
                            result.int()? as u8
                        };
                        return Ok(report);
                    }
                }
                Op::Assert(r) => {
                    if !v[*r].boolean()? {
                        return Err(Trap(*line, "assert falhou"));
                    }
                }
                Op::Out(regs, nl) => {
                    for (i, r) in regs.iter().enumerate() {
                        if i > 0 && *nl {
                            out.write_all(b" ")?;
                        }
                        match &v[*r] {
                            Value::Int(n) => write!(out, "{n}")?,
                            Value::Bool(b) => write!(out, "{b}")?,
                            Value::Text(s) => out.write_all(s.as_bytes())?,
                            Value::Unit => return Err(Invalid("saída sem valor")),
                        }
                    }
                    if *nl {
                        writeln!(out)?;
                    }
                }
                Op::Acquire(d, s) => {
                    let Value::Text(text) = &v[*s] else {
                        return Err(Invalid("texto esperado"));
                    };
                    if sizes[*d] != 0 {
                        return Err(Invalid("sobrescrita de String viva"));
                    }
                    sizes[*d] = text.len() + 1;
                    report.allocations += 1;
                    report.live_bytes += sizes[*d];
                    v[*d] = v[*s].clone();
                }
                Op::Move(d, s) => {
                    if sizes[*s] == 0 || sizes[*d] != 0 {
                        return Err(Invalid("move inválido"));
                    }
                    sizes[*d] = std::mem::take(&mut sizes[*s]);
                    v[*d] = std::mem::replace(&mut v[*s], Value::Unit);
                }
                Op::DropIfLive(r) => {
                    if sizes[*r] != 0 {
                        report.live_bytes -= std::mem::take(&mut sizes[*r]);
                        report.drops += 1;
                        v[*r] = Value::Unit;
                    }
                }
                Op::Unreachable => return Err(Invalid("fim sem retorno")),
            }
        }
    }
}
