//! Iterative dispatch, checked arithmetic and logical owner lifetimes.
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
    pub collections: usize,
    pub reclaimed: usize,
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

// Parse in base ten without delegating to the C implementation. The first
// invalid byte or overflowing prefix determines the recoverable error.
fn parse_decimal(text: &str) -> Result<i32, i32> {
    let negative = text.starts_with('-');
    let digits = text.strip_prefix(['+', '-']).unwrap_or(text);
    if digits.is_empty() {
        return Err(1);
    }
    let mut value = 0i32;
    for byte in digits.bytes() {
        if !byte.is_ascii_digit() {
            return Err(1);
        }
        let digit = i32::from(byte - b'0');
        value = value
            .checked_mul(10)
            .and_then(|n| {
                if negative {
                    n.checked_sub(digit)
                } else {
                    n.checked_add(digit)
                }
            })
            .ok_or(2)?;
    }
    Ok(value)
}

impl Value {
    pub(super) fn text(&self) -> Result<&str, Failure> {
        if let Self::Text(s) = self {
            Ok(s)
        } else {
            Err(Invalid("texto esperado"))
        }
    }
    fn project(&self, path: &[usize]) -> Result<Value, Failure> {
        let mut current = self;
        for (n, &i) in path.iter().enumerate() {
            current = match current {
                Value::Record(fields) => fields.get(i).ok_or(Invalid("campo inexistente"))?,
                Value::Variant(tag, _) if i == 0 && n + 1 == path.len() => {
                    return Ok(Value::Int(*tag as i64));
                }
                Value::Variant(tag, v) if i == *tag + 1 && **v != Value::Unit => v,
                _ => return Err(Invalid("campo inativo")),
            };
        }
        Ok(current.clone())
    }

