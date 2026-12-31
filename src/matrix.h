// For a single output column the reduction is contiguous. Reassociation
// is exact only after the same absolute bound as the general kernel.
static inline __attribute__((always_inline)) void bf_dot_rows(
    int32_t *restrict d,const int32_t *a,const int32_t *b,int m,int k) {
    for(int r=0;r<m;r++) {
        int32_t total=0;
        for(int p=0;p<k;p++) total+=a[r*k+p]*b[p];
        d[r]=total;
    }
}
// Four output rows share each load of the right-hand matrix. Entry is
// guarded by a proof that every product and every partial sum fits in i32.
static inline __attribute__((always_inline)) void bf_rows(
    int32_t *restrict dst, const int32_t *a, const int32_t *b,
    int m, int k, int n) {
    int row=0;
    for (;m-row>=4;row+=4) {
        int32_t *d=dst+row*n;
        const int32_t *x=a+row*k;
        for (int p=0;p<k;p++) {
            const int32_t *y=b+p*n;
            int32_t a0=x[p], a1=x[p+k], a2=x[p+2*k], a3=x[p+3*k];
            for (int j=0;j<n;j++) {
                d[j]+=a0*y[j];
                d[n+j]+=a1*y[j];
                d[2*n+j]+=a2*y[j];
                d[3*n+j]+=a3*y[j];
            }
        }
    }
    for (;row<m;row++)
        for (int p=0;p<k;p++)
            for (int j=0;j<n;j++)
                dst[row*n+j]+=a[row*k+p]*b[p*n+j];
}
#if !defined(BF_PORTABLE) && defined(__x86_64__) && (defined(__GNUC__) || defined(__clang__))
#include <immintrin.h>
// Interleave pairs of rows of B. One signed madd computes two adjacent
// products per lane. The caller has proved all partial sums fit in i32.
__attribute__((target("avx2"))) static bool bf_packed(
    int32_t *d,const int32_t *a,const int32_t *b,int m,int k,int n) {
    if (n<16 || k<16 || m<4) return false;
    int pairs=k/2;
    // Temporary scratch space is capped. Large inputs use the i32 kernel.
    if ((int64_t)pairs*n > 4194304) return false;
    uint32_t *packed=bf_alloc(sizeof(uint32_t)*(size_t)pairs*n);
    if (!packed) return false;
    EVENT("ALLOC",packed);
    for(int p=0;p<pairs;p++){
        const int32_t *x=b+(p*2)*n;
        for(int j=0;j<n;j++)
            packed[p*n+j]=(uint16_t)x[j] | ((uint32_t)x[n+j]<<16);
    }
    int r=0;
    for (;m-r>=4;r+=4) {
        int j=0;
        for (;n-j>=16;j+=16) {
            __m256i l[4],h[4];
            for(int u=0;u<4;u++) l[u]=h[u]=_mm256_setzero_si256();
            for(int p=0;p<pairs;p++) {
                const uint32_t *y=packed+p*n+j;
                __m256i lo=_mm256_loadu_si256((const __m256i*)y);
                __m256i hi=_mm256_loadu_si256((const __m256i*)(y+8));
                for (int u=0;u<4;u++) {
                    const int32_t *x=a+(r+u)*k+2*p;
                    __m256i v=_mm256_set1_epi32((uint16_t)x[0] | ((uint32_t)x[1]<<16));
                    l[u]=_mm256_add_epi32(l[u],_mm256_madd_epi16(v,lo));
                    h[u]=_mm256_add_epi32(h[u],_mm256_madd_epi16(v,hi));
                }
            }
            for (int u=0;u<4;u++) {
                int32_t *out=d+(r+u)*n+j;
                _mm256_storeu_si256((__m256i*)out,l[u]);
                _mm256_storeu_si256((__m256i*)(out+8),h[u]);
            }
        }
        for (int u=0;u<4;u++){
            int32_t *out=d+(r+u)*n;
            for (int p=0;p<2*pairs;p++)
                for(int t=j;t<n;t++) out[t]+=a[(r+u)*k+p]*b[p*n+t];
            if (k%2)
                for(int t=0;t<n;t++) out[t]+=a[(r+u)*k+k-1]*b[(k-1)*n+t];
        }
    }
    if(r<m) bf_rows(d+r*n,a+r*k,b,m-r,k,n);
    release(packed);
    return true;
}
__attribute__((target("avx2"))) static void bf_rows_avx2(
    int32_t *dst,const int32_t *a,const int32_t *b,int m,int k,int n) {
    if(n==1) bf_dot_rows(dst,a,b,m,k);
    else bf_rows(dst,a,b,m,k,n);
}
#endif
static uint64_t bf_max_abs(Array a) {
    const int32_t *x=a.data;
    uint64_t limit=0;
    for (int i=0;i<a.len;i++) {
        uint64_t v=x[i]<0 ? -(int64_t)x[i] : x[i];
        if (v>limit) limit=v;
    }
    return limit;
}
#if !defined(BF_PORTABLE) && defined(__x86_64__) && (defined(__GNUC__) || defined(__clang__))
// abs(INT32_MIN) has the bit pattern 0x80000000. Compare UNSIGNED lanes
// so that a single such element can never weaken the overflow guard.
__attribute__((target("avx2"))) static uint64_t bf_avx_bound(Array a) {
    const int32_t *x=a.data;
    __m256i max=_mm256_setzero_si256();
    int i=0;
    for(;a.len-i>=8;i+=8){
        __m256i v=_mm256_loadu_si256((const __m256i *)(x+i));
        max=_mm256_max_epu32(max,_mm256_abs_epi32(v));
    }
    uint32_t lanes[8];
    _mm256_storeu_si256((__m256i *)lanes,max);
    uint64_t result=bf_max_abs((Array){(void *)(x+i),a.len-i,a.len-i});
    for(int j=0;j<8;j++) if(lanes[j]>result) result=lanes[j];
    return result;
}
#endif
static uint64_t bf_bound(Array a) {
#if !defined(BF_PORTABLE) && defined(__x86_64__) && (defined(__GNUC__) || defined(__clang__))
    if(a.len>=32 && __builtin_cpu_supports("avx2")) return bf_avx_bound(a);
#endif
    return bf_max_abs(a);
}
static void bf_matmul(Array out,Array left,Array right,int m,int k,int n,int line) {
    if (m<0 || k<0 || n<0 || (int64_t)m*k!=left.len ||
        (int64_t)k*n!=right.len || (int64_t)m*n!=out.len)
        fail(line,"dimensões incompatíveis");
    if (!out.len) return;
    int32_t *d=out.data, *a=left.data, *b=right.data;
    memset(d,0,(size_t)out.len*sizeof(*d));
    if (!k) return;
    uint64_t ma=bf_bound(left),mb=bf_bound(right);
    if (ma*mb <= (uint64_t)INT32_MAX/k) {
#if !defined(BF_PORTABLE) && defined(__x86_64__) && (defined(__GNUC__) || defined(__clang__))
        if (__builtin_cpu_supports("avx2")) {
            if (ma<=32767 && mb<=32767 && bf_packed(d,a,b,m,k,n)) return;
            bf_rows_avx2(d,a,b,m,k,n);
            return;
        }
#endif
        if(n==1) bf_dot_rows(d,a,b,m,k);
        else bf_rows(d,a,b,m,k,n);
    } else {
        for (int row=0;row<m;row++)
            for (int p=0;p<k;p++)
                bf_scaled_add((Array){d+row*n,n,n},(Array){b+p*n,n,n},a[row*k+p],line);
    }
}

