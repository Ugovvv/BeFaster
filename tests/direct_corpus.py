"""Check direct ELF execution over the accepted historical corpus on Linux x64."""
import json
import os
from pathlib import Path
import subprocess as sp
import sys
import tempfile

root = Path(__file__).resolve().parents[1]
bf = Path(sys.argv[1] if len(sys.argv) > 1 else "target/release/bfster").resolve()
inputs = json.loads(sp.check_output(
    [sys.executable, "tests/differential.py", "--extended", "--dump-corpus"], cwd=root))
rejected, outside = [], []
cases = traps = 0
with tempfile.TemporaryDirectory() as tmp:
    src = Path(tmp, "input.bfster")
    for i, text in enumerate(inputs):
        src.write_text(text)
        run = sp.run([bf, "validate", src, "--range", "-2", "2", "--steps", "50000000", "--x64"],
                     cwd=tmp, env=dict(os.environ, CC="missing-cc"), capture_output=True, timeout=45)
        if run.returncode == 1 and not run.stdout:
            check = sp.run([bf, "check", src], cwd=tmp, capture_output=True, timeout=10)
            if check.returncode == 1 and check.stderr == run.stderr:
                rejected.append(i)
                continue
        try:
            r = json.loads(run.stdout)
        except ValueError:
            sys.exit(f"case {i} failed {run!r}")
        if run.returncode == 2 and r["status"] == "unsupported" and r["engine"] == "x64-debug":
            outside.append(i)
        elif (run.returncode == 0 and r["status"] == "equivalent_on_range" and
              r["engines"] == ["mir", "mir-fold", "x64-debug", "x64-release"] and r["cases"] == 5):
            cases += r["cases"]
            traps += r["traps"]
        else:
            sys.exit(f"case {i} {text} {run!r}")
print(f"{len(inputs)} programs, {len(rejected)} rejected, {cases//5} compared, "
      f"{cases} inputs, {traps} traps, unsupported {outside}")
# Ratchet by content rather than corpus position. Only known examples can
# remain outside the direct backend. A new supported example is welcome.
known = {Path(root, "examples", name + ".bfster").read_text() for name in (
    "binary_digits", "gc_pressure", "handoff", "histogram", "leaderboard", "library",
    "moving_average", "network", "normalize", "numbers", "parallel_filter",
    "parallel_primes", "reserve", "shared_dag", "telemetry", "tree", "undo", "weak_cache")}
if len(inputs) != 625 or len(rejected) != 149 or any(inputs[i] not in known for i in outside):
    sys.exit("unexpected change in direct backend coverage")
