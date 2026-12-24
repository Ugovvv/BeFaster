"""Describe a saved run. Resample each language independently."""
import json
import random
import statistics as st
import sys
from pathlib import Path

rng = random.Random(42)
workloads = json.loads(Path(sys.argv[1]).read_text())["workloads"]
for baseline in ["C++", "Rust"]:
    ratios = []
    for name, workload in workloads.items():
        languages = workload["languages"]
        base, bf = (languages[k]["run"]["raw_ms"] for k in [baseline, "BeFaster"])
        ratios.append(st.median(base)/st.median(bf))
        samples = sorted(st.median(rng.choices(base, k=len(base))) /
                         st.median(rng.choices(bf, k=len(bf))) for _ in range(10000))
        print(f"{baseline} / BeFaster {name}: {ratios[-1]:.3f} [{samples[249]:.3f}, {samples[9749]:.3f}]")
    print(f"Geomean: {st.geometric_mean(ratios):.3f}")
