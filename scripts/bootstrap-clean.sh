#!/usr/bin/env bash
# Build the full CLI with a fresh cache and no checked-in compiler fragments.
# Cargo and the C toolchain remain prerequisites for the full CLI.
set -euo pipefail
tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT
mkdir "$tmp/compiler"
cp -R src std build.rs Cargo.toml Cargo.lock releases.json "$tmp/"
cp compiler/*.bfster compiler/seed.h compiler/seed.c compiler/host.rs "$tmp/compiler/"
root=$PWD
cd "$tmp"
export CARGO_TARGET_DIR="$tmp/target"
cargo build --offline --locked --bin bfster
for src in patterns tasks recover; do
    target/debug/bfster run "$root/tests/$src.bfster" --release
done
target/debug/bfster run compiler/seed.bfster --release >stage1.c
cmp stage1.c compiler/seed.c
echo "Bootstrap do núcleo com cache vazio e sem .inc ou generated.rs OK"
