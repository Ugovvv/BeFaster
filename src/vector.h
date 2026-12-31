// A view has a stable length. Only the unique owner may grow its allocation.
static void grow(Array *a, int32_t need, size_t width, int line) {
    if (need < 0) fail(line, "capacidade negativa");
    if (need <= a->cap) return;
    int32_t next = bfcore_growth(a->cap,need);
    Array buf = allocate_array((int32_t)next, width, line);
    if (a->len) memcpy(buf.data, a->data, (size_t)a->len * width);
    COPIED((size_t)a->len * width);
    release(a->data);
    a->cap = buf.cap;
    a->data = buf.data;
}

#define VECTOR(T, S) \
static void reserve_##S(Array *a, int32_t n, int line) { grow(a, n, sizeof(T), line); } \
static void clear_##S(Array *a, int line) { a->len = 0; } \
static void truncate_##S(Array *a, int32_t n, int line) { \
    if (n < 0) fail(line, "tamanho negativo"); \
    if (n < a->len) a->len = n; \
} \
static void push_##S(Array *a, T x, int line) { \
    if (a->len == a->cap) grow(a, add_i32(a->len, 1, line), sizeof(T), line); \
    ((T *)a->data)[a->len++] = x; \
} \
static T pop_##S(Array *a, int line) { \
    if (!a->len) fail(line, "pop em vetor vazio"); \
    return ((T *)a->data)[--a->len]; \
} \
static void insert_##S(Array *a, int32_t i, T x, int line) { \
    if (i < 0 || i > a->len) fail(line, "índice fora dos limites"); \
    grow(a, add_i32(a->len, 1, line), sizeof(T), line); \
    T *p = a->data; \
    if (i<a->len) memmove(p+i+1, p+i, (size_t)(a->len-i)*sizeof(T)); \
    p[i] = x; ++a->len; \
} \
static T remove_##S(Array *a, int32_t i, int line) { \
    T *p = a->data; \
    T x = p[checked_index(i, a->len, line)]; \
    --a->len; \
    if (i<a->len) memmove(p+i, p+i+1, (size_t)(a->len-i)*sizeof(T)); \
    return x; \
} \
static void resize_##S(Array *a, int32_t n, T x, int line) { \
    grow(a,n,sizeof(T),line); \
    T *p = a->data; \
    for (int32_t i=a->len; i<n; ++i) p[i]=x; \
    a->len=n; \
} \
static void reverse_##S(Array *a, int line) { \
    T *p = a->data; \
    for (int32_t i=0; i<a->len/2; ++i) { \
        int32_t j=a->len-i-1; T x=p[i]; p[i]=p[j]; p[j]=x; \
    } \
}

VECTOR(int32_t, i32)
VECTOR(int64_t, i64)
VECTOR(bool, bool)
VECTOR(double, f64)
