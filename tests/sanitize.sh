#!/usr/bin/env bash
set -eu -o pipefail
tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT
"${SAN_CC:-clang}" -std=c11 -pthread -O1 -g -fsanitize=address,undefined tests/runtime_faults.c -o "$tmp/faults"
ASAN_OPTIONS=detect_leaks=1 UBSAN_OPTIONS=halt_on_error=1 "$tmp/faults"
for src in io_faults gc_retention float_panels; do
    "${SAN_CC:-clang}" -std=c11 -O1 -g -ffp-contract=off -fsanitize=address,undefined "tests/$src.c" -o "$tmp/test"
    ASAN_OPTIONS=detect_leaks=1 UBSAN_OPTIONS=halt_on_error=1 "$tmp/test"
done
"${SAN_CC:-clang}" -std=c11 -O1 -g -DBF_GC_EXTERNAL_EDGES -fsanitize=address,undefined tests/gc_retention.c -o "$tmp/test"
ASAN_OPTIONS=detect_leaks=1 UBSAN_OPTIONS=halt_on_error=1 "$tmp/test"
for src in examples/*.bfster tests/*.bfster; do
    target/release/bfster build --emit-c --release "$src" |
        "${SAN_CC:-clang}" -std=c11 -pthread -O1 -g -fno-omit-frame-pointer -fsanitize=address,undefined -x c - -o "$tmp/test"
    ASAN_OPTIONS=detect_leaks=1 UBSAN_OPTIONS=halt_on_error=1 "$tmp/test"
done
