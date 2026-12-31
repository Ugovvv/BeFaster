#!/usr/bin/env bash
# Run on the native CI jobs. Pass a runner before the executable for cross checks.
set -euo pipefail
tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT
if [[ $# == 0 ]]; then
    target/release/bfster build tests/cases/depth.bfster --release -o "$tmp/depth.exe" >/dev/null
    set -- "$tmp/depth.exe"
fi
"$@" 511 >"$tmp/ok"
test "$(tr -d '\r' <"$tmp/ok")" = 42
for depth in 512 10000000; do
    code=0
    "$@" "$depth" >"$tmp/out" 2>"$tmp/err" || code=$?
    test "$code" = 101
    test ! -s "$tmp/out"
    grep -q 'linha 1: limite de recurs' "$tmp/err"
done
echo "recursion depth OK"
