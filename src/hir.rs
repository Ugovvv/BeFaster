use crate::lexer::Token;

#[derive(Debug, Clone, Copy, PartialEq, Eq, serde::Serialize, serde::Deserialize)]
pub enum Elem {
    I32,
    I64,
    F64,
    Bool,
}
impl Elem {
    pub fn ty(self) -> Type {
        match self {
            Self::I32 => Type::I32,
            Self::I64 => Type::I64,
            Self::F64 => Type::F64,
            Self::Bool => Type::Bool,
        }
    }
}
#[derive(Debug, Clone, Copy, PartialEq, Eq, serde::Serialize, serde::Deserialize)]
pub enum Type {
    Record(Id, bool),
    Tag(Id),
    Channel,
    Bytes,
    Array(Elem),
    Vector(Elem),
    Gc,
    Weak,
    View(Elem, bool),
    Ref(Elem, bool),
    I32,
    I64,
    Bool,
    Str,
    Owned,
    Borrow,
    F64,
    Void,
}
impl Type {
    pub fn tracked(self) -> bool {
        matches!(
            self,
            Self::Record(..)
                | Self::Gc
                | Self::Vector(_)
                | Self::Owned
                | Self::Borrow
                | Self::Array(_)
                | Self::View(..)
        )
    }
    pub fn scalar(self) -> Option<Elem> {
        Some(match self {
            Self::I32 => Elem::I32,
            Self::I64 => Elem::I64,
            Self::F64 => Elem::F64,
            Self::Bool => Elem::Bool,
            _ => return None,
        })
    }
    pub fn element(self) -> Option<Elem> {
        match self {
            Self::Vector(t) | Self::Array(t) | Self::View(t, _) => Some(t),
            _ => None,
        }
    }
    pub fn borrowed(self) -> bool {
        matches!(self, Self::View(..) | Self::Ref(..) | Self::Borrow)
    }
    pub fn exclusive(self) -> bool {
        matches!(self, Self::View(_, true) | Self::Ref(_, true))
    }
    pub fn numeric(self) -> bool {
        matches!(self, Self::I32 | Self::I64 | Self::F64)
    }
}
impl std::fmt::Display for Type {
    fn fmt(&self, f: &mut std::fmt::Formatter) -> std::fmt::Result {
        write!(
            f,
            "{}",
            match self {
                Self::Record(id, _) => return write!(f, "struct#{id}"),
                Self::Tag(id) => return write!(f, "enum#{id}"),
                Self::Channel => "Channel",
                Self::Bytes => "Bytes",
                Self::Gc => "Gc",
                Self::Weak => "Weak",
                Self::Vector(t) => return write!(f, "Vec<{}>", t.ty()),
                Self::Array(t) => return write!(f, "{}[]", t.ty()),
                Self::View(t, m) =>
                    return write!(f, "&{}{}[]", if *m { "mut " } else { "" }, t.ty()),
                Self::Ref(t, m) => return write!(f, "&{}{}", if *m { "mut " } else { "" }, t.ty()),
                Self::I32 => "i32",
                Self::I64 => "i64",
                Self::F64 => "f64",
                Self::Str => "str",
                Self::Owned => "String",
                Self::Borrow => "&String",
                Self::Void => "void",
                Self::Bool => "bool",
            }
        )
    }
}
pub type Id = usize;
pub struct Definition {
    pub path: std::path::PathBuf,
    pub line: usize,
    pub column: usize,
    pub len: usize,
}
pub(crate) const RECURSION_LIMIT: usize = 512;
pub struct Program {
    pub external: std::collections::HashMap<Id, Definition>,
    pub records: Vec<Record>,
    pub gc_site: Option<usize>,
    pub recursive: std::collections::BTreeSet<Id>,
    pub reachable: std::collections::BTreeSet<Id>,
    pub functions: Vec<Function>,
    pub symbols: Vec<Symbol>,
}
pub struct Record {
    pub tagged: bool,
    pub fields: Vec<(String, Type)>,
}
#[derive(serde::Serialize, serde::Deserialize)]
pub struct Symbol {
    pub token: Token,
    pub def: Id,
    pub label: String,
}
#[derive(serde::Serialize, serde::Deserialize)]
pub struct Function {
    pub name: Token,
    pub args: Vec<(Id, Type)>,
    pub result: Type,
    pub body: Block,
}
pub type Block = Vec<Stmt>;
#[derive(serde::Serialize, serde::Deserialize)]
pub enum Stmt {
    Let(Id, Expr),
    Allocate(Id, Expr),
    Adopt(Id, Id, usize),
    VectorOp {
        owner: Id,
        elem: Elem,
        op: String,
        args: Vec<Expr>,
        pos: usize,
        result: Option<Id>,
    },
    Move(Id, Id, usize, Type),
    Array(Id, Elem, Vec<Expr>, Option<Expr>),
    Write(Expr, Token, Expr),
    Store(Id, Expr),
    Out(Vec<Expr>, bool),
    Assert(Expr),
    Eval(Expr),
    If(Expr, Block, Block),
    Chain(Vec<(Expr, Block)>, Block),
    While(Expr, Block),
    For(Id, Expr, Expr, bool, Block),
    Return(Option<Expr>),
    Break,
    Continue,
}
#[derive(Clone, serde::Serialize, serde::Deserialize)]
pub struct Expr {
    pub pos: usize,
    pub ty: Type,
    pub kind: Kind,
}
#[derive(Clone, serde::Serialize, serde::Deserialize)]
pub enum Kind {
    Record(Vec<Expr>),
    Field(Id, Vec<usize>),
    Variant(usize, Option<Box<Expr>>),
    ParseInt(Box<Expr>),
    TakeString(Id, usize),
    Transfer(Id),
    Literal(Literal),
    Local(Id),
    Address(Id),
    Deref(Id),
    Len(Box<Expr>),
    Slice(Id, Box<Expr>, Box<Expr>),
    Index(Id, Box<Expr>),
    Arg(Box<Expr>, Box<Expr>),
    Call(Id, Vec<Expr>),
    Parallel(Id, Vec<Expr>, String),
    Builtin(String, Vec<Expr>),
    Capacity(Box<Expr>),
    Unary(String, Box<Expr>),
    Binary(String, Box<Expr>, Box<Expr>),
}
#[derive(Clone, Debug, serde::Serialize, serde::Deserialize)]
pub enum Literal {
    Int(i64),
    Float(f64),
    Text(String),
    Bool(bool),
}

