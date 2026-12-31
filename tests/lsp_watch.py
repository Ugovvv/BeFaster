"""Exercise watched transitive dependencies over JSON-RPC using an actual server."""
import json
from pathlib import Path
import subprocess as sp
import sys
import tempfile


def check(server, root):
    def message(method, params, request=None):
        msg = dict(jsonrpc="2.0", method=method, params=params)
        if request is not None:
            msg["id"] = request
        data = json.dumps(msg).encode()
        server.stdin.write(f"Content-Length: {len(data)}\r\n\r\n".encode() + data)
        server.stdin.flush()
        line = server.stdout.readline()
        if not line.startswith(b"Content-Length: ") or server.stdout.readline() != b"\r\n":
            raise RuntimeError(line)
        response = json.loads(server.stdout.read(int(line.split()[1])))
        if request is not None:
            if response.get("id") != request:
                raise RuntimeError(response)
            return response["result"]
        if response["method"] != "textDocument/publishDiagnostics":
            raise RuntimeError(response)
        diag = response["params"]
        if (diag["uri"], diag["version"]) != (uri, version):
            raise RuntimeError(response)
        return diag["diagnostics"]

    root = root.resolve()
    mid = root / "middle.bfster"
    leaf = root / "leaf.bfster"
    mid.write_text("use local::leaf\nfn get():i32{ret leaf::n()}")
    leaf.write_text("fn n():i32{ret 2}")
    uri = (root / "main.bfster").as_uri()
    source = "use local::middle\nfn main(){@::out(middle::get())}"
    version = 1
    init = message("initialize", {"capabilities": {}}, 1)
    if init["capabilities"]["textDocumentSync"] != 2:
        raise RuntimeError(init)
    opened = message("textDocument/didOpen", {"textDocument": {
        "uri": uri, "version": 1, "languageId": "befaster", "text": source}})
    if opened:
        raise RuntimeError(opened)
    for path, text, failure in [
        (leaf, "fn n():i64{ret 2}", True),
        (leaf, "fn n():i32{ret 4}", False),
        (mid, "use local::leaf\n// moved\nfn get():i32{ret leaf::n()}", False),
    ]:
        path.write_text(text)
        diagnostics = message("workspace/didChangeWatchedFiles",
                              {"changes": [{"type": 2, "uri": path.as_uri()}]})
        if bool(diagnostics) != failure:
            raise RuntimeError(diagnostics)
    definition = message("textDocument/definition", {"textDocument": {"uri": uri},
                         "position": {"line": 1, "character": 26}}, 2)
    if definition[0]["uri"] != mid.as_uri() or definition[0]["range"]["start"]["line"] != 2:
        raise RuntimeError(definition)
    def change(edits, failure):
        nonlocal version
        version += 1
        diagnostics = message("textDocument/didChange", {
            "textDocument": {"uri": uri, "version": version}, "contentChanges": edits})
        if bool(diagnostics) != failure:
            raise RuntimeError((edits, diagnostics))

    def replace(line, left, right, text):
        return {"range": {"start": {"line": line, "character": left},
                          "end": {"line": line, "character": right}}, "text": text}

    # The second edit uses the longer line produced by the first edit.
    prefix = 'fn main(){@::out("🌱",'
    col = len(prefix.encode("utf-16-le")) // 2
    change([{"text": prefix + "1)}"}], False)
    change([replace(0, col, col+1, "1234"), replace(0, col+4, col+4, "+bad")], True)
    change([replace(0, col+5, col+8, "2")], False)
    change([{"text": "fn broken("}, {"text": source}], False)
    leaf.write_text("fn n():bool{ret true}")
    if not message("workspace/didChangeWatchedFiles",
                   {"changes": [{"type": 2, "uri": leaf.as_uri()}]}):
        raise RuntimeError("transitive dependency lost after range edits")
    message("shutdown", {}, 3)
    server.stdin.close()
    if server.wait(timeout=5):
        raise RuntimeError("LSP shutdown failed")


if __name__ == "__main__":
    bf = Path(sys.argv[1] if len(sys.argv) > 1 else "target/release/bfster").resolve()
    with tempfile.TemporaryDirectory(prefix="bf módulos ") as tmp:
        with sp.Popen([bf, "lsp"], stdin=sp.PIPE, stdout=sp.PIPE) as server:
            try:
                check(server, Path(tmp))
            finally:
                if server.poll() is None:
                    server.kill()
    print("LSP: transitive diagnostics and definition OK")
