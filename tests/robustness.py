"""Linux CLI regressions. Run in a disposable directory as an ordinary user."""
from pathlib import Path
import os
import resource
import signal
import subprocess as sp
import sys
import tempfile

bf = Path(sys.argv[1]).resolve()
failures = []
resource.setrlimit(resource.RLIMIT_CORE, (0, 0))


def expect(name, condition, detail):
    print(name, "ok" if condition else f"failed {str(detail)[:160]}", flush=True)
    if not condition:
        failures.append(name)


def invoke(*args, **kwargs):
    return sp.run([bf, *args], capture_output=True, timeout=30, **kwargs)


def limit():
    signal.signal(signal.SIGXFSZ, signal.SIG_IGN)
    resource.setrlimit(resource.RLIMIT_FSIZE, (4096, 4096))


with tempfile.TemporaryDirectory() as folder:
    os.chdir(folder)
    os.environ["XDG_CACHE_HOME"] = str(Path(folder) / "cache")
    p = Path("demo.bfster")
    p.write_text("fn f(n:i32):i32{if n==0{ret 0};ret 1+f(n-1)} fn main(){@::out(f(@::arg(0,3)))}")
    for flags in ([], ["--release"], ["--release", "--units"]):
        build = invoke("build", p, *flags)
        exe = Path(build.stdout.decode().strip()).resolve()
        small = sp.run([exe, "30"], capture_output=True, timeout=5)
        assert small.stdout == b"30\n"
        deep = sp.run([exe, "10000000"], capture_output=True, timeout=5)
        expect("recursion " + str(flags), deep.returncode == 101 and b"recurs" in deep.stderr,
               (deep.returncode, deep.stderr))
    p.write_text("fn main(){if false{}" + "elif false{}" * 400 + "else{@::out(42)}}")
    chain = invoke("run", p)
    expect("elif", chain.stdout == b"42\n", chain.stderr)
    for x in ("a", "b"):
        Path(x).mkdir()
        (Path(x) / "main.bfster").write_text(f'fn main(){{@::out("{x}")}}')
    Path("a").chmod(0o555)
    try:
        result = invoke("run", "main.bfster", cwd="a")
        expect("read-only", result.stdout == b"a\n", result.stderr)
    finally:
        Path("a").chmod(0o755)
    names = [invoke("build", f"{x}/main.bfster").stdout.decode().strip() for x in ("a", "b")]
    expect("collision", names[0] != names[1] and
           [sp.check_output([name]) for name in names] == [b"a\n", b"b\n"], names)
    p.write_text("fn main(){val a=[" + ",".join(["7"] * 100000) + "];@::out(a[99999])}")
    result = invoke("run", p)
    expect("array", result.stdout == b"7\n", result.stderr)
    p.write_text("fn f(" + ",".join(f"x{i}:i32" for i in range(128)) +
                 "):i32{ret x127} fn main(){@::out(f(" + ",".join(map(str, range(128))) + "))}")
    result = invoke("run", p)
    expect("call", result.stdout == b"127\n", result.stderr)
    comment = "/* mapa\n   |A|    \n     |B|\n   */"
    p.write_text('fn main(){\n@::out("/*") // /*\n' + comment + '\n@::out(2)\n}\n')
    p.chmod(0o644)
    alias = Path("alias.bfster")
    alias.symlink_to(p)
    result = invoke("fmt", alias)
    expect("comment", result.returncode == 0 and comment in p.read_text()
           and alias.is_symlink() and p.stat().st_mode & 0o777 == 0o644
           and invoke("fmt", p, "--check").returncode == 0, p.read_text())
    p.write_text("fn main(){\n" + "@::out(1)\n" * 500 + "}\n")
    original = p.read_bytes()
    result = invoke("fmt", p, preexec_fn=limit)
    expect("atomic", result.returncode != 0 and p.read_bytes() == original,
           (len(original), p.stat().st_size))
    lock = Path("bfster.lock")
    lock.write_text("{}\n")
    lock.chmod(0o644)
    p.write_text("fn value():i32{ret 1}")
    result = invoke("pkg", "add", "demo", p)
    expect("lock mode", result.returncode == 0 and lock.stat().st_mode & 0o777 == 0o644,
           (result.stderr, oct(lock.stat().st_mode)))
if failures:
    sys.exit(f"failed {failures}")
