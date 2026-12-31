"""Test distributed Linux manager, including a temporary HTTPS mirror on loopback."""
from functools import partial
from http.server import HTTPServer, SimpleHTTPRequestHandler
import os
from pathlib import Path
import ssl
import subprocess
import tempfile
import threading

dist = Path("target/dist").resolve()
tool = dist / "bfup-linux-x86_64"


def call(*args, fail=False):
    r = subprocess.run([tool, *args], env=env, capture_output=True, text=True)
    assert (r.returncode != 0) == fail, (args, r.stdout, r.stderr)
    return r.stdout.strip()


with tempfile.TemporaryDirectory() as tmp:
    root = Path(tmp)
    env = dict(os.environ, BFUP_HOME=str(root/"home"), NO_PROXY="localhost", no_proxy="localhost")
    env.pop("BFUP_SOURCE", None)
    call("install", "../bad", fail=True)
    call("install")
    current = call("run", "version").split()[1]
    binary = Path(call("path"))
    call("verify")
    call("run", "check", "tests/library12.bfster")
    if "0.1.4-beta2 " in call("list") and current != "0.1.4-beta2":
        call("install", "0.1.4-beta2")
        assert call("run", "version") == "bfster 0.1.4-beta2"
        call("rollback")
        assert call("run", "version") == "bfster " + current
    if "0.1.4-beta1 " in call("list") and current != "0.1.4-beta1":
        call("install", "0.1.4-beta1")
        assert call("run", "version") == "bfster 0.1.4-beta1"
        call("rollback")
        assert call("run", "version") == "bfster " + current
    if "0.1.3 " in call("list") and current != "0.1.3":
        call("install", "0.1.3")
        assert call("run", "version") == "bfster 0.1.3"
        call("rollback")
        assert call("run", "version") == "bfster " + current
    if "0.1.1 " in call("list"):
        call("fetch", "0.1.1")
        assert call("run", "version") == "bfster " + current
        call("install", "0.1.1")
        assert call("run", "version") == "bfster 0.1.1"
        call("rollback")
        assert call("run", "version") == "bfster " + current
        call("rollback")
        assert call("run","version") == "bfster 0.1.1"
        call("use", current)
    env["BFUP_SOURCE"] = "http://localhost"
    call("install", fail=True)
    fake = root/current/"bfster-linux-x86_64"
    fake.parent.mkdir()
    fake.write_bytes(b"bad")
    env["BFUP_SOURCE"] = tmp
    call("install", fail=True)
    call("verify")
    binary.write_bytes(b"bad")
    call("verify", fail=True)
    call("run", "version", fail=True)
    cert, key = root/"cert.pem", root/"key.pem"
    subprocess.run(["openssl","req","-x509","-newkey","rsa:2048","-nodes","-days","1",
                    "-subj","/CN=localhost","-addext","subjectAltName=DNS:localhost",
                    "-keyout",key,"-out",cert], check=True, stderr=subprocess.DEVNULL)
    context = ssl.SSLContext(ssl.PROTOCOL_TLS_SERVER)
    context.load_cert_chain(cert, key)
    handler = partial(SimpleHTTPRequestHandler, directory=str(dist/"releases"))
    with HTTPServer(("127.0.0.1", 0), handler) as server:
        server.socket = context.wrap_socket(server.socket, server_side=True)
        threading.Thread(target=server.serve_forever, daemon=True).start()
        env.update(BFUP_SOURCE=f"https://localhost:{server.server_port}", CURL_CA_BUNDLE=str(cert))
        call("install")
        assert call("run", "version") == "bfster " + current
        server.shutdown()
    print("bfup OK")
