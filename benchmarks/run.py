"""Run from the repository root after cargo build --release."""
from datetime import datetime, timezone
import json
import math
import os
from pathlib import Path
import platform
import random
import statistics
import subprocess
import tempfile
import time

BF = "target/release/bfster"
os.environ["CC"] = "gcc"
rng = random.Random(42)
versions = {tool: subprocess.check_output([tool, "--version"], text=True).splitlines()[0]
            for tool in [BF, "gcc", "g++", "rustc", "strip"]}
cpu = next(line.split(":", 1)[1].strip() for line in Path("/proc/cpuinfo").read_text().splitlines()
           if line.startswith("model name"))
report = dict(date=datetime.now(timezone.utc).isoformat(), system=platform.platform(), cpu=cpu,
              versions=versions, backend="gcc -pipe -std=c11 -ffp-contract=off -O3 -DNDEBUG", workloads={})


def measure(args, expected=None):
    start = time.perf_counter_ns()
    result = subprocess.run(args, check=True, stdout=subprocess.PIPE, timeout=60)
    ms = (time.perf_counter_ns() - start) / 1e6
    if expected is not None and result.stdout != f"{expected}\n".encode():
        raise ValueError((args, result.stdout, expected))
    return ms


def describe(samples):
    med = statistics.median(samples)
    return {"p95_ms": sorted(samples)[math.ceil(.95*len(samples))-1], "median_ms": med, "mad_ms": statistics.median(abs(x-med) for x in samples), "raw_ms": samples}


def bench(name, expected, directory):
    src = "benchmarks/" + name
    commands = {
        "BeFaster": [BF, "build", "--release", src+".bfster"],
        "C++": ["g++", "-std=c++20", "-O3", "-DNDEBUG", src+".cpp"],
        "Rust": ["rustc", "-C", "opt-level=3", "-C", "overflow-checks=yes", src+".rs"],
    }
    if name.startswith("parallel_"):
        commands["C++"].append("-pthread")
    keys = list(commands)
    data = {k: {"command": commands[k] + ["-o", k], "build": [], "run": []} for k in keys}
    for _ in range(5):
        rng.shuffle(keys)
        for k in keys:
            path = directory/k
            path.unlink(missing_ok=True)
            data[k]["build"].append(measure(commands[k]+["-o", path]))
    for k in keys:
        path = directory/k
        subprocess.run(["strip", "--strip-all", path], check=True)
        data[k]["stripped_bytes"] = path.stat().st_size
        for _ in range(2):
            measure([path], expected)
    for _ in range(21):
        rng.shuffle(keys)
        for k in keys:
            data[k]["run"].append(measure([directory/k], expected))
    for k, d in data.items():
        for field in ("build", "run"):
            d[field] = describe(d[field])
        d["run"]["p95_below_70_ms"] = d["run"]["p95_ms"] < 70
        print(name, k, "run, MAD, build (ms), bytes, p95 (ms):",
              *[round(x, 3) for x in (d["run"]["median_ms"], d["run"]["mad_ms"],
                                     d["build"]["median_ms"], d["stripped_bytes"], d["run"]["p95_ms"])])
    return dict(expected=expected, languages=data)


checksum = 0
for value in sorted(i * 97 % 65521 for i in range(200000)):
    checksum = (checksum * 31 + value) % 1000003

# Incoming samples pop every smaller or equal value. The remaining stack
# is strictly decreasing. Count popped entries and sum their distances.
stack = []
distance = 0
for i in range(1000000):
    x = i * 997 % 65521
    while stack and stack[-1][0] <= x:
        distance += i - stack.pop()[1]
    stack.append((x, i))

with tempfile.TemporaryDirectory() as temp:
    for name, expected in [("primes", 78498), ("square", 78498), ("sequence", pow(48271, 10_000_000, 2147483647)),
                           ("trial_div", 78498), ("trial_square", 78498), ("sieve", 78498),
                           ("prefix_div", 78498), ("prefix_square", 78498), ("merge", checksum),
                           ("stack", distance), ("parallel_primes", 78498), ("parallel_square", 78498),
                           ("parallel_wheel", 78498)]:
        report["workloads"][name] = bench(name, expected, Path(temp))
        if name.startswith("parallel_"):
            report["workloads"][name]["backend_extra"] = "-pthread"
stamp = datetime.now(timezone.utc).strftime("%Y%m%dT%H%M%SZ")
Path(f"benchmarks/{stamp}.json").write_text(json.dumps(report, indent=2)+"\n")
