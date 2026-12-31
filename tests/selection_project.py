"""Audit affected tests against two isolated suites sharing the same edit history."""
from collections import Counter
from pathlib import Path
import re
import subprocess as sp
import sys
import tempfile

bf = Path(sys.argv[1] if len(sys.argv) > 1 else "target/release/bfster").resolve()
modes = {"selected": ["--affected"], "audit": ["--audit-selection"], "full": []}
totals = Counter()


def pin(root, name, source):
    file = root / f"{name}.bfster"
    file.write_text(source)
    sp.run([bf, "pkg", "add", name, file.name], cwd=root, check=True, capture_output=True, timeout=15)


def leaf(root, index, value):
    pin(root, f"leaf{index}", f"fn get():i32{{ret {value}}}")


def prepare(root):
    (root / "tests").mkdir(parents=True)
    for i in range(4):
        leaf(root, i, i)
    for i in range(4):
        other = (i + 1) % 4
        pin(root, f"mid{i}", f"use pkg::leaf{i}\nuse pkg::leaf{other}\n"
            f"fn sum():i32{{ret leaf{i}::get()+leaf{other}::get()}}")
    for i in range(16):
        a, b = i % 4, (i+1) % 4
        expected = a + 2*b + (b+1) % 4
        (root / "tests" / f"t{i}.bfster").write_text(
            f"use pkg::mid{a}\nuse pkg::mid{b}\nfn main(){{assert(mid{a}::sum()+mid{b}::sum()=={expected})}}")


def trial(root, mode, expected, count):
    p = sp.run([bf, "test", "tests", *modes[mode]], cwd=root, text=True,
               capture_output=True, timeout=90)
    log = p.stdout + p.stderr
    failures = {int(i) for i in re.findall(r"falhou tests/t(\d+)\.bfster", log)}
    n = 16 if mode != "selected" else count
    summary = f"{n} executado(s)" if mode != "full" else "16 teste(s)"
    if (p.returncode != int(bool(expected)) or failures != expected or
            not re.search(r"(?m)^"+re.escape(summary), log)):
        raise RuntimeError((mode, expected, log))
    if mode == "audit" and log.count("seria pulado") != 16-count:
        raise RuntimeError((mode, count, log))
    totals[mode] += n


with tempfile.TemporaryDirectory(prefix="bf audit ") as tmp:
    roots = {k: Path(tmp, k) for k in modes}
    for root in roots.values():
        prepare(root)
    for edit, count in [("cold", 16), ("warm", 0), ("shift", 0), ("one", 12),
                        ("repair", 16), ("two", 16), ("reset", 16), ("warm", 0)]:
        changed = {"one": {0}, "two": {0, 2}}.get(edit, set())
        failures = {i for i in range(16) if changed.intersection({i%4, (i+1)%4, (i+2)%4})}
        for mode, root in roots.items():
            if edit == "shift":
                pin(root, "leaf0", "fn get():i32{ret 0} fn unused():i32{ret 99}")
            elif edit in ("one", "two", "repair", "reset"):
                for i in (0, 2):
                    leaf(root, i, i+1 if i in changed else i)
            trial(root, mode, failures, count)
        print(edit, count, len(failures), flush=True)
print(dict(totals))
