"""Linux, CLI check only. No C compilation, link or executable cache."""
from pathlib import Path
import json, os, random, statistics, subprocess, tempfile
from math import ceil

folder=Path(__file__).resolve().parent
compilers={"0.1.3":Path("target/beta14/bfster-013").resolve(),
           "0.1.4-beta1":Path("target/release/bfster").resolve()}
rng=random.Random(141)
result={"cpu":next(s.split(":")[1].strip() for s in Path("/proc/cpuinfo").read_text().splitlines()
                   if s.startswith("model name")),
        "affinity":sorted(os.sched_getaffinity(0)), "cases":{}}
assert len(result["affinity"])==1
for v,p in compilers.items():
    assert subprocess.check_output([p,"version"],text=True).strip()=="bfster "+v
def aliases(n):
    return "fn main(){mut x=0;\n"+"".join(f"val a{i}=&mut x;*a{i}+=1;\n" for i in range(n))+"}"
def graph(n):
    code=""
    for i in range(n):
        for j in range(64):
            child=f"G{i}T{j+1}" if j<63 else "i32"
            code+=f"struct G{i}T{j}{{child:{child}}}\n"
    return code+"fn main(){}"
cases={"small":"fn main(){mut x=1;val r=&mut x;*r+=1}",
       "loans_128":aliases(128),"loans_1024":aliases(1024),"loans_4096":aliases(4096),
       "types_4096":graph(64),
       "functions_2000":"".join(f"fn f{i}(x:i32):i32{{ret x+{i}}}\n" for i in range(2000))+"fn main(){}",
       "core":Path("compiler/core.bfster").read_text()}
with tempfile.TemporaryDirectory() as tmp:
    measure=Path(tmp)/"measure"
    subprocess.run(["gcc","-O2",folder.parent/"stable13/measure.c","-o",measure],check=True)
    src=Path(tmp)/"input.bfster"
    for name,body in cases.items():
        samples=result["cases"][name]={v:[] for v in compilers}
        src.write_text(body)
        for round_no in range(-2,21):
            for v in rng.sample(list(compilers),2):
                r=subprocess.run([measure,compilers[v],"check",src],capture_output=True,text=True,timeout=60)
                if r.returncode or not r.stdout.startswith("ok "):
                    raise RuntimeError(r.stderr)
                ns,rss=map(int,r.stderr.strip().splitlines()[-1].split())
                if round_no>=0:
                    samples[v].append([ns/1e6,rss])
        for v,rows in samples.items():
            times,rss=zip(*rows)
            print(name,v,"median",statistics.median(times),"p95",sorted(times)[ceil(len(times)*.95)-1],"rss",max(rss),flush=True)
(folder/"results.json").write_text(json.dumps(result,indent=1)+"\n")
