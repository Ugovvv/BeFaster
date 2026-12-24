// Bit i denotes a non-space byte. A word starts at each 0-to-1
// transition, including a transition from the preceding vector.
#if defined(__x86_64__) && !defined(BF_PORTABLE)
#include <immintrin.h>
__attribute__((target("avx2,popcnt"))) static int32_t bf_words_avx(
    const unsigned char *s,int32_t len) {
    uint32_t prev=0;
    int32_t n=0,i=0;
    for(;len-i>=32;i+=32) {
        __m256i x=_mm256_loadu_si256((const __m256i*)(s+i));
        __m256i y=_mm256_sub_epi8(x,_mm256_set1_epi8(9));
        __m256i inrange=_mm256_cmpeq_epi8(_mm256_min_epu8(y,_mm256_set1_epi8(4)),y);
        __m256i spaces=_mm256_or_si256(inrange,_mm256_cmpeq_epi8(x,_mm256_set1_epi8(32)));
        uint32_t mask=~(uint32_t)_mm256_movemask_epi8(spaces);
        n+=__builtin_popcount(mask & ~((mask<<1)|prev));
        prev=mask>>31;
    }
    for(;i<len;i++){uint32_t next=bf_is_word(s[i]);n+=next&~prev;prev=next;}
    return n;
}
#endif
static int32_t bf_text_words(const char *s,int line) {
    int32_t len=bf_text_bytes(s,line);
    if (len==0) return 0;
#if defined(__x86_64__) && !defined(BF_PORTABLE)
    if(len>=64 && __builtin_cpu_supports("avx2") && __builtin_cpu_supports("popcnt"))
        return bf_words_avx((const unsigned char*)s,len);
#endif
    int32_t n=bf_is_word(s[0]);
    for (int32_t i=1;i<len;++i)
        n+=bf_is_word(s[i]) & !bf_is_word(s[i-1]);
    return n;
}
