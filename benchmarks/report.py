"""Build a standalone local report and verify every recorded comparison."""
import json
import statistics as stats
from pathlib import Path
from streams import SERIES, TRANSFORMS

base = Path(__file__).resolve().parent
payload = {"series": SERIES, "ops": TRANSFORMS}
hashes = {}
for key, suffix in [("tuned", "-tuned"), ("standard", "")]:
    raw = json.loads((base/f"streams-011{suffix}.json").read_text())
    cases = raw["cases"]
    assert len(cases) == len(SERIES)*len(TRANSFORMS)
    assert len({c["name"] for c in cases}) == len(cases)
    ratios = []
    losers = set()
    winners = set()
    for case in cases:
        med = case["median_ms"]
        assert case["sha256"] == hashes.setdefault(case["name"], case["sha256"])
        for lang, samples in case["raw_ms"].items():
            assert len(samples) == raw["samples"] and stats.median(samples) == med[lang]
        ratio = min(med["C++"], med["Rust"])/med["BeFaster"]
        ratios.append(ratio)
        if ratio > 1:
            winners.add(case["sha256"])
        else:
            losers.add(case["sha256"])
    assert raw["wins"] == sum(r > 1 for r in ratios)
    print(key, raw["wins"], "outputs winning every case", len(winners - losers), "margin", raw["margin_5"])
    print("median of medians", {k: stats.median(c["median_ms"][k] for c in cases)
                                for k in ("BeFaster","C++","Rust")})
    print("geomean ratio", {k: stats.geometric_mean(c["median_ms"][k]/c["median_ms"]["BeFaster"]
                                                   for c in cases) for k in ("C++","Rust")})
    payload[key] = {c["name"]: c for c in cases}
payload["general"] = json.loads((base/"20261223T203335Z.json").read_text())["workloads"]
payload["second"] = json.loads((base/"20261223T204153Z.json").read_text())["workloads"]
data = json.dumps(payload, separators=(",", ":")).replace("<", "\\u003c")
(base/"REPORT.html").write_text((base/"report.template.html").read_text().replace("/*DATA*/",data))
