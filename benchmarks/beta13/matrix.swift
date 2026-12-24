let n = Int(CommandLine.arguments[1])!
var a = [Int32](repeating:0,count:n*n)
var b = [Int32](repeating:0,count:n*n)
var c = [Int32](repeating:0,count:n*n)
for i in 0..<n*n { a[i]=Int32(i%7); b[i]=Int32(i%5) }
for i in 0..<n {
    for k in 0..<n {
        for j in 0..<n { c[i*n+j] += a[i*n+k]*b[k*n+j] }
    }
}
print(c.reduce(0,+))
