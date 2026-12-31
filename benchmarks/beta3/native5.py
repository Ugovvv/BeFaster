"""Fixed inputs from benchmarks/, independent output checks and paired wall time."""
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
root = Path(__file__).resolve().parents[1]
rng = random.Random(14305)
report = dict(affinity=sorted(os.sched_getaffinity(0)), bf=hashlib.sha256(bf.read_bytes()).hexdigest(),
              versions={c: sp.check_output([c, "--version"], text=True).splitlines()[0]
                        for c in ("gcc", "g++", "rustc", "as", "ld")}, cases={})
checksum = 0
for x in sorted(i * 97 % 65521 for i in range(200000)):
    checksum = (checksum * 31 + x) % 1000003
for name, expected in [("sieve", 78498), ("merge", checksum)]:
    with tempfile.TemporaryDirectory() as tmp:
        modes = {
            "bf_gcc": [bf, "build", root / f"{name}.bfster", "--release"],
            "bf_x64": [bf, "build", root / f"{name}.bfster", "--release", "--x64"],
            "cpp": ["g++", "-std=c++20", "-O3", root / f"{name}.cpp"],
            "rust": ["rustc", "-C", "opt-level=3", root / f"{name}.rs"],
        }
        case = report["cases"][name] = {"expected": expected, "bytes": {}}
        for key in ("build", "run"):
            timings = {mode: [] for mode in modes}
            for i in range(24):
                order = list(modes)
                rng.shuffle(order)
                for mode in order:
                    exe = Path(tmp, mode)
                    if key == "build":
                        exe.unlink(missing_ok=True)
                        command = [*modes[mode], "-o", exe]
                    else:
                        command = [exe]
                    env = dict(os.environ, CC="gcc", XDG_CACHE_HOME=tmp)
                    start = time.perf_counter_ns()
                    out = sp.check_output(command, cwd=tmp, env=env, timeout=30)
                    ns = time.perf_counter_ns() - start
                    if key == "build":
                        case["bytes"][mode] = exe.stat().st_size
                        out = sp.check_output([exe], timeout=10)
                    if out != f"{expected}\n".encode():
                        sys.exit(f"{name} {mode} {out!r}")
                    if i >= 3:
                        timings[mode].append(ns)
            case[key] = {"ns": timings, "p50_p95_ms": {
                mode: [round(sorted(values)[math.ceil(q * len(values)) - 1] / 1e6, 3)
                       for q in (.50, .95)] for mode, values in timings.items()}}
            print(name, key, case[key]["p50_p95_ms"], file=sys.stderr, flush=True)
print(json.dumps(report, indent=1))
