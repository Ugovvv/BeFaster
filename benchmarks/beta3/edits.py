"""Two LSP sessions. Compare every diagnostic, including UTF-16 ranges and versions."""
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


def send(server, method, params, request=None):
    msg = dict(jsonrpc="2.0", method=method, params=params)
    if request is not None:
        msg["id"] = request
    data = json.dumps(msg, ensure_ascii=False, separators=(",", ":")).encode()
    packet = f"Content-Length: {len(data)}\r\n\r\n".encode() + data
    start = time.perf_counter_ns()
    server.stdin.write(packet)
    server.stdin.flush()
    header = server.stdout.readline()
    if not header.startswith(b"Content-Length: ") or server.stdout.readline() != b"\r\n":
        raise RuntimeError(header)
    response = json.loads(server.stdout.read(int(header.split()[1])))
    elapsed = time.perf_counter_ns() - start
    if request is not None and response.get("id") != request:
        raise RuntimeError(response)
    return response, elapsed, len(packet)


bf = Path(sys.argv[1]).resolve()
rng = random.Random(14307)
before = "".join(f"fn f{i}(x:i32):i32{{ret x+{i}}}\n" for i in range(599))
prefix = 'fn main(){@::out("🌱",'
column = len(prefix.encode("utf-16-le")) // 2
point = lambda n: {"line": 599, "character": column + n}
report = {"sha256": hashlib.sha256(bf.read_bytes()).hexdigest(),
          "cpu": sorted(os.sched_getaffinity(0)), "functions": 600,
          "ns": {"full": [], "range": []}, "bytes": {"full": [], "range": []}}
servers = {}
with tempfile.TemporaryDirectory() as tmp:
    uri = (Path(tmp) / "app.bfster").as_uri()
    try:
        previous = "f1(1)"
        for mode in report["ns"]:
            server = sp.Popen([bf, "lsp"], stdin=sp.PIPE, stdout=sp.PIPE)
            servers[mode] = server
            init = send(server, "initialize", {"capabilities": {}}, 1)[0]
            if init["result"]["capabilities"]["textDocumentSync"] != 2:
                raise RuntimeError(init)
            opened = send(server, "textDocument/didOpen", {"textDocument": {
                "uri": uri, "version": 1, "languageId": "befaster",
                "text": before + prefix + previous + ")}"}})[0]
            if opened["params"]["diagnostics"]:
                raise RuntimeError(opened)
        for i in range(106):
            replacement = f"f{i % 599}({i})" if i % 2 == 0 else f"missing{i}()"
            replies = {}
            order = list(servers)
            rng.shuffle(order)
            for mode in order:
                edit = ({"text": before + prefix + replacement + ")}"} if mode == "full" else
                        {"text": replacement, "range": {"start": point(0), "end": point(len(previous))}})
                reply, ns, size = send(servers[mode], "textDocument/didChange",
                                       {"textDocument": {"uri": uri, "version": i+2},
                                        "contentChanges": [edit]})
                params = reply["params"]
                if (reply["method"] != "textDocument/publishDiagnostics" or params["uri"] != uri or
                        params["version"] != i+2 or bool(params["diagnostics"]) != bool(i % 2)):
                    raise RuntimeError(reply)
                replies[mode] = reply
                if i >= 5:
                    report["ns"][mode].append(ns)
                    report["bytes"][mode].append(size)
            if replies["range"] != replies["full"]:
                raise RuntimeError(replies)
            previous = replacement
        for server in servers.values():
            send(server, "shutdown", {}, 2)
            server.stdin.close()
            if server.wait(timeout=5):
                raise RuntimeError("server failed")
    finally:
        for server in servers.values():
            if server.poll() is None:
                server.kill()
                server.wait()
report["p50_p95_ns"] = {k: [sorted(v)[math.ceil(len(v)*p)-1] for p in (.50, .95)]
                        for k, v in report["ns"].items()}
report["total_bytes"] = {k: sum(sizes) for k, sizes in report["bytes"].items()}
print(json.dumps(report, indent=1))
