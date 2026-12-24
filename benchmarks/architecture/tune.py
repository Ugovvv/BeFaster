"""Emit the same wheel of 30 in three languages. Retain historical programs."""
from pathlib import Path

root = Path(__file__).resolve().parent
for case in ("primes","square","parallel_primes","parallel_square"):
    limit = "d * d <= n" if "square" in case else "d <= n / d"
    # The largest input is 999999. Check small factors before testing the
    # eight possible coprime residues beginning at 7, up through d+24.
    mod = " || ".join(f"n % (d + {offset}) == 0" for offset in [0,4,6,10,12,16,22,24])
    for suffix in ("bfster","cpp","rs"):
        name=case+"."+suffix
        src=(root.parent/name).read_text()
        a,b=src.index("{"),src.index("\n}")
        body = ["if n < 2 { ret false }"]
        body += [f"if n % {p} == 0 {{ ret n == {p} }}" for p in [2,3,5]]
        # Stop early for small primes so the widened wheel cannot divide n by itself.
        body += ["if n < 49 { ret true }","mut d = 7",f"while {limit} {{",
                 "    if "+mod+" { ret false }","    d += 30","}","ret true"]
        if suffix!="bfster":
            body=[s.replace("ret ","return ").replace(" }","; }") for s in body]
            body[5]=("int d = 7;" if suffix=="cpp" else "let mut d = 7;")
            body[8]+=";"
            body[-1]+=";"
            if suffix=="cpp":
                body=[s.replace("if ","if (").replace("while ","while (").replace(" {",") {")
                      if "if " in s or "while " in s else s for s in body]
        (root/name).write_text(src[:a+1]+"\n    "+"\n    ".join(body)+src[b:])
