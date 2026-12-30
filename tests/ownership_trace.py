"""Match every native allocation with a single cleanup on normal control paths."""
from pathlib import Path
import os
import subprocess
import tempfile

with tempfile.TemporaryDirectory() as directory:
    exe = Path(directory) / "trace"
    for name, expected in [("lifetime", 2000), ("branches", 9), ("arrays", 4),
                           ("cycles", 2), ("hybrid", 4), ("gc_paths", 102), ("gc_stress", 20001),
                           ("views", 4), ("growth", 14), ("patterns", 1), ("recover", 40), ("tasks", 2), ("results13", 4), ("cancel", 2), ("regions", 3), ("recovery14", 19)]:
        for flags in ([], ["--release"]):
            code = subprocess.check_output(["target/release/bfster", "build", "--emit-c",
                                            "tests/" + name + ".bfster", *flags])
            subprocess.run([os.getenv("CC", "cc"), "-x", "c", "-std=c11", "-DBF_TRACE_OWNERS", "-pthread",
                            "-O3" if flags else "-O0", "-", "-o", exe], check=True, input=code)
            trace = subprocess.run([exe], check=True, capture_output=True, text=True).stderr
            live = set()
            allocations = 0
            for event in trace.splitlines():
                kind, address = event.split()
                if kind == "BF_ALLOC":
                    assert address not in live, event
                    live.add(address)
                    allocations += 1
                elif kind == "BF_DROP":
                    live.remove(address)
                else:
                    raise ValueError(event)
            assert not live and allocations == expected, (name, allocations, live)
            print(name, flags or ["debug"], allocations, "allocations, 0 pending")
