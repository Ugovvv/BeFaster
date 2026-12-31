"""Optional independent SMT-LIB consumers. Replay each Z3 witness in all engines."""
import subprocess as sp
import sys
import tempfile
from pathlib import Path
import cvc5
import z3

bf = Path(sys.argv[1]).resolve()
guard = Path(__file__).with_name("cases").joinpath("guard.bfster").read_text()
cases = [
    (guard, "unsat"), (guard.replace("1073741823", "1073741824"), "sat"),
    ("assert(x==0 || x/x==1)", "unsat"), ("assert(x/x==1)", "sat"),
    ("if x!=0{@::out(42/x)}", "unsat"), ("@::out(x % -1)", "sat"),
    ("if x>0{assert(x-1>=0)}", "unsat"), ("@::out(-x)", "sat"),
    ("val n:i64=9223372036854775807;@::out(n+1)", "sat"),
    ("val n:i64=-9223372036854775808;@::out(n % -1)", "sat"),
    ("mut y=0;if x<1{y=3}else{y=4};assert(y>=3 && y<=4)", "unsat"),
    ("@::out(@::arg(x,1))", "sat"),
]


def solve_other(text):
    tm = cvc5.TermManager()
    solver = cvc5.Solver(tm)
    solver.setOption("tlimit-per", "5000")
    parser = cvc5.InputParser(solver)
    parser.setStringInput(cvc5.InputLanguage.SMT_LIB_2_6, text, "test")
    result = None
    while True:
        cmd = parser.nextCommand()
        if cmd.isNull():
            return result
        answer = cmd.invoke(solver, parser.getSymbolManager()).strip()
        if answer:
            result = answer


with tempfile.TemporaryDirectory() as tmp:
    path = Path(tmp) / "case.bfster"
    for index, (src, expected) in enumerate(cases):
        path.write_text(src if src.startswith("fn ") else "fn main(){val x=@::arg(0,0);" + src + "}")
        text = sp.check_output([bf, "smt", path], text=True, timeout=8)
        solver = z3.Solver()
        solver.set(timeout=5000)
        solver.from_string(text)
        answers = [str(solver.check()), solve_other(text)]
        if answers != [expected, expected]:
            raise RuntimeError((index, answers, text))
        if expected == "sat":
            witness = str(solver.model().eval(z3.BitVec("arg0", 32), model_completion=True).as_signed_long())
            results = []
            for mode in (["interpret"], ["run"], ["run", "--release"]):
                r = sp.run([bf, *mode, path, "--", witness], cwd=tmp, capture_output=True, timeout=12)
                if r.returncode != 101:
                    raise RuntimeError((index, witness, r))
                results.append((r.stdout, r.stderr))
            if len(set(results)) != 1:
                raise RuntimeError(results)
        print(index, expected, flush=True)

    path.write_text("fn g(x:i32):i32{if x<0{ret -x} ret x} fn f(x:i32):i32{ret g(x)+1} "
                    "fn main(){val a=f(@::arg(0,0));@::out(a)}")
    for lo, hi, cap, expected in [(-4, 5, 6, "unsat"), (-7, 5, 6, "sat"),
                                  (-2147483648, 0, 2147483647, "sat"),
                                  (0, 2147483647, 2147483647, "sat")]:
        text = sp.check_output([bf, "smt", path, "--function", "f", "--range", str(lo),
                                str(hi), "--returns", "1", str(cap)], text=True, timeout=8)
        solver = z3.Solver()
        solver.set(timeout=5000)
        solver.from_string(text)
        answers = [str(solver.check()), solve_other(text)]
        if answers != [expected, expected]:
            raise RuntimeError((lo, hi, cap, answers, text))
        if expected == "sat":
            x = solver.model().eval(z3.BitVec("arg0", 32)).as_signed_long()
            for mode in (["interpret"], ["run"], ["run", "--release"]):
                r = sp.run([bf, *mode, path, "--", str(x)], cwd=tmp, capture_output=True, timeout=12)
                if not lo <= x <= hi or not (r.returncode == 101 or
                                              (r.returncode == 0 and int(r.stdout) > cap)):
                    raise RuntimeError((x, r))
        print("contract", lo, hi, cap, expected)
