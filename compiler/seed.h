// Native primitives for the bootstrap subset. No compiler or interpreter.
#include "../src/runtime.h"
#include "../src/text.h"
#define seed_at(a,i) (((int32_t *)(a).data)[checked_index((i),(a).len,__LINE__)])
#define seed_count(a) ((a).len)
#define seed_values(...) ((Array){(int32_t[]){__VA_ARGS__},(int32_t)(sizeof((int32_t[]){__VA_ARGS__})/sizeof(int32_t)),0})
#define seed_zeros(n) ((Array){(int32_t[n]){0},(n),0})
#define seed_bytes(s) bf_text_bytes(s,__LINE__)
#define seed_byte(s,i) bf_text_byte(s,i,__LINE__)
#define seed_substring(s,a,b) bf_text_substring(s,a,b,__LINE__)
#define seed_argument(i,s) bf_text_argument(i,s,__LINE__)
#define seed_read_file(s) bf_text_read(s,__LINE__)
#define seed_starts_with(a,b) bf_text_starts(a,b,__LINE__)
#define seed_write(s) fputs(s,stdout)
#define seed_assert(x) do{if(!(x))fail(__LINE__,"seed assertion");}while(0)
static int32_t v_main(void);
int main(int argc, char **argv) { bf_argc=argc; bf_argv=argv; return v_main(); }
