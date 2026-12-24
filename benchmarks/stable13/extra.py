"""Additional studies. Excluded from the application geomean."""
import os
import json
import random
import statistics
import subprocess
from run import d, root, timed, summary

def main():
    flags = ["gcc","-O3","-std=c11","-ffp-contract=off"]
    subprocess.run([*flags,root/"blas.c","-l:libopenblaso.so.0","-o",d/"blas"],check=True)
    subprocess.run(["gcc","-O2",root/"measure.c","-o",d/"measure"],check=True)
    subprocess.run(["target/release/bfster","build","--release",root/"pipeline.bfster","-o",d/"pipe"],check=True)
    result=subprocess.run(["taskset","-c","2",d/"blas"],capture_output=True,text=True,
                          env=dict(os.environ,OPENBLAS_NUM_THREADS="1",OMP_NUM_THREADS="1"),check=True)
    (root/"blas.csv").write_text(result.stdout)
    print(result.stderr)
    rows=result.stdout.splitlines()[1:]
    for start in range(0,len(rows),21):
        chunk=[row.split(",") for row in rows[start:start+21]]
        print(chunk[0][:3],*[statistics.median(float(r[i]) for r in chunk) for i in (4,5,6)])
    # Independent closed form for x <- 3*x+7, modulo odd p.
    mod=100003
    power=pow(3,2048,mod)
    offset=7*(power-1)*pow(2,-1,mod)
    expected=sum((power*x+offset)%mod for x in range(16384))
    rng=random.Random(13)
    samples={1:[],2:[],4:[]}
    cpus=sorted(os.sched_getaffinity(0))
    try:
        for i in range(-2,21):
            for workers in rng.sample([1,2,4],3):
                os.sched_setaffinity(0,cpus[:workers])
                row=timed([d/"pipe",str(workers)],expected)
                if i>=0:
                    samples[workers].append(row)
    finally:
        os.sched_setaffinity(0,cpus)
    summary({"pipeline":samples})
    (root/"pipeline.json").write_text(json.dumps(dict(samples=samples,checksum=expected,
        openblas=result.stderr.strip(),cpus=cpus),indent=2)+"\n")

if __name__=="__main__":
    main()
