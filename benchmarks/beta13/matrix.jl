function matrix(n)
    a, b, c = (zeros(Int32,n*n) for _ in 1:3)
    for i in 0:n*n-1
        a[i+1]=i%7
        b[i+1]=i%5
    end
    for i in 0:n-1, k in 0:n-1, j in 0:n-1
        c[i*n+j+1]+=a[i*n+k+1]*b[k*n+j+1]
    end
    println(sum(c))
end
matrix(parse(Int, ARGS[1]))
