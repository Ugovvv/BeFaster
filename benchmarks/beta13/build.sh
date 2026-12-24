#!/usr/bin/env bash
# Root of repository, Linux. Needs the native toolchains listed in results.json.
set -euo pipefail
out=target/matrix13
mkdir -p "$out"
cp benchmarks/beta13/matrix.* benchmarks/architecture/{work.c,work.rs,matrix.f90,Work.java,work.ts} "$out/"
target/release/bfster build --release benchmarks/beta13/matrix.bfster -o "$out/bf"
if [[ -x target/beta122/bfster ]]; then
    target/beta122/bfster build --release benchmarks/beta13/matrix.bfster -o "$out/previous"
fi
gcc -O3 -march=native benchmarks/beta13/control.c -o "$out/control"
cd "$out"
gcc -O3 -march=native -DMATRIX work.c -o c
g++ -O3 -march=native -DMATRIX work.c -o cpp
rustc --cfg matrix -Ctarget-cpu=native -Copt-level=3 work.rs -o rust
gfortran -O3 -march=native matrix.f90 -o fortran
javac Work.java
zig build-exe matrix.zig -OReleaseFast -femit-bin=zigtest
swiftc -O matrix.swift -o swift
go build -o gotest matrix.go
kotlinc matrix.kt -include-runtime -d matrix.jar
T="${GOROOT:-}"
T="${T%/go}"
R="${R:-$T/root/usr}"
if [[ -n "${R:-}" && -f "$R/bin/gcc-12" && -n "${T:-}" ]]; then
    # Locally extracted Debian toolchains on Fedora.
    ln -sf "$R/bin/gcc-12" x86_64-linux-gnu-gcc
    ln -sf /usr/bin/as x86_64-linux-gnu-as
    export PATH="$PWD:$PATH" LIBRARY_PATH=/usr/lib64
    cp "$T/root/etc/nim/nim.cfg" matrix.nim.cfg
    gnatmake -f -O3 matrix.adb -o ada -largs -B/usr/lib64/ -L/usr/lib64
    gdc-12 -O3 -B/usr/lib64/ -L/usr/lib64 matrix.d -o d
    nim c --lib:"$R/lib/nim/lib" -d:release --nimcache:cache -o:nimtest matrix.nim
    mono-sgen --config "$T/root/etc/mono/config" "$MONO_PATH/mcs.exe" -optimize+ matrix.cs
else
    gnatmake -f -O3 matrix.adb -o ada
    gdc-12 -O3 matrix.d -o d
    nim c -d:release -o:nimtest matrix.nim
    mcs -optimize+ matrix.cs
fi
ocamlopt -cc gcc matrix.ml -o ocaml
