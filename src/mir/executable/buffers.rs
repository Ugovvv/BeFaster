//! Shared backing for owners and their views. The verifier restricts elements
//! to scalars so buffers cannot form cycles. Capacity models the native policy.
use super::*;
use Failure::{Invalid, Limit, Trap};
use std::cell::RefCell;

#[derive(Debug, Clone, PartialEq, Eq, PartialOrd, Ord)]
pub(super) struct Buffer {
    cells: Rc<RefCell<Vec<i64>>>,
    offset: usize,
    pub len: usize,
    pub cap: usize,
    width: usize,
    floating: bool,
}
impl Value {
    pub(super) fn buffer(&self) -> Result<&Buffer, Failure> {
        if let Self::Buffer(b) = self {
            Ok(b)
        } else {
            Err(Invalid("buffer esperado"))
        }
    }
    fn cell(&self) -> Result<i64, Failure> {
        match self {
            Self::Float(bits) => Ok(*bits as i64),
            Self::Bool(b) => Ok(i64::from(*b)),
            _ => self.int(),
        }
    }
}
fn debit(left: &mut usize, count: usize) -> Result<(), Failure> {
    *left = left.checked_sub(count).ok_or(Limit("elementos de array"))?;
    Ok(())
}
impl Buffer {
    pub fn new(
        t: Ty,
        values: &[Value],
        args: &[Reg],
        count: Option<Reg>,
        line: usize,
        left: &mut usize,
    ) -> Result<Self, Failure> {
        let width = match t {
            Ty::Buffer(Elem::Bool) => 1,
            Ty::Buffer(Elem::I32) => 4,
            Ty::Buffer(Elem::I64 | Elem::F64) => 8,
            _ => return Err(Invalid("elemento inválido")),
        };
        let len = match count {
            Some(i) => usize::try_from(values[i].int()?)
                .map_err(|_| Trap(line, "tamanho de array inválido"))?,
            None => args.len(),
        };
        debit(left, len)?;
        let data = if count.is_some() {
            vec![values[args[0]].cell()?; len]
        } else {
            args.iter()
                .map(|&i| values[i].cell())
                .collect::<Result<_, _>>()?
        };
        Ok(Self {
            cells: Rc::new(RefCell::new(data)),
            offset: 0,
            len,
            cap: len,
            width,
            floating: t == Ty::Buffer(Elem::F64),
        })
    }
    pub fn bytes(&self) -> usize {
        self.cap * self.width
    }
    pub fn slice(&self, lo: i64, hi: i64, line: usize) -> Result<Self, Failure> {
        if lo < 0 || lo > hi || hi > self.len as i64 {
            return Err(Trap(line, "fatia fora dos limites"));
        }
        Ok(Self {
            offset: self.offset + lo as usize,
            len: (hi - lo) as usize,
            cap: 0,
            ..self.clone()
        })
    }
    fn index(&self, i: i64, line: usize) -> Result<usize, Failure> {
        if i < 0 || i >= self.len as i64 {
            return Err(Trap(line, "índice fora dos limites"));
        }
        Ok(self.offset + i as usize)
    }
    fn decode(&self, x: i64) -> Value {
        if self.floating {
            Value::Float(x as u64)
        } else if self.width == 1 {
            Value::Bool(x != 0)
        } else {
            Value::Int(x)
        }
    }
    pub fn get(&self, i: i64, line: usize) -> Result<Value, Failure> {
        let at = self.index(i, line)?;
        self.cells
            .borrow()
            .get(at)
            .map(|&x| self.decode(x))
            .ok_or(Invalid("vista expirada"))
    }
    pub fn set(&self, i: i64, x: &Value, line: usize) -> Result<(), Failure> {
        let at = self.index(i, line)?;
        *self
            .cells
            .borrow_mut()
            .get_mut(at)
            .ok_or(Invalid("vista expirada"))? = x.cell()?;
        Ok(())
    }
    pub fn edit(
        &mut self,
        op: &str,
        args: &[Reg],
        v: &[Value],
        line: usize,
        left: &mut usize,
    ) -> Result<Value, Failure> {
        let arg = |i: usize| v[args[i]].cell();
        let bounds = Trap(line, "índice fora dos limites");
        let need = match op {
            "reserve" | "resize" => {
                usize::try_from(arg(0)?).map_err(|_| Trap(line, "capacidade negativa"))?
            }
            "insert" if arg(0)? < 0 || arg(0)? > self.len as i64 => return Err(bounds),
            "push" | "insert" => self.len + 1,
            _ => 0,
        };
        if need > self.cap {
            self.cap = need.max(4).max(2 * self.cap);
            debit(left, self.cap)?;
        }
        let mut data = self.cells.borrow_mut();
        let mut result = Value::Unit;
        match op {
            "reserve" => {}
            "push" => data.push(arg(0)?),
            "resize" => data.resize(need, arg(1)?),
            "insert" => data.insert(arg(0)? as usize, arg(1)?),
            "remove" => result = self.decode(data.remove(self.index(arg(0)?, line)?)),
            "pop" => result = self.decode(data.pop().ok_or(Trap(line, "pop em vetor vazio"))?),
            "truncate" => {
                data.truncate(usize::try_from(arg(0)?).map_err(|_| Trap(line, "tamanho negativo"))?)
            }
            "clear" => data.clear(),
            "reverse" => data.reverse(),
            _ => return Err(Invalid("operação desconhecida")),
        }
        self.len = data.len();
        Ok(result)
    }
}

