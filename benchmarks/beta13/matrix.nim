import os, strutils
let n = parseInt(paramStr(1))
var a, b, c = newSeq[int32](n*n)
for i in 0..<n*n:
  a[i] = int32(i mod 7)
  b[i] = int32(i mod 5)
for i in 0..<n:
  for k in 0..<n:
    for j in 0..<n:
      c[i*n+j] += a[i*n+k] * b[k*n+j]
var sum = 0'i32
for x in c: sum += x
echo sum
