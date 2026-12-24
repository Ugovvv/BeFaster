"""Check every cell, including scalar tails, i32-wide and overflow fallback."""
from pathlib import Path
import subprocess
import tempfile

bf = Path("target/release/bfster").resolve()
cases = [(0,3,5,1),(4,0,7,1),(5,7,0,1),(1,1,1,1),(3,13,17,1),
         (4,16,16,1),(5,17,19,1),(9,32,33,1),(8,21,32,10000),(7,17,19,1)]
with tempfile.TemporaryDirectory() as tmp:
    source = Path(tmp)/"matrix.bfster"
    for i,(m,k,n,scale) in enumerate(cases):
        a = [((x*3)%11-5)*scale for x in range(m*k)]
        b = [(x*7)%13-6 for x in range(k*n)]
        if i==len(cases)-1:
            a[0] = -2147483648
            b[:n] = [0]*n
        expected = [sum(a[r*k+p]*b[p*n+c] for p in range(k)) for r in range(m) for c in range(n)]
        lines = ["use std::matrix","fn main():",f"    mut a = [0; {len(a)}]",f"    mut b = [0; {len(b)}]",f"    mut d = [1; {m*n}]"]
        for name,values in (("a",a),("b",b)):
            lines.extend(f"    {name}[{idx}] = {v}" for idx,v in enumerate(values))
        lines.extend([f"    matrix::multiply(&a, &b, &mut d, {m}, {k}, {n})","    for i in 0..@::count(d):","        @::out(d[i])"])
        source.write_text("\n".join(lines)+"\n")
        out = subprocess.check_output([bf,"run","--release",source])
        assert list(map(int,out.split()))==expected, (m,k,n,scale)
    for a,b,n,k,err in [(2147483647,2,1,1,"overflow"),(1073741824,1,1,2,"overflow"),(1,1,2,1,"dimensões")]:
        source.write_text(f"""use std::matrix
fn main():
    mut a = [{a}; {k}]
    mut b = [{b}; {k}]
    mut d = [0; 1]
    matrix::multiply(&a, &b, &mut d, 1, {k}, {n})
""")
        p=subprocess.run([bf,"run","--release",source],capture_output=True,text=True)
        assert p.returncode==101 and err in p.stderr, p
print("matrix: 10 full outputs and 3 failure paths OK")
