//! Independent 64-bit heap model. Reference identities never repeat. Native
//! weak slots reuse generations instead. Channel scheduling is eager and serial.
use super::*;
use Failure::{Invalid, Limit, Trap};
use std::collections::{BTreeSet, VecDeque};

pub(super) fn signature(name: &str) -> Option<(&'static [Ty], Ty)> {
    use Ty::*;
    let sig: (&'static [Ty], Ty) = match name {
        "matmul" => (
            &[
                Buffer(Elem::I32),
                Buffer(Elem::I32),
                Buffer(Elem::I32),
                I32,
                I32,
                I32,
            ],
            Unit,
        ),
        "matmul_f64" => (
            &[
                Buffer(Elem::F64),
                Buffer(Elem::F64),
                Buffer(Elem::F64),
                I32,
                I32,
                I32,
            ],
            Unit,
        ),
        "scaled_add" => (&[Buffer(Elem::I32), Buffer(Elem::I32), I32], Unit),
        "reduce_bounds" => (&[I32, I32, I32], Unit),
        "reduce_count" => (&[I32, Bool], I32),
        "reduce_all" | "reduce_any" => (&[Bool, Bool], Bool),
        "reduce_sum" => (&[I64, I32], I64),
        "text_substring" => (&[Text, I32, I32], Text),
        "text_concat" => (&[Text, Text], Text),
        "text_words" => (&[Text], I32),
        "text_byte" => (&[Text, I32], I32),
        "text_as_bytes" => (&[Text], Bytes),
        "text_length" => (&[Bytes], I32),
        "text_octet" => (&[Bytes, I32], I32),
        "text_contains" | "text_starts" | "text_ends" => (&[Text, Text], Bool),
        "gc" => (&[I32], Gc),
        "adopt" => (&[Text], Gc),
        "root" => (&[Gc], Gc),
        "take_text" | "copy_text" => (&[Gc], Text),
        "has_text" => (&[Gc], Bool),
        "upgrade" => (&[Weak], Gc),
        "weak" => (&[Gc], Weak),
        "alive" => (&[Weak], Bool),
        "edge" => (&[Gc, I32], Gc),
        "edges" | "value" => (&[Gc], I32),
        "link" => (&[Gc, Gc], Unit),
        "unlink" | "set" => (&[Gc, I32], Unit),
        "clear_links" => (&[Gc], Unit),
        "collect" | "collect_trim" | "live" => (&[], I32),
        "collections" | "reclaimed" | "gc_bytes" | "weak_bytes" => (&[], I64),
        "task_channel" => (&[I32], Channel),
        "task_pool" => (&[I32], Unit),
        "task_send" => (&[Channel, I32], Bool),
        "task_space" => (&[Channel], Bool),
        "task_await" | "task_pending" => (&[Channel], I32),
        _ => return None,
    };
    Some(sig)
}
struct Node {
    value: i64,
    roots: usize,
    edges: Vec<usize>,
    cap: usize,
    text: Option<Rc<str>>,
    weak: bool,
}
impl Node {
    fn external(&self) -> usize {
        if self.cap > 2 { self.cap * 8 } else { 0 }
    }
    fn bytes(&self) -> usize {
        80 + self.external() + self.text.as_ref().map_or(0, |s| s.len() + 1)
    }
}
#[derive(Default)]
pub(super) struct Model {
    nodes: BTreeMap<usize, Node>,
    serial: usize,
    bytes: usize,
    weak: usize,
    slots: usize,
    collections: usize,
    reclaimed: usize,
    threshold: usize,
    limit: usize,
    pool: i64,
    work: usize,
}
impl Model {
    fn collect(&mut self, trim: bool, r: &mut Report) -> Result<usize, Failure> {
        self.work += self.nodes.len();
        let mut pending: Vec<_> = self
            .nodes
            .iter()
            .filter_map(|(&i, n)| (n.roots != 0).then_some(i))
            .collect();
        let mut seen = BTreeSet::new();
        while let Some(id) = pending.pop() {
            if seen.insert(id) {
                let edges = &self.nodes[&id].edges;
                self.work += edges.len();
                if self.work > 8_000_000 {
                    return Err(Limit("trabalho do GC"));
                }
                pending.extend(edges);
            }
        }
        let removed = self.nodes.len() - seen.len();
        self.nodes.retain(|id, node| {
            if seen.contains(id) {
                if trim && node.cap >= 256 && node.edges.is_empty() {
                    self.bytes -= node.external();
                    node.edges = vec![];
                    node.cap = 2;
                    r.drops += 1;
                }
                true
            } else {
                self.bytes -= node.bytes();
                self.weak -= usize::from(node.weak);
                if let Some(text) = &node.text {
                    r.live_bytes -= text.len() + 1;
                    r.drops += 1;
                }
                r.drops += 1 + usize::from(node.cap > 2);
                false
            }
        });
        if trim && self.slots >= 256 && self.weak == 0 {
            self.slots = 0;
            r.drops += 1;
        }
        self.threshold = 64.max(2 * self.nodes.len());
        self.limit = 65536.max(2 * self.bytes);
        self.collections += 1;
        self.reclaimed += removed;
        Ok(removed)
    }
    pub fn finish(&mut self, r: &mut Report) -> Result<(), Failure> {
        if !self.nodes.is_empty() {
            self.collect(false, r)?;
        }
        if !self.nodes.is_empty() {
            return Err(Invalid("raiz viva no fim"));
        }
        if self.slots > 0 {
            r.drops += 1;
        }
        r.collections = self.collections;
        r.reclaimed = self.reclaimed;
        Ok(())
    }
    pub fn drop_local(&mut self, value: &Value, r: &mut Report) -> Result<(), Failure> {
        match value {
            Value::Handle(id) => {
                let n = self.nodes.get_mut(id).ok_or(Invalid("raiz expirada"))?;
                n.roots = n.roots.checked_sub(1).ok_or(Invalid("raiz duplicada"))?;
            }
            Value::Channel(..) => r.drops += 1,
            _ => {}
        }
        Ok(())
    }
    pub fn invoke(
        &mut self,
        name: &str,
        args: &[Reg],
        v: &[Value],
        line: usize,
        r: &mut Report,
    ) -> Result<Value, Failure> {
        let arg = |i: usize| &v[args[i]];
        let num = |i| arg(i).int();
        let handle = |i| match arg(i) {
            Value::Handle(id) => Ok(*id),
            _ => Err(Invalid("referência esperada")),
        };
        let integer = |n: usize| Value::Int(n as i64);
        let mut result = Value::Unit;
        match name {
            "reduce_bounds" => {
                if !(1..=64).contains(&num(2)?) {
                    return Err(Trap(line, "esperava 1 a 64 threads"));
                }
                if num(1)? - num(0)? > i32::MAX as i64 {
                    return Err(Trap(line, "intervalo paralelo grande demais"));
                }
            }
            "reduce_count" => result = Value::Int(num(0)? + i64::from(arg(1).boolean()?)),
            "reduce_sum" => result = Value::Int(num(0)? + num(1)?),
            "reduce_all" => result = Value::Bool(arg(0).boolean()? && arg(1).boolean()?),
            "reduce_any" => result = Value::Bool(arg(0).boolean()? || arg(1).boolean()?),
            "text_substring" => {
                let part = arg(0)
                    .text()?
                    .get(num(1)? as usize..num(2)? as usize)
                    .ok_or(Trap(line, "fatia UTF-8 inválida"))?;
                result = Value::Text(part.into());
            }
            "text_concat" => {
                let (a, b) = (arg(0).text()?, arg(1).text()?);
                if a.len() + b.len() > 16 * 1024 * 1024 {
                    return Err(Limit("tamanho do texto"));
                }
                result = Value::Text(format!("{a}{b}").into());
            }
            "text_words" => {
                result = integer(
                    arg(0)
                        .text()?
                        .split([' ', '\t', '\n', '\r', '\x0b', '\x0c'])
                        .filter(|s| !s.is_empty())
                        .count(),
                )
            }
            "text_as_bytes" => result = arg(0).clone(),
            "text_length" => result = integer(arg(0).text()?.len()),
            "text_octet" | "text_byte" => {
                result = integer(
                    *arg(0)
                        .text()?
                        .as_bytes()
                        .get(num(1)? as usize)
                        .ok_or(Trap(line, "índice fora dos limites"))? as usize,
                )
            }
            "text_contains" => result = Value::Bool(arg(0).text()?.contains(arg(1).text()?)),
            "text_starts" => result = Value::Bool(arg(0).text()?.starts_with(arg(1).text()?)),
            "text_ends" => result = Value::Bool(arg(0).text()?.ends_with(arg(1).text()?)),
            "gc" | "adopt" => {
                if self.nodes.len() >= self.threshold.max(64) || self.bytes >= self.limit.max(65536)
                {
                    self.collect(false, r)?;
                }
                if self.nodes.len() >= 250_000 {
                    return Err(Limit("nós do GC"));
                }
                let (value, text) = match arg(0) {
                    Value::Text(s) => (0, Some(s.clone())),
                    x => (x.int()?, None),
                };
                let node = Node {
                    value,
                    text,
                    roots: 0,
                    weak: false,
                    edges: vec![],
                    cap: 2,
                };
                self.serial += 1;
                self.bytes += node.bytes();
                r.allocations += 1;
                self.nodes.insert(self.serial, node);
                result = Value::Handle(self.serial);
            }
            "collect" | "collect_trim" => {
                result = integer(self.collect(name == "collect_trim", r)?)
            }
            "collections" => result = integer(self.collections),
            "reclaimed" => result = integer(self.reclaimed),
            "live" => result = integer(self.nodes.len()),
            "weak_bytes" => result = integer(16 * self.slots),
            "gc_bytes" => result = integer(self.bytes),
            "alive" => result = Value::Bool(self.nodes.contains_key(&handle(0)?)),
            "task_pool" => {
                let n = num(0)?;
                if !(1..=64).contains(&n) || self.pool != 0 && self.pool != n {
                    return Err(Trap(line, "pool requer tamanho fixo entre 1 e 64"));
                }
                self.pool = n;
            }
            "task_channel" => {
                let n = num(0)?;
                if n < 1 {
                    return Err(Trap(line, "capacidade inválida"));
                }
                r.allocations += 1;
                result = Value::Channel(
                    Rc::new(std::cell::RefCell::new(VecDeque::new())),
                    n as usize,
                );
            }
            "task_pending" | "task_send" | "task_await" | "task_space" => {
                let Value::Channel(queue, cap) = arg(0) else {
                    return Err(Invalid("canal esperado"));
                };
                let mut q = queue.borrow_mut();
                result = match name {
                    "task_pending" => integer(q.len()),
                    "task_await" => Value::Int(q.pop_front().ok_or(Trap(line, "canal vazio"))?),
                    _ => {
                        let free = q.len() < *cap;
                        if free {
                            if name == "task_send" {
                                q.push_back(num(1)?);
                            } else if self.pool == 0 {
                                self.pool = 4;
                            }
                        }
                        Value::Bool(free)
                    }
                };
            }
            _ => {
                let id = handle(0)?;
                let node = self
                    .nodes
                    .get_mut(&id)
                    .ok_or(Trap(line, "referência fraca expirada"))?;
                match name {
                    "root" => {
                        node.roots += 1;
                        result = Value::Handle(id);
                    }
                    "upgrade" => result = Value::Handle(id),
                    "weak" => {
                        if !node.weak {
                            if self.weak == self.slots {
                                r.drops += usize::from(self.slots != 0);
                                r.allocations += 1;
                                self.slots = (2 * self.slots).max(16);
                            }
                            self.weak += 1;
                            node.weak = true;
                        }
                        result = Value::Handle(id);
                    }
                    "set" => node.value = num(1)?,
                    "value" => result = Value::Int(node.value),
                    "has_text" => result = Value::Bool(node.text.is_some()),
                    "copy_text" | "take_text" => {
                        let text = node.text.clone().ok_or(Trap(line, "nó sem String"))?;
                        if name == "take_text" {
                            node.text = None;
                            self.bytes -= text.len() + 1;
                        }
                        result = Value::Text(text);
                    }
                    "edges" => result = integer(node.edges.len()),
                    "clear_links" => node.edges.clear(),
                    "link" => {
                        if node.edges.len() == node.cap {
                            self.bytes -= node.external();
                            r.drops += usize::from(node.cap > 2);
                            node.cap += node.cap / 2 + 2;
                            self.bytes += node.external();
                            r.allocations += 1;
                        }
                        node.edges.push(handle(1)?);
                    }
                    "edge" | "unlink" => {
                        let i = num(1)? as usize;
                        let edge = *node
                            .edges
                            .get(i)
                            .ok_or(Trap(line, "índice fora dos limites"))?;
                        if name == "unlink" {
                            node.edges.remove(i);
                        } else {
                            result = Value::Handle(edge);
                        }
                    }
                    _ => return Err(Invalid("serviço desconhecido")),
                }
            }
        }
        Ok(result)
    }
}
