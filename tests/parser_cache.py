"""Linux: alternate two compilers and check a transitive edit against clean builds."""
from pathlib import Path
import subprocess as sp
import sys
import tempfile


def test(first, second, root):
    (root / 'app.bfster').write_text('use local::liba\nfn main(){@::out(liba::num())}')
    (root / 'liba.bfster').write_text('use local::libb\nfn num():i32{ret libb::get()}')

    def change(n):
        (root / 'libb.bfster').write_text(f'fn get():i32{{val x:i32={n};ret x}}')

    def build(compiler, expect, hit):
        cmd = [compiler, 'build', 'app.bfster', '--release']
        run = sp.run([*cmd, '--incremental'], cwd=root, capture_output=True, check=True)
        if (b'build reutilizado' in run.stderr) != hit:
            raise AssertionError(run)
        sp.run([*cmd, '-o', 'clean'], cwd=root, capture_output=True, check=True)
        for binary in ('.bfster/release/app', 'clean'):
            if sp.check_output([root / binary], cwd=root) != f'{expect}\n'.encode():
                raise AssertionError((binary, expect))

    change(1)
    for path, hit in [(first, False), (first, True), (second, False),
                      (second, True), (first, False), (second, False)]:
        build(path, 1, hit)
    change(42)
    build(second, 42, False)
    build(second, 42, True)


if __name__ == '__main__':
    a, b = map(Path, sys.argv[1:])
    with tempfile.TemporaryDirectory() as tmp:
        test(a.resolve(), b.resolve(), Path(tmp))
    print('8 incremental builds matched clean builds')
