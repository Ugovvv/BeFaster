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
