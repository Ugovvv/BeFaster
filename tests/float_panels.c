// Check all AVX2 lane counts at unaligned addresses. Allocations end at
// the last logical element, so ASan can catch a tail that overruns a row.
#include "../src/runtime.h"
#include "../src/matrix.h"

static double *storage(int count) {
    double *raw = malloc((size_t)(count+1)*sizeof(*raw));
    if (!raw) abort();
    *raw = -12345.0;
    return raw+1;
}

static void check(int m, int k, int n) {
    double *a=storage(m*k), *b=storage(k*n), *d=storage(m*n);
    for(int i=0;i<m*k;i++) a[i]=(i*17%31-15)/11.0;
    for(int i=0;i<k*n;i++) b[i]=(i*13%29-14)/19.0;
    for(int i=0;i<m*n;i++) d[i]=913.0;
    bf_matmul_f64((Array){d,m*n,m*n},(Array){a,m*k,m*k},(Array){b,k*n,k*n},m,k,n,1);
    for(int r=0;r<m;r++) {
        for(int j=0;j<n;j++) {
            double x=0.0;
            for(int p=0;p<k;p++) {
                volatile double product=a[r*k+p]*b[p*n+j];
                x+=product;
            }
            if(memcmp(&x,&d[r*n+j],sizeof(x))) {
                fprintf(stderr,"%d x %d x %d [%d,%d] expected %a got %a\n",m,k,n,r,j,x,d[r*n+j]);
                abort();
            }
        }
    }
    if(a[-1]!=-12345.0 || b[-1]!=-12345.0 || d[-1]!=-12345.0) abort();
    free(a-1);
    free(b-1);
    free(d-1);
}
int main(void) {
    const int widths[]={0,1,7,8,9,63,64,65,128,129};
    int count=0;
    for(int m=0;m<=9;m++)
        for(int n=0;n<=24;n++)
            for(size_t p=0;p<sizeof(widths)/sizeof(*widths);p++) {
                check(m,widths[p],n);
                count++;
            }
    printf("%d f64 shapes OK\n",count);
    return 0;
}
