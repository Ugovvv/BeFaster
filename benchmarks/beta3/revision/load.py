"""One competing CPU-bound worker on logical CPU 1 during the 33-function test."""
import json
from pathlib import Path
import subprocess as sp
import sys

worker = sp.Popen(["taskset", "-c", "1", sys.executable, "-c",
                   "import time\nt=time.monotonic()+90\nwhile time.monotonic()<t: sum(range(5000))"])
try:
    result = sp.check_output(["taskset", "-c", "0,1", sys.executable,
                             str(Path(__file__).resolve().parents[1] / "round4.py"), sys.argv[1]], timeout=80)
    if worker.poll() is not None:
        raise RuntimeError("background worker stopped early")
    data = json.loads(result)
    data["load_worker"] = "Python sum(range(5000)) on CPU 1"
    print(json.dumps(data, indent=1))
finally:
    worker.terminate()
    worker.wait()
