"""Differential execution of pre-optimization MIR, native debug and native release."""
from collections import Counter
from pathlib import Path
import json
import os
import re
import subprocess
import sys
import tempfile

ROOT = Path(__file__).resolve().parents[1]
CASES = [
    # name, source, status, stdout, drops or expected diagnostic, optional argv
    ("float", "fn main(){@::out(-0.0,0.1,0.00001,1.0e20,1.0/3.0)}",0,b"-0 0.10000000000000001 1.0000000000000001e-05 1e+20 0.33333333333333331\n",0),
    ("float-zero", "fn main(){@::out(1.0/(-0.0))}",101,b"","divisão por zero"),
    ("scalar-ref", "fn f(x:&mut i32){*x+=5} fn main(){mut x=2;f(&mut x);@::out(x)}",0,b"7\n",0),
    ("field-ref", "struct A {x:i32} struct B {a:A} fn f(x:&mut i32){*x+=5} fn main(){mut p=B(A(1));val q=p.a.x;f(&mut p.a.x);p.a.x*=2;@::out(p.a.x,q)}",0,b"12 1\n",0),
    ("parallel", "fn id(x:i32):i32{ret x} fn ok(x:i32):bool{ret x>0} fn main(){@::out(@::parallel_sum(-2,4,2,id),@::parallel_count(-2,4,2,ok),@::parallel_any(1,0,2,ok),@::parallel_all(2,2,1,ok))}",0,b"3 3 false true\n",0),
    ("range", "fn ok(x:i32):bool{ret true} fn main(){@::out(@::parallel_count(-2147483648,1,1,ok))}",101,b"","intervalo paralelo grande demais"),
    ("cycle", (ROOT/"tests/cycles.bfster").read_text(), 0, b"", 2),
    ("adopt", (ROOT/"tests/hybrid.bfster").read_text(), 0, b"", 4),
    ("trim", (ROOT/"tests/trim14.bfster").read_text(), 0, b"", 4771),
    ("pool", (ROOT/"tests/tasks.bfster").read_text(), 0, b"", 2),
    ("full", "fn fail(x:i32):i32{ret 1/x} fn main(){val ch=@::channel(1);assert(@::send(ch,2));assert(!@::spawn(ch,0,fail));@::out(@::await(ch))}",0,b"2\n",1),
    ("expired", "fn weak():Weak{val a=@::gc(1);ret @::weak(a)} fn main(){val w=weak();@::collect();val n=@::upgrade(w)}",101,b"","referência fraca expirada"),
    ("records", (ROOT/"tests/records.bfster").read_text(), 0, b"", 1),
    ("owned-result", (ROOT/"tests/cases/relay.bfster").read_text(), 0, b"", 2),
    ("views", (ROOT/"tests/views.bfster").read_text(), 0, b"", 4),
    ("empty", "fn main(){val x:i32[]=[];val y=move x;@::out(@::count(y))}", 0, b"0\n", 0),
    ("wide", "fn main(){mut x:i64[]=[3000000000;2];x[1]+=2;@::out(x[1])}", 0, b"3000000002\n", 1),
    ("nested-owner", 'struct Child {x:String} struct Parent{a:Child,b:String} fn main(){val a=String("a");val b=String("b");val u:Child=Child(move a);val v:Parent=Parent(move u,move b);val w=move v;@::out(w.a.x,w.b)}', 0, b"a b\n", 2),
    ("bounds-before-rhs", "fn f():i32{@::out(9);ret 0} fn main(){mut a=[2];a[-1]=f()}",101,b"","índice fora dos limites"),
    ("slice", "fn main(){val a=[2];val v=&a[1..0];@::out(@::count(v))}",101,b"","fatia fora dos limites"),
    ("negative-size", "fn main(){val a=[2;-1]}",101,b"","tamanho de array inválido"),
    ("negative-reserve", "fn main(){mut a:Vec<i32> = [];@::reserve(&mut a,-1)}",101,b"","capacidade negativa"),
    ("vec", "fn main(){mut a:Vec<i32> = [];@::reserve(&mut a,8);@::resize(&mut a,2,7);@::insert(&mut a,1,9);@::reverse(&mut a);val x=@::remove(&mut a,1);@::truncate(&mut a,1);val y=@::pop(&mut a);@::clear(&mut a);@::out(x,y,@::capacity(a))}",0,b"9 7 8\n",1),
    ("recovery", (ROOT / "tests/cases/recovery.bfster").read_text(encoding="utf-8"),
     0, b"42\n-2147483647\nerror 2\nerror 1\nerror 1\n5\n6 2\n", 0),
    ("precedence", "fn main(){@::out(8-3-2*2)}", 0, b"1\n", 0),
    ("branch", "fn main(){if @::arg(0,0)>0{@::out(1/@::arg(0,0))}}", 0, b"", 0),
    ("loop", "fn main(){mut s=0;for i in 0..=5{if i%2==0{s+=i}};@::out(s)}", 0, b"6\n", 0),
    ("overflow", "fn inc(x:i32):i32{ret x+1} fn main(){@::out(inc(@::arg(0,2147483647)))}", 101, b"", "linha 1: overflow"),
    ("drop", 'fn leave(){val x=String("ok");val y=move x;if @::arg(0,1)>0{ret};@::out(y)} fn main(){leave()}', 0, b"", 1),
    ("rejected", 'fn main(){val x=String("ok");val y=move x;@::out(x)}', 1, b"", "uso após move"),
    ("recursive", "fn f(n:i32):i32{if n<2{ret 1};ret n*f(n-1)} fn main(){ret f(5)}", 120, b"", 0),
    ("short", "fn main(){val x=@::arg(0,0);@::out(x!=0 && 8/x>1,x==0 || 1/x==0,!false)}", 0, b"false true true\n", 0),
    ("partial", 'fn main(){@::write("ok")\n@::out(4/@::arg(0,0))}', 101, b"ok", "linha 2: divisão por zero"),
    ("assert", "fn main(){\nassert(@::arg(0,2)==0)}", 101, b"", "linha 2: assert falhou"),
    ("i64", "fn main(){val x:i64=9000000000;@::out(-x/7,-x%7)}", 0, b"-1285714285 -5\n", 0),
    ("min", "fn main(){val x:i64=-9223372036854775808;@::out(x % -1)}", 101, b"", "overflow"),
    ("last", "fn main(){for i in 2147483646..=2147483647{@::out(i);cont}}", 0, b"2147483646\n2147483647\n", 0),
    ("bound", "fn main(){mut n=3;for i in 0..n{n=0;@::write(i)}}", 0, b"012", 0),
    ("nested", 'fn main(){mut j=0;while j<3{j+=1;for i in 0..4{val x=String("á");val y=move x;if i==0{cont};if i==2{brk};@::write(y)}}}', 0, "ááá".encode(), 9),
    ("clone", 'fn main(){val x=String("abc");val y=clone(x);@::out(x==y,y)}', 0, b"true abc\n", 2),
    ("argv", "fn main(){@::out(@::arg(0,9),@::arg(1,7))}", 0, b"-8 7\n", 0, ["-8"]),
    ("bad-arg", "fn main(){@::out(@::arg(0,0))}", 101, b"", "argumento inválido para i32", ["2147483648"]),
    ("negative", "fn main(){@::out(@::arg(-1,0))}", 101, b"", "índice de argumento negativo"),
]


