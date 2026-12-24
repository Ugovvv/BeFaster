"""Compare generated C before and after frontend optimizations at identical GCC flags."""
from datetime import datetime, timezone
import json
from pathlib import Path
import platform
import random
import statistics
import subprocess
import tempfile
import time

compiler = "target/release/bfster"
flags = ["gcc", "-std=c11", "-O3", "-DNDEBUG", "-ffp-contract=off", "-x", "c", "-"]
rng = random.Random(42)
now = datetime.now(timezone.utc)
report = {"timestamp": now.isoformat(), "system": platform.platform(), "flags": flags,
          "versions": {tool: subprocess.check_output([tool, "--version"], text=True).splitlines()[0]
                       for tool in [compiler, "gcc"]}, "workloads": {}}
with tempfile.TemporaryDirectory() as temp:
    for name, expected in [("prefix_div", 78498), ("prefix_square", 78498), ("sieve", 78498), ("merge", 355567)]:
        cases = {"plain": [], "optimized": ["--release"]}
        keys = list(cases)
        results = {}
        for key, args in cases.items():
            c = subprocess.check_output([compiler, "build", "benchmarks/"+name+".bfster", "--emit-c", *args])
            subprocess.run(flags + ["-o", Path(temp)/key], check=True, input=c)
            results[key] = {"bytes_c": len(c), "checked_accesses": c.count(b"checked_index(") - 1,
                            "raw_ms": []}
        for i in range(23):
            rng.shuffle(keys)
            for key in keys:
                t = time.perf_counter_ns()
                result = subprocess.check_output([Path(temp)/key], timeout=60)
                elapsed = (time.perf_counter_ns()-t) / 1e6
                if result != f"{expected}\n".encode():
                    raise ValueError((name, key, result))
                if i >= 2:
                    results[key]["raw_ms"].append(elapsed)
        for key, values in results.items():
            m = statistics.median(values["raw_ms"])
            values["median_ms"] = m
            values["mad_ms"] = statistics.median(abs(x-m) for x in values["raw_ms"])
            print(name, key, values["checked_accesses"], values["bytes_c"], m, values["mad_ms"])
        report["workloads"][name] = results
dest = Path("benchmarks/frontend")
dest.mkdir(exist_ok=True)
(dest / now.strftime("%Y%m%dT%H%M%SZ.json")).write_text(json.dumps(report, indent=2)+"\n")
