"""Isolate x64 register allocation, compile once and interleave executable runs."""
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

old, new = (Path(p).resolve() for p in sys.argv[1:])
root = Path(__file__).resolve().parents[1]
rng = random.Random(1436)
report = dict(affinity=sorted(os.sched_getaffinity(0)),
              compilers=[hashlib.sha256(p.read_bytes()).hexdigest() for p in (old, new)],
              cases={})
for name, expected in [("sieve", b"78498\n"), ("merge", b"355567\n")]:
    with tempfile.TemporaryDirectory() as folder:
        modes = {
            "stack": [old, "build", root / f"{name}.bfster", "--release", "--x64"],
            "registers": [new, "build", root / f"{name}.bfster", "--release", "--x64"],
            "gcc": [new, "build", root / f"{name}.bfster", "--release"],
            "cpp": ["g++", "-std=c++20", "-O3", root / f"{name}.cpp"],
            "rust": ["rustc", "-C", "opt-level=3", root / f"{name}.rs"],
        }
        case = report["cases"][name] = {"stack_operands": {}, "bytes": {}}
        timings = {mode: [] for mode in modes}
        for mode, command in modes.items():
            exe = Path(folder, mode)
            sp.check_output([*command, "-o", exe], cwd=folder, env=dict(os.environ, CC="gcc"), timeout=30)
            case["bytes"][mode] = exe.stat().st_size
            if mode in ("stack", "registers"):
                asm = sp.check_output([*command[:-1], "--emit-asm"], cwd=folder, timeout=15)
                case["stack_operands"][mode] = asm.count(b"QWORD PTR [rbp-")
        for i in range(34):
            order = list(modes)
            rng.shuffle(order)
            for mode in order:
                exe = Path(folder, mode)
                start = time.perf_counter_ns()
                output = sp.check_output([exe], cwd=folder, timeout=10)
                ns = time.perf_counter_ns() - start
                if output != expected:
                    sys.exit(f"{name} {mode} {output!r}")
                if i >= 3:
                    timings[mode].append(ns)
        case["ns"] = timings
        case["p50_p95_ms"] = {
            mode: [round(sorted(values)[math.ceil(q * len(values)) - 1] / 1e6, 3)
                   for q in (.50, .95)] for mode, values in timings.items()}
        print(name, case["stack_operands"], case["p50_p95_ms"], file=sys.stderr)
print(json.dumps(report, indent=1))
