"""Regenerate native units from BeFaster, excluding CLI main and the common runtime."""
import re
import subprocess
import sys
from pathlib import Path

compiler = sys.argv[1] if len(sys.argv)>1 else "target/release/bfster"
for module in ("core", "bfup"):
    src = Path(f"compiler/{module}.bfster")
    c = subprocess.check_output([compiler,"build","--release","--emit-c",src],text=True)
    names = {str(m.start(1)):m[1].decode() for m in re.finditer(rb"(?m)^fn (\w+)\(",src.read_bytes())}
    c = c[re.search(r'(?m)^static \w+ f\d+\(',c).start():c.index("int main(int argc")]
    c = re.sub(r"\bf(\d+)\(",lambda m:"bfcore_"+names[m[1]]+"(",c)
    c = re.sub(r"static \w+ bfcore_main\(void\);.*?\n","",c)
    c = re.split(r"static \w+ bfcore_main\(void\) \{",c)[0]
    if module in ("core","bfup"):
        c = re.sub(r"static int32_t bfcore_(scan|token_info|type_order|declaration|binding|body_step|match_head|cycles|ast_links|ast_build|module_visit|push_slot|scope_step|assemble|layout|postfix|api|linear|ownership|loan|loan_block|overlap|binary_rule|plan|status)\(",r"int32_t bfcore_\1(",c)
    expected = ("scan token_info type_order declaration binding body_step match_head cycles ast_links ast_build module_visit push_slot scope_step assemble layout postfix api linear ownership loan loan_block overlap binary_rule"
                if module == "core" else "plan status")
    for symbol in expected.split():
        if not re.search(rf"(?m)^int32_t bfcore_{symbol}\([^;]*\) \{{",c):
            sys.exit(f"{module}: símbolo ausente {symbol}, confira a cobertura em main")
    path = src.with_suffix(".inc")
    c = f"// Generated from {src} by scripts/bootstrap.py\n"+c
    if "--check" in sys.argv:
        if c != path.read_text():
            sys.exit(f"stale snapshot: {path}")
    else:
        path.write_text(c)
