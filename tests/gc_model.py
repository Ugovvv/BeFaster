"""Compare the native collector with independent reachability sets in Python."""
from pathlib import Path
import random
import subprocess
import tempfile

rng = random.Random(4221)
source = """
fn exercise(n:i32, edges:i32, factor:i32, step:i32, bias:i32, left:i32, second:i32):
    val all = @::gc(-1)
    for i in 0..n:
        val node = @::gc(i)
        @::link(all, node)
    for i in 0..n:
        val node = @::edge(all, i)
        for j in 0..edges:
            val next = @::edge(all, (i * factor + j * step + bias) % n)
            @::link(node, next)
    val first = @::edge(all, 0)
    val last = @::edge(all, n - 1)
    @::clear_links(all)
    assert(@::collect() == n - left)
    assert(@::live() == left + 1)
    assert(@::value(first) == 0 && @::value(last) == n - 1)
    @::clear_links(first)
    assert(@::collect() == left - second)
    assert(@::live() == second + 1)
    for i in 0..@::edges(last):
        val child = @::edge(last, i)
        assert(@::value(child) == ((n - 1) * factor + i * step + bias) % n)

fn main():
"""


def reachable(adjacency):
    seen = {0, len(adjacency)-1}
    queue = list(seen)
    while queue:
        fresh = adjacency[queue.pop()] - seen
        seen.update(fresh)
        queue.extend(fresh)
    return len(seen)


for _ in range(100):
    n = rng.randint(2, 1100)
    edges, factor, step, bias = (rng.randint(0, k) for k in [6, 40, 37, 100])
    arcs = [{(i*factor + j*step + bias) % n for j in range(edges)} for i in range(n)]
    left = reachable(arcs)
    arcs[0].clear()
    second = reachable(arcs)
    source += f"    exercise({n}, {edges}, {factor}, {step}, {bias}, {left}, {second})\n"
    source += f"    assert(@::collect() == {second+1} && @::gc_bytes() == 0)\n"

with tempfile.TemporaryDirectory() as tmp:
    path = Path(tmp)/"model.bfster"
    path.write_text(source)
    for flags in ([], ["--release"]):
        subprocess.run(["target/release/bfster", "run", path, *flags], check=True, timeout=60)
        print(flags or ["debug"], "100 graphs and 300 collections OK")
