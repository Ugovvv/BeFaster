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
// Block the only worker without using sleeps. Force queued head, middle,
// tail, a wrapped ring, and a claimed job to coexist.
static pthread_mutex_t gate=PTHREAD_MUTEX_INITIALIZER;
static pthread_cond_t changed=PTHREAD_COND_INITIALIZER;
static int entered,allow;
static int32_t blocked(int32_t n){
    pthread_mutex_lock(&gate);
    entered=1;
    pthread_cond_signal(&changed);
    while(!allow) pthread_cond_wait(&changed,&gate);
    pthread_mutex_unlock(&gate);
    return n;
}
static void interleaved(void){
    int32_t out=0;
    remaining=1;
    assert(!bf_task_try_pool(1,&out) && out==1);
    Channel *a=bf_task_channel(4,0), *b=bf_task_channel(3,0);
    for(int pass=0;pass<128;pass++){
        pthread_mutex_lock(&gate);
        allow=entered=0;
        assert(bf_task_spawn(a,pass,blocked,0));
        while(!entered) pthread_cond_wait(&changed,&gate);
        pthread_mutex_unlock(&gate);
        assert(bf_task_spawn(a,1,plus_one,0));
        assert(bf_task_spawn(b,2,plus_one,0));
        assert(bf_task_spawn(a,3,plus_one,0));
        assert(bf_task_spawn(b,4,plus_one,0));
        assert(bf_task_spawn(a,5,plus_one,0));
        assert(!bf_task_send(a,9,0));
        assert(bf_task_cancel(a,0)==3 && bf_task_cancel(a,0)==0);
        assert(bf_task_spawn(b,6,plus_one,0));
        assert(bf_task_receive(a,0,&out)==21);
        pthread_mutex_lock(&gate);
        allow=1;
        pthread_cond_signal(&changed);
        pthread_mutex_unlock(&gate);
        assert(!bf_task_receive(a,-1,&out) && out==pass);
        for(int i=0;i<3;i++){
            assert(bf_task_receive(a,-1,&out)==22);
            assert(!bf_task_receive(b,-1,&out) && out==3+2*i);
        }
        assert(bf_task_send(a,8,0) && bf_task_await(a,0)==8);
    }
    bf_task_drop(&a);
    bf_task_drop(&b);
    bf_pool_shutdown();
}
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
    interleaved();
    puts("runtime fault injection OK");
}
