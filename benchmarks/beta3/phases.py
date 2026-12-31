"""Trace an edited module with a single reachable declaration. Linux, one CPU."""
import json
import math
import os
from pathlib import Path
import statistics
import subprocess as sp
import sys
import tempfile
import time

bf = Path(sys.argv[1]).resolve()
cpu = sorted(os.sched_getaffinity(0))
if len(cpu) != 1:
    sys.exit("use taskset -c N")
report = {"cpu": cpu, "n": 21, "warmup": 3, "unit": "ns", "runs": {}}
with tempfile.TemporaryDirectory() as tmp:
    root = Path(tmp)
    (root / "app.bfster").write_text("use local::mathx\nfn main(){@::out(mathx::f0(1))}\n")
    for size in (600, 2400):
        rest = "".join(f"fn f{i}(x:i32):i32{{ret x+{i}}}\n" for i in range(1, size))
        records = []
        for n in range(24):
            (root / "mathx.bfster").write_text(f"fn f0(x:i32):i32{{ret x+{n}}}\n" + rest)
            start = time.perf_counter_ns()
            p = sp.run([bf, "build", "--release", "--incremental", "--timings", "app.bfster"],
                       cwd=tmp, capture_output=True, check=True, env=dict(os.environ, CC="gcc"))
            elapsed = time.perf_counter_ns() - start
            if sp.check_output([root / ".bfster/release/app"], cwd=tmp) != f"{n+1}\n".encode():
                sys.exit("wrong program")
            trace = json.loads(p.stderr.splitlines()[-1])
            if n >= 3:
                records.append(dict(trace["ns"], process=elapsed))
        report["runs"][size] = {"counts": trace["counts"], "raw": records, "summary": {}}
        for key in records[0]:
            ns = sorted(r[key] for r in records)
            report["runs"][size]["summary"][key] = [statistics.median(ns), ns[math.ceil(.95*len(ns))-1]]
print(json.dumps(report, indent=1))
