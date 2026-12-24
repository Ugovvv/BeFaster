"""One factorial experiment: 20 integer series × 20 sample transforms.

Generate comparable standalone release programs for each encoder. Select the
series and transformation once per process, before the hot loop. Each program
must produce the same complete byte stream. No benchmark-specific runtime flags.
"""
import argparse
import datetime as dt
import hashlib
import json
import os
from pathlib import Path
import platform
import random
import statistics
import subprocess
import tempfile
import time

# Arithmetic expressions are shared by the generators. Values stay inside i32.
SERIES = {
    "ramp": "i",
    "descending": "n - i",
    "sawtooth": "i % 4096",
    "triangle": "abs(500 - i % 1000)",
    "square_wave": "i / 100 % 2 * 1000",
    "pulse": "1 / (1 + i % 97) * 5000",
    "staircase": "i / 8",
    "batch_id": "i / 128 + 1000000",
    "timestamp_ms": "3600000 + i * 17",
    "calendar": "i / 1440 * 10000 + i / 60 % 24 * 100 + i % 60",
    "grid_row": "i / 640",
    "grid_column": "i % 640",
    "radial": "(i % 640 - 320) * (i % 640 - 320) + (i / 640 - 160) * (i / 640 - 160)",
    "checker": "(i / 640 + i % 640 / 8) % 2 * 255",
    "parabola": "i % 1000 * (1000 - i % 1000)",
    "periodic_jitter": "i * 10 + i * 73 % 17",
    "beats": "i % 31 * (i % 37)",
    "quantized": "i * 103 % 65521 / 16 * 16",
    "decay": "1000000 / (i + 1)",
    "interleaved": "i % 4 * 100000 + i / 4",
}
TRANSFORMS = {
    "identity": "x",
    "inverted": "0 - x",
    "offset": "x - 2048",
    "calibrated": "(x * 9 + 160) / 5",
    "magnitude": "abs(x - 512)",
    "delta": "x - p",
    "curvature": "x - 2 * p + q",
    "variation": "abs(x - p) + abs(p - q)",
    "midpoint": "(x + p) / 2",
    "mean3": "(x + p + q) / 3",
    "weighted": "(3 * x + 2 * p + q) / 6",
    "lowpass": "(x + 2 * p + q) / 4",
    "highpass": "2 * x - p - q",
    "sharpen": "3 * p - x - q",
    "predict": "2 * x - p",
    "peak": "max(x, max(p, q))",
    "floor3": "min(x, min(p, q))",
    "range": "max(x, max(p, q)) - min(x, min(p, q))",
    "median": "max(min(x, p), min(max(x, p), q))",
    "clipped": "min(1023, max(0, x - 100))",
}

START = {
    "BeFaster": """fn abs(v:i32):i32 {if v<0 {ret -v} ret v}
fn min(a:i32,b:i32):i32 {if a<b {ret a} ret b}
fn max(a:i32,b:i32):i32 {if a>b {ret a} ret b}
fn main(){
    val s = @::arg(0,0)
    val t = @::arg(1,0)
    val n = @::arg(2,200000)
    mut p=0
    mut q=0
    for i in 0..n {
""",
    "C++": """#include <algorithm>
#include <cstdlib>
#include <iostream>
using std::min; using std::max; using std::abs;
int main(int argc,char** argv) {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int s=std::atoi(argv[1]), t=std::atoi(argv[2]), n=std::atoi(argv[3]);
    int p=0, q=0;
    for(int i=0; i<n; ++i) {
""",
    "Rust": """use std::cmp::{min,max};
use std::io::{self,Write};
fn abs(x:i32)->i32{x.abs()}
fn main(){
    let args:Vec<i32>=std::env::args().skip(1).map(|a|a.parse().unwrap()).collect();
    let (s,t,n)=(args[0],args[1],args[2]);
    let mut out=io::BufWriter::with_capacity(65536,io::stdout().lock());
    let (mut p,mut q)=(0,0);
    for i in 0..n {
""",
}
END = {"BeFaster": "        @::out(y)", "C++": r"        std::cout << y << '\n';",
       "Rust": '        writeln!(out,"{}",y).unwrap();'}


def program(lang, tuned=False):
    code = START[lang]
    for selector, var, options in [("s", "x", SERIES), ("t", "y", TRANSFORMS)]:
        # Same branch structure in all three variants.
        code += "        " + {"BeFaster": "mut ", "Rust": "let mut ", "C++": "int "}[lang]
        code += var + " = 0;\n"
        for i, expr in enumerate(options.values()):
            test = f"{selector} == {i}"
            if lang == "C++":
                test = f"({test})"
            code += ("        if " if i == 0 else " else if ") + test + " { " + var + " = " + expr + "; }"
        code += "\n"
    code += END[lang] + "\n        q=p; p=x;\n    }\n}\n"
    if tuned and lang == "C++":
        code = "#include <charconv>\n#include <cstdio>\n" + code
        code = code.replace("    std::ios::sync_with_stdio(false);\n    std::cin.tie(nullptr);",
            "    char buf[65536]; char *ptr=buf;")
        code = code.replace(END[lang], """        if (buf+sizeof buf-ptr < 12) {std::fwrite(buf,1,ptr-buf,stdout); ptr=buf;}
        ptr=std::to_chars(ptr, buf+sizeof buf, y).ptr;
        *ptr++='\\n';""")
        code = code[:-2] + "    std::fwrite(buf,1,ptr-buf,stdout);\n}\n"
    if tuned and lang == "Rust":
        code = code.replace(END[lang], """        let mut digits=itoa::Buffer::new();
        out.write_all(digits.format(y).as_bytes()).unwrap();
        out.write_all(b"\\n").unwrap();""")
    return code


