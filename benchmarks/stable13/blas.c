// LP64 OpenBLAS, row major. Both paths run inside this process and use
// exactly representable integer inputs. Include internal packing/clearing.
#define _POSIX_C_SOURCE 200809L
#include "../../src/runtime.h"
#include "../../src/matrix.h"
#include <time.h>
extern int openblas_get_num_threads(void);
extern char *openblas_get_config(void);
extern void cblas_dgemm(int,int,int,int,int,int,double,const double*,int,
                        const double*,int,double,double*,int);
static double now(void) {
    struct timespec t;
    if(clock_gettime(CLOCK_MONOTONIC,&t)) abort();
    return t.tv_sec*1000.0+t.tv_nsec*1e-6;
}
static void compare(int m,int k,int n) {
    Array a=allocate_array(m*k,8,0),b=allocate_array(k*n,8,0);
    Array z=allocate_array(m*n,8,0),c=allocate_array(m*n,8,0),d=allocate_array(m*n,8,0);
    for(int i=0;i<m*k;i++) ((double*)a.data)[i]=i%17-8;
    for(int i=0;i<k*n;i++) ((double*)b.data)[i]=i%5-2;
    for(int t=-2;t<21;t++){
        double ms[3];
        for(int p=0;p<3;p++) {
            int method=(t+p+2)%3;
            double start=now();
            if(method==2) {memset(z.data,0,(size_t)m*n*8);bf_f64_tiles(z.data,a.data,b.data,m,k,n);}
            else if(method) cblas_dgemm(101,111,111,m,n,k,1,a.data,k,b.data,n,0,d.data,n);
            else bf_matmul_f64(c,a,b,m,k,n,0);
            ms[method]=now()-start;
        }
        for(int i=0;i<m*n;i++)
            if(((double*)z.data)[i]!=((double*)d.data)[i] || ((double*)c.data)[i]!=((double*)d.data)[i]) abort();
        if(t>=0)printf("%d,%d,%d,%d,%.6f,%.6f,%.6f\n",m,k,n,t,ms[0],ms[1],ms[2]);
    }
    release(z.data);release(a.data);release(b.data);release(c.data);release(d.data);
}
int main(void){
    fprintf(stderr,"%s\n",openblas_get_config());
    if(openblas_get_num_threads()!=1) return 1;
    puts("m,k,n,round,bf_ms,openblas_ms,portable_ms");
    compare(63,257,511);
    compare(385,385,385);
    compare(512,512,512);
}
