"""Run at project root. Includes process start and file I/O. No network."""
from pathlib import Path
from datetime import datetime, timezone
import argparse, json, math, os, platform, random, statistics, subprocess, tempfile, time

root = Path(__file__).resolve().parent
cli = argparse.ArgumentParser()
cli.add_argument("suite",choices=["wheel","applications","node"])
cli.add_argument("--previous",default="target/beta12/bfster")
cli.add_argument("--before-tuning")
args = cli.parse_args()
current = "target/release/bfster"
os.environ["CC"]="gcc"
tools = [current,"gcc","g++","rustc"]
if args.suite=="wheel":
    tools.append(args.previous)
else:
    tools += ["node"] if args.suite=="node" else ["javac","gfortran","java"]
report = dict(date=datetime.now(timezone.utc).isoformat(), system=platform.platform(),
              cpu=next(x.split(":")[1].strip() for x in Path("/proc/cpuinfo").read_text().splitlines()
                       if x.startswith("model name")),affinity=sorted(os.sched_getaffinity(0)),
              tools={k:subprocess.check_output([k,"--version"],text=True).splitlines()[0] for k in tools},cases={})
rng = random.Random(312)
def measure(command, expected=None):
    start=time.perf_counter_ns()
    result=subprocess.run(command,check=True,capture_output=True,timeout=90)
    ms=(time.perf_counter_ns()-start)/1e6
    if expected is not None and result.stdout != f"{expected}\n".encode():
        raise ValueError((command,result.stdout,expected))
    return ms

def run(name, commands, expected, tmp, argv=()):
    raw={}
    calls={}
    for lang,cmd in commands.items():
        exe=tmp/lang
        if lang=="TypeScript":
            calls[lang]=[*cmd,name,*argv]
            raw[lang]=dict(command=list(map(str,cmd)),build_ms=None,runs=[])
            continue
        if lang=="Java":
            build=cmd+["-d",tmp]
            calls[lang]=["java","-cp",tmp,"Work",name,*argv]
        else:
            build=cmd+["-o",exe]
            calls[lang]=[exe,*argv]
        raw[lang]=dict(command=list(map(str,build)),build_ms=measure(build),runs=[])
    keys=list(commands)
    for iteration in range(23):
        rng.shuffle(keys)
        for k in keys:
            ms=measure(calls[k],expected)
            if iteration>=2:
                raw[k]["runs"].append(ms)
    for lang,row in raw.items():
        data=row["runs"]
        m=statistics.median(data)
        row.update(median=m,p95=sorted(data)[math.ceil(.95*len(data))-1],
                   mad=statistics.median(abs(v-m) for v in data))
    print(name, {k:(round(v["median"],2),round(v["p95"],2)) for k,v in raw.items()},flush=True)
    report["cases"][name]=dict(expected=expected,results=raw)
    (root/(args.suite+".json")).write_text(json.dumps(report,indent=2)+"\n")

def graph_checksum(n):
    from collections import deque
    d={0:0}
    queue=deque([0])
    while queue:
        i=queue.popleft()
        for v in ((i+1)%n,(i*97+5)%n):
            if v not in d:
                d[v]=d[i]+1
                queue.append(v)
    return len(d)+sum(d.values())

with tempfile.TemporaryDirectory() as d:
    tmp=Path(d)
    if args.suite=="wheel":
        for case in ("primes","square","parallel_primes","parallel_square"):
            before=root.parent/(case+".bfster")
            cmds={"old-original":[args.previous,"build","--release",before],
                  "new-original":[current,"build","--release",before],
                  "BeFaster":[current,"build","--release",root/(case+".bfster")],
                  "C++":["g++","-O3","-std=c++20","-pthread",root/(case+".cpp")],
                  "Rust":["rustc","-Copt-level=3","-Coverflow-checks=yes",root/(case+".rs")]}
            run(case,cmds,78498,tmp)
    else:
        text=tmp/"data.txt"
        text.write_bytes(b"alpha  beta\tgamma\n"*400000)
        for case,expected,argv in [
            ("text",1200000,[text]), ("matrix",sum(
                sum((i*160+k)%7 for i in range(160))*sum((k*160+j)%5 for j in range(160))
                for k in range(160)),[]), ("graph",graph_checksum(100000),[]),("report","1200000 7200000 7200000",[text])]:
            cmds={"BeFaster":[current,"build","--release",root/(case+".bfster")],
                  "C":["gcc","-O3","-std=c11","-D"+case.upper(),root/"work.c"],
                  "C++":["g++","-O3","-std=c++20","-D"+case.upper(),"-x","c++",root/"work.c"],
                  "Rust":["rustc","-Copt-level=3","-Coverflow-checks=yes","--cfg",case,root/"work.rs"],
                  "Java":["javac",root/"Work.java"]}
            if args.before_tuning:
                cmds["BF-before"]=[args.before_tuning,"build","--release",root/(case+".bfster")]
            if case=="matrix":
                cmds["Fortran"]=["gfortran","-O3",root/"matrix.f90"]
            if args.suite=="node":
                cmds={"BeFaster":cmds["BeFaster"],"TypeScript":["node","--experimental-strip-types",root/"work.ts"]}
            run(case,cmds,expected,tmp,argv)
