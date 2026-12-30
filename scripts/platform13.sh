#!/usr/bin/env bash
# Run at the root with Zig, Clang, GNU C and qemu-user installed.
set -euo pipefail
tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT
bf=target/release/bfster
for name in kernels cancel results13 regions recovery14 trim14; do
    "$bf" build "tests/$name.bfster" --emit-c --release > "$tmp/$name.c"
    gcc -std=c11 -ffp-contract=off -DBF_PORTABLE -mno-avx -mno-avx2 -O3 -pthread "$tmp/$name.c" -o "$tmp/portable"
    "$tmp/portable"
    zig cc -target aarch64-linux-musl -O3 -ffp-contract=off -pthread -std=gnu11 "$tmp/$name.c" -o "$tmp/arm"
    qemu-aarch64-static "$tmp/arm"
    if [[ $name == kernels ]]; then
        zig cc -target aarch64-linux-musl -O3 -ffp-contract=off -std=gnu11 -S "$tmp/$name.c" -o "$tmp/arm.s"
        grep -Em3 '(f(add|mul).*\.2d|mla.*\.4s)' "$tmp/arm.s"
    fi
    echo "$name: ARM64 emulado e x86-64 sem AVX OK"
done