/// A region is relative to a single root. Absence of a proof always
/// means the entire root. The encoding is shared by call checking and MIR.
#[derive(Clone, Debug, Default, serde::Serialize, serde::Deserialize)]
pub(crate) struct Region(Vec<i32>);
impl Region {
    pub fn data(&self) -> &[i32] {
        if self.0.is_empty() { &[0] } else { &self.0 }
    }
    pub fn overlaps(&self, other: &Self) -> bool {
        crate::native::overlap(self.data(), other.data())
    }
    pub fn field(path: &[usize]) -> Self {
        let mut v = vec![path.len() as i32];
        v.extend(path.iter().map(|&x| x as i32));
        Self(v)
    }
    fn number(e: &Expr) -> Option<i32> {
        if let Kind::Literal(Literal::Int(i)) = e.kind
            && i >= 0
        {
            i.try_into().ok()
        } else {
            None
        }
    }
    pub fn index(i: &Expr) -> Self {
        match Self::number(i) {
            Some(lo) if lo < i32::MAX => Self(vec![-1, lo, lo + 1]),
            _ => Self::default(),
        }
    }
    pub fn slice(lo: &Expr, hi: &Expr) -> Self {
        match (Self::number(lo), Self::number(hi)) {
            (Some(a), Some(b)) if a <= b => Self(vec![-1, a, b]),
            _ => Self::default(),
        }
    }
}
impl Expr {
    pub(crate) fn region(&self) -> Region {
        match &self.kind {
            Kind::Field(_, path) => Region::field(path),
            Kind::Slice(_, a, b) => Region::slice(a, b),
            Kind::Index(_, i) => Region::index(i),
            _ => Region::default(),
        }
    }
    pub(crate) fn origin(&self) -> Id {
        match self.kind {
            Kind::Local(id) | Kind::Address(id) | Kind::Field(id, _) | Kind::Slice(id, ..) => id,
            _ => unreachable!("referência sem origem"),
        }
    }
}
