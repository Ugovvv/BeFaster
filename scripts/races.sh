#!/usr/bin/env bash
set -euo pipefail
tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT
"${SAN_CC:-clang}" -std=c11 -fsanitize=thread -g -O1 -pthread tests/runtime_faults.c -o "$tmp/retry"
TSAN_OPTIONS=halt_on_error=1 "$tmp/retry"
for name in tasks cancel; do
    target/release/bfster build --release --emit-c "tests/$name.bfster" |
        "${SAN_CC:-clang}" -std=c11 -fsanitize=thread -g -O1 -pthread -x c - -o "$tmp/$name"
    TSAN_OPTIONS=halt_on_error=1 "$tmp/$name"
    echo "$name TSan OK"
done
