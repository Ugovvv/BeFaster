"""Linux. Print JSON to stdout, never overwrite the baseline automatically."""
import hashlib
import json
import math
import os
from pathlib import Path
import platform
import random
import subprocess as sp
import sys
import tempfile
import time

N = 101
WARMUP = 5
SEED = 143
cpu = sorted(os.sched_getaffinity(0))
if len(cpu) != 1:
    sys.exit("Use taskset -c com uma única CPU")
bf = Path(sys.argv[1]).resolve(strict=True)
env = dict(os.environ, CC="gcc")
command = ["build", "--release", "--incremental", "app.bfster"]
app = "use local::mathx\nfn main(){@::out(mathx::f0(1))}\n"
rest = "".join(f"fn f{i}(x:i32):i32{{ret x+{i}}}\n" for i in range(1,600))


def module(edit):
    return f"fn f0(x:i32):i32{{ret x+{edit}}}\n" + rest


def sample(folder, edit):
    # Editing and verification are outside the interval. A build includes linking.
    if edit is not None:
        (folder / "mathx.bfster").write_text(module(edit))
    start = time.perf_counter_ns()
    result = sp.run([bf, *command], env=env, cwd=folder, capture_output=True, timeout=30)
    elapsed = time.perf_counter_ns() - start
    if result.returncode:
        sys.exit(result.stderr.decode(errors="replace"))
    expected = f"{1 + (edit or 0)}\n".encode()
    output = sp.check_output([folder / ".bfster/release/app"], cwd=folder, timeout=5)
    if output != expected:
        sys.exit(f"saída divergente em {folder.name}: {output!r} != {expected!r}")
    return elapsed


samples = {kind: [] for kind in ("cold", "unchanged", "body_edit")}
rng = random.Random(SEED)
with tempfile.TemporaryDirectory() as tmp:
    base = Path(tmp)
    for kind in ("unchanged", "body_edit"):
        work = base / kind
        work.mkdir()
        (work / "app.bfster").write_text(app)
        sample(work, 0)
    for i in range(N + WARMUP):
        order = list(samples)
        rng.shuffle(order)
        for kind in order:
            work = base / kind
            if kind == "cold":
                work = base / f"cold-{i}"
                work.mkdir()
                (work / "app.bfster").write_text(app)
                edit = 0
            else:
                edit = i + 1 if kind == "body_edit" else None
            elapsed = sample(work, edit)
            if i >= WARMUP:
                samples[kind].append(elapsed)


def percentiles(values):
    ordered = sorted(values)
    return {f"p{p}": round(ordered[math.ceil(len(values)*p/100)-1]/1e6, 3)
            for p in (50, 95, 99)}


report = {
    "bfster": sp.check_output([bf,"version"], text=True).strip(),
    "compiler_sha256": hashlib.sha256(bf.read_bytes()).hexdigest(),
    "cc": sp.check_output(["gcc","--version"], text=True).splitlines()[0],
    "kernel": platform.release(), "arch": platform.machine(), "cpu": cpu,
    "model": next(s.split(":",1)[1].strip() for s in Path("/proc/cpuinfo").read_text().splitlines()
                  if s.startswith("model name")),
    "args": command, "seed": SEED, "warmup": WARMUP, "n": N,
    "functions_in_module": 600, "initial_bytes": len((app + module(0)).encode()),
    "ms": {k: percentiles(v) for k,v in samples.items()}, "ns": samples,
}
print(json.dumps(report, indent=2))
