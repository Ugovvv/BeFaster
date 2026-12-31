"""Run from repository root, pinned to one CPU. Requires the baseline git object."""
from pathlib import Path
import json
import os
import random
import statistics
import subprocess as sp
import tempfile

base = "b2cf41c7c9b3f52d8c97d58ead45129d79e3d33e"
cpu = sorted(os.sched_getaffinity(0))
if len(cpu) != 1:
    raise SystemExit("use taskset -c N")
rng = random.Random(143)
flags = ["-O3", "-std=c11", "-ffp-contract=off"]
rows = []
with tempfile.TemporaryDirectory() as folder:
    root = Path(folder)
    for name in ("old", "new"):
        path = root / name
        path.mkdir()
        for header in ("matrix.h", "runtime.h"):
            (path/header).write_bytes(sp.check_output(["git", "show", base+":src/"+header])
                                      if name == "old" else Path("src", header).read_bytes())
        sp.run(["gcc", *flags, "-I", path, Path(__file__).with_suffix(".c"), "-o", path/"run"], check=True)
    for m, k, iters in [(17, 63, 3000), (257, 513, 48), (1024, 1024, 6)]:
        for fp in (0, 1):
            measurements = {"old": [], "new": []}
            for _ in range(15):
                order = list(measurements)
                rng.shuffle(order)
                for key in order:
                    ns = int(sp.check_output([root/key/"run", *map(str, (m, k, fp, iters))], timeout=10))
                    measurements[key].append(ns)
            medians = [statistics.median(v) for v in measurements.values()]
            rows.append(dict(m=m, k=k, type=("i32", "f64")[fp], iterations=iters, ns=measurements,
                             speedup=medians[0]/medians[1]))
print(json.dumps(dict(base=base, cpu=cpu, flags=flags, rows=rows), indent=1))