    pub(super) fn int(&self) -> Result<i64, Failure> {
        match self {
            Self::Int(n) => Ok(*n),
            _ => Err(Invalid("inteiro esperado")),
        }
    }
    pub(super) fn boolean(&self) -> Result<bool, Failure> {
        match self {
            Self::Bool(b) => Ok(*b),
            _ => Err(Invalid("bool esperado")),
        }
    }
}
fn binary(op: &str, a: &Value, b: &Value, t: Ty, line: usize) -> Result<Value, Failure> {
    if let (Value::Float(a), Value::Float(b)) = (a, b) {
        let (x, y) = (f64::from_bits(*a), f64::from_bits(*b));
        let result = match op {
            "==" => x == y,
            "!=" => x != y,
            "<" => x < y,
            "<=" => x <= y,
            ">" => x > y,
            ">=" => x >= y,
            _ => {
                let value = match op {
                    "+" => x + y,
                    "-" => x - y,
                    "*" => x * y,
                    "/" if y == 0.0 => return Err(Trap(line, "divisão por zero")),
                    "/" => x / y,
                    _ => return Err(Invalid("operação f64")),
                };
                return Ok(Value::Float(value.to_bits()));
            }
        };
        return Ok(Value::Bool(result));
    }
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

#[derive(Default, Clone, Copy)]
struct Owned {
    bytes: usize,
    allocations: usize,
}
impl Owned {
    fn allocate(&mut self, bytes: usize, report: &mut Report) {
        if bytes > 0 {
            self.bytes = bytes;
            self.allocations = 1;
            report.allocations += 1;
            report.live_bytes += bytes;
        }
    }
    fn release(&mut self, report: &mut Report) {
        report.live_bytes -= self.bytes;
        report.drops += self.allocations;
        *self = Self::default();
    }
}
struct Frame<'a> {
    f: &'a Function,
    pc: Pc,
    values: Vec<Value>,
    sizes: Vec<Owned>,
    dest: Reg,
}
impl<'a> Frame<'a> {
    fn new(f: &'a Function, dest: Reg) -> Self {
        Self {
            f,
            pc: 0,
            values: vec![Value::Unit; f.types.len()],
            sizes: vec![Owned::default(); f.types.len()],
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
        let mut elements = 8_000_000;
        let mut model = services::Model::default();
        let mut report = Report::default();
        let mut frames = vec![Frame::new(&self.functions[&self.main], 0)];
        let mut slots = frames[0].values.len();
        let mut recursive = usize::from(frames[0].f.guard.is_some());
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
                Op::Service(d, name, args)
                    if matches!(name.as_str(), "matmul" | "matmul_f64" | "scaled_add") =>
                {
                    buffers::linear_algebra(name, args, v, *line, &mut report.steps, budget)?;
                    v[*d] = Value::Unit;
                }
                Op::Service(d, name, args) => {
                    let value = model.invoke(name, args, v, *line, &mut report)?;
                    if matches!(name.as_str(), "text_concat" | "text_substring") {
                        let bytes = value.text()?.len() + 1;
                        sizes[*d].allocate(bytes, &mut report);
                    } else if name == "adopt" {
                        sizes[args[0]] = Owned::default();
                        v[args[0]] = Value::Unit;
                    } else if name == "take_text" {
                        sizes[*d] = Owned {
                            bytes: value.text()?.len() + 1,
                            allocations: 1,
                        };
                    }
                    v[*d] = value;
                }
                Op::NegFloat(d, s) => {
                    let Value::Float(bits) = v[*s] else {
                        return Err(Invalid("f64 esperado"));
                    };
                    v[*d] = Value::Float(bits ^ (1 << 63));
                }
                Op::Address(d, s, path) => {
                    v[*d] = Value::Ref(depth - 1, *s, path.as_slice().into())
                }
                Op::Load(d, ptr) | Op::StoreRef(ptr, d) => {
                    let Value::Ref(owner, base, path) = v[*ptr].clone() else {
                        return Err(Invalid("referência esperada"));
                    };
                    let write = matches!(op, Op::StoreRef(..)).then(|| v[*d].clone());
                    let mut place = frames
                        .get_mut(owner)
                        .and_then(|f| f.values.get_mut(base))
                        .ok_or(Invalid("referência expirada"))?;
                    if let Some(value) = write {
                        for &index in path.iter() {
                            let Value::Record(fields) = place else {
                                return Err(Invalid("registro esperado"));
                            };
                            place = Rc::make_mut(fields)
                                .get_mut(index)
                                .ok_or(Invalid("campo ausente"))?;
                        }
                        *place = value;
                    } else {
                        let value = place.project(&path)?;
                        frames[depth - 1].values[*d] = value;
                    }
                }
                Op::Const(d, x) => v[*d] = x.clone(),
                Op::Array(d, items, n) => {
                    let buf = buffers::Buffer::new(
                        frame.f.types[*d],
                        v,
                        items,
                        *n,
                        *line,
                        &mut elements,
                    )?;
                    sizes[*d].allocate(buf.bytes(), &mut report);
                    v[*d] = Value::Buffer(buf);
                }
                Op::Count(d, s, capacity) => {
                    let b = v[*s].buffer()?;
                    v[*d] = Value::Int(if *capacity { b.cap } else { b.len } as i64);
                }
                Op::Slice(d, s, lo, hi) => {
                    v[*d] =
                        Value::Buffer(v[*s].buffer()?.slice(v[*lo].int()?, v[*hi].int()?, *line)?)
                }
                Op::Index(d, s, i) => v[*d] = v[*s].buffer()?.get(v[*i].int()?, *line)?,
                Op::Write(s, i, r) => v[*s].buffer()?.set(v[*i].int()?, &v[*r], *line)?,
                Op::Vector(s, op, args, d) => {
                    let mut buf = v[*s].buffer()?.clone();
                    let result = buf.edit(op, args, v, *line, &mut elements)?;
                    if buf.bytes() != sizes[*s].bytes {
                        sizes[*s].release(&mut report);
                        sizes[*s].allocate(buf.bytes(), &mut report);
                    }
                    v[*s] = Value::Buffer(buf);
                    if let Some(r) = d {
                        v[*r] = result;
                    }
                }
                Op::Take(d, s, i) => {
                    v[*d] = v[*s].project(&[*i])?;
                    sizes[*d] = std::mem::take(&mut sizes[*s]);
                    v[*s] = Value::Unit;
                }
                Op::Pack(d, args) => {
                    for &r in args {
                        let child = std::mem::take(&mut sizes[r]);
                        sizes[*d].bytes += child.bytes;
                        sizes[*d].allocations += child.allocations;
                    }
                    v[*d] = Value::Record(args.iter().map(|&i| v[i].clone()).collect())
                }
                Op::Variant(d, tag, r) => {
                    if let Some(i) = r {
                        sizes[*d] = std::mem::take(&mut sizes[*i]);
                    }
                    v[*d] = Value::Variant(*tag, Rc::new(r.map_or(Value::Unit, |i| v[i].clone())))
                }
                Op::Field(d, s, path) => v[*d] = v[*s].project(path)?,
                Op::ParseInt(d, s) => {
                    let (tag, n) = match parse_decimal(v[*s].text()?) {
                        Ok(n) => (0, n),
                        Err(code) => (1, code),
                    };
                    v[*d] = Value::Variant(tag, Rc::new(Value::Int(n.into())));
                }
                Op::Length(d, s, chars) => {
                    let text = v[*s].text()?;
                    let n = if *chars {
                        text.chars().count()
                    } else {
                        text.len()
                    };
                    v[*d] = Value::Int(
                        i32::try_from(n)
                            .map_err(|_| Trap(*line, "texto longo demais"))?
                            .into(),
                    );
                }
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
                    if let Some(row) = f.guard {
                        if recursive >= crate::hir::RECURSION_LIMIT {
                            return Err(Trap(row, "limite de recursão"));
                        }
                        recursive += 1;
                    }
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
                    let owned =
                        r.map_or_else(Owned::default, |src| std::mem::take(&mut sizes[src]));
                    if sizes.iter().any(|n| n.bytes != 0) {
                        return Err(Invalid("alocação viva no retorno"));
                    }
                    let result = r.map_or(Value::Unit, |r| v[r].clone());
                    let dest = frame.dest;
                    slots -= v.len();
                    recursive -= usize::from(frame.f.guard.is_some());
                    frames.pop();
                    if let Some(caller) = frames.last_mut() {
                        caller.values[dest] = result;
                        caller.sizes[dest] = owned;
                    } else {
                        report.status = if result == Value::Unit {
                            0
                        } else {
                            result.int()? as u8
                        };
                        model.finish(&mut report)?;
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
                            Value::Float(bits) => {
                                write!(out, "{}", decimal(f64::from_bits(*bits)))?
                            }
                            Value::Int(n) => write!(out, "{n}")?,
                            Value::Bool(b) => write!(out, "{b}")?,
                            Value::Text(s) => out.write_all(s.as_bytes())?,
                            _ => return Err(Invalid("saída sem valor")),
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
                    if sizes[*d].bytes != 0 {
                        return Err(Invalid("sobrescrita de String viva"));
                    }
                    sizes[*d].allocate(text.len() + 1, &mut report);
                    v[*d] = v[*s].clone();
                }
                Op::Move(d, s) => {
                    if v[*s] == Value::Unit || sizes[*d].bytes != 0 {
                        return Err(Invalid("move inválido"));
                    }
                    sizes[*d] = std::mem::take(&mut sizes[*s]);
                    v[*d] = std::mem::replace(&mut v[*s], Value::Unit);
                }
                Op::DropIfLive(r) => {
                    model.drop_local(&v[*r], &mut report)?;
                    sizes[*r].release(&mut report);
                    v[*r] = Value::Unit;
                }
                Op::Unreachable => return Err(Invalid("fim sem retorno")),
            }
        }
    }
}

// Match the native %.17g contract, including the exponent of the rounded
// number, signed zero, and two exponent digits for magnitudes under 100.
fn decimal(x: f64) -> String {
    if x.is_nan() {
        return if x.is_sign_negative() { "-nan" } else { "nan" }.into();
    }
    if !x.is_finite() || x == 0.0 {
        return x.to_string();
    }
    let scientific = format!("{x:.16e}");
    let (digits, exponent) = scientific.split_once('e').unwrap();
    let power = exponent.parse::<i32>().unwrap();
    if !(-4..17).contains(&power) {
        let significand = digits.trim_end_matches('0').trim_end_matches('.');
        return format!("{significand}e{power:+03}");
    }
    let mut value = format!("{:.*}", (16 - power) as usize, x);
    if value.contains('.') {
        value.truncate(value.trim_end_matches('0').trim_end_matches('.').len());
    }
    value
}
