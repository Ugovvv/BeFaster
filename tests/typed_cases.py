"""Generate typed expression trees, mutate one argument type, shrink by failure identity."""
from collections import Counter
from pathlib import Path
import platform
import argparse
import json
import random
import subprocess as sp
import tempfile

ROOT = Path(__file__).resolve().parents[1]
SEED = 1432026


def gen(rng, depth):
    if not depth or rng.randrange(5) == 0:
        return rng.choice([-7, -1, 0, 1, 3, 7, 41, 46341, 2147483647])
    return rng.choice("+-*/%"), gen(rng, depth-1), gen(rng, depth-1)


def render(tree):
    if isinstance(tree, int):
        return str(tree)
    op, a, b = tree
    return f"({render(a)} {op} {render(b)})"


def value(tree, bits):
    if isinstance(tree, int):
        return tree
    op, lhs, rhs = tree
    a, b = value(lhs, bits), value(rhs, bits)
    low = -(1 << (bits-1))
    if op in "/%":
        if b == 0:
            raise ArithmeticError("divisão por zero")
        if a == low and b == -1:
            raise ArithmeticError("overflow")
        quotient = (abs(a) // abs(b)) * (-1 if (a < 0) != (b < 0) else 1)
        result = quotient if op == "/" else a - quotient * b
    else:
        result = {"+": a+b, "-": a-b, "*": a*b}[op]
    if not low <= result < -low:
        raise ArithmeticError("overflow")
    return result


def smaller(tree):
    if isinstance(tree, int):
        if tree not in (0, 1):
            yield 0
            yield 1
        return
    op, left, right = tree
    yield left
    yield right
    for child in smaller(left):
        yield op, child, right
    for child in smaller(right):
        yield op, left, child


def shrink(tree, failure, identity, budget=48):
    # Reject a smaller witness of another issue, even in the same engine.
    while budget:
        for candidate in smaller(tree):
            budget -= 1
            if failure(candidate) == identity:
                tree = candidate
                break
            if not budget:
                return tree
        else:
            break
    return tree


def program(tree, bits, invalid):
    # Both versions retain the same expression and operator context.
    ty = "i" + str(bits)
    arg = "false" if invalid else "x"
    return (f"fn passval<T>(v:T):T{{ret v}}\nfn main(){{val x:{ty}={render(tree)};"
            f"@::out(passval<{ty}>({arg}))}}\n")


def inspect(bf, cwd, tree, bits, invalid):
    path = cwd / "input.bfster"
    path.write_text(program(tree, bits, invalid))
    logs = {}

    def invoke(mode, args):
        p = sp.run([bf, *args, path], cwd=cwd, capture_output=True, timeout=12)
        logs[mode] = [p.returncode, p.stdout.decode(), p.stderr.decode()]
        return logs[mode]

    if invalid:
        code, out, _ = invoke("check", ["check", "--json"])
        if code != 1:
            return ("check", "accepted" if code == 0 else "crash"), logs
        result = json.loads(out)["result"]
        if result["phase"] != "typing" or "bool" not in result["message"]:
            return ("check", "wrong-diagnostic"), logs
        return None, logs
    try:
        expected = [0, f"{value(tree, bits)}\n", ""]
    except ArithmeticError as exc:
        expected = [101, "", f"BeFaster: linha 2: {exc}\n"]
    code, out, _ = invoke("fold", ["validate", "--range", "0", "0"])
    if code or json.loads(out)["status"] != "equivalent_on_range":
        return ("fold", code), logs
    modes = [("mir", ["interpret"]), ("debug", ["run"]), ("release", ["run", "--release"])]
    if platform.system() == "Linux" and platform.machine() == "x86_64":
        modes += [("x64", ["run", "--x64"]), ("x64-release", ["run", "--x64", "--release"])]
    for mode, args in modes:
        actual = invoke(mode, args)
        if actual != expected:
            logs["expected"] = expected
            return (mode, expected[0], actual[0], expected[2], actual[2]), logs
    return None, logs


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("compiler", type=Path)
    parser.add_argument("--pairs", type=int, default=64)
    args = parser.parse_args()
    bf = args.compiler.resolve()
    rng = random.Random(SEED)
    counts = Counter()
    # Negative control. The left subtree is smaller but has a different fault.
    bug = lambda t: "target" if "41" in render(t) else "other"
    reduced = shrink(("+", 3, ("-", 41, 7)), bug, "target")
    if reduced != 41:
        raise AssertionError(reduced)
    with tempfile.TemporaryDirectory() as tmp:
        cwd = Path(tmp)
        seen = set()
        while len(seen) < args.pairs:
            bits = (32, 64)[len(seen) % 2]
            tree = gen(rng, 3)
            if (tree, bits) in seen:
                continue
            seen.add((tree, bits))
            for invalid in (False, True):
                identity, logs = inspect(bf, cwd, tree, bits, invalid)
                if identity is not None:
                    def replay(candidate):
                        return inspect(bf, cwd, candidate, bits, invalid)[0]
                    reduced = shrink(tree, replay, identity)
                    fault, reduced_logs = inspect(bf, cwd, reduced, bits, invalid)
                    case = ROOT / "target"
                    case.mkdir(exist_ok=True)
                    folder = Path(tempfile.mkdtemp(dir=case, prefix="typed-failure-"))
                    (folder / "original.bfster").write_text(program(tree, bits, invalid))
                    (folder / "reduced.bfster").write_text(program(reduced, bits, invalid))
                    for cmd, dest in [(["mir-exec"], "mir.txt"), (["build", "--release", "--emit-c"], "release.c")]:
                        result = sp.run([bf, *cmd, cwd / "input.bfster"], cwd=cwd, capture_output=True, timeout=12)
                        (folder / dest).write_bytes(result.stdout or result.stderr)
                    (folder / "report.json").write_text(json.dumps(dict(seed=SEED, index=len(seen),
                        identity=identity, replay=fault, original=logs, reduced=reduced_logs), indent=2))
                    raise RuntimeError((folder, identity))
                counts["rejected" if invalid else "trap" if logs["mir"][0] else "returned"] += 1
    print(json.dumps(dict(seed=SEED, pairs=len(seen), outcomes=counts)))


if __name__ == "__main__":
    main()
