"""Compare two release CLIs, all timings include the GCC debug build and execution."""
import hashlib
import json
import os
from pathlib import Path
import random
import subprocess as sp
import sys
import tempfile
import time

tools = dict(zip(("before", "after"), map(lambda arg: Path(arg).resolve(), sys.argv[1:]), strict=True))
cpu = sorted(os.sched_getaffinity(0))
if len(cpu) != 1:
    sys.exit("use taskset -c N")
rng = random.Random(143)
data = dict(cpu=cpu, seed=143, n=5, warmup=1,
            compiler={k: hashlib.sha256(v.read_bytes()).hexdigest() for k, v in tools.items()},
            gcc=sp.check_output(["gcc", "--version"], text=True).splitlines()[0], cases={})
with tempfile.TemporaryDirectory() as root:
    env = dict(os.environ, CC="gcc")
    for kind, values in [("repeat", [7]*10000), ("varying", list(range(10000)))]:
        file = Path(root) / "data.bfster"
        file.write_text("fn main(){val a=[" + ",".join(map(str, values)) +
                        "];mut s=0;for i in 0.." + str(len(values)) + "{s+=a[i]};@::out(s)}")
        results = data["cases"][kind] = {}
        for name, tool in tools.items():
            code = sp.check_output([tool,"build",file,"--emit-c"], cwd=root, env=env)
            results[name] = dict(c_bytes=len(code), ns=[], max_rss_kib=[])
        for i in range(6):
            order = list(tools)
            rng.shuffle(order)
            for name in order:
                start = time.perf_counter_ns()
                run = sp.run(["timeout","55","/usr/bin/time","-f","%M",tools[name],"run",file], capture_output=True,
                             check=True, env=env, cwd=root, timeout=60)
                elapsed = time.perf_counter_ns()-start
                if run.stdout != f"{sum(values)}\n".encode():
                    raise RuntimeError(run)
                if i:
                    results[name]["ns"].append(elapsed)
                    results[name]["max_rss_kib"].append(int(run.stderr.strip()))
print(json.dumps(data, indent=2))