def bench(root, args):
    compiler = Path("target/release/bfster").resolve()
    commands = {
        "BeFaster": [str(compiler), "build", "--release", "series.bfster"],
        "C++": ["g++", "-std=c++20", "-O3", "-DNDEBUG", "series.cpp"],
        "Rust": ["rustc", "-C", "opt-level=3", "-C", "overflow-checks=yes", "series.rs"],
    }
    tools = [compiler, "gcc", "g++", "rustc"]
    versions = [subprocess.check_output([t, "--version"], text=True).splitlines()[0] for t in tools]
    report = {"date": dt.datetime.now(dt.timezone.utc).isoformat(), "versions": versions,
              "host": platform.platform(), "cpu": next(l.split(":")[1].strip() for l in
              Path("/proc/cpuinfo").read_text().splitlines() if l.startswith("model name")),
              "commands": commands, "backend": "gcc -pipe -std=c11 -ffp-contract=off -O3 -DNDEBUG",
              "samples": args.samples, "lines": args.lines, "warmups": 1, "cases": []}
    report["tuned"] = args.tuned
    report["commands"] = {k: v.copy() for k,v in commands.items()}
    report["commands"]["BeFaster"][0] = "target/release/bfster"
    if args.tuned:
        sources = list((Path(os.environ.get("CARGO_HOME", Path.home()/".cargo"))/"registry/src").glob("*/itoa-1.0.19/src/lib.rs"))
        if not sources:
            raise SystemExit("run cargo fetch --locked first (itoa 1.0.19)")
        subprocess.run(["rustc","--edition=2021","--crate-name","itoa","--crate-type=rlib","-O",
                        sources[0],"-o",root/"libitoa.rlib"], check=True)
        commands["Rust"][1:1]=["--extern","itoa=libitoa.rlib"]
        report["commands"]["Rust"] = commands["Rust"].copy()
    for lang, command in commands.items():
        (root/command[-1]).write_text(program(lang,args.tuned))
        subprocess.run(command + ["-o", lang], cwd=root, check=True, env=dict(os.environ, CC="gcc"))
    if args.generate:
        return
    order = list(commands)
    rng = random.Random(115)
    pairs = [(i,j) for i in range(len(SERIES)) for j in range(len(TRANSFORMS))]
    rng.shuffle(pairs)
    wins = robust = 0
    for i, j in pairs[:args.limit]:
        key = list(SERIES)[i] + "/" + list(TRANSFORMS)[j]
        argv = [str(i), str(j), str(args.lines)]
        # Full byte comparison before measuring with stdout sent to /dev/null.
        outputs = [subprocess.check_output([root/lang,*argv], timeout=10) for lang in order]
        assert outputs[0].count(b"\n") == args.lines and all(x == outputs[0] for x in outputs), key
        raw = {k: [] for k in order}
        for _ in range(args.samples):
            rng.shuffle(order)
            for lang in order:
                start = time.perf_counter_ns()
                proc = subprocess.run([root/lang,*argv], stdout=subprocess.DEVNULL, check=True)
                raw[lang].append((time.perf_counter_ns()-start)/1e6)
        med = {k: statistics.median(v) for k,v in raw.items()}
        best = min(med["C++"],med["Rust"])
        wins += med["BeFaster"] < best
        robust += med["BeFaster"] < 0.95 * best
        report["cases"].append(dict(name=key, argv=argv, bytes=len(outputs[0]),
            sha256=hashlib.sha256(outputs[0]).hexdigest(), raw_ms=raw, median_ms=med))
        if len(report["cases"]) % 20 == 0 or args.limit < 20:
            print(len(report["cases"]), "wins", wins, "margin >5%", robust, key, med, flush=True)
    report.update(wins=wins, margin_5=robust,
                  distinct_outputs=len({w["sha256"] for w in report["cases"]}))
    args.output.write_text(json.dumps(report,indent=2)+"\n")


if __name__ == "__main__":
    p = argparse.ArgumentParser()
    p.add_argument("--samples", type=int, default=9)
    p.add_argument("--lines", type=int, default=200000)
    p.add_argument("--limit", type=int, default=400)
    p.add_argument("--tuned", action="store_true", help="C++ to_chars and Rust itoa 1.0.19")
    p.add_argument("--generate", type=Path)
    p.add_argument("--output", type=Path, default=Path("target/streams.json"))
    args = p.parse_args()
    if not (1 <= args.lines <= 250000 and 1 <= args.limit <= 400 and args.samples >= 3):
        p.error("use 1..250000 lines, 1..400 cases, >=3 samples")
    if args.generate:
        args.generate.mkdir(parents=True, exist_ok=True)
        bench(args.generate.resolve(),args)
    else:
        with tempfile.TemporaryDirectory() as tmp:
            bench(Path(tmp),args)
