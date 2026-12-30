// Deterministic stdio fault injection. No changes to production dispatch.
#define BF_STATS
#include "../src/runtime.h"
#include <assert.h>

static size_t pos, length, chunk, stop;
static int opens, closes, broken, close_error, alloc_fail, read_short, extra;
static char data[128];
static FILE *start(const char *path, const char *mode) {
    ++opens;
    pos = *mode=='a' ? length : 0;
    if (*mode=='w') length=0;
    return stdout; // opaque sentinel, never passed to real stdio
}
static size_t send_part(const char *s,size_t one,size_t count,FILE *f) {
    assert(f==stdout && one==1 && count>0);
    if (pos==stop) return 0;
    if (count>chunk) count=chunk;
    if (count>stop-pos) count=stop-pos;
    assert(pos+count<=sizeof data);
    memcpy(data+pos,s,count);
    length=pos+=count;
    return count;
}
static size_t read_part(char *s,size_t one,size_t count,FILE *f) {
    assert(f==stdout && one==1 && count==length);
    if(read_short && count) --count;
    memcpy(s,data,count);
    return count;
}
static int finish(FILE *f) { assert(f==stdout); ++closes; return close_error; }
#define fopen start
#define fwrite send_part
#define fread read_part
#define fclose finish
#define fseek(f,a,b) 0
#define ftell(f) ((long)length)
#define fgetc(f) (extra ? 'x' : EOF)
#define ferror(f) broken
#define bf_alloc(n) (alloc_fail ? NULL : bf_alloc(n))
#include "../src/text.h"

int main(void) {
    int32_t out;
    const char *payload="abcdefghi";
    for (chunk=1;chunk<=10;++chunk) {
        for (stop=0;stop<=9;++stop) {
            out=-1;
            int err=bf_text_try_write("x",payload,&out);
            assert(err==(stop==9 ? 0 : 16));
            assert(out==(stop==9 ? 9 : -1));
            assert(length==stop && !memcmp(data,payload,stop));
        }
    }
    chunk=2;stop=sizeof data;
    assert(!bf_text_try_append("x",payload,&out) && out==9);
    assert(length==18 && !memcmp(data,"abcdefghiabcdefghi",18));
    out=-1;broken=1;
    assert(bf_text_try_append("x",payload,&out)==16 && out==-1 && length==20);
    broken=0;close_error=1;
    assert(bf_text_try_write("x",payload,&out)==16 && out==-1);
    char *s=data;
    for(int i=0;i<4;++i) {
        close_error=i==0;broken=i==1;read_short=i==2;extra=i==3;
        assert(bf_text_try_read("x",&s)==13 && s==data && !stats.live);
    }
    extra=0;alloc_fail=1;
    assert(bf_text_try_read_limit("x",8,&s)==17 && s==data);
    assert(bf_text_try_read_limit("x",9,&s)==15 && s==data);
    assert(bf_text_try_substring("a",0,1,&s)==15 && s==data);
    assert(bf_text_try_concat("a","b",&s)==15 && s==data);
    assert(bf_text_try_clone("a",&s)==15 && s==data);
    alloc_fail=0;
    assert(!bf_text_try_read_limit("x",9,&s) && !strcmp(s,payload));
    release(s);
    assert(opens==closes && !stats.live && stats.allocs==stats.drops);
    puts("partial transfers, reads, close, allocation and cleanup OK");
}