// Scalar reference independent of the native dispatch, range proof and
// packing. The verifier fixes element types, argument order and arity.
pub(super) fn linear_algebra(
    op: &str,
    args: &[Reg],
    values: &[Value],
    line: usize,
    steps: &mut u64,
    budget: u64,
) -> Result<(), Failure> {
    let arg = |i: usize| &values[args[i]];
    let dst = arg(0).buffer()?;
    let a = arg(1).buffer()?;
    let mut charge = |work: u64| -> Result<(), Failure> {
        if work > budget.saturating_sub(*steps) {
            return Err(Limit("passos"));
        }
        *steps += work;
        Ok(())
    };
    let madd = |acc: i32, x: i32, y: i32| {
        x.checked_mul(y)
            .and_then(|p| acc.checked_add(p))
            .ok_or(Trap(line, "overflow"))
    };
    if op == "scaled_add" {
        if dst.len != a.len {
            return Err(Trap(line, "vetores de tamanhos diferentes"));
        }
        charge(dst.len as u64)?;
        let factor = arg(2).int()? as i32;
        for i in 0..dst.len as i64 {
            let sum = madd(
                dst.get(i, line)?.int()? as i32,
                a.get(i, line)?.int()? as i32,
                factor,
            )?;
            dst.set(i, &Value::Int(i64::from(sum)), line)?;
        }
        return Ok(());
    }
    let b = arg(2).buffer()?;
    let (m, k, n) = (arg(3).int()?, arg(4).int()?, arg(5).int()?);
    if m < 0
        || k < 0
        || n < 0
        || m * k != a.len as i64
        || k * n != b.len as i64
        || m * n != dst.len as i64
    {
        return Err(Trap(line, "dimensões incompatíveis"));
    }
    if dst.len == 0 {
        return Ok(());
    }
    charge(dst.len as u64 * (k as u64 + 1))?;
    let (m, k, n) = (m as usize, k as usize, n as usize);
    for row in 0..m {
        for col in 0..n {
            // Release both input borrows before each write. Disjoint views
            // may be backed by the very same owner.
            let cell = {
                let left = a.cells.borrow();
                let right = b.cells.borrow();
                let x = left
                    .get(a.offset + row * k..a.offset + (row + 1) * k)
                    .ok_or(Invalid("vista expirada"))?;
                let y = right
                    .get(b.offset..b.offset + b.len)
                    .ok_or(Invalid("vista expirada"))?;
                if op == "matmul_f64" {
                    let mut acc = 0.0;
                    for (p, &v) in x.iter().enumerate() {
                        acc += f64::from_bits(v as u64) * f64::from_bits(y[p * n + col] as u64);
                    }
                    Value::Float(acc.to_bits())
                } else {
                    let mut acc = 0;
                    for (p, &v) in x.iter().enumerate() {
                        acc = madd(acc, v as i32, y[p * n + col] as i32)?;
                    }
                    Value::Int(i64::from(acc))
                }
            };
            dst.set((row * n + col) as i64, &cell, line)?;
        }
    }
    Ok(())
}
