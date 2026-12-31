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

# The exact magnitude of INT32_MIN must survive unsigned lane reduction.
# Exercise all lanes, a scalar tail and both sides of the dot product.
with tempfile.TemporaryDirectory() as tmp:
    source = Path(tmp)/"bounds.bfster"
    source.write_text("""use std::matrix
fn main():
    val i = @::arg(0, 0)
    mut a = [0; 35]
    mut b = [0; 35]
    mut d = [1; 1]
    if @::arg(1, 0) == 0:
        a[i] = -2147483648
        b[i] = 2
    else:
        a[i] = 2
        b[i] = -2147483648
    matrix::multiply(&a, &b, &mut d, 1, 35, 1)
""")
    binary = Path(tmp)/"bounds"
    subprocess.run([bf, "build", "--release", source, "-o", binary], check=True)
    for i in range(35):
        for side in (0, 1):
            p = subprocess.run([binary, str(i), str(side)], capture_output=True, timeout=5)
            assert p.returncode == 101 and b"overflow" in p.stderr, (i, side, p)
print("matrix: 70 INT32_MIN guard cases OK")
