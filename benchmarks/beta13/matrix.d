import std.stdio, std.conv;
void main(string[] args){
    int n=to!int(args[1]);
    auto a=new int[n*n], b=new int[n*n], c=new int[n*n];
    foreach(i;0..n*n){a[i]=i%7; b[i]=i%5;}
    foreach(i;0..n) foreach(k;0..n) foreach(j;0..n)
        c[i*n+j]+=a[i*n+k]*b[k*n+j];
    int sum=0;
    foreach(x;c) sum+=x;
    writeln(sum);
}
