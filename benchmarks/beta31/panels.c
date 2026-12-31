// Built privately for each path by panels.py. Inputs are contiguous row-major.
#define _POSIX_C_SOURCE 200809L
#include <time.h>
#ifdef OPENBLAS
extern void cblas_dgemm(int,int,int,int,int,int,double,const double*,int,const double*,int,double,double*,int);
#else
#include "runtime.h"
#include "matrix.h"
#endif

// A barrier prevents the compiler from removing identical calls in a batch.
long long batch(double *d, double *a, double *b, int m,int k,int n,int repeats) {
    struct timespec start,end;
    clock_gettime(CLOCK_MONOTONIC,&start);
    for(int i=0;i<repeats;i++) {
#ifdef OPENBLAS
        cblas_dgemm(101,111,111,m,n,k,1.0,a,k,b,n,0.0,d,n);
#else
        bf_matmul_f64((Array){d,m*n,m*n},(Array){a,m*k,m*k},(Array){b,k*n,k*n},m,k,n,1);
#endif
        __asm__ __volatile__(""::"r"(d):"memory");
    }
    clock_gettime(CLOCK_MONOTONIC,&end);
    return (end.tv_sec-start.tv_sec)*1000000000LL+end.tv_nsec-start.tv_nsec;
}
