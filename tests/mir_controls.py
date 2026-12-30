"""Native side of the beta3 controls. No MIR execution is claimed here."""
import json
from pathlib import Path
import subprocess
import sys
import tempfile

CASES = [
    ("precedence", "fn main(){@::out(8-3-2*2)}", 0, b"1\n"),
    ("branch", "fn main(){if @::arg(0,0)>0{@::out(1/@::arg(0,0))}}", 0, b""),
    ("loop", "fn main(){mut s=0;for i in 0..=5{if i%2==0{s+=i}};@::out(s)}", 0, b"6\n"),
    ("overflow", "fn inc(x:i32):i32{ret x+1} fn main(){@::out(inc(@::arg(0,2147483647)))}", 101, b""),
    ("drop", 'fn leave(){val x=String("ok");val y=move x;if @::arg(0,1)>0{ret};@::out(y)} fn main(){leave()}', 0, b""),
    ("rejected", 'fn main(){val x=String("ok");val y=move x;@::out(x)}', 1, b""),
]


def verify(name, result, code, output):
    if (result.returncode, result.stdout) != (code, output):
        raise RuntimeError((name, result))
    if name == "overflow":
        if b"overflow" not in result.stderr:
            raise RuntimeError(result)
    elif name == "rejected":
        if "uso após move".encode() not in result.stderr:
            raise RuntimeError(result)
    else:
        stats = json.loads(result.stderr)
        if stats["live_bytes"] != 0 or stats["allocations"] != stats["drops"]:
            raise RuntimeError(result)
        if name == "drop" and stats["drops"] != 1:
            raise RuntimeError(result)


if __name__ == "__main__":
    bf = sys.argv[1] if len(sys.argv) > 1 else "target/release/bfster"
    with tempfile.TemporaryDirectory() as tmp:
        for name, source, code, output in CASES:
            path = Path(tmp) / (name + ".bfster")
            path.write_text(source, encoding="utf-8")
            if name == "rejected":
                commands = [["check", path]]
            else:
                commands = [["run", path, "--stats", *flags] for flags in ([], ["--release"])]
            for command in commands:
                result = subprocess.run([bf, *command], capture_output=True, timeout=15)
                verify(name, result, code, output)
            print(name, "OK")
