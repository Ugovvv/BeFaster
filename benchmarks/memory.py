"""Compare allocation patterns separately from uninstrumented execution times."""
import json
import math
import os
import platform
import random
import statistics
import subprocess
import tempfile
import time
from datetime import datetime, timezone
from pathlib import Path

bf = Path("target/release/bfster").resolve()
cc = "gcc"
os.environ["CC"] = cc
rng = random.Random(42)


def run(args, directory):
    return subprocess.run(args, cwd=directory, capture_output=True, timeout=60, check=True)


def describe(times):
    med = statistics.median(times)
    return dict(median_ms=med, mad_ms=statistics.median(abs(x-med) for x in times),
                p95_ms=sorted(times)[math.ceil(.95*len(times))-1], raw_ms=times)


flags = ["-std=c11", "-ffp-contract=off", "-O3", "-DNDEBUG"]
report = dict(date=datetime.now(timezone.utc).isoformat(), system=platform.platform(),
              cpu=next(x.split(":", 1)[1].strip() for x in Path("/proc/cpuinfo").read_text().splitlines()
                       if x.startswith("model name")),
              compiler=run([bf, "version"], ".").stdout.decode().strip(),
              cc=run([cc, "--version"], ".").stdout.decode().splitlines()[0],
              flags=flags, warmups=2, workloads={})
with tempfile.TemporaryDirectory() as tmp:
    directory = Path(tmp)
    commands = {}
    cases = [
        ("external", "gc_pressure", ["500000"], ["-DBF_GC_EXTERNAL_EDGES"], b"1000000\n"),
        ("inline", "gc_pressure", ["500000"], [], b"1000000\n"),
        ("growing", "reserve", ["1000000", "0"], [], b"1048576\n"),
        ("reserved", "reserve", ["1000000", "1"], [], b"1000000\n"),
        ("merge", "merge_sort", ["200000"], [], b"355567\n"),
    ]
    for name, src, args, extra, expected in cases:
        source = "examples/" + src + ".bfster"
        code = run([bf, "build", "--release", "--emit-c", source], ".").stdout
        binary = directory/name
        for stats in [True, False]:
            options = [*flags, *extra, *(["-DBF_STATS"] if stats else [])]
            subprocess.run([cc, *options, "-x", "c", "-", "-o", binary], input=code, check=True)
            result = run([binary, *args], directory)
            assert result.stdout == expected
            if stats:
                counters = json.loads(result.stderr)
                assert counters["live_bytes"] == 0 and counters["allocations"] == counters["drops"]
        report["workloads"][name] = dict(source=source, arguments=args, extra=extra, stats=counters)
        commands[name] = ([binary, *args], expected)

    source = Path("examples/merge_sort.bfster").resolve()
    build = [bf, "build", "--release", source]
    commands["build"] = (build, b".bfster/release/merge_sort\n")
    commands["incremental"] = ([*build, "--incremental"], commands["build"][1])
    run(commands["incremental"][0], directory)
    names = list(commands)
    times = {name: [] for name in names}
    for i in range(23):
        rng.shuffle(names)
        for name in names:
            args, expected = commands[name]
            start = time.perf_counter_ns()
            result = run(args, directory)
            elapsed = (time.perf_counter_ns()-start)/1e6
            assert result.stdout == expected
            if name == "incremental":
                assert b"reutilizado" in result.stderr
            if i >= 2:
                times[name].append(elapsed)
    for name, samples in times.items():
        d = report["workloads"].setdefault(name, dict(source="examples/merge_sort.bfster"))
        d["time"] = describe(samples)
        print(name, round(d["time"]["median_ms"], 3), d.get("stats", {}))

stamp = datetime.now(timezone.utc).strftime("%Y%m%dT%H%M%SZ")
Path(f"benchmarks/memory-{stamp}.json").write_text(json.dumps(report, indent=2)+"\n")
