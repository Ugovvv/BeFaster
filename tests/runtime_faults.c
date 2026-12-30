// Isolate nondeterministic system failures without modifying the runtime.
#define _POSIX_C_SOURCE 200809L
#include <assert.h>
#include <stddef.h>
#include <pthread.h>
#include "../src/runtime.h"
_Static_assert(sizeof(Array)==sizeof(void*)+8, "Array layout");
_Static_assert(offsetof(Array,len)==sizeof(void*), "length offset");
_Static_assert(offsetof(Array,cap)==sizeof(void*)+4, "capacity offset");
#undef bf_alloc
static int deny_alloc;
#define bf_alloc(n) (deny_alloc ? NULL : malloc(n))
#include "../src/text.h"
static int remaining;
static int limited_create(pthread_t *t,const pthread_attr_t *attr,void *(*fn)(void *),void *arg) {
    if (!remaining) return EAGAIN;
    --remaining;
    return pthread_create(t,attr,fn,arg);
}
#define pthread_create limited_create
static int32_t plus_one(int32_t x) { return x+1; }
#include "../src/tasks.h"
int main(void) {
    char *s=NULL;
    int32_t out=41;
    deny_alloc=1;
    assert(bf_text_try_clone("abc",&s)==15 && !s);
    assert(bf_text_try_read("tests/results13.bfster",&s)==15 && !s);
    deny_alloc=0;
    assert(bf_text_try_write("/dev/full","abc",&out)==16 && out==41);
    assert(bf_task_try_pool(1,&out)==25 && !pool.count && out==41);
    for(int before=1;before<5;++before){
        remaining=before;
        assert(bf_task_try_pool(5,&out)==25 && out==41);
        assert(!pool.count && !pool.stop && !pool.first && !pool.last);
    }
    remaining=2;
    assert(!bf_task_try_pool(2,&out) && out==2);
    Channel *c=bf_task_channel(2,0);
    assert(bf_task_spawn(c,40,plus_one,0));
    assert(!bf_task_receive(c,-1,&out) && out==41);
    bf_pool_shutdown();
    assert(!pool.count && !pool.stop);
    bf_task_drop(&c);
    c=bf_task_channel(2,0);
    assert(bf_task_send(c,19,0));
    // No running worker. Only this test can publish the head.
    c->slots[0].ready=false;
    assert(bf_task_receive(c,0,&out)==21 && out==41 && c->count==1);
    assert(bf_task_receive(c,2,&out)==21 && out==41 && c->count==1);
    c->slots[0].ready=true;
    assert(bf_task_receive(c,0,&out)==0 && out==19 && !c->count);
    assert(bf_task_receive(c,-1,&out)==20 && out==19);
    bf_task_drop(&c);
    puts("runtime fault injection OK");
}
