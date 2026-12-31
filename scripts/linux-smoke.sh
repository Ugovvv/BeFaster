#!/usr/bin/env bash
# Verify the extracted archive with a clean version directory and no mirror.
set -euo pipefail
tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT
version=$(target/release/bfster version | cut -d' ' -f2)
zip="BeFaster-$version-linux-x86_64.zip"
(cd target/dist && sha256sum --check "$zip.sha256")
unzip -q "target/dist/$zip" -d "$tmp/área de teste"
cd "$tmp/área de teste"
export BFUP_HOME="$tmp/versions"
unset BFUP_SOURCE
chmod +x bfup
./bfup install
./bfup verify
[[ "$(./bfup run version)" == "bfster $version" ]]
if [[ $(uname -m) == x86_64 ]]; then
    CC=missing-cc ./bfup run validate compiler/core.bfster --range 0 0 --x64 | grep equivalent_on_range
    ./bfup run validate examples/sieve.bfster --range 0 5 --native --x64 | grep equivalent_on_range
    python3 scripts/seed_direct.py "$(./bfup path)"
fi
for src in tests/{patterns,recover,tasks,cancel,kernels,results13,regions,recovery14}.bfster; do
    ./bfup run run "$src" --release --no-gc --stats
done
./bfup run run tests/trim14.bfster --release --stats
[[ "$(./bfup run run benchmarks/beta13/matrix.bfster --release -- 385)" == 342399750 ]]
bash scripts/selfhost.sh --from-c
echo 'fn answer():i32{ret 42}' >base.bfster
./bfup run pkg add base base.bfster
./bfup run pkg verify
printf 'use pkg::base\nfn main(){@::out(base::answer())}\n' >main.bfster
[[ "$(./bfup run run main.bfster --release)" == 42 ]]
./bfup run pkg vendor offline
cp main.bfster offline/main.bfster
(cd offline && ../bfup run pkg verify && test "$(../bfup run run main.bfster --release)" = 42)
./bfup run doc tests/results13.bfster | grep 'fn read_size'
if ./bfup list | grep -q '0.1.3 '; then
    ./bfup install 0.1.3
    ./bfup rollback
    test "$(./bfup run version)" = "bfster $version"
fi
echo "Linux: arquivo extraído, bfup, seed, pacotes, ownership, tarefas e matriz OK"
