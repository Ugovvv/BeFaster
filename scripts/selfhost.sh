#!/usr/bin/env bash
# Run in the repository root. Only trusted sources belong in the seed dialect.
set -euo pipefail
stage0="${1:-target/release/bfster}"
tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT
if [[ "$stage0" == "--from-c" ]]; then
    "${CC:-cc}" -O2 -std=gnu11 -ftrapv compiler/seed.c -o "$tmp/seed0"
else
    "$stage0" build compiler/seed.bfster --release -o "$tmp/seed0"
fi
source_path=$(realpath compiler/seed.bfster)
headers=$(realpath compiler)
cd "$tmp"
for i in 1 2 3; do
    "./seed$((i-1))" "$source_path" > "$i.c"
    if (( i > 1 )); then cmp 1.c "$i.c"; fi
    "${CC:-cc}" -O2 -std=gnu11 -ftrapv -I"$headers" "$i.c" -o "seed$i"
done
if [[ "${REFRESH_SEED:-0}" == 1 ]]; then cp 1.c "$headers/seed.c"; fi
cmp 1.c "$headers/seed.c"
for unit in core bfup; do
    ./seed3 "$headers/$unit.bfster" layout >"$unit.explicit"
    ./seed3 "$unit.explicit" library >"$unit.seed.inc"
    if [[ "${REFRESH_SEED:-0}" == 1 ]]; then cp "$unit.seed.inc" "$headers/$unit.seed.inc"; fi
    cmp "$unit.seed.inc" "$headers/$unit.seed.inc"
    ./seed3 "$headers/$unit.bfster" program >"$unit.test.bfster"
    ./seed3 "$unit.test.bfster" >"$unit.c"
    "${CC:-cc}" -O2 -std=gnu11 -ftrapv -I"$headers" "$unit.c" -o "$unit"
    "./$unit"
done
for unit in grammar policy; do
    ./seed3 "$headers/$unit.bfster" > "$unit.c"
    "${CC:-cc}" -O2 -std=gnu11 -ftrapv -I"$headers" "$unit.c" -o "$unit"
done
./grammar >generated.rs
./policy
./seed3 "$headers/policy.bfster" policy >policy.inc
if [[ "${REFRESH_SEED:-0}" == 1 ]]; then
    cp generated.rs "$headers/generated.rs"
    cp policy.inc "$headers/policy.inc"
fi
cmp generated.rs "$headers/generated.rs"
cmp policy.inc "$headers/policy.inc"
cat >sample.bfster <<'BF'
fn twice(n: i32): i32 { ret n * 2; }
fn main(): i32 {
    if (twice(21) == 42) { @::write("ok"); ret 0; }
    ret 1;
}
BF
./seed3 sample.bfster > sample.c
"${CC:-cc}" -O2 -std=gnu11 -ftrapv -I"$headers" sample.c -o sample
test "$(./sample)" = ok
echo "seed: C idêntico nos estágios 1, 2 e 3. Programa independente OK."
