"""Measure changing byte offsets in one reachable body. Validate every executable."""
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

previous, current = (Path(x).resolve() for x in sys.argv[1:3])
rng = random.Random(1439)
report = {"cpu": sorted(os.sched_getaffinity(0)), "load": os.getloadavg(),
          "sha256": [hashlib.sha256(x.read_bytes()).hexdigest() for x in (previous, current)],
          "cases": {}}
with tempfile.TemporaryDirectory() as tmp:
    for label, compiler in [("previous", previous), ("stable", current)]:
        Path(tmp, label).mkdir()
        report["cases"][label] = {"samples": []}
    for edit in range(24):
        alternate = "--alternate" in sys.argv
        value = edit + (1000 if alternate and edit % 2 else 100)
        pad = "" if alternate else " " * edit
        body = "".join(f"fn f{i}(x:i32):i32{{ret x*{i + 11}+{value if i==7 else i+100}{pad if i==7 else ''}}}\n"
                       for i in range(32))
        body += "fn main(){val x=@::arg(0,2);mut s=0;" + "".join(
            f"s+=f{i}(x);" for i in range(32)) + "@::out(s)}"
        expected = sum(3*(i+11)+(value if i==7 else i+100) for i in range(32))
        order = list(report["cases"])
        rng.shuffle(order)
        for label in order:
            folder = Path(tmp, label)
            (folder / "app.bfster").write_text(body)
            env = dict(os.environ, XDG_CACHE_HOME=str(folder / "cache"), CC="gcc")
            command = [current if label=="stable" else previous, "build", "app.bfster",
                       "--release", "--units", "--timings"]
            start = time.perf_counter_ns()
            proc = sp.run(command, cwd=folder, env=env, capture_output=True, check=True, timeout=30)
            elapsed = time.perf_counter_ns() - start
            stats = json.loads(proc.stderr)
            hits = stats["counts"]["object_hits"]
            if label=="stable" and hits != (32 if edit else 0):
                raise RuntimeError(stats)
            if sp.check_output([folder/".bfster/release/app","3"], timeout=5) != f"{expected}\n".encode():
                raise RuntimeError("wrong output")
            if edit >= 3:
                report["cases"][label]["samples"].append({"ns":elapsed,"hits":hits})
for info in report["cases"].values():
    values = sorted(item["ns"] for item in info["samples"])
    info["p50_p95_ms"] = [round(values[math.ceil(q*len(values))-1]/1e6,3) for q in (.50,.95)]
    print(info["p50_p95_ms"],[v["hits"] for v in info["samples"]],file=sys.stderr)
print(json.dumps(report,indent=1))
