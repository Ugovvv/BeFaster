"""Build both x86-64 bundles from Linux. The optional argument is the stable Linux binary."""
from pathlib import Path
import hashlib
import json
import shutil
import subprocess
import sys
import zipfile
import tomllib

dist = Path("target/dist")
platforms = {"linux-x86_64": (Path("target/release"), "", []),
             "windows-x86_64": (Path("target/x86_64-pc-windows-gnu/release"), ".exe",
                                ["--target", "x86_64-pc-windows-gnu"])}
catalog = {}
# Reuse only local, hash-pinned releases. Never silently replace an
# older executable with the current build under its historical version.
previous = Path("releases.json")
if previous.is_file():
    pinned = json.loads(previous.read_text())
    current = tomllib.loads(Path("Cargo.toml").read_text())["package"]["version"]
    for prior in sorted(pinned):
        if prior == current:
            continue
        if not prior or not all(c.isascii() and (c.isalnum() or c in ".-") for c in prior) or prior in (".", ".."):
            sys.exit(f"versão inválida no catálogo: {prior}")
        for platform, (_, ext, _) in platforms.items():
            name = f"bfster-{platform}{ext}"
            binary = dist / "releases" / prior / name
            expected = pinned.get(prior, {}).get(name)
            if expected and binary.is_file():
                if hashlib.sha256(binary.read_bytes()).hexdigest() != expected:
                    sys.exit(f"versão anterior alterada: {binary}")
                catalog.setdefault(prior, {})[name] = expected


def digest(path):
    return hashlib.sha256(path.read_bytes()).hexdigest()


def add(version, platform, ext, binary):
    dest = dist / "releases" / version / f"bfster-{platform}{ext}"
    dest.parent.mkdir(parents=True, exist_ok=True)
    shutil.copy2(binary, dest)
    catalog.setdefault(version, {})[dest.name] = digest(dest)


def build(name, flags):
    subprocess.run(["cargo", "build", "--locked", "--release", "--bin", name, *flags], check=True)


if len(sys.argv) == 2:
    if subprocess.check_output([sys.argv[1], "version"]).strip() != b"bfster 0.1.1":
        sys.exit("esperado bfster 0.1.1")
    add("0.1.1", "linux-x86_64", "", sys.argv[1])

for platform, (folder, ext, flags) in platforms.items():
    build("bfster", flags)
    if not ext:
        version = subprocess.check_output([folder / "bfster", "version"], text=True).split()[1]
    add(version, platform, ext, folder / ("bfster" + ext))

manifest = Path("releases.json")
serialized = json.dumps(catalog, indent=2, sort_keys=True) + "\n"
if not manifest.exists() or manifest.read_text() != serialized:
    manifest.write_text(serialized)
for platform, (folder, ext, flags) in platforms.items():
    build("bfup", flags)
    tool = dist / f"bfup-{platform}{ext}"
    shutil.copy2(folder / ("bfup" + ext), tool)
    bundle = dist / f"BeFaster-{version}-{platform}.zip"
    pending = bundle.with_suffix(".zip.tmp")
    with zipfile.ZipFile(pending, "w", zipfile.ZIP_DEFLATED) as z:
        z.write(tool, "bfup" + ext)
        for v, files in catalog.items():
            filename = f"bfster-{platform}{ext}"
            if filename in files:
                relative = Path("releases") / v / filename
                z.write(dist / relative, relative)
        editor = Path("editors/vscode") / f"befaster-{version}.vsix"
        if editor.is_file():
            z.write(editor,editor.name)
        for name in ["BETA14_3_CLOSE.md", "BETA14_3_REVIEW.md", "BETA14_3.md", "BETA14_3_NEXT.md",
                     "BETA14_3_EVOLUTION.md", "BETA14_3_ROBUSTNESS.md", "SECURITY.md",
                     "scripts/seed_direct.py", "benchmarks/beta3/relocate.py", "benchmarks/beta3/round4.py",
                     *sorted(Path("benchmarks/beta3/close").glob("*.json")), "INSTALL.md", "CHANGELOG.md", "VALIDATION13.md", "LICENSE", "LANGUAGE_SPEC.md", "releases.json",
                     *Path("std").glob("*.*"), "MEMORY_MODEL.md", "TYPE_SYSTEM.md", "tests/stdlib.bfster", *Path("examples").glob("*.bfster"),
                     Path("tests/library12.bfster"),Path("tests/records.bfster"),Path("tests/graph.bfster"),
                     Path("tests/reduce.bfster"), *Path("compiler").glob("*.bfster"),
                     "benchmarks/research/audit.py","benchmarks/research/summary.json","BETA14_2.md","RESEARCH.md","tests/recovery14.bfster","tests/trim14.bfster",
                     "tests/text_model.py","tests/io_faults.c","tests/gc_retention.c","benchmarks/beta14_gc/README.md",
                     "benchmarks/beta14_gc/results.json","benchmarks/beta14_gc/burst.bfster","benchmarks/beta14_gc/run.py",
                     "BETA14.md","ROADMAP.md","tests/regions.bfster","tests/regions.rs","tests/headers.rs","tests/type_graph.rs",
                     *Path("benchmarks/beta14").glob("*.*"), "RELEASE13.md","src/words.h","tests/cancel.bfster","tests/results13.bfster","tests/kernels.bfster",
                     "scripts/races.sh","scripts/platform13.sh","scripts/provenance.py","src/tasks.h",
                     "tests/runtime_faults.c","tests/properties.rs","tests/native/stable.rs","tests/differential.py", *Path("benchmarks/stable13").glob("*.*"),
                     "benchmarks/architecture/primes.cpp","benchmarks/architecture/primes.rs", *Path("benchmarks/architecture").glob("*.bfster"),
                     "BETA13.md", "tests/patterns.bfster", "tests/recover.bfster", "tests/native/beta13.rs", "tests/matrix13.py", "src/matrix.h", "tests/tasks.bfster",
                     "compiler/host.rs", "scripts/selfhost.sh", "compiler/seed.c", "compiler/seed.h",
                     "compiler/core.seed.inc", "compiler/bfup.seed.inc", "compiler/generated.rs", "compiler/policy.inc", "src/runtime.h", "src/text.h",
                     *Path("benchmarks/beta13").glob("*.*"),
                     *[Path("benchmarks/architecture") / p for p in ("work.c", "work.rs","matrix.f90","work.ts","Work.java")],
                     "MATURITY.md", "ARCHITECTURE.md", "benchmarks/architecture/README.md",
                     *Path("benchmarks/architecture").glob("*.json")]:
            z.write(name)
    pending.replace(bundle)
    for path in [bundle, tool]:
        Path(str(path)+".sha256").write_text(f"{digest(path)}  {path.name}\n")
    print(bundle)
