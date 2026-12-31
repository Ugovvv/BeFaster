"""Edit one of 32 reachable functions. Fold the same arithmetic in each backend."""
import hashlib
import json
import math
import os
from pathlib import Path
import random
import subprocess as sp
import sys
import tempfile
import time

bf = Path(sys.argv[1]).resolve()
cpu = sorted(os.sched_getaffinity(0))
if len(cpu) < 2:
    sys.exit("use taskset -c 0,1")
rng = random.Random(143)
modes = dict(incremental=["--incremental"], units=["--units"],
             batch=["--units", "--batch", "8", "--jobs", "2"], x64=["--x64"],
             check=[], cached=["--cache"])
raw = {k: [] for k in modes}
cold = {}
sizes = {}
flags = ["build", "app.bfster", "--release", "--timings"]
with tempfile.TemporaryDirectory() as tmp:
    env = dict(os.environ, XDG_CACHE_HOME=str(Path(tmp) / "cache"), CC="gcc")
    for i in range(25):
        order = list(raw)
        rng.shuffle(order)
        for kind in order:
            folder = Path(tmp) / kind
            folder.mkdir(exist_ok=True)
            source = "".join(f"fn f{n}(x:i32):i32{{ret x*{n+11}+{(i if n == 7 else n)+100}}}\n"
                             for n in range(32))
            source += "fn main(){val x=@::arg(0,2);mut s=0;" + "".join(
                f"s+=f{n}(x);" for n in range(32)) + "@::out(s)}"
            checking = kind in ("check", "cached")
            if checking:
                source = "".join(f"fn f{n}(x:i32):i32{{mut y=x+{(i if n==7 else n)+100};"
                                 + "if y>0{y-=1}else{y+=2};"*12 + "ret y}\n"
                                 for n in range(128)) + "fn main(){@::out(f7(0))}"
            (folder / "app.bfster").write_text(source)
            start = time.perf_counter_ns()
            args = ["check", "app.bfster", "--timings"] if checking else flags
            proc = sp.run([bf, *args, *modes[kind]], env=env, cwd=folder,
                          capture_output=True, check=True, timeout=30)
            ns = time.perf_counter_ns() - start
            if not checking:
                exe = folder / ".bfster/release/app"
                sizes[kind] = exe.stat().st_size
                expected = sum(3 * (n+11) + (i if n == 7 else n) + 100 for n in range(32))
                if sp.check_output([exe, "3"], timeout=4) != f"{expected}\n".encode():
                    raise RuntimeError("incorrect output")
            report = json.loads(proc.stderr.splitlines()[-1])
            if kind == "units" and (report["counts"]["object_hits"] != (32 if i else 0)
                                    or report["counts"]["object_misses"] != (1 if i else 33)):
                raise RuntimeError(report)
            if kind == "batch" and report["counts"]["object_misses"] != (1 if i else 5):
                raise RuntimeError(report)
            if kind == "cached" and report["counts"]["analysis_hits"] != (128 if i else 0):
                raise RuntimeError(report)
            if i == 0:
                cold[kind] = ns
            if i >= 4:
                raw[kind].append(dict(report["ns"], process=ns))
stats = {}
for name, rows in raw.items():
    stats[name] = {k: [sorted(r[k] for r in rows)[math.ceil(p*len(rows))-1] for p in (.50, .95)]
                   for k in rows[0]}
print(json.dumps(dict(ns=stats, samples=raw, first_build_ns=cold, bytes=sizes, cpu=cpu,
                      compiler=hashlib.sha256(bf.read_bytes()).hexdigest()), indent=1))
