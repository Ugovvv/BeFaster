"""End-to-end incremental build time, including CLI and build system startup."""
from pathlib import Path
import os, json, platform, random, statistics, subprocess, tempfile, time

here = Path(__file__).resolve().parent
base = here.parents[1]
rng = random.Random(130)
report = {"cpus":sorted(os.sched_getaffinity(0)), "platform":platform.platform(), "commands":{}, "measurements":{}}
commands = {
    "BF-previous":[str(base/"target/beta122/bfster"), "build", "app.bfster","--incremental","--release"],
    "BeFaster":[str(base/"target/release/bfster"), "build", "app.bfster","--incremental","--release"],
    "Rust-Cargo":["cargo","build","--release","--offline","--quiet"],
    "C++-Ninja":["ninja","-f","build.ninja"],
}

with tempfile.TemporaryDirectory() as tmp:
    folders = {lang:Path(tmp)/lang for lang in commands}
    for lang, d in folders.items():
        d.mkdir()
        report["commands"][lang] = [Path(commands[lang][0]).name,*commands[lang][1:]]
        if lang=="Rust-Cargo":
            (d/"src").mkdir()
            (d/"Cargo.toml").write_text('[package]\nname="app"\nversion="0.1.0"\nedition="2024"\n[profile.release]\nincremental=true\n')
        if lang=="C++-Ninja":
            (d/"build.ninja").write_text("rule cpp\n  command = g++ -O3 app.cpp -o app\nbuild app: cpp app.cpp\n")
    def update(lang,value,unused):
        d=folders[lang]
        if lang=="Rust-Cargo":
            src="#![allow(dead_code)]\n"+"".join(f"fn f{i}(x:i32)->i32{{x+{100+unused if i==599 else i}}}\n" for i in range(600))
            (d/"src/main.rs").write_text(src+'fn main(){println!("{}", f42('+str(value)+'))}\n')
        elif lang=="C++-Ninja":
            src="#include <cstdio>\n"+"".join(f"static int f{i}(int x){{return x+{100+unused if i==599 else i};}}\n" for i in range(600))
            (d/"app.cpp").write_text(src+'int main(){printf("%d\\n", f42('+str(value)+'));}\n')
        else:
            src="".join(f"fn f{i}(x:i32):i32{{ret x+{100+unused if i==599 else i}}}\n" for i in range(600))
            (d/"app.bfster").write_text(src+'fn main(){@::out(f42('+str(value)+'))}\n')
    def measure(lang,value,hit,unused=0):
        if not hit: update(lang,value,unused)
        start=time.perf_counter_ns()
        p=subprocess.run(commands[lang],cwd=folders[lang],capture_output=True,check=True)
        ms=(time.perf_counter_ns()-start)/1e6
        if lang.startswith("B"): assert (b"reutilizado" in p.stderr)==(hit or unused!=0), (lang,p)
        dest={"C++-Ninja":"app","Rust-Cargo":"target/release/app"}.get(lang,".bfster/release/app")
        assert subprocess.check_output([folders[lang]/dest]).strip()==str(42+value).encode()
        return ms
    for lang in commands: measure(lang,0,False)
    for mode,rounds in [("hit",31),("unused",21),("changed",21)]:
        samples={k:[] for k in commands}
        for i in range(rounds+2):
            order=list(commands)
            rng.shuffle(order)
            for lang in order:
                ms=measure(lang,i+1 if mode=="changed" else 0,mode=="hit",i+1 if mode=="unused" else 0)
                if i>=2: samples[lang].append(ms)
        stats={}
        for lang,values in samples.items():
            med=statistics.median(values)
            stats[lang]=dict(median_ms=med,mad=statistics.median(abs(v-med) for v in values),raw_ms=values)
            print(mode,lang,round(med,3))
        report["measurements"][mode]=stats
(here/"compile.json").write_text(json.dumps(report,indent=2)+"\n")
