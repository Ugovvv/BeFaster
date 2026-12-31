"""Compare beta2 and a candidate from the current tree, without installing either."""
from collections import Counter
from pathlib import Path
import itertools
import json
import os
import shutil
import subprocess as sp
import sys
import tempfile

BASE = "18015b6e64ef60599dab60a08e0aaadf56af081e"
ROOT = Path(__file__).resolve().parents[1]
INPUTS = ("src", "compiler", "std", "Cargo.toml", "Cargo.lock", "build.rs", "releases.json")


def cases():
    historical = json.loads(sp.check_output(
        [sys.executable, "tests/differential.py", "--extended", "--dump-corpus"], cwd=ROOT))
    yield "historical", historical
    yield "repository", [p.read_text(encoding="utf-8") for folder in ("tests", "compiler", "std")
                         for p in sorted((ROOT / folder).glob("*.bfster"))]
    bindings = []
    for keyword, ty, value in itertools.product(
        ("val", "mut", "const"),
        ("", ":i32", ":Vec<i32>", ":&mut i32[]", ":&String", ":Vec<Vec>", ":Vec<i32>[]",
         ":&mut Vec<i32>[]", ":&", ":Vec<", ":Vec<i32", ":i32[", ":", ":&mut"),
        ("=1", " = 2", "=try f()", "=", "=;", "==2", "=[0;4]", "=x[0..1]", " 7"),
    ):
        for pre, post in [('fn main(){@::out("ç🙂");', "}"), ("fn main():\n    ", "\n")]:
            bindings.append(f"{pre}{keyword} item{ty}{value}{post}")
    yield "local", bindings
    damaged = set()
    for text in ["val x:&mut Vec<i32>[] = try f(1)", "mut a:Vec<i32>=[1,2]",
                 "val x=try @::try_clone(\"aç🙂\")", "if true{@::out(1)} <<> else{@::out[1](2)}",
                 "match v{Ok(x){ret x} Err(code){ret code}}", "for i in 0..=5{assert(i>=0)}"]:
        for i in range(len(text)):
            damaged.add("fn main(){"+text[:i])
            damaged.add("fn main(){"+text[:i]+text[i+1:]+"}")
    yield "mutations", sorted(damaged)
    blocks = []
    for head, sep, tail in itertools.product(
        ("if true{@::out(1)}", "ret", "assert(true)", "while false{cont}",
         "for write in 1..=2{brk}", "mut x=0", "x+=2", "x[0]=1", "f(1)",
         "match v{Ok(x){ret x}, Err(e){ret e}}", "@::out(1)", "loop{brk}"),
        ("", " ", ";", ";;"),
        ("", "else{ret}", "elif false{ret}", "ret 1", "@::write(2)", "<<> else{@::out[1](3)}")
    ):
        blocks.append("fn main(){" + head + sep + tail + "}")
    for stmt in ("for i in 1..=9{@::write(i)}", "assert(true)", "@::out(0)", "a[2]+=1",
                 "if false{}else if true{ret}", "while true{brk}", "match v{Ok(x){ret x}}"):
        blocks.extend("fn main(){" + stmt[:end] for end in range(len(stmt) + 1))
    for n in (38, 39, 40, 41, 47, 48, 49, 78, 79, 80, 81, 95, 96, 97):
        blocks.extend(["fn main(){" + "if true{" * n + "}" * (n + 1),
                       "fn main(){" + "loop{" * n + "}" * (n + 1),
                       "fn main(){val x=" + "1+" * n + "1}"])
    yield "blocks", blocks
    yield "primary", [
        "fn main(){val v=" + prefix + atom + suffix + "}"
        for prefix, atom, suffix in itertools.product(
            ("", "-", "*", "!", "&", "&mut ", "move ", "(", "@::", "@"),
            ("1", "x", "true", "a.b", "m::f", "Vec", "out", '"á🙂"', "[1,2]", "if", ""),
            ("", ")", "(", "(1,2,)", "(1,,2)", "[1]", "[0..2]", "[0..]", "[", "+1"))
    ]
    yield "paths", ["fn main(){val x="+a+sep+b+end+"}" for a,sep,b,end in
                    itertools.product(("x","Vec","true","a.b","write"),(".","::"," ::",":: ",".."),
                                      ("","y","out","true","mut"),("","()",".foo","[0]"))]
    yield "push", ["fn main(){if true{"+template+"} <<> "+arm+"{"+edit+"}}"
                   for template,arm,edit in itertools.product(
                       ("","@::out(1)","@::write(2);@::out(3)","ret"),
                       ("else","elif false","<1if> to <else>"),
                       ("","@::out[1](0)","@::out[2](3)","@::out[0](1)",
                        "@::out[1](1);@::out[1](2)","@::out(3);@::write[1](0)","!=toprint(4)"))]
    yield "arms", [
        "fn main(){match v{" + first + separator + second + "}}"
        for first, separator, second in itertools.product(
            ("", "Ok(x){ret x}", "Nil{}", "Vec(Vec){ret 4}"),
            ("", ",", ";", ",;", ";,", ",,", ";;"),
            ("", "Err(e){}", "_{}", "X(_){}", "X(try){}", "X(){}", "X(x{}", "Y", "try{}"))
    ]


def build(folder, reference, features):
    folder.mkdir()
    if reference:
        archive = folder / "source.tar"
        sp.run(["git","archive","-o",archive,BASE,*INPUTS], cwd=ROOT, check=True)
        sp.run(["tar","-xf",archive],cwd=folder,check=True)
    else:
        for name in INPUTS:
            src = ROOT / name
            if src.is_dir():
                shutil.copytree(src,folder/name,ignore=shutil.ignore_patterns(".bfster","__pycache__"))
            else:
                shutil.copyfile(src,folder/name)
    shutil.copyfile(ROOT/"tests/support/parser_probe.rs",folder/"src/bin/parser_probe.rs")
    env = dict(os.environ,CARGO_TARGET_DIR=str(folder/"target"))
    sp.run(["cargo","build","--quiet","--offline","--locked","--bin","parser_probe",*features],
           cwd=folder,env=env,check=True)
    return folder/"target/debug/parser_probe"


def run(probe, inputs):
    response = sp.run([probe],input=json.dumps(inputs),text=True,capture_output=True,timeout=120)
    if response.returncode:
        sys.exit(f"{probe}: falha {response.returncode}\n{response.stderr}")
    rows = response.stdout.splitlines()
    if len(rows)!=len(inputs):
        sys.exit(f"{probe}: {len(rows)} respostas para {len(inputs)} entradas")
    return rows


def main():
    features = ["--features","body-parser"]
    if "--reference-core" in sys.argv:
        features[-1] += ",reference-core"
    with tempfile.TemporaryDirectory() as tmp:
        reference = build(Path(tmp)/"beta2",True,[])
        candidate = build(Path(tmp)/"candidate",False,features)
        total = Counter()
        for group, inputs in cases():
            left, right = run(reference,inputs),run(candidate,inputs)
            for i,(a,b) in enumerate(zip(left,right,strict=True)):
                if a!=b:
                    sys.exit(f"{group} #{i}\n{inputs[i]}\nbeta2 {a}\ncandidata {b}")
            counts = Counter(json.loads(row)[0] for row in left)
            total.update(counts)
            print(group,len(inputs),dict(counts),flush=True)
        print("total",sum(total.values()),dict(total))


if __name__ == "__main__":
    main()
