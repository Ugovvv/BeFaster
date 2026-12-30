"""Compare two offline Linux builds from one Git snapshot and a fixed toolchain."""
import hashlib
import os
from pathlib import Path
import subprocess
import tempfile


def run(*args, **kwargs):
    return subprocess.run(args, check=True, **kwargs)


def compare(root):
    # Resolve once. Two checkouts must use the same revision even if HEAD moves.
    commit = subprocess.check_output(["git", "rev-parse", "HEAD"], text=True).strip()
    print(f"commit {commit}", flush=True)
    archive = root / "source.tar"
    run("git", "archive", "--format=tar", "-o", archive, commit)
    # Rust panic locations include the absolute path of generated.rs. Map
    # OUT_DIR inside rustc so Cargo sees the same flags for both builds.
    # Cargo includes RUSTC_WORKSPACE_WRAPPER's path in its artifact hash.
    # Use a regular wrapper and give each run a different wrapper path too.
    script = """#!/usr/bin/env bash
set -eu
if [[ -n ${OUT_DIR:-} ]]; then
    exec "$@" "--remap-path-prefix=$OUT_DIR=/befaster/generated"
fi
exec "$@"
"""
    builds = []
    for name in ("first", "second"):
        source = root / name
        source.mkdir()
        run("tar", "-xf", archive, "-C", source)
        target = source / "target"
        wrapper = root / f"rustc-wrapper-{name}"
        wrapper.write_text(script)
        wrapper.chmod(0o700)
        env = dict(os.environ, RUSTC_WRAPPER=str(wrapper),
                   CARGO_TARGET_DIR=str(target))
        run("cargo", "build", "-q", "--locked", "--offline", "--release", "--bins",
            cwd=source, env=env)
        run(target / "release/bfster", "version", cwd=source)
        builds.append(target / "release")
    for name in ("bfster", "bfup"):
        a, b = (folder / name for folder in builds)
        run("cmp", a, b)
        print(name, hashlib.sha256(a.read_bytes()).hexdigest(), flush=True)


if __name__ == "__main__":
    with tempfile.TemporaryDirectory() as tmp:
        compare(Path(tmp).resolve())
