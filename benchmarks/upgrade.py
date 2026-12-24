"""Matched measurements against a local copy of the previous stable compiler."""
from pathlib import Path
import json
import os
import random
import statistics
import subprocess
import argparse
import tempfile
import time
from datetime import datetime, timezone

parser = argparse.ArgumentParser()
parser.add_argument("baseline", type=Path)
parser.add_argument("--candidate", type=Path, default=Path("target/release/bfster"))
parser.add_argument("--output", type=Path, default=Path("benchmarks/upgrade-012.json"))
args = parser.parse_args()
os.environ["CC"] = "gcc"
rng = random.Random(11)
tools = {"previous": args.baseline.resolve(), "current": args.candidate.resolve()}
versions = {k: subprocess.check_output([v, "version"], text=True).strip() for k,v in tools.items()}
assert versions["previous"] != versions["current"]
report = dict(date=datetime.now(timezone.utc).isoformat(), versions=versions, cases={}, affinity=sorted(os.sched_getaffinity(0)),
              gcc=subprocess.check_output(["gcc","--version"], text=True).splitlines()[0],
              cpu=next(l.split(":")[1].strip() for l in Path("/proc/cpuinfo").read_text().splitlines()
                       if l.startswith("model name")))


def pairs(name, fn, runs):
    raw = {k: [] for k in tools}
    order = list(tools)
    for i in range(runs+2):
        rng.shuffle(order)
        for k in order:
            ms = fn(k)
            if i >= 2:
                raw[k].append(ms)
    med = {k: statistics.median(v) for k,v in raw.items()}
    print(name, med, med["previous"]/med["current"])
    report["cases"][name] = dict(raw_ms=raw, median_ms=med, speedup=med["previous"]/med["current"])


with tempfile.TemporaryDirectory() as tmp:
    folder = Path(tmp)
    # Unused helpers are still parsed, typed and checked in both compilers.
    library = folder/"library.bfster"
    library.write_text("".join(f"fn scale{i}(x:i32):i32{{ret (x+{i})*3}}\n" for i in range(600)) +
                       "fn main(){@::out(scale32(@::arg(0,10)))}\n")
    for name, source, expected in [
        ("library", library, b"126\n"),
        ("merge", Path("benchmarks/merge.bfster"), b"355567\n"),
        ("weak", Path("benchmarks/weak_lookup.bfster"), b"67092480\n"),
    ]:
        def build(k):
            exe = folder/k
            exe.unlink(missing_ok=True)
            start = time.perf_counter_ns()
            subprocess.run([tools[k],"build","--release",source,"-o",exe],check=True,stdout=subprocess.DEVNULL)
            ms = (time.perf_counter_ns()-start)/1e6
            assert subprocess.check_output([exe]) == expected
            return ms

        def execute(k):
            start = time.perf_counter_ns()
            data = subprocess.check_output([folder/k])
            ms = (time.perf_counter_ns()-start)/1e6
            assert data == expected
            return ms

        pairs("build_" + name, build, 9)
        if name == "weak":
            pairs("run_weak", execute, 21)
        report["cases"]["build_"+name]["c_bytes"] = {
            k: len(subprocess.check_output([exe,"build","--emit-c","--release",source]))
            for k,exe in tools.items()}
    for case in ["examples/gc_pressure.bfster","tests/weak_slots.bfster","tests/gc_stress.bfster"]:
        out = subprocess.run([tools["current"],"run",case,"--release","--stats"],
                             capture_output=True, check=True)
        report["cases"][case] = json.loads(out.stderr)
        assert report["cases"][case]["live_bytes"] == 0
args.output.write_text(json.dumps(report,indent=2)+"\n")
