#ifdef BF_STATS
#define _POSIX_C_SOURCE 200809L
#endif
#include <stdint.h>
#include <errno.h>
#include <inttypes.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

_Noreturn static void fail(int line, const char *msg) {
    fprintf(stderr, "BeFaster: linha %d: %s\n", line, msg);
    exit(101);
}

#define CHECKED(T, NAME, OP) \
static inline T NAME(T a, T b, int line) { \
    T result; \
    if (OP(a, b, &result)) fail(line, "overflow"); \
    return result; \
}
#define DIVISION(T, NAME, MINIMUM, OP) \
static inline T NAME(T a, T b, int line) { \
    if (b == 0) fail(line, "divisão por zero"); \
    if (a == MINIMUM && b == -1) fail(line, "overflow"); \
    return a OP b; \
}
#define ARITH(T, SUFFIX, MINIMUM) \
CHECKED(T, add_##SUFFIX, __builtin_add_overflow) \
CHECKED(T, sub_##SUFFIX, __builtin_sub_overflow) \
CHECKED(T, mul_##SUFFIX, __builtin_mul_overflow) \
DIVISION(T, div_##SUFFIX, MINIMUM, /) \
DIVISION(T, rem_##SUFFIX, MINIMUM, %)
ARITH(int32_t, i32, INT32_MIN)
ARITH(int64_t, i64, INT64_MIN)

#ifdef BF_TRACE_OWNERS
#define EVENT(kind, ptr) fprintf(stderr, "BF_" kind " %p\n", (void *)(ptr))
#else
#define EVENT(kind, ptr) ((void)0)
#endif

// Instrument only --stats builds. The aligned header is excluded from payload.
#ifdef BF_STATS
#include <stddef.h>
#include <time.h>
#define PAUSE_WINDOW 8192
static uint64_t pauses[PAUSE_WINDOW], pause_max;
static uint64_t bf_time_ns(void) {
    struct timespec ts;
    if (clock_gettime(CLOCK_MONOTONIC, &ts)) fail(0, "relógio indisponível");
    return (uint64_t)ts.tv_sec * 1000000000u + ts.tv_nsec;
}
static int compare_pause(const void *a, const void *b) {
    uint64_t x = *(const uint64_t *)a, y = *(const uint64_t *)b;
    return (x > y) - (x < y);
}
static uint64_t percentile(size_t n, size_t p) {
    return n ? pauses[(n * p + 99) / 100 - 1] : 0;
}
static struct {
    uint64_t allocs, drops, peak, live, copied, collections, reclaimed, peak_nodes;
    uint64_t peak_weak_bytes, trimmed_bytes, pause_total_ns;
} stats;
static void *bf_alloc(size_t n) {
    if (n > SIZE_MAX - sizeof(max_align_t)) return NULL;
    max_align_t *p = malloc(n + sizeof(max_align_t));
    if (!p) return NULL;
    memcpy(p, &n, sizeof n);
    stats.live += n;
    if (stats.live > stats.peak) stats.peak = stats.live;
    ++stats.allocs;
    return p+1;
}
#define COPIED(n) (stats.copied += (n))
static void report_stats(void) {
    size_t samples = stats.collections < PAUSE_WINDOW ? stats.collections : PAUSE_WINDOW;
    qsort(pauses, samples, sizeof(uint64_t), compare_pause);
    fprintf(stderr, "{\"allocations\":%" PRIu64 ",\"drops\":%" PRIu64
        ",\"peak_bytes\":%" PRIu64 ",\"live_bytes\":%" PRIu64
        ",\"copied_bytes\":%" PRIu64 ",\"collections\":%" PRIu64
        ",\"reclaimed\":%" PRIu64 ",\"peak_nodes\":%" PRIu64
        ",\"peak_weak_bytes\":%" PRIu64 ",\"trimmed_bytes\":%" PRIu64
        ",\"pause_total_ns\":%" PRIu64
        ",\"pause_samples\":%zu,\"pause_p50_ns\":%" PRIu64
        ",\"pause_p95_ns\":%" PRIu64 ",\"pause_p99_ns\":%" PRIu64
        ",\"pause_max_ns\":%" PRIu64 "}\n",
        stats.allocs, stats.drops, stats.peak, stats.live, stats.copied,
        stats.collections, stats.reclaimed, stats.peak_nodes,
        stats.peak_weak_bytes, stats.trimmed_bytes, stats.pause_total_ns, samples,
        percentile(samples,50), percentile(samples,95), percentile(samples,99), pause_max);
}
#else
#define bf_alloc malloc
#define COPIED(n) ((void)0)
#define report_stats() ((void)0)
#endif

static void release(void *ptr) {
    if (ptr) {
        EVENT("DROP", ptr);
#ifdef BF_STATS
        max_align_t *p = (max_align_t *)ptr - 1;
        size_t n;
        memcpy(&n, p, sizeof n);
        stats.live -= n;
        ++stats.drops;
        free(p);
#else
        free(ptr);
#endif
    }
}
static inline char *copy_text(const char *s, int line) {
    size_t length = strlen(s) + 1;
    char *copy = bf_alloc(length);
    if (!copy) fail(line, "memória insuficiente");
    EVENT("ALLOC", copy);
    COPIED(length);
    return memcpy(copy, s, length);
}
static inline void drop_text(char **s) { release(*s); }
#define OWNER char * __attribute__((cleanup(drop_text)))

static inline double div_f64(double a, double b, int line) {
    if (b == 0.0) fail(line, "divisão por zero");
    return a / b;
}

typedef struct { void *data; int32_t len, cap; } Array;
// Immutable byte spans, separate from the typed element arrays.
// Backing storage is static for user programs and borrowed for compiler calls.
static inline Array bf_text_as_bytes(const char *s, int line) {
    size_t n = strlen(s);
    if (n>INT32_MAX) fail(line,"texto longo demais");
    return (Array){(void*)s,(int32_t)n,0};
}
static inline int32_t bf_text_octet(Array s,int32_t index,int line) {
    if ((uint32_t)index >= (uint32_t)s.len) fail(line,"índice fora dos limites");
    return ((const unsigned char *)s.data)[index];
}
static inline int32_t bf_text_length(Array s,int line) { (void)line; return s.len; }
#define seed_as_bytes(s) bf_text_as_bytes(s,__LINE__)
#define seed_octet(s,i) bf_text_octet(s,i,__LINE__)
#define seed_length(s) bf_text_length(s,__LINE__)
static inline void drop_array(Array *a) { release(a->data); }
#define ARRAY_OWNER Array __attribute__((cleanup(drop_array)))

static inline Array allocate_array(int32_t length, size_t width, int line) {
    if (length < 0 || (size_t)length > SIZE_MAX / width)
        fail(line, "tamanho de array inválido");
    if (!length) return (Array){NULL, 0, 0};
    void *data = bf_alloc((size_t)length * width);
    if (!data) fail(line, "memória insuficiente");
    EVENT("ALLOC", data);
    return (Array){data, length, length};
}
static inline int32_t checked_index(int32_t i, int32_t length, int line) {
    if ((uint32_t)i >= (uint32_t)length) fail(line, "índice fora dos limites");
    return i;
}

#ifdef BF_SEPARATE
extern int bf_argc;
extern char **bf_argv;
#else
static int bf_argc;
static char **bf_argv;
#endif
static int32_t arg_i32(int32_t index, int32_t fallback, int line) {
    if (index < 0) fail(line, "índice de argumento negativo");
    if (index >= bf_argc - 1) return fallback;
    const char *s = bf_argv[index + 1];
    char *end;
    errno = 0;
    long n = strtol(s, &end, 10);
    if (errno || end == s || *end || n < INT32_MIN || n > INT32_MAX)
        fail(line, "argumento inválido para i32");
    return (int32_t)n;
}

static inline Array slice_of(Array a, int32_t begin, int32_t end, size_t width, int line) {
    if (begin < 0 || begin > end || end > a.len) fail(line, "fatia fora dos limites");
    if (begin == end) return (Array){NULL, 0, 0};
    return (Array){(unsigned char *)a.data + (size_t)begin * width, end - begin, end - begin};
}

// Validate both i32 operations, even if the final sum would fit after a
// product overflow. No observer can access the destination during this call.
static inline void bf_scaled_add(Array dst, Array src, int32_t factor, int line) {
    if (dst.len != src.len) fail(line,"vetores de tamanhos diferentes");
    int32_t *a=dst.data;
    const int32_t *b=src.data;
    uint64_t bounds=0;
    for (int32_t i=0;i<dst.len;i++) {
        int64_t prod=(int64_t)b[i]*factor;
        int64_t sum=prod+a[i];
        bounds|=(uint64_t)(prod-INT32_MIN) | (uint64_t)(sum-INT32_MIN);
        a[i]=(int32_t)sum;
    }
    if (bounds>UINT32_MAX) fail(line,"overflow");
}

// Decimal conversion without locale-dependent whitespace or truncation.
// Result 1 is invalid input, 2 is outside i32.
static inline int32_t bf_parse_i32(const char *p,int32_t *out) {
    bool neg=*p=='-';
    if (neg || *p=='+') ++p;
    if (!*p) return 1;
    int64_t value=0;
    while (*p) {
        if (*p<'0' || *p>'9') return 1;
        value=value*10+(*p++-'0');
        if (value>(int64_t)INT32_MAX+neg) return 2;
    }
    *out=(int32_t)(neg ? -value : value);
    return 0;
}
