"""Use Python's UTF-8 codec as a separate oracle for recoverable text operations."""
from pathlib import Path
import json
import random
import subprocess
import tempfile

# Compare individual bytes as well as lengths. An empty slice is valid only
# when the index is at a code-point boundary.
PROGRAM = """
fn cuts(s: str, boundary: &i32[]):
    val size = @::bytes(s)
    for x in 0..size+3:
        for y in 0..size+3:
            val a = x-1
            val b = y-1
            val valid = a >= 0 && a <= b && b <= size && boundary[a] == 1 && boundary[b] == 1
            val piece = @::try_substring(s,a,b)
            match piece:
                Ok(t):
                    assert(valid && @::bytes(t) == b-a)
                    for i in 0..b-a:
                        assert(@::byte(t,i) == @::byte(s,a+i))
                Err(code):
                    assert(!valid && code == 18)

fn read(path: str, limit: i32, expected: i32, size: i32):
    val data = @::try_read_limit(path,limit)
    match data:
        Ok(text):
            assert(expected == 0 && @::bytes(text) == size)
        Err(code):
            assert(expected != 0 && expected == code)

fn main():
"""

rng = random.Random(1402)
alphabet = "açΩ語🙂🌕\u0301"
texts = ["", alphabet] + [
    "".join(rng.choice(alphabet) for _ in range(rng.randrange(1, 14)))
    for _ in range(48)
]
files = [s.encode() for s in texts] + [
    b"a"*k + tail for k in (0, 7, 8, 15, 16)
    for tail in (b"\0", b"\xc0\x80", b"\xed\xa0\x80", b"\xf4\x90\x80\x80",
                 b"\xf0\x90\x80", b"\xf4\x8f\xbf\xbf", b"\x80")
] + [rng.randbytes(rng.randrange(1, 24)) for _ in range(100)]

with tempfile.TemporaryDirectory() as tmp:
    folder = Path(tmp)
    lines = [PROGRAM]
    slices = reads = 0
    for i, text in enumerate(texts):
        size = len(text.encode())
        boundaries = [0] * (size+1)
        for j in range(len(text)+1):
            boundaries[len(text[:j].encode())] = 1
        lines.append(f'    val b{i} = {boundaries}\n    cuts("{text}", &b{i})')
        slices += (size+3)**2
    for i, payload in enumerate(files):
        (folder / f"in{i}").write_bytes(payload)
        size = len(payload)
        try:
            valid = "\0" not in payload.decode()
        except UnicodeDecodeError:
            valid = False
        for limit in sorted({-1, 0, size-1, size, size+1}):
            error = 17 if size > limit else 0 if valid else 14
            lines.append(f'    read("in{i}", {limit}, {error}, {size})')
            reads += 1
    (folder / "probe.bfster").write_text("\n".join(lines)+"\n", encoding="utf-8")
    for flags in ([], ["--release"]):
        run = subprocess.run([Path("target/release/bfster").resolve(), "run", "probe.bfster",
                              "--stats", "--no-gc", *flags], cwd=folder,
                             stderr=subprocess.PIPE, text=True, timeout=120)
        if run.returncode:
            raise SystemExit(run.stderr)
        stats = json.loads(run.stderr)
        assert stats["live_bytes"] == 0 and stats["allocations"] == stats["drops"]
        print(flags or ["debug"], slices, "slices", reads, "reads", stats["drops"], "drops OK")
