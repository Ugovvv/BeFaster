// Exercise generation exhaustion without billions of allocations.
#define BF_STATS
#include "../src/runtime.h"
#include "../compiler/policy.inc"
#include "../src/gc.h"
#include <assert.h>

int main(void) {
    Node *a=root(bf_gc(1,1));
    Node *b=root(bf_gc(2,1));
    for(int i=0;i<512;++i) bf_link(a,b,1);
    assert(!bf_collect_trim(1) && a->len==512);
    bf_clear_links(a,1);
    assert(!bf_collect_trim(1) && !external_edges(a));
    bf_link(a,b,1);
    assert(bf_edge(a,0,1)==b);
    uint64_t stale=bf_weak(b,1);
    bf_clear_links(a,1);
    unroot(&b);
    assert(bf_collect_trim(1)==1 && !bf_alive(stale,1));
    // First reuse advances a slot farther than its neighbors.
    for(int pass=0;pass<3;pass++){
        uint64_t ids[256];
        for(int i=0;i<256;i++) {
            Node *n=bf_gc(i,1);
            bf_link(a,n,1);
            ids[i]=bf_weak(n,1);
            assert(!bf_alive(stale,1) && bf_alive(ids[i],1));
        }
        stale=ids[0];
        bf_clear_links(a,1);
        assert(bf_collect_trim(1)==256 && !bf_weak_bytes(1));
        for(int i=0;i<256;i++) assert(!bf_alive(ids[i],1));
    }
    generation_floor=UINT32_MAX-1;
    for(int i=0;i<256;i++){
        Node *n=bf_gc(i,1);
        bf_link(a,n,1);
        stale=bf_weak(n,1);
        assert((stale>>32)==UINT32_MAX);
    }
    bf_clear_links(a,1);
    assert(bf_collect_trim(1)==256 && bf_weak_bytes(1)>0);
    uint64_t current=bf_weak(a,1);
    assert(current!=stale && !bf_alive(stale,1) && bf_alive(current,1));
    unroot(&a);
    bf_shutdown();
    assert(stats.allocs==stats.drops && !stats.live);
    puts("weak generation and edge capacity OK");
}
