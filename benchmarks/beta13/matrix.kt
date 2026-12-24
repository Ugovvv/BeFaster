fun main(args: Array<String>) {
    val n=args[0].toInt()
    val a=IntArray(n*n){it%7}
    val b=IntArray(n*n){it%5}
    val c=IntArray(n*n)
    for(i in 0 until n) for(k in 0 until n) for(j in 0 until n)
        c[i*n+j]+=a[i*n+k]*b[k*n+j]
    println(c.sum())
}
