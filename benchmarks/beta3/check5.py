"""Compare clean checks and two cache generations on identical one-body edits."""
import hashlib, json, math, os, random, subprocess as sp, sys, tempfile, time
from pathlib import Path

old, new = (Path(x).resolve() for x in sys.argv[1:])
rng = random.Random(1435)
modes = {"previous": (old, ["--cache"]), "clean": (new, []), "summary": (new, ["--cache"])}
result = {"affinity": sorted(os.sched_getaffinity(0)),
          "compilers": [hashlib.sha256(p.read_bytes()).hexdigest() for p in (old, new)],
          "cases": []}
for size in (128, 512):
    with tempfile.TemporaryDirectory() as root:
        cache = dict(os.environ, XDG_CACHE_HOME=root)
        source = Path(root, "input.bfster")
        samples = {name: [] for name in modes}
        for edit in range(24):
            body = "if y>0{y-=1}else{y+=2};"*12
            source.write_text("".join(f"fn f{n}(x:i32):i32{{mut y=x+{(edit if n==7 else n)+100};"
                                      + body + "ret y}\n" for n in range(size))
                              + "fn main(){@::out(f7(0))}")
            order = list(modes)
            rng.shuffle(order)
            for name in order:
                compiler, flags = modes[name]
                folder = Path(root, name)
                start = time.perf_counter_ns()
                r = sp.run([compiler, "check", source, *flags, "--timings", "--json"],
                           env=dict(cache, XDG_CACHE_HOME=str(folder)), check=True,
                           capture_output=True, timeout=20)
                ns = time.perf_counter_ns()-start
                report = json.loads(r.stderr)
                counts = report["counts"]
                if json.loads(r.stdout)["result"] != dict(ok=True, reachable=2, functions=size+1):
                    raise ValueError(r)
                if flags and counts["analysis_hits"] != (size if edit else 0):
                    raise ValueError(report)
                if edit >= 3:
                    samples[name].append(ns)
        quantiles = {k:[sorted(v)[math.ceil(p*len(v))-1] for p in (0.5, 0.95)] for k,v in samples.items()}
        sizes = {k:sum(f.stat().st_size for f in Path(root,k).rglob("*") if f.is_file()) for k in modes}
        result["cases"].append(dict(functions=size+1,bytes=sizes,ns=samples,p50_p95=quantiles))
print(json.dumps(result,indent=1))
