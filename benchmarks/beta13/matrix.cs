using System;
class Matrix {
    public static void Main(string[] args) {
        int n=int.Parse(args[0]);
        int[] a=new int[n*n], b=new int[n*n], c=new int[n*n];
        for(int i=0;i<n*n;i++){a[i]=i%7;b[i]=i%5;}
        for(int i=0;i<n;i++) for(int k=0;k<n;k++) for(int j=0;j<n;j++)
            c[i*n+j]+=a[i*n+k]*b[k*n+j];
        int sum=0;
        foreach(int x in c) sum+=x;
        Console.WriteLine(sum);
    }
}
