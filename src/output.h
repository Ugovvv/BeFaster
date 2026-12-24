// Buffer only numeric lines in hot loops. All other writes synchronize first.
#include <unistd.h>
static char bf_buffer[65536];
static size_t bf_used;
static bool bf_terminal;
static void bf_flush(void) {
    if (bf_used) {
        if (fwrite(bf_buffer, 1, bf_used, stdout) != bf_used) {
            fputs("BeFaster: falha ao escrever stdout\n", stderr);
            _Exit(101);
        }
        bf_used = 0;
    }
}
static void bf_output_init(void) {
    bf_terminal = isatty(STDOUT_FILENO);
    if (atexit(bf_flush)) fail(0, "falha ao configurar stdout");
}
static const char pairs[] =
        "0001020304050607080910111213141516171819"
        "2021222324252627282930313233343536373839"
        "4041424344454647484950515253545556575859"
        "6061626364656667686970717273747576777879"
        "8081828384858687888990919293949596979899";
static inline void bf_number_i32(int32_t x) {
    if (bf_used + 12 > sizeof bf_buffer) bf_flush();
    uint32_t n = (uint32_t)x;
    if (x < 0) {
        n = 0u - n;
        bf_buffer[bf_used++] = '-';
    }
    // Write directly into the final buffer, with two digits per division.
    unsigned width = n < 10000 ?
        (n < 100 ? (n < 10 ? 1 : 2) : (n < 1000 ? 3 : 4)) :
        (n < 1000000 ? (n < 100000 ? 5 : 6) :
         n < 100000000 ? (n < 10000000 ? 7 : 8) : (n < 1000000000 ? 9 : 10));
    bf_used += width;
    char *p = bf_buffer + bf_used;
    bf_buffer[bf_used++] = '\n';
    while (n >= 100) {
        p -= 2;
        memcpy(p, pairs + 2 * (n % 100), 2);
        n /= 100;
    }
    if (n < 10) *--p = (char)('0' + n);
    else { p -= 2; memcpy(p, pairs + 2 * n, 2); }
    if (bf_terminal) bf_flush();
}
static inline void bf_number_i64(int64_t x) {
    // Unsigned subtraction is defined even for INT64_MIN.
    uint64_t n = x < 0 ? 0 - (uint64_t)x : (uint64_t)x;
    char digits[21], *p = digits + sizeof digits;
    *--p = '\n';
    while (n >= 100) {
        p -= 2;
        memcpy(p, pairs + 2 * (n % 100), 2);
        n /= 100;
    }
    if (n < 10) *--p = (char)('0' + n);
    else { p -= 2; memcpy(p, pairs + 2 * n, 2); }
    if (x < 0) *--p = '-';
    size_t size = (size_t)(digits + sizeof digits - p);
    if (bf_used + size > sizeof bf_buffer) bf_flush();
    memcpy(bf_buffer + bf_used, p, size);
    bf_used += size;
    if (bf_terminal) bf_flush();
}
