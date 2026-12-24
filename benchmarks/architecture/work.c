// Same portable implementation compiled by GCC and G++.
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
static int *zeros(int n) { return (int*)calloc(n,sizeof(int)); }
int main(int argc, char **argv) {
#if defined(MATRIX)
    int n=argc>1 ? atoi(argv[1]) : 160;
    int *a=zeros(n*n), *b=zeros(n*n), *c=zeros(n*n);
    for(int i=0;i<n*n;i++){a[i]=i%7;b[i]=i%5;}
    for(int i=0;i<n;i++) for(int k=0;k<n;k++) for(int j=0;j<n;j++)
        c[i*n+j]+=a[i*n+k]*b[k*n+j];
    int sum=0;
    for(int i=0;i<n*n;i++) sum+=c[i];
    printf("%d\n",sum);
    free(a);free(b);free(c);
#elif defined(GRAPH)
    int n=argc>1 ? atoi(argv[1]) : 100000;
    int *o=zeros(n+1), *e=zeros(2*n), *d=zeros(n), *q=zeros(n);
    for(int i=0;i<n;i++){o[i]=2*i;e[2*i]=(i+1)%n;e[2*i+1]=(i*97+5)%n;d[i]=-1;}
    o[n]=2*n;d[0]=0;
    int t=1;
    for(int h=0;h<t;h++){
        int u=q[h];
        for(int p=o[u];p<o[u+1];p++){
            int v=e[p];
            if(d[v]<0){d[v]=d[u]+1;q[t++]=v;}
        }
    }
    for(int i=0;i<n;i++) t+=d[i];
    printf("%d\n",t);
    free(o);free(e);free(d);free(q);
#else
    FILE *f=fopen(argv[1],"rb");
    if(!f || fseek(f,0,SEEK_END)) return 1;
    long n=ftell(f);
    rewind(f);
    unsigned char *s=(unsigned char*)malloc(n);
    if(fread(s,1,n,f)!=(size_t)n) return 1;
    fclose(f);
    int words=0,inside=0,chars=0;
    for(long i=0;i<n;i++){
        int c=s[i],w=c!=32 && (c<9 || c>13);
        words+=w && !inside;
        inside=w;
        chars+=(c&192)!=128;
    }
#ifdef REPORT
    printf("%d %ld %d\n",words,n,chars);
#else
    printf("%d\n",words);
#endif
    free(s);
#endif
}
