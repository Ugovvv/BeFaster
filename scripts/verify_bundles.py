"""Offline consistency checks for both packages, including the version catalog."""
import argparse
import hashlib
import tomllib
import json
from pathlib import Path
import subprocess
import zipfile

dist = Path("target/dist")
parser = argparse.ArgumentParser(description=__doc__)
parser.add_argument("--revision", help="compare the ZIPs with a specific local git revision")
args = parser.parse_args()
if not __debug__:
    raise SystemExit("run without Python -O to enable all checks")
if args.revision:
    commit = subprocess.check_output(["git", "rev-parse", "--verify", "--end-of-options",
                                      args.revision + "^{commit}"], text=True).strip()

def source(name):
    if args.revision:
        return subprocess.check_output(["git", "show", f"{commit}:{name}"])
    return Path(name).read_bytes()

version = tomllib.loads(source("Cargo.toml").decode())["package"]["version"]
catalog = json.loads(source("releases.json"))
manifest = json.loads((dist / f"BeFaster-{version}.json").read_bytes()) if args.revision else None
for platform,ext in (("linux",""),("windows",".exe")):
    target = platform + "-x86_64"
    archive = dist / f"BeFaster-{version}-{target}.zip"
    tool = dist / f"bfup-{target}{ext}"
    for file in (archive,tool):
        if manifest and file == tool:
            continue  # The standalone manager may now belong to a newer release.
        expected = Path(str(file)+".sha256").read_text().split()[0]
        if manifest:
            assert expected == manifest["artifacts"][file.name]
        assert hashlib.sha256(file.read_bytes()).hexdigest()==expected, file
    with zipfile.ZipFile(archive) as bundle:
        names=bundle.namelist()
        assert bundle.testzip() is None and len(set(names))==len(names)
        assert json.loads(bundle.read("releases.json"))==catalog
        for name in names:
            if name.startswith("releases/") or name in ("bfup","bfup.exe") or name.endswith(".vsix"):
                continue
            assert bundle.read(name)==source(name),name
        manager = bundle.read("bfup"+ext)
        if manifest:
            assert hashlib.sha256(manager).hexdigest() == manifest["artifacts"][tool.name]
        else:
            assert manager == tool.read_bytes()
        for name in ["BETA14_3_CLOSE.md","BETA14_3_REVIEW.md","scripts/seed_direct.py","benchmarks/research/audit.py","benchmarks/research/summary.json","BETA14_2.md","RESEARCH.md","tests/recovery14.bfster","tests/trim14.bfster",
                     "tests/text_model.py","tests/io_faults.c","tests/gc_retention.c","benchmarks/beta14_gc/README.md",
                     "benchmarks/beta14_gc/results.json","benchmarks/beta14_gc/burst.bfster","benchmarks/beta14_gc/run.py",
                     "BETA14.md","ROADMAP.md","tests/regions.bfster","compiler/seed.c","compiler/seed.bfster","BETA13.md","CHANGELOG.md",
                     "RELEASE13.md","src/words.h","tests/cancel.bfster","VALIDATION13.md","tests/recover.bfster","benchmarks/beta13/README.md",
                     "LANGUAGE_SPEC.md"]:
            assert bundle.read(name)==source(name),name
        vsix=Path("editors/vscode")/f"befaster-{version}.vsix"
        if vsix.exists():
            assert bundle.read(vsix.name)==vsix.read_bytes()
        for release,files in catalog.items():
            exe=f"bfster-{target}{ext}"
            if exe in files:
                binary=bundle.read(f"releases/{release}/{exe}")
                assert hashlib.sha256(binary).hexdigest()==files[exe]
        print(archive,len(names),"files OK")
