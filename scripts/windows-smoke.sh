#!/usr/bin/env bash
# Exercise packaged Windows binaries under Wine, using an isolated bfup home.
set -euo pipefail
export WINEPREFIX="${WINEPREFIX:-$PWD/target/wine}" WINEDEBUG=-all
tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT
export BFUP_HOME="Z:${tmp//\//\\}\\bfup"
version=$(target/release/bfster version | cut -d' ' -f2)
unzip -q "target/dist/BeFaster-$version-windows-x86_64.zip" -d "$tmp/windows"
cd "$tmp/windows"
tool=./bfup.exe
wine "$tool" install
wine "$tool" run version
wine "$tool" verify
for src in tests/patterns.bfster tests/recover.bfster tests/tasks.bfster tests/cancel.bfster tests/kernels.bfster tests/results13.bfster tests/regions.bfster tests/recovery14.bfster tests/trim14.bfster benchmarks/beta13/matrix.bfster; do
    wine "$tool" run check "$src"
    wine "$tool" run build --release --emit-c "$src" | tr -d '\r' |
        x86_64-w64-mingw32-gcc -std=c11 -pthread -static -O3 -x c - -o "$tmp/run.exe"
    if [[ "$src" == *matrix* ]]; then
        test "$(wine "$tmp/run.exe" 224 | tr -d '\r')" = 67435424
    else
        wine "$tmp/run.exe"
    fi
done
echo "Windows GNU + Wine: bfup, frontend, enums, tasks, matrix OK"
