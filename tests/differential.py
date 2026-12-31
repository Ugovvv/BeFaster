"""Compare the previous and current CLI on a deterministic, common subset."""
from pathlib import Path
import random
import subprocess
import tempfile
import sys

dump = "--dump-corpus" in sys.argv
if not dump:
    old, new = sys.argv[1:3]
rng = random.Random(2412)
cases = []
for path in sorted(Path("examples").glob("*.bfster")):
    cases.append(path.read_text())
for i in range(120):
    terms = [str(rng.randrange(1, 10)) for _ in range(8)]
    expr = terms[0] + "".join(rng.choice(["+","-","*","/","%"]) + x for x in terms[1:])
    cases.append(f"fn main():\n    val n = {expr}\n    @::out(n)\n")
for moved in ["", "val y=move x", "val y=move x;val z=move y"]:
    for alt in ["", "val y=move x", "ret"]:
        for use in ["", "@::out(x)"]:
            cases.append('fn main(){val x=String("a"); if @::arg(0,1)>0 {'+moved+'} else {'+alt+'} '+use+'}')
for body in ["val x=0x", "val x=0b2", "val x=1e-", "/*", 'val x="a', "ret false",
             "val x=4_", "val x=1.2.3", "val x=1<true", "val x=2147483648"]:
    cases.append("fn main(){"+body+"}")

# Stable suite includes the original beta corpus unchanged.
if "--extended" in sys.argv:
    for i in range(192):
        x, y = rng.randrange(1,100), rng.randrange(1,100)
        cases.append(f"""fn main():
    val n = {i}
    mut sum = 0
    for k in 0..n:
        if k % {x} < {y}:
            sum += k
        else:
            sum -= k
    @::out(sum)
""")
    for i in range(128):
        cases.append(f'fn main(){{val x="\\u{0xd800+i:04x}"}}')
        cases.append(f'fn main(){{val x="\\u{0xd800+i:04x}\\u{0xdc00+i:04x}"}}')
    assert len(set(cases[-448:])) == 448

if dump:
    import json
    print(json.dumps(cases))
    sys.exit(0)

with tempfile.TemporaryDirectory() as folder:
    path = Path(folder)/"input.bfster"
    valid = 0
    executed = 0
    for i, src in enumerate(cases):
        path.write_text(src)
        results = [subprocess.run([tool, "check",path], capture_output=True,timeout=8) for tool in (old,new)]
        codes = [r.returncode for r in results]
        if codes not in [[0,0],[1,1]]:
            raise RuntimeError((src,results))
        valid += codes[0]==0
        if "val n = " in src and src.startswith("fn main():\n    val n = ") and not codes[0]:
            runs = [subprocess.run([tool, "run",path,"--release"],capture_output=True,timeout=10) for tool in (old,new)]
            if runs[0].returncode or runs[1].returncode or runs[0].stdout!=runs[1].stdout:
                raise RuntimeError((src,runs))
            if "mut sum = 0" in src and "if k % " in src:
                import re
                n,x,y=map(int,re.search(r"val n = (\d+).*if k % (\d+) < (\d+)",src,re.S).groups())
                assert int(runs[1].stdout) == sum(k if k%x<y else -k for k in range(n))
            executed += 1
    print(len(cases),"programs", valid,"accepted",len(cases)-valid,"rejected",executed,"equal outputs")
