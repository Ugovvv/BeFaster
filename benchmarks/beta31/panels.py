"""Single-threaded differential check and timings of portable, AVX2 and BLAS paths."""
import ctypes as c
import json
import math
import os
from pathlib import Path
import random
import subprocess as sp
import sys
import tempfile

root = Path(__file__).resolve().parents[2]
ref = "9c05b6dd33a03e2748125284132e29cc0b986d38"
rng = random.Random(1431)
os.environ.update(OMP_NUM_THREADS="1", OPENBLAS_NUM_THREADS="1")
blas = c.CDLL("libopenblas.so.0")
blas.openblas_set_num_threads(1)
if blas.openblas_get_num_threads() != 1:
    raise RuntimeError("expected a single BLAS thread")
blas.openblas_get_config.restype = c.c_char_p
compiler = os.environ.get("CC", "gcc")
cases = [(127, 257, n) for n in [2,3,4,5,6,7,8,9,15,16,17,63,64,65]]
cases += [(5, 13, 3), (4, 8, 7), (257, 31, 19), (128, 128, 128), (64, 192, 257)]
report = dict(cpu=sorted(os.sched_getaffinity(0)), blas=blas.openblas_get_config().decode(),
              cc=sp.check_output([compiler, "--version"], text=True).splitlines()[0],
              reference=ref, threads=1, cases=[])
if len(report["cpu"]) != 1:
    sys.exit("run with taskset -c N")
with tempfile.TemporaryDirectory() as folder:
    old = Path(folder) / "matrix.h"
    old.write_bytes(sp.check_output(["git", "show", ref+":src/matrix.h"], cwd=root))
    modes = {"scalar": ["-DBF_PORTABLE", "-fno-tree-vectorize"],
             "beta3": ["-I", folder], "candidate": [],
             "blas": ["-DOPENBLAS", "-l:libopenblas.so.0"]}
    runners = {}
    for mode, flags in modes.items():
        obj = Path(folder) / (mode+".so")
        sp.run([compiler, "-O3", "-ffp-contract=off", "-std=c11", "-fPIC", "-shared",
                Path(__file__).with_suffix(".c"), *flags, "-I", root/"src", "-o", obj], check=True)
        fn = c.CDLL(str(obj)).batch
        fn.restype = c.c_longlong
        fn.argtypes = [c.POINTER(c.c_double)]*3+[c.c_int]*4
        runners[mode] = fn
    for m,k,n in cases:
        count = m*k*n
        repeats = min(4096, max(1, 300000//count))
        a = (c.c_double*(m*k))(*(rng.uniform(-1,1) for i in range(m*k)))
        b = (c.c_double*(k*n))(*(rng.uniform(-1,1) for i in range(k*n)))
        dst = {mode: (c.c_double*(m*n))(*([19.0]*(m*n))) for mode in modes}
        raw = {mode: [] for mode in modes}
        for i in range(24):
            order = list(modes)
            rng.shuffle(order)
            for mode in order:
                ns = runners[mode](dst[mode],a,b,m,k,n,repeats)
                if i >= 3:
                    raw[mode].append(ns)
        for mode in ("beta3","candidate"):
            if bytes(dst[mode]) != bytes(dst["scalar"]):
                raise RuntimeError((mode,m,k,n))
        error = max(abs(x-y) for x,y in zip(dst["scalar"],dst["blas"]))
        if not math.isfinite(error) or error > 1e-12*k:
            raise RuntimeError(("BLAS",m,k,n,error))
        times = {mode:[round(sorted(v)[i]/repeats,2) for i in (10,19)] for mode,v in raw.items()}
        report["cases"].append(dict(shape=[m,k,n],repeats=repeats,batch_ns=raw,
                                    p50_p95_ns=times,blas_max_abs=error))
        print(m,k,n,round(times["beta3"][0]/times["candidate"][0],2),
              round(times["blas"][0]/times["candidate"][0],2),file=sys.stderr)
print(json.dumps(report,indent=1))
