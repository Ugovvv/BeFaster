"""Check the actual seed translator with frozen inputs, without CC or file I/O in MIR.

Keep all helpers, layout and emit verbatim. Replace only the filesystem driver.
The generated C is data for byte comparison. Never compile or execute it here.
"""
import json
import os
from pathlib import Path
import subprocess
import sys
import tempfile

compiler = Path(sys.argv[1] if len(sys.argv) > 1 else "target/release/bfster").resolve()
root = Path(__file__).resolve().parents[1] / "compiler"
seed = (root / "seed.bfster").read_text()
helpers, sep, driver = seed.rpartition("\nfn main(): i32 {")
if not sep or "@::read_file" not in driver:
    sys.exit("seed driver changed")


def translate(text, entry, mode):
    src = helpers + "\nfn main(): i32 {\n"
    src += f"    val source = String({json.dumps(text, ensure_ascii=False)})\n"
    src += f"    ret {entry}(&source, {mode})\n" + "}\n"
    with tempfile.TemporaryDirectory() as tmp:
        unit = Path(tmp) / "frozen.bfster"
        unit.write_text(src)
        commands = (["interpret", "--steps", "50000000"], ["run", "--release", "--x64"])
        outputs = [subprocess.check_output([compiler, *cmd, unit], cwd=tmp,
                                           env=dict(os.environ, CC="missing-cc"),
                                           timeout=60) for cmd in commands]
    if outputs[0] != outputs[1]:
        sys.exit(f"{entry}({mode}): MIR != x64")
    return outputs[0]


def verify(name, output):
    if (root / name).read_bytes() != output:
        sys.exit(f"{name} differs from repository")
    print(f"{name} OK ({len(output)} bytes)", flush=True)


verify("seed.c", translate(seed, "emit", 0))
for module in ("core", "bfup"):
    braces = translate((root / f"{module}.bfster").read_text(), "layout", 0)
    verify(f"{module}.seed.inc", translate(braces.decode(), "emit", 1))
verify("policy.inc", translate((root / "policy.bfster").read_text(), "emit", 2))
