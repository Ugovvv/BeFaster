"""Offline consistency checks for both packages, including the version catalog."""
import hashlib
import json
from pathlib import Path
import subprocess
import zipfile

dist = Path("target/dist")
version = subprocess.check_output(["target/release/bfster","version"],text=True).split()[1]
catalog = json.loads(Path("releases.json").read_text())
for platform,ext in (("linux",""),("windows",".exe")):
    target = platform + "-x86_64"
    archive = dist / f"BeFaster-{version}-{target}.zip"
    tool = dist / f"bfup-{target}{ext}"
    for file in (archive,tool):
        expected = Path(str(file)+".sha256").read_text().split()[0]
        assert hashlib.sha256(file.read_bytes()).hexdigest()==expected, file
    with zipfile.ZipFile(archive) as bundle:
        names=bundle.namelist()
        assert bundle.testzip() is None and len(set(names))==len(names)
        assert json.loads(bundle.read("releases.json"))==catalog
        for name in names:
            if name.startswith("releases/") or name in ("bfup","bfup.exe") or name.endswith(".vsix"):
                continue
            assert bundle.read(name)==Path(name).read_bytes(),name
        assert bundle.read("bfup"+ext)==tool.read_bytes()
        for name in ["BETA14_3_CLOSE.md","BETA14_3_REVIEW.md","scripts/seed_direct.py","benchmarks/research/audit.py","benchmarks/research/summary.json","BETA14_2.md","RESEARCH.md","tests/recovery14.bfster","tests/trim14.bfster",
                     "tests/text_model.py","tests/io_faults.c","tests/gc_retention.c","benchmarks/beta14_gc/README.md",
                     "benchmarks/beta14_gc/results.json","benchmarks/beta14_gc/burst.bfster","benchmarks/beta14_gc/run.py",
                     "BETA14.md","ROADMAP.md","tests/regions.bfster","compiler/seed.c","compiler/seed.bfster","BETA13.md","CHANGELOG.md",
                     "RELEASE13.md","src/words.h","tests/cancel.bfster","VALIDATION13.md","tests/recover.bfster","benchmarks/beta13/README.md",
                     "LANGUAGE_SPEC.md"]:
            assert bundle.read(name)==Path(name).read_bytes(),name
        vsix=Path("editors/vscode")/f"befaster-{version}.vsix"
        if vsix.exists():
            assert bundle.read(vsix.name)==vsix.read_bytes()
        for release,files in catalog.items():
            exe=f"bfster-{target}{ext}"
            if exe in files:
                binary=bundle.read(f"releases/{release}/{exe}")
                assert hashlib.sha256(binary).hexdigest()==files[exe]
        print(archive,len(names),"files OK")
