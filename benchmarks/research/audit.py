"""Read only public data tables at pinned commits. Never execute third-party code."""
from collections import Counter
from pathlib import Path
import json
import re
import sys
import urllib.request

pins = {"anomalyco/blood": "cde4117bc26bf60822c06dd5e7cdaba1f5acfca4",
        "anthropics/rattle": "3237c1496bb7566637d2bacf51c67d8c984d4e56"}


def read(repo, path):
    if len(sys.argv) > 1:
        return (Path(sys.argv[1]) / repo.split("/")[1] / path).read_text()
    url = f"https://raw.githubusercontent.com/{repo}/{pins[repo]}/{path}"
    with urllib.request.urlopen(url, timeout=30) as response:
        return response.read().decode()


def rows(md):
    for line in md.splitlines():
        if line.startswith("|") and line.endswith("|"):
            yield [cell.strip().replace("**", "") for cell in line[1:-1].split("|")]


suites = json.loads(read("anomalyco/blood", "bench/manifest.json"))["suites"]
active = [s for s in suites if s["status"] == "active"]
summary = {"commits": pins, "blood": {
    "suites": Counter(s["status"] for s in suites),
    "active_with_counts": sum("workload_count" in s for s in active),
    "explicit_workloads": sum(s.get("workload_count", 0) for s in active),
    "size_reduction_percent_vs_rust": []}}
sizes = summary["blood"]["size_reduction_percent_vs_rust"]
for cells in rows(read("anomalyco/blood", "bench/wasm/README.md")):
    if len(cells)==5 and cells[0].startswith("for "):
        a,b,c,d = [int(x.replace(",", "")) for x in cells[1:]]
        sizes.append({"raw": round(100*(1-a/b),2), "gzip": round(100*(1-c/d),2)})
assert len(sizes)==3

stats = {}
for cells in rows(read("anthropics/rattle", "rattle/examples/zlib/benchmark/README.md")):
    if len(cells)!=6 or not re.match(r"^\d+\.",cells[3]):
        continue
    for i,operation in [(3,"encode_6"), (4,"decode")]:
        factors=list(map(float,cells[i].split(",")))
        assert len(factors)==3
        for variant,x in zip(("lean_zip","faster","assembly"),factors):
            group = "fresh" if "fresh" in cells[0] else "warm"
            key = f"{operation}/{variant}/{group}"
            stats.setdefault(key,[]).append(x)
assert len(stats)==12 and all(len(v)>1 for v in stats.values())
summary["rattle_relative_to_libdeflate"] = {
    key: {"rows":len(v),"min":min(v),"max":max(v),"above_one":sum(x>1 for x in v)}
    for key,v in sorted(stats.items())}
print(json.dumps(summary, indent=2))
