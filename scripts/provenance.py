"""Create an offline manifest, sign it, verify it and reject a modified copy.
BF_SIGNING_KEY can point to an existing Ed25519 PEM. Without it this is a local
test signature. Its temporary private key is deleted when the script exits.
"""
import hashlib
import json
import os
from pathlib import Path
import subprocess
import tempfile
import tomllib

def run(*args):
    return subprocess.run(args, check=True, capture_output=True).stdout.decode().strip()

def digest(path):
    return hashlib.sha256(path.read_bytes()).hexdigest()

dist = Path("target/dist")
version = run("target/release/bfster","version").split()[1]
base = dist/f"BeFaster-{version}"
manifest, public, signature = (Path(str(base)+suffix) for suffix in (".json",".pub",".sig"))
supplied = os.environ.get("BF_SIGNING_KEY")
files = [dist/f"BeFaster-{version}-{p}-x86_64.zip" for p in ("linux","windows")]
files += [dist/"bfup-linux-x86_64",dist/"bfup-windows-x86_64.exe"]
inputs = [Path(n) for n in ("build.rs","Cargo.toml","Cargo.lock","releases.json")]
for p in ("src","compiler","std","scripts","editors/vscode"):
    inputs.extend(f for f in Path(p).rglob("*") if f.is_file() and
                  not set(f.parts).intersection(("node_modules","out","__pycache__")) and
                  f.suffix not in (".vsix",".pyc"))
with tempfile.TemporaryDirectory() as tmp:
    key = Path(supplied) if supplied else Path(tmp)/"local.pem"
    if not supplied:
        run("openssl","genpkey","-algorithm","ED25519","-out",key)
    run("openssl","pkey","-in",key,"-pubout","-out",public)
    data = dict(version=version,mode="external" if supplied else "local-test",
                pub_sha256=digest(public),artifacts={p.name:digest(p) for p in files},
                sources={str(p):digest(p) for p in sorted(inputs)},
                packages=tomllib.loads(Path("Cargo.lock").read_text())["package"],
                tools=[run(t,"--version").splitlines()[0] for t in
                       ("rustc","cargo","cc","x86_64-w64-mingw32-gcc","openssl")])
    manifest.write_text(json.dumps(data,sort_keys=True,indent=2)+"\n")
    run("openssl","pkeyutl","-sign","-rawin","-inkey",key,"-in",manifest,"-out",signature)
    verify=["openssl","pkeyutl","-verify","-rawin","-pubin","-inkey",public,"-sigfile",signature,"-in"]
    run(*verify,manifest)
    bad=Path(tmp)/"changed.json"
    bad.write_bytes(manifest.read_bytes()+b"\n")
    if not subprocess.run([*verify,bad],capture_output=True).returncode:
        raise RuntimeError("manifesto adulterado aceito")
    print(manifest,data["mode"],data["pub_sha256"],"OK")
