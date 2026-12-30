"""Linux. Run from the repo root. Outputs samples only after all checks pass."""
from pathlib import Path
import json
import os
import platform
import random
from statistics import median
import subprocess as sp
import sys
import tempfile
from time import perf_counter_ns

here = Path(__file__).resolve().parent
cc = os.getenv("CC", "gcc")
cpu = sorted(os.sched_getaffinity(0))
if len(cpu) != 1:
    sys.exit("selecione uma CPU com taskset -c")
report = {"cpu": cpu, "kernel": platform.release(), "cc": sp.check_output(
    [cc,"--version"], text=True).splitlines()[0], "loads": {}}
report["model"] = next(line.split(":")[1].strip() for line in Path("/proc/cpuinfo").read_text().splitlines()
                       if line.startswith("model name"))
rng = random.Random(142)
with tempfile.TemporaryDirectory() as tmp:
    bins = {}
    for label, bf in [("beta1",sys.argv[1]),("beta2",sys.argv[2]),("beta2-eager",sys.argv[2]),("beta2-trim",sys.argv[2])]:
        assert sp.check_output([bf,"version"],text=True).strip()=="bfster 0.1.4-"+label.split("-")[0]
        source=(here/"burst.bfster").read_text()
        if label in ("beta1","beta2"):
            source=source.replace("@::collect_trim()", "@::collect()")
        if label=="beta2-eager":
            source=source.replace("@::collect()", "@::collect_trim()")
        path=Path(tmp)/(label+".bfster")
        path.write_text(source)
        src = sp.check_output([bf,"build",path,"--release","--emit-c"],text=True)
        exe = Path(tmp)/label
        bins[label] = exe
        for probe in (False,True):
            code = src
            flags = []
            dst = exe
            if probe:
                # Sample the old runtime as well. This function is called
                # exactly once after the last burst, before final shutdown.
                assert code.count("return heap.bytes;")==1
                code=code.replace("return heap.bytes;",
                    'fprintf(stderr,"%zu %zu\\n",sizeof(Node),sizeof(WeakSlot)*slots_cap);return heap.bytes;')
                flags=["-DBF_STATS"]
                dst=exe.with_suffix(".stats")
            sp.run([cc,"-std=c11","-O3","-ffp-contract=off","-pthread",*flags,"-x","c","-","-o",dst],
                   input=code,text=True,check=True)
    for n, rounds in [(64,4096),(8192,32),(131072,2)]:
        args=[str(n),str(rounds)]
        load = report["loads"][f"{n}x{rounds}"]={}
        for label, exe in bins.items():
            readings=[]
            for _ in range(5):
                run=sp.run([exe.with_suffix(".stats"),*args],capture_output=True,text=True,check=True)
                count,size=map(int,run.stdout.split())
                widths,stats=run.stderr.splitlines()
                owner,weak=map(int,widths.split())
                data=json.loads(stats)
                assert count==n*rounds and data["reclaimed"]==count+1
                assert data["live_bytes"]==0 and data["allocations"]==data["drops"]
                assert size>=owner
                readings.append({**data,"retained_aux":size-owner+weak,"weak":weak})
            if n>=256:
                assert (readings[0]["retained_aux"]==0)==("-" in label)
            load[label]={"stats":readings,"ms":[],"stdout":run.stdout}
        for rep in range(23):
            order=list(bins)
            rng.shuffle(order)
            for label in order:
                t=perf_counter_ns()
                result=sp.check_output([bins[label],*args],text=True)
                elapsed=(perf_counter_ns()-t)/1e6
                assert result==load[label]["stdout"]
                if rep>=2:
                    load[label]["ms"].append(elapsed)
        for name,x in load.items():
            print(n,rounds,name,round(median(x["ms"]),3),sorted(x["ms"])[19],
                  *[median(m[k] for m in x["stats"]) for k in
                    ("retained_aux","peak_bytes","collections","pause_p95_ns","pause_p99_ns","allocations")],flush=True)
(here/"results.json").write_text(json.dumps(report,indent=2)+"\n")
