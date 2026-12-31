// Compile with -ffp-contract=off. Timing excludes setup and the scalar oracle.
#define _POSIX_C_SOURCE 200809L
#include <time.h>
#include "runtime.h"
#include "matrix.h"

static uint64_t now(void) {
    struct timespec t;
    if(clock_gettime(CLOCK_MONOTONIC,&t)) abort();
    return (uint64_t)t.tv_sec*1000000000+t.tv_nsec;
}
static volatile unsigned char observable;
int main(int argc,char **argv){
    if(argc!=5) return 2;
    int m=atoi(argv[1]),k=atoi(argv[2]),fp=atoi(argv[3]),iters=atoi(argv[4]);
    if(m<1||m>2048||k<0||k>2048||iters<1) return 2;
    Array a=allocate_array(m*k,8,1), b=allocate_array(k,8,1), d=allocate_array(m,8,1);
    for(int i=0;i<m*k;i++){
        int x=i*7%107-53;
        if(fp) ((double*)a.data)[i]=x/11.;
        else ((int32_t*)a.data)[i]=x;
    }
    for(int i=0;i<k;i++){
        int x=i*3%113-56;
        if(fp) ((double*)b.data)[i]=x/17.;
        else ((int32_t*)b.data)[i]=x;
    }
    uint64_t start=0;
    for(int i=-3;i<iters;i++){
        if(!i) start=now();
        if(fp) bf_matmul_f64(d,a,b,m,k,1,1);
        else bf_matmul(d,a,b,m,k,1,1);
        __asm__ __volatile__(""::"r"(d.data):"memory");
        observable^=((unsigned char*)d.data)[i<0?0:i%m];
    }
    uint64_t elapsed=now()-start;
    for(int r=0;r<m;r++){
        double x=0;
        int32_t y=0;
        for(int j=0;j<k;j++){
            if(fp) x+=((double*)a.data)[r*k+j]*((double*)b.data)[j];
            else y+=((int32_t*)a.data)[r*k+j]*((int32_t*)b.data)[j];
        }
        if(fp ? memcmp(&x,(double*)d.data+r,8) : y!=((int32_t*)d.data)[r]) abort();
    }
    printf("%" PRIu64 "\n",elapsed);
    drop_array(&a); drop_array(&b); drop_array(&d);
}
