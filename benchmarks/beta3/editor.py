"""End-to-end JSON-RPC. Alternate two resident servers, one disk edit per pair."""
import hashlib
import json
import math
import os
from pathlib import Path
import random
import subprocess as sp
import sys
import tempfile
import time


def exchange(server, method, params, request=None):
    msg = dict(jsonrpc="2.0", method=method, params=params)
    if request is not None:
        msg["id"] = request
    data = json.dumps(msg).encode()
    start = time.perf_counter_ns()
    server.stdin.write(f"Content-Length: {len(data)}\r\n\r\n".encode() + data)
    server.stdin.flush()
    head = server.stdout.readline()
    if not head.startswith(b"Content-Length: ") or server.stdout.readline() != b"\r\n":
        raise RuntimeError(head)
    reply = json.loads(server.stdout.read(int(head.split()[1])))
    ns = time.perf_counter_ns() - start
    if request is not None:
        if reply.get("id") != request or "result" not in reply:
            raise RuntimeError(reply)
    elif (reply["method"] != "textDocument/publishDiagnostics" or
          reply["params"]["diagnostics"] or reply["params"]["version"] != 1):
        raise RuntimeError(reply)
    return ns


cpu = sorted(os.sched_getaffinity(0))
if len(cpu) != 1:
    sys.exit("use taskset -c N")
rng = random.Random(143)
binaries = [Path(f).resolve() for f in sys.argv[1:]]
runs = {bf.name: [] for bf in binaries}
if len(runs) != 2:
    sys.exit("pass two binaries with different names")
servers = {}
report = {"cpu": cpu, "seed": 143, "n": 41, "warmup": 5, "functions": 600,
          "sha256": {b.name: hashlib.sha256(b.read_bytes()).hexdigest() for b in binaries}}
with tempfile.TemporaryDirectory() as tmp:
    root = Path(tmp)
    path = root / "mathx.bfster"
    rest = "".join(f"fn f{i}(x:i32):i32{{ret x+{i}}}\n" for i in range(1, 600))
    path.write_text("fn f0(x:i32):i32{ret x+100}\n" + rest)
    try:
        for bf in binaries:
            server = sp.Popen([bf, "lsp"], stdin=sp.PIPE, stdout=sp.PIPE)
            servers[bf.name] = server
            exchange(server, "initialize", {"capabilities": {}}, 1)
            exchange(server, "textDocument/didOpen", {"textDocument": {
                "uri": (root / "app.bfster").as_uri(), "version": 1, "languageId": "befaster",
                "text": "use local::mathx\nfn main(){@::out(mathx::f0(1))}"}})
        for n in range(46):
            path.write_text(f"fn f0(x:i32):i32{{ret x+{101+n}}}\n" + rest)
            order = list(servers)
            rng.shuffle(order)
            for name in order:
                ns = exchange(servers[name], "workspace/didChangeWatchedFiles",
                              {"changes": [{"type": 2, "uri": path.as_uri()}]})
                if n >= 5:
                    runs[name].append(ns)
        for server in servers.values():
            exchange(server, "shutdown", {}, 2)
            server.stdin.close()
            if server.wait(timeout=5):
                raise RuntimeError("server failed")
    finally:
        for server in servers.values():
            if server.poll() is None:
                server.kill()
                server.wait()
report["raw_ns"] = runs
report["p50_p95_ns"] = {name: [sorted(ns)[math.ceil(len(ns)*p)-1] for p in (.5,.95)]
                        for name, ns in runs.items()}
print(json.dumps(report, indent=2))
