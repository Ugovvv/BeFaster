"""Package previously tested local Linux artifacts without publishing them."""
from pathlib import Path
import hashlib
import json
import platform
import subprocess
import tarfile
import tempfile
import tomllib
import zipfile

root = Path(__file__).resolve().parent.parent
version = tomllib.loads((root/"Cargo.toml").read_text())["package"]["version"]
name = f"BeFaster-{version}-{platform.system().lower()}-{platform.machine()}"
binary = root/"target/release/bfster"
extension = root/f"editors/vscode/befaster-{version}.vsix"
assert subprocess.check_output([binary, "--version"], text=True).strip() == "bfster "+version
with zipfile.ZipFile(extension) as z:
    assert json.loads(z.read("extension/package.json"))["version"] == version.split("-")[0]
    assert (b"Microsoft.VisualStudio.Code.PreRelease" in z.read("extension.vsixmanifest")) == ("-" in version)
    for icon in ["bfster.svg", "extension.png"]:
        assert z.read("extension/icons/"+icon) == (root/"editors/vscode/icons"/icon).read_bytes()
out = root/"target/dist"
out.mkdir(parents=True, exist_ok=True)
archive = out/(name+".tar.gz")
with tempfile.TemporaryDirectory(dir=out) as temp:
    tmp = Path(temp)/archive.name
    with tarfile.open(tmp, "w:gz") as tar:
        tar.add(binary, arcname=name+"/bin/bfster")
        tar.add(extension, arcname=name+"/editors/vscode/"+extension.name)
        for pattern in ("*.md","LICENSE","Cargo.*","build.rs","releases.json","compiler/*","scripts/*","src/**/*","std/*","examples/*","tests/**/*",
                        "benchmarks/**/*","DECISIONS/*","editors/vscode/README.md","editors/vscode/icons/*"):
            for f in sorted(root.glob(pattern)):
                if f.is_file() and not f.is_symlink() and not {".bfster","__pycache__"}.intersection(f.parts):
                    tar.add(f,arcname=str(Path(name)/f.relative_to(root)))
    with tarfile.open(tmp) as tar:
        tar.extractall(temp, filter="data")
    package = Path(temp)/name
    subprocess.run([package/"bin/bfster","doctor"], check=True, cwd=package)
    subprocess.run([package/"bin/bfster","run","examples/library.bfster","--no-gc"],check=True,cwd=package)
    tmp.replace(archive)
digest = hashlib.sha256(archive.read_bytes()).hexdigest()
(out/(archive.name+".sha256")).write_text(f"{digest}  {archive.name}\n")
print(archive.relative_to(root))