def run(bf, folder, mode, args=()):
    flags = {"check": ["check"], "mir": ["interpret"], "debug": ["run"],
             "release": ["run", "--release"]}[mode]
    env = os.environ.copy()
    if mode == "mir":
        env["CC"] = str(folder / "no-native-compiler")
    cmd = [bf, *flags, "input.bfster"]
    if mode == "mir":
        cmd += ["--steps", "50000000"]
    if mode != "check":
        cmd += ["--stats", "--", *args]
    return subprocess.run(cmd, cwd=folder, capture_output=True, timeout=15, env=env)


def observable(result):
    if result.returncode < 0:
        raise RuntimeError(result)
    if result.stderr.startswith(b"{"):
        stats = json.loads(result.stderr)
        if stats["live_bytes"] or stats["allocations"] != stats["drops"]:
            raise RuntimeError(result)
        detail = stats["drops"]
    else:
        detail = result.stderr.decode()
    return result.returncode, result.stdout, detail


def compare(bf, root, source, expected=None, args=()):
    for mode in ("check", "mir", "debug", "release"):
        folder = root / mode
        folder.mkdir(exist_ok=True)
        (folder / "input.bfster").write_text(source, encoding="utf-8")
    check = run(bf, root / "check", "check")
    if check.returncode not in (0, 1):
        raise RuntimeError(check)
    mir = run(bf, root / "mir", "mir", args)
    if expected is None and not check.returncode:
        if mir.returncode == 2 and mir.stderr.startswith("MIR não executável: ".encode()):
            if b"MIR inv" in mir.stderr or mir.stdout:
                raise RuntimeError(mir)
            return "unsupported"
        if mir.returncode == 3 and mir.stderr.startswith(b"MIR: limite"):
            return "limit"
    result = observable(mir)
    if check.returncode and observable(check) != result:
        raise RuntimeError((check, mir))
    for mode in ("debug", "release"):
        native = run(bf, root / mode, mode, args)
        if native.stderr.startswith(b"{") and mir.stderr.startswith(b"{"):
            for metric in ("collections", "reclaimed"):
                if json.loads(native.stderr)[metric] != json.loads(mir.stderr)[metric]:
                    raise RuntimeError((metric, mir, native))
        if observable(native) != result:
            raise RuntimeError((mir, native))
    if expected is not None:
        code, output, detail = expected
        if (code, output) != result[:2] or not (
            detail == result[2] or
            isinstance(detail, str) and isinstance(result[2], str) and detail in result[2]
        ):
            raise RuntimeError((mir, expected))
    if check.returncode:
        return "rejected"
    if not isinstance(result[2], int) and not (result[0] == 101 and result[2].startswith("BeFaster: linha ")):
        raise RuntimeError(mir)
    return "executed"