// Column and reduction tiles bound the active B panel to 32 KiB. Each
// element keeps the original p order. Contraction is disabled by the driver.
static inline __attribute__((always_inline)) void bf_f64_tiles(
    double *restrict d,const double *a,const double *b,int m,int k,int n) {
    for(int j=0;j<n;){
        int end=j+(n-j>64?64:n-j);
        for(int p=0;p<k;){
            int last=p+(k-p>64?64:k-p);
            for(int r=0;r<m;r++){
                double *dest=d+r*n;
                for(int q=p;q<last;q++){
                    double factor=a[r*k+q];
                    const double *src=b+q*n;
                    for(int t=j;t<end;t++) dest[t]+=factor*src[t];
                }
            }
            p=last;
        }
        j=end;
    }
}
#if !defined(BF_PORTABLE) && defined(__x86_64__) && (defined(__GNUC__) || defined(__clang__))
// One to seven columns, including the tail after full panels. Masked
// lanes never read beyond the last row. Each lane keeps its own q order.
__attribute__((target("avx2"))) static void bf_tail_f64(
    double *d,const double *a,const double *b,int m,int k,int n,int j) {
    for(;j<n;j+=4) {
        const int width=n-j;
        __m256i mask=_mm256_set_epi64x(-(width>=4),-(width>=3),-(width>=2),-1);
        int r=0;
        for(;m-r>=4;r+=4) {
            __m256d sums[4];
            for(int u=0;u<4;u++) sums[u]=_mm256_setzero_pd();
            for(int q=0;q<k;q++) {
                __m256d y=_mm256_maskload_pd(b+q*n+j,mask);
                for(int u=0;u<4;u++) {
                    __m256d v=_mm256_broadcast_sd(a+(r+u)*k+q);
                    sums[u]=_mm256_add_pd(sums[u],_mm256_mul_pd(v,y));
                }
            }
            for(int u=0;u<4;u++) _mm256_maskstore_pd(d+(r+u)*n+j,mask,sums[u]);
        }
        for(;r<m;r++){
            __m256d sum=_mm256_setzero_pd();
            for(int q=0;q<k;q++) {
                __m256d y=_mm256_maskload_pd(b+q*n+j,mask);
                __m256d v=_mm256_broadcast_sd(a+r*k+q);
                sum=_mm256_add_pd(sum,_mm256_mul_pd(v,y));
            }
            _mm256_maskstore_pd(d+r*n+j,mask,sum);
        }
    }
}
__attribute__((target("avx2"))) static void bf_avx_f64(
    double *d,const double *a,const double *b,int m,int k,int n) {
    // Eight independent accumulators keep four rows in registers.
    // Retain reduction order and separate multiply/add even at tile seams.
    if (m<4 || k<8) {bf_f64_tiles(d,a,b,m,k,n);return;}
    int j=0;
    for(;n-j>=8;j+=8) {
        for(int p=0;p<k;){
            int last=p+(k-p>64?64:k-p);
            int r=0;
            for(;m-r>=4;r+=4){
                double *out=d+r*n+j;
                const double *x=a+r*k;
                __m256d s0=_mm256_loadu_pd(out), t0=_mm256_loadu_pd(out+4);
                __m256d s1=_mm256_loadu_pd(out+n), t1=_mm256_loadu_pd(out+n+4);
                __m256d s2=_mm256_loadu_pd(out+2*n), t2=_mm256_loadu_pd(out+2*n+4);
                __m256d s3=_mm256_loadu_pd(out+3*n), t3=_mm256_loadu_pd(out+3*n+4);
                for(int q=p;q<last;q++){
                    const double *src=b+q*n+j;
                    __m256d lo=_mm256_loadu_pd(src), hi=_mm256_loadu_pd(src+4);
                    __m256d v=_mm256_broadcast_sd(x+q);
                    s0=_mm256_add_pd(s0,_mm256_mul_pd(v,lo));
                    t0=_mm256_add_pd(t0,_mm256_mul_pd(v,hi));
                    v=_mm256_broadcast_sd(x+k+q);
                    s1=_mm256_add_pd(s1,_mm256_mul_pd(v,lo));
                    t1=_mm256_add_pd(t1,_mm256_mul_pd(v,hi));
                    v=_mm256_broadcast_sd(x+2*k+q);
                    s2=_mm256_add_pd(s2,_mm256_mul_pd(v,lo));
                    t2=_mm256_add_pd(t2,_mm256_mul_pd(v,hi));
                    v=_mm256_broadcast_sd(x+3*k+q);
                    s3=_mm256_add_pd(s3,_mm256_mul_pd(v,lo));
                    t3=_mm256_add_pd(t3,_mm256_mul_pd(v,hi));
                }
                _mm256_storeu_pd(out,s0); _mm256_storeu_pd(out+4,t0);
                _mm256_storeu_pd(out+n,s1); _mm256_storeu_pd(out+n+4,t1);
                _mm256_storeu_pd(out+2*n,s2); _mm256_storeu_pd(out+2*n+4,t2);
                _mm256_storeu_pd(out+3*n,s3); _mm256_storeu_pd(out+3*n+4,t3);
            }
            for(;r<m;r++)
                for(int q=p;q<last;q++)
                    for(int t=j;t<j+8;t++) d[r*n+t]+=a[r*k+q]*b[q*n+t];
            p=last;
        }
    }
    if (j<n) bf_tail_f64(d,a,b,m,k,n,j);
}
#endif
static void bf_matmul_f64(Array out,Array left,Array right,int m,int k,int n,int line) {
    if(m<0 || k<0 || n<0 || (int64_t)m*k!=left.len ||
       (int64_t)k*n!=right.len || (int64_t)m*n!=out.len)
        fail(line,"dimensões incompatíveis");
    if(!out.len)return;
    if(n==1){
        // Four independent chains. Do not reassociate the floating point sum.
        double *d=out.data;
        const double *a=left.data,*b=right.data;
        int r=0;
        for(;m-r>=4;r+=4){
            double x=0,y=0,z=0,w=0;
            for(int p=0;p<k;p++){
                x+=a[r*k+p]*b[p];
                y+=a[(r+1)*k+p]*b[p];
                z+=a[(r+2)*k+p]*b[p];
                w+=a[(r+3)*k+p]*b[p];
            }
            d[r]=x;d[r+1]=y;d[r+2]=z;d[r+3]=w;
        }
        for(;r<m;r++){
            double x=0;
            for(int p=0;p<k;p++) x+=a[r*k+p]*b[p];
            d[r]=x;
        }
        return;
    }
    memset(out.data,0,(size_t)out.len*sizeof(double));
    if(!k)return;
#if !defined(BF_PORTABLE) && defined(__x86_64__) && (defined(__GNUC__) || defined(__clang__))
    if(__builtin_cpu_supports("avx2")){
        bf_avx_f64(out.data,left.data,right.data,m,k,n);
        return;
    }
#endif
    bf_f64_tiles(out.data,left.data,right.data,m,k,n);
}
