"""Run from the project root on Linux with one CPU in the affinity mask."""
from pathlib import Path
from statistics import geometric_mean, median
import json, math, os, platform, random, shutil, subprocess

root = Path(__file__).parent
arch = root.parent / 'architecture'
d = Path('target/stable13/timing').absolute()
d.mkdir(parents=True, exist_ok=True)
rng = random.Random(1313)
compilers = {k: Path('target', v, 'bfster').absolute() for k,v in
             [('beta', 'beta13'), ('bf','release')]}
def version(*cmd):
    return subprocess.check_output(cmd, text=True).splitlines()[0]

def timed(cmd, expect=None, cwd=d):
    result = subprocess.run([d/"measure",*cmd],cwd=cwd,capture_output=True,timeout=60)
    if result.returncode or (expect is not None and result.stdout.strip()!=str(expect).encode()):
        raise ValueError(cmd,result.stdout,result.stderr)
    ns,rss = map(int,result.stderr.splitlines()[-1].split())
    return [ns/1e6, rss]

def series(commands, expect=None, prepare=lambda _:None, check=lambda _:None, n=21):
    rows = {lang:[] for lang in commands}
    keys = list(commands)
    for i in range(-2,n):
        rng.shuffle(keys)
        for key in keys:
            prepare(key)
            sample = timed(commands[key],expect,d/key if (d/key).is_dir() else d)
            check(key)
            if i>=0:
                rows[key].append(sample)
    return rows

def summary(data):
    for name, langs in data.items():
        for lang, rows in langs.items():
            t,r = zip(*rows)
            print(name,lang,*[round(sorted(t)[math.ceil(len(t)*q)-1],3)
                              for q in (.5,.95,.99)],max(r),flush=True)

def bfs(n):
    dist = [-1]*n
    dist[0] = 0
    queue = [0]
    for u in queue:
        for v in ((u+1)%n, (97*u+5)%n):
            if dist[v]<0:
                queue.append(v)
                dist[v] = dist[u]+1
    return len(queue)+sum(dist)

def ratio(data, refs, bootstrap):
    ratios = []
    for langs in data.values():
        ids = rng.choices(range(21), k=21) if bootstrap else range(21)
        times = {k:median(rows[i][0] for i in ids) for k,rows in langs.items()}
        ratios.append(min(times[k] for k in refs)/times['bf'])
    return geometric_mean(ratios)

def main():
    subprocess.run(["gcc","-O2",root/"measure.c","-o",d/"measure"],check=True)
    meta = dict(cpu=next(x.split(':')[1].strip() for x in Path('/proc/cpuinfo').read_text().splitlines()
                         if x.startswith('model name')), os=platform.platform(), cpu_set=sorted(os.sched_getaffinity(0)),
                tools=[version(p,'--version') for p in ('gcc','g++','rustc')]+
                [version(p,'version') for p in compilers.values()])
    if len(meta['cpu_set'])!=1:
        raise SystemExit('Use taskset -c CPU')
    (d/'data').write_bytes(b'alpha beta gamma delta\n'*400000)
    tasks = dict(graph=(['200000'], bfs(200000)),matrix=(['385'],342399750),
                 primes=([],78498),text=([str(d/'data')],1600000))
    plans = {}
    for name,(args,expected) in tasks.items():
        prime = name=='primes'
        cmds = {k:[p,'build','--release',arch/(name+'.bfster')] for k,p in compilers.items()}
        cmds['cpp'] = ['g++','-O3','-march=native','-D'+name.upper(),arch/('primes.cpp' if prime else 'work.c')]
        cmds['rust'] = ['rustc','-Ctarget-cpu=native','-Copt-level=3','--cfg',name,arch/('primes.rs' if prime else 'work.rs')]
        if name in ('text','matrix'):
            cmds['control'] = ['gcc','-O3','-march=native',(root if name=='text' else root.parent/'beta13')/'control.c']
        elif prime:
            cmds['control'] = ['gcc','-O3','-march=native','-x','c',d/'primes.c']
            (d/'primes.c').write_text((arch/'primes.cpp').read_text().replace('#include <cstdio>','#include <stdio.h>\n#include <stdbool.h>').replace('std::printf','printf'))
        else:
            cmds['control'] = ['gcc','-O3','-march=native','-DGRAPH',arch/'work.c']
        plans[name]={}
        for key,cmd in cmds.items():
            out = d/(name+key)
            subprocess.run(cmd+['-o',out],check=True,stdout=subprocess.DEVNULL)
            plans[name][key]=[out,*args]
            timed([out,*args],expected)
    data = {name:series(plan,tasks[name][1]) for name,plan in plans.items()}
    summary(data)
    comparisons = {}
    for refs in [['cpp','rust'],['cpp','rust','control'],['beta']]:
        boot = sorted(ratio(data,refs,True) for _ in range(3000))
        comparisons['+'.join(refs)] = [ratio(data,refs,False),boot[75],boot[2924]]
    print(comparisons,flush=True)
    checks = {}
    for name,src in [('owners','fn main(){\n'+''.join(f'val x{i}=String("a");val y{i}=move x{i}\n' for i in range(2000))+'}'),
                     ('comment','//'+'a'*4194304+'\nfn main(){}')]:
        path = d/(name+'.bfster')
        path.write_text(src)
        checks[name] = series({k:[p,'check',path] for k,p in compilers.items()})
    body = ''.join(f'fn f{i}(x:i32):i32{{ret x+{i}}}\n' for i in range(1,600))
    expected = {k:1 for k in compilers}
    def write(k):
        (d/k/'mathx.bfster').write_text(f'fn f0(x:i32):i32{{ret x+{expected[k]-1}}}\n'+body)
    def change(k):
        expected[k] += 1
        write(k)
    def check(k):
        timed([d/k/'.bfster'/'release'/'app'],expected[k])
    def cold(k):
        shutil.rmtree(d/k/'.bfster',ignore_errors=True)
        (d/k/'.bfster').mkdir()
    for key in compilers:
        (d/key).mkdir(exist_ok=True)
        (d/key/'app.bfster').write_text('use local::mathx\nfn main(){@::out(mathx::f0(1))}')
        write(key)
    build = {k:[p,'build','--release','--incremental','app.bfster'] for k,p in compilers.items()}
    checks['cold'] = series(build,prepare=cold,check=check,n=9)
    checks['hot'] = series(build,check=check)
    checks['edit'] = series(build,prepare=change,check=check,n=9)
    meta['cache_bytes'] = {k:sum(p.stat().st_size for p in (d/k/'.bfster').rglob('*') if p.is_file() and p.parent.name.startswith('.')) for k in compilers}
    summary(checks)
    (root/'results.json').write_text(json.dumps(dict(meta=meta,comparisons=comparisons,apps=data,compiler=checks),indent=1)+'\n')

if __name__=='__main__':
    main()
