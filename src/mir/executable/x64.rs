//! Standalone Linux x86-64 backend. Input is a verified MIR image. Only
//! numeric identifiers and encoded bytes may cross into assembler syntax.
use super::*;
mod registers;
use std::collections::BTreeSet;
use std::fmt::Write;

#[derive(Default)]
struct Asm {
    code: String,
    pool: BTreeMap<String, usize>,
    faults: BTreeSet<usize>,
}
fn slot(r: Reg) -> String {
    format!("QWORD PTR [rbp-{}]", (r + 1) * 8)
}
struct Element {
    width: usize,
    part: &'static str,
    suffix: &'static str,
    load: &'static str,
}
impl Element {
    fn of(t: Ty) -> Result<Self, String> {
        let (width, part, suffix, load) = match t {
            Ty::Buffer(Elem::I32) => (4, "eax", "d", "movsxd rax,DWORD PTR"),
            Ty::Buffer(Elem::I64) => (8, "rax", "q", "mov rax,QWORD PTR"),
            Ty::Buffer(Elem::Bool) => (1, "al", "b", "movzx eax,BYTE PTR"),
            _ => return Err("elemento x64 incompatível".into()),
        };
        Ok(Self {
            width,
            part,
            suffix,
            load,
        })
    }
}
impl Asm {
    fn line(&mut self, s: impl AsRef<str>) {
        self.code.push_str(s.as_ref());
        self.code.push('\n');
    }
    fn string(&mut self, s: &str) -> usize {
        let next = self.pool.len();
        *self.pool.entry(s.to_owned()).or_insert(next)
    }
    fn fault(&mut self, line: usize, msg: &str) -> String {
        let label = self.string(&format!("BeFaster: linha {line}: {msg}\n"));
        self.faults.insert(label);
        format!(".Lfail{label}")
    }
    fn literal(&mut self, s: &str) {
        let id = self.string(s);
        self.line(format!(
            "lea rsi,[rip+.Ls{id}]\nmov edx,{}\ncall .Lstdout",
            s.len()
        ));
    }
    fn binary(&mut self, op: &str, ty: Ty, line: usize) -> Result<(), String> {
        let narrow = ty == Ty::I32;
        let (x, y) = if narrow {
            ("eax", "ecx")
        } else {
            ("rax", "rcx")
        };
        match op {
            "+" | "-" | "*" => {
                let instr = match op {
                    "+" => "add",
                    "-" => "sub",
                    _ => "imul",
                };
                let fail = self.fault(line, "overflow");
                self.line(format!("{instr} {x},{y}\njo {fail}"));
            }
            "/" | "%" => {
                let zero = self.fault(line, "divisão por zero");
                let overflow = self.fault(line, "overflow");
                let min = if narrow { i32::MIN as i64 } else { i64::MIN };
                self.line(format!("test rcx,rcx\njz {zero}\ncmp rcx,-1\njne 1f\nmov rdx,{min}\ncmp rax,rdx\nje {overflow}\n1:\ncqo\nidiv rcx"));
                if op == "%" {
                    self.line("mov rax,rdx");
                }
            }
            _ => {
                let cond = match op {
                    "==" => "e",
                    "!=" => "ne",
                    "<" => "l",
                    "<=" => "le",
                    ">" => "g",
                    ">=" => "ge",
                    _ => return Err("operador x64 não suportado".into()),
                };
                if ty == Ty::Text {
                    self.line("mov rsi,rax\nmov rdi,rcx\ncall .Lstrcmp");
                } else {
                    self.line("cmp rax,rcx");
                }
                self.line(format!("set{cond} al\nmovzx eax,al"));
                return Ok(());
            }
        }
        if narrow {
            self.line("movsxd rax,eax");
        }
        Ok(())
    }
    fn function(&mut self, id: Id, f: &Function, optimize: bool) -> Result<(), String> {
        if f.types.len() > 65536
            || f.types.iter().any(|t| {
                !matches!(
                    t,
                    Ty::I32
                        | Ty::I64
                        | Ty::Bool
                        | Ty::Unit
                        | Ty::Text
                        | Ty::Bytes
                        | Ty::Ref(Elem::I32 | Elem::I64 | Elem::Bool)
                        | Ty::Buffer(Elem::I32 | Elem::I64 | Elem::Bool)
                )
            })
        {
            return Err(format!("tipo ou quadro fora do backend x64 em f{id}"));
        }
        let locations = optimize.then(|| registers::allocate(f));
        let slot = |r: Reg| {
            locations
                .as_ref()
                .and_then(|map| map[r])
                .map(str::to_string)
                .unwrap_or_else(|| slot(r))
        };
        // A descriptor (pointer,length) is frame-local. Copying views
        // aliases the backing store, only owner cleanup issues munmap.
        let count = f
            .code
            .iter()
            .filter(|inst| matches!(inst.op, Op::Array(..) | Op::Slice(..)))
            .count();
        let frame = f.types.len() * 8 + count * 16;
        let mut descriptors = (1..=count).map(|n| f.types.len() * 8 + n * 16);
        let row = f.guard.unwrap_or(f.code[0].line);
        let stack = self.fault(row, "limite de pilha x64");
        self.line(format!(
            "f{id}:\npush rbp\nmov rbp,rsp\nlea rax,[rsp-{}]\ncmp rax,r13\njb {stack}\nmov rsp,rax",
            frame
        ));
        if let Some(line) = f.guard {
            let fail = self.fault(line, "limite de recursão");
            self.line(format!(
                "cmp r14,{}\njae {fail}\ninc r14",
                crate::hir::RECURSION_LIMIT
            ));
        }
        for r in 0..f.params {
            self.line(format!("mov rax,[rbp+{}]\nmov {},rax", 16 + 8 * r, slot(r)));
        }
        let pc_label = |pc| format!(".Lpc{id}_{pc}");
        for (pc, inst) in f.code.iter().enumerate() {
            let line = inst.line;
            self.line(format!("{}:", pc_label(pc)));
            let dest = match &inst.op {
                Op::Const(d, v) => {
                    match v {
                        Value::Int(n) => self.line(format!("mov rax,{n}")),
                        Value::Bool(b) => self.line(format!("mov eax,{}", u8::from(*b))),
                        Value::Text(s) => {
                            let n = self.string(s);
                            self.line(format!("lea rax,[rip+.Ls{n}]"));
                        }
                        _ => return Err("constante x64 inválida".into()),
                    }
                    d
                }
                Op::Copy(d, s) | Op::Not(d, s) => {
                    self.line(format!("mov rax,{}", slot(*s)));
                    if matches!(inst.op, Op::Not(..)) {
                        self.line("xor eax,1");
                    }
                    d
                }
                Op::Address(d, base, path) if path.is_empty() => {
                    self.line(format!("lea rax,[rbp-{}]", 8 * (base + 1)));
                    d
                }
                Op::Load(d, ptr) => {
                    self.line(format!("mov rcx,{}\nmov rax,[rcx]", slot(*ptr)));
                    d
                }
                Op::StoreRef(ptr, value) => {
                    self.line(format!(
                        "mov rcx,{}\nmov rax,{}\nmov [rcx],rax",
                        slot(*ptr),
                        slot(*value)
                    ));
                    continue;
                }
                Op::Move(d, s) => {
                    self.line(format!("mov rax,{}\nmov {},0", slot(*s), slot(*s)));
                    d
                }
                Op::Acquire(d, s) => {
                    let oom = self.fault(line, "memória insuficiente");
                    self.line(format!("mov rax,{}\nmov rsi,[rax-8]\nadd rsi,9\ncall .Lmap\njs {oom}\nmov rdi,rax\nmov rcx,rsi\nmov rsi,{}\nsub rsi,8\nrep movsb\nadd rax,8",slot(*s),slot(*s)));
                    d
                }
                Op::Array(d, args, repeat) => {
                    let spec = Element::of(f.types[*d])?;
                    let w = spec.width;
                    let neg = self.fault(line, "tamanho de array inválido");
                    let oom = self.fault(line, "memória insuficiente");
                    let desc = descriptors.next().unwrap();
                    if let Some(n) = repeat {
                        self.line(format!("mov rsi,{}\ntest rsi,rsi\njs {neg}", slot(*n)));
                    } else {
                        self.line(format!("mov rsi,{}", args.len()));
                    }
                    self.line(format!("lea rbx,[rbp-{desc}]\nmov [rbx+8],rsi\nimul rsi,{w}\ncall .Lmap\njs {oom}\nmov [rbx],rax\nmov rdi,rax"));
                    if repeat.is_some() {
                        self.line(format!(
                            "mov rax,{}\nmov rcx,[rbx+8]\nrep stos{}",
                            slot(args[0]),
                            spec.suffix
                        ));
                    } else {
                        for (i, r) in args.iter().enumerate() {
                            self.line(format!(
                                "mov rax,{}\nmov [rdi+{}],{}",
                                slot(*r),
                                i * w,
                                spec.part
                            ));
                        }
                    }
                    self.line("mov rax,rbx");
                    d
                }
                Op::Count(d, s, _) => {
                    // Vector mutation opcodes are rejected by this backend.
                    self.line(format!("mov rax,{}\nmov rax,[rax+8]", slot(*s)));
                    d
                }
                Op::Slice(d, s, lo, hi) => {
                    let w = Element::of(f.types[*d])?.width;
                    let fail = self.fault(line, "fatia fora dos limites");
                    let desc = descriptors.next().unwrap();
                    self.line(format!("mov rbx,{}\nmov rcx,{}\nmov rdx,{}\ncmp rcx,rdx\nja {fail}\ncmp rdx,[rbx+8]\nja {fail}\nsub rdx,rcx\nmov rbx,[rbx]\nlea rcx,[rbx+rcx*{w}]\nlea rax,[rbp-{desc}]\nmov [rax],rcx\nmov [rax+8],rdx",slot(*s),slot(*lo),slot(*hi)));
                    d
                }
                Op::Index(d, s, i) | Op::Write(s, i, d) => {
                    let spec = Element::of(f.types[*s])?;
                    let fail = self.fault(line, "índice fora dos limites");
                    self.line(format!(
                        "mov rbx,{}\nmov rcx,{}\ncmp rcx,[rbx+8]\njae {fail}\nmov rbx,[rbx]",
                        slot(*s),
                        slot(*i)
                    ));
                    if matches!(inst.op, Op::Write(..)) {
                        self.line(format!(
                            "mov rax,{}\nmov [rbx+rcx*{}],{}",
                            slot(*d),
                            spec.width,
                            spec.part
                        ));
                        continue;
                    }
                    self.line(format!("{} [rbx+rcx*{}]", spec.load, spec.width));
                    d
                }
                Op::DropIfLive(r) => {
                    self.line(format!(
                        "mov rax,{}\ntest rax,rax\njz 1f\nmov {},0",
                        slot(*r),
                        slot(*r)
                    ));
                    if f.types[*r] == Ty::Text {
                        self.line("lea rdi,[rax-8]\nmov rsi,[rdi]\nadd rsi,9");
                    } else {
                        let w = Element::of(f.types[*r])?.width;
                        self.line(format!(
                            "mov rdi,[rax]\nmov rsi,[rax+8]\ntest rsi,rsi\njz 1f\nimul rsi,{w}"
                        ));
                    }
                    self.line("mov eax,11\nsyscall\ntest rax,rax\njs .Lfatal\n1:");
                    continue;
                }
                Op::Binary(d, op, a, b) => {
                    self.line(format!("mov rax,{}\nmov rcx,{}", slot(*a), slot(*b)));
                    self.binary(op, f.types[*a], line)?;
                    d
                }
                Op::Arg(d, i, fallback) => {
                    let neg = self.fault(line, "índice de argumento negativo");
                    let invalid = self.fault(line, "argumento inválido para i32");
                    self.line(format!(
                        "mov rax,{}\ntest rax,rax\njs {neg}\nmov rdx,{}\ncall .Larg\njc {invalid}",
                        slot(*i),
                        slot(*fallback)
                    ));
                    d
                }
                Op::Service(d, name, args)
                    if matches!(name.as_str(), "text_starts" | "text_ends") =>
                {
                    self.line(format!("mov rsi,{}\nmov rdi,{}\nmov rcx,[rdi-8]\nmov rdx,[rsi-8]\nxor eax,eax\nsub rdx,rcx\njb 2f",slot(args[0]),slot(args[1])));
                    if name == "text_ends" {
                        self.line("add rsi,rdx");
                    }
                    // test sets ZF on an empty needle even when cmpsb does no work.
                    self.line("test rcx,rcx\nrepe cmpsb\nsete al\n2:");
                    d
                }
                Op::Service(d, name, args) if name == "text_substring" => {
                    let fail = self.fault(line, "fatia UTF-8 inválida");
                    let oom = self.fault(line, "memória insuficiente");
                    self.line(format!("mov rbx,{}\nmov rcx,{}\nmov rdx,{}\ncmp rcx,rdx\nja {fail}\ncmp rdx,[rbx-8]\nja {fail}",slot(args[0]),slot(args[1]),slot(args[2])));
                    for index in ["rcx", "rdx"] {
                        self.line(format!(
                            "mov al,[rbx+{index}]\nand al,192\ncmp al,128\nje {fail}"
                        ));
                    }
                    self.line(format!("add rbx,rcx\nsub rdx,rcx\nlea rsi,[rdx+9]\ncall .Lmap\njs {oom}\nlea rcx,[rsi-9]\nmov [rax],rcx\nadd rax,8\nmov rdi,rax\nmov rsi,rbx\nrep movsb"));
                    d
                }
                Op::Service(d, name, args) if name == "text_concat" => {
                    let long = self.fault(line, "texto longo demais");
                    let oom = self.fault(line, "memória insuficiente");
                    self.line(format!("mov rbx,{}\nmov rax,{}\nmov rsi,[rbx-8]\nadd rsi,[rax-8]\ncmp rsi,2147483647\nja {long}\nadd rsi,9\ncall .Lmap\njs {oom}\nsub rsi,9\nmov [rax],rsi\nadd rax,8\nmov rdi,rax",slot(args[0]),slot(args[1])));
                    for &arg in args {
                        self.line(format!("mov rsi,{}\nmov rcx,[rsi-8]\nrep movsb", slot(arg)));
                    }
                    d
                }
                // Immutable UTF-8 spans borrow the length-prefixed storage.
                Op::Service(d, name, args) if name == "text_as_bytes" => {
                    self.line(format!("mov rax,{}", slot(args[0])));
                    d
                }
                Op::Service(d, name, args) if name == "text_length" => {
                    self.line(format!("mov rax,{}\nmov rax,[rax-8]", slot(args[0])));
                    d
                }
                Op::Service(d, name, args)
                    if matches!(name.as_str(), "text_byte" | "text_octet") =>
                {
                    let fail = self.fault(line, "índice fora dos limites");
                    self.line(format!("mov rax,{}\nmov rcx,{}\ncmp rcx,[rax-8]\njae {fail}\nmovzx eax,byte ptr [rax+rcx]",slot(args[0]),slot(args[1])));
                    d
                }
                Op::Length(d, s, chars) => {
                    self.line(format!("mov rsi,{}\nmov rax,[rsi-8]", slot(*s)));
                    if *chars {
                        self.line("mov rcx,rax\nxor eax,eax\n1:\ntest rcx,rcx\njz 2f\nmov dl,[rsi]\ninc rsi\nand dl,192\ncmp dl,128\nsetne dl\nmovzx edx,dl\nadd rax,rdx\ndec rcx\njmp 1b\n2:");
                    }
                    d
                }
                Op::Call(d, target, args) => {
                    for &r in args.iter().rev() {
                        self.line(format!("push {}", slot(r)));
                    }
                    self.line(format!("call f{target}\nadd rsp,{}", args.len() * 8));
                    d
                }
                Op::Branch(r, when, target) => {
                    self.line(format!(
                        "cmp {},0\n{} {}",
                        slot(*r),
                        if *when { "jne" } else { "je" },
                        pc_label(*target)
                    ));
                    continue;
                }
                Op::Jump(target) => {
                    self.line(format!("jmp {}", pc_label(*target)));
                    continue;
                }
                Op::Assert(r) => {
                    let fail = self.fault(line, "assert falhou");
                    self.line(format!("cmp {},0\nje {fail}", slot(*r)));
                    continue;
                }
                Op::Out(args, nl) => {
                    for (i, &r) in args.iter().enumerate() {
                        if *nl && i > 0 {
                            self.literal(" ");
                        }
                        self.line(format!("mov rax,{}", slot(r)));
                        match f.types[r] {
                            Ty::Bool => {
                                self.line("test eax,eax\njz 1f");
                                self.literal("true");
                                self.line("jmp 2f\n1:");
                                self.literal("false");
                                self.line("2:");
                            }
                            Ty::Text => self.line("mov rsi,rax\nmov rdx,[rax-8]\ncall .Lstdout"),
                            Ty::I32 | Ty::I64 => self.line("call .Ldecimal"),
                            _ => return Err("saída x64 inválida".into()),
                        }
                    }
                    if *nl {
                        self.literal("\n");
                    }
                    continue;
                }
                Op::Ret(r) => {
                    if let Some(r) = r {
                        self.line(format!("mov rax,{}", slot(*r)));
                    } else {
                        self.line("xor eax,eax");
                    }
                    if f.guard.is_some() {
                        self.line("dec r14");
                    }
                    self.line("leave\nret");
                    continue;
                }
                Op::Unreachable => {
                    self.line("ud2");
                    continue;
                }
                _ => return Err(format!("operação fora do backend x64 na linha {line}")),
            };
            self.line(format!("mov {},rax", slot(*dest)));
        }
        Ok(())
    }
}
impl Image {
    pub fn linux_x64(&self) -> Result<String, String> {
        self.emit_linux_x64(false)
    }
    pub fn emit_linux_x64(&self, optimize: bool) -> Result<String, String> {
        let mut asm = Asm::default();
        asm.line(include_str!("linux64.s"));
        asm.line(format!(".set bf_main,f{}", self.main));
        for (&id, f) in &self.functions {
            asm.function(id, f, optimize)?;
        }
        for id in asm.faults {
            writeln!(asm.code,".Lfail{id}:\nlea rsi,[rip+.Ls{id}]\nmov rdx,[rsi-8]\nmov edi,2\ncall .Lwrite\njmp .Lfatal").unwrap();
        }
        asm.code.push_str(".section .rodata\n");
        for (s, id) in asm.pool {
            writeln!(asm.code, ".balign 8\n.quad {}\n.Ls{id}:", s.len()).unwrap();
            for chunk in s.as_bytes().chunks(32) {
                asm.code.push_str(".byte ");
                for b in chunk {
                    write!(asm.code, "{b},").unwrap();
                }
                asm.code.pop();
                asm.code.push('\n');
            }
            asm.code.push_str(".byte 0\n");
        }
        Ok(asm.code)
    }
}