def corpus(bf, root):
    inputs = json.loads(subprocess.check_output(
        [sys.executable, "tests/differential.py", "--extended", "--dump-corpus"], cwd=ROOT))
    counts = Counter()
    folding = Counter()
    # All historical inputs must be either rejected by the frontend or
    # run to an observable result in every engine. No exclusion list.
    # These previously unsupported examples have large default CLI workloads.
    # Fix the data size. The parallel filter has a fixed million-element range.
    bounded = {(ROOT / "examples" / f"{name}.bfster").read_text()
               for name in ("merge_sort", "sieve", "reserve", "gc_pressure", "parallel_primes")}
    for index, source in enumerate(inputs):
        expected = None
        loop = re.search(r"val n = (\d+).*mut sum = 0.*if k % (\d+) < (\d+)", source, re.S)
        if loop:
            n, x, y = map(int, loop.groups())
            value = sum(k if k % x < y else -k for k in range(n))
            expected = (0, f"{value}\n".encode(), 0)
        try:
            outcome = compare(bf, root, source, expected, ["511"] if source in bounded else [])
            if outcome not in ("executed", "rejected"):
                raise RuntimeError(f"unexpected {outcome} in historical case {index}")
            if outcome == "executed":
                trial = subprocess.run([bf, "validate", "input.bfster", "--range", "-2", "2", "--steps", "50000000"],
                                       cwd=root / "mir", capture_output=True, timeout=45)
                if trial.returncode or json.loads(trial.stdout)["status"] != "equivalent_on_range":
                    raise RuntimeError(trial)
                report = json.loads(trial.stdout)
                folding["inputs"] += report["cases"]
                folding["traps"] += report["traps"]
            counts[outcome] += 1
        except Exception:
            print("historical", index, source, flush=True)
            raise
    print("historical", len(inputs), dict(counts), "fold", dict(folding))


if __name__ == "__main__":
    paths = [s for s in sys.argv[1:] if s != "--corpus"]
    bf = Path(paths[0] if paths else "target/release/bfster").resolve()
    with tempfile.TemporaryDirectory() as tmp:
        root = Path(tmp)
        for name, source, code, output, detail, *argv in CASES:
            compare(bf, root, source, (code, output, detail), *argv)
            print(name, "OK", flush=True)
        if "--corpus" in sys.argv:
            corpus(bf, root)
