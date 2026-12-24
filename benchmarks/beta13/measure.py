"""End-to-end latency, including VM startup. Run after building the 17 programs."""
import json, os, platform, random, statistics, subprocess, time
from pathlib import Path
from datetime import datetime, timezone

root = Path(__file__).resolve().parent
out = root.parents[1]/"target/matrix13"
os.chdir(out)
commands = {
    "BeFaster":["./bf"], "BF-unpacked":["./unpacked"], "BF-previous":["./previous"], "C":["./c"],"C++":["./cpp"],
    "Rust":["./rust"], "Fortran":["./fortran"],"Zig":["./zigtest"],"Nim":["./nimtest"],
    "Go":["./gotest"],"D":["./d"],"Julia":["julia","--startup-file=no","matrix.jl"],
    "Kotlin":["java","-jar","matrix.jar"],"C#":["mono-sgen","matrix.exe"],
    "OCaml":["./ocaml"],"Swift":["./swift"],"Ada":["./ada"],
    "Java":["java","Work","matrix"],"TypeScript":["node","--experimental-strip-types","work.ts","matrix"]
}
for name in ["BF-previous","BF-unpacked"]:
    if not Path(commands[name][0]).exists(): del commands[name]
commands["C-same-kernel"]=["./control"]
versions = {}
for cmd in ["gcc --version","g++ --version","rustc -V","julia --version","go version","gdc-12 --version",
            "zig version","nim --version","mono-sgen --version","ocamlopt -version","gnatmake --version",
            "swiftc --version","kotlinc -version","gfortran --version","node -v","java --version"]:
    p=subprocess.run(cmd.split(),capture_output=True,text=True,check=True)
    versions[cmd] = next(x for x in (p.stdout+p.stderr).splitlines() if x and not x.startswith(("WARNING","OpenJDK")) and "no version information" not in x)
rng=random.Random(130)
report=dict(start=datetime.now(timezone.utc).isoformat(),versions=versions,commands=commands,
    platform=platform.platform(),cpu=next(x for x in Path("/proc/cpuinfo").read_text().splitlines() if x.startswith("model name")),sizes={})
for n in (224,385):
    expected=sum(sum((i*n+k)%7 for i in range(n))*sum((k*n+j)%5 for j in range(n)) for k in range(n))
    names=list(commands)
    data={name:[] for name in names}
    for r in range(17):
        rng.shuffle(names)
        for lang in names:
            begin=time.perf_counter_ns()
            p=subprocess.run([*commands[lang],str(n)],capture_output=True,timeout=40)
            elapsed=(time.perf_counter_ns()-begin)/1e6
            if p.returncode or p.stdout.strip()!=str(expected).encode():
                raise ValueError((n,lang,p,expected))
            if r>=2: data[lang].append(elapsed)
        print(n,r,flush=True)
    results={}
    for lang,values in data.items():
        med=statistics.median(values)
        results[lang]=dict(median_ms=med,mad=statistics.median(abs(v-med) for v in values),raw_ms=values)
    report["sizes"][n]=dict(expected=expected,results=results)
    (root/"results.json").write_text(json.dumps(report,indent=2)+"\n")
    print(sorted((round(v["median_ms"],2),k) for k,v in results.items()),flush=True)
