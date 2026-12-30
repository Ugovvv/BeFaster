// Non-moving, single-threaded heap. Only stack handles contribute roots.
// Graph edges participate in tracing, never in reference counting.
typedef struct Node Node;
struct Node {
    Node *next, *pending;
    Node **edges;
#ifndef BF_GC_EXTERNAL_EDGES
    Node *small[2];
#endif
    char *text;
    uint64_t serial;
    size_t roots;
    int32_t len, cap, value;
    bool marked;
};
static inline void unroot(Node **p) { --(*p)->roots; }
static inline Node *root(Node *n) { ++n->roots; return n; }
#define GC_ROOT Node * __attribute__((cleanup(unroot)))
static Node *bf_edge(Node *a, int32_t i, int line) {
    return a->edges[checked_index(i, a->len, line)];
}
static bool bf_has_text(Node *n, int line) { return n->text != NULL; }

uint64_t bf_new_weak(Node *node, int line);
static inline uint64_t bf_weak(Node *node, int line) {
    return node->serial ? node->serial : bf_new_weak(node,line);
}
int32_t bf_collect(int line);
int32_t bf_collect_trim(int line);
Node *bf_gc(int32_t value, int line);
Node *bf_adopt(char *s, int line);
const char *bf_copy_text(Node *n, int line);
char *bf_take_text(Node *n, int line);
void bf_link(Node *a, Node *b, int line);
void bf_unlink(Node *a, int32_t i, int line);
static inline void bf_clear_links(Node *a, int line) { a->len = 0; }
static inline int32_t bf_edges(Node *a, int line) { return a->len; }
static inline int32_t bf_value(Node *a, int line) { return a->value; }
static inline void bf_set(Node *a, int32_t x, int line) { a->value = x; }
int32_t bf_live(int line);
int64_t bf_collections(int line);
int64_t bf_reclaimed(int line);
int64_t bf_gc_bytes(int line);
int64_t bf_weak_bytes(int line);
bool bf_alive(uint64_t id, int line);
Node *bf_upgrade(uint64_t id, int line);
void bf_shutdown(void);
// GC implementation
static struct {
    Node *head;
    int64_t bytes, collections, reclaimed;
    int32_t count;
    int64_t threshold, byte_limit;
} heap = {.threshold = 64, .byte_limit = 65536};

static inline bool external_edges(Node *n) {
#ifdef BF_GC_EXTERNAL_EDGES
    return n->edges != NULL;
#else
    return n->edges != n->small;
#endif
}

static void enqueue(Node **work, Node *n) {
    if (n->marked) return;
    n->marked = true;
    n->pending = *work;
    *work = n;
}

// Weak slots are allocated lazily. A handle stores generation:slot, never
// a raw address. Retire a slot instead of wrapping its generation.
typedef struct {
    Node *node;
    uint32_t generation, next;
} WeakSlot;
static WeakSlot *slots;
static uint32_t slots_used, slots_cap, free_slot = UINT32_MAX;

// Across a table reset, every fresh slot starts above all earlier
// generations. On exhaustion keep the table and retire individual slots.
static uint32_t slots_live, generation_floor, generation_high;
int64_t bf_weak_bytes(int line) { return (int64_t)slots_cap * sizeof(WeakSlot); }
uint64_t bf_new_weak(Node *node, int line) {
    uint32_t i;
    if (free_slot != UINT32_MAX) {
        i = free_slot;
        free_slot = slots[i].next;
    } else {
        if (slots_used == slots_cap) {
            uint32_t cap = slots_cap ? slots_cap * 2 : 16;
            if (cap <= slots_cap || cap > INT32_MAX) fail(line, "limite de referências fracas");
            WeakSlot *fresh = allocate_array((int32_t)cap, sizeof(WeakSlot), line).data;
            if (slots_used) memcpy(fresh, slots, slots_used * sizeof(WeakSlot));
            COPIED(slots_used * sizeof(WeakSlot));
            release(slots);
            slots = fresh;
            slots_cap = cap;
#ifdef BF_STATS
            uint64_t size = (uint64_t)bf_weak_bytes(line);
            if (size > stats.peak_weak_bytes) stats.peak_weak_bytes = size;
#endif
        }
        i = slots_used++;
        slots[i].generation = generation_floor;
    }
    slots[i].node = node;
    node->serial = ((uint64_t)++slots[i].generation << 32) | i;
    ++slots_live;
    if (slots[i].generation > generation_high) generation_high = slots[i].generation;
    return node->serial;
}
static void expire(Node *node) {
    if (!node->serial) return;
    uint32_t i = (uint32_t)node->serial;
    slots[i].node = NULL;
    --slots_live;
    if (slots[i].generation != UINT32_MAX) {
        slots[i].next = free_slot;
        free_slot = i;
    }
}
static Node *resolve(uint64_t id) {
    uint32_t i = (uint32_t)id;
    return i < slots_used && slots[i].generation == id >> 32 ? slots[i].node : NULL;
}
static int32_t collect_impl(int line, bool trim) {
#ifdef BF_STATS
    uint64_t started = bf_time_ns();
#endif
    Node *work = NULL;
    for (Node *n = heap.head; n; n = n->next)
        if (n->roots) enqueue(&work, n);
    while (work) {
        Node *n = work;
        work = n->pending;
        n->pending = NULL;
        for (int32_t i = 0; i < n->len; ++i) enqueue(&work, n->edges[i]);
    }
    int32_t before = heap.count;
    Node **slot = &heap.head;
    while (*slot) {
        Node *n = *slot;
        if (n->marked) {
            n->marked = false;
            if (trim && bfcore_trim(n->cap,n->len)) {
                size_t bytes = (size_t)n->cap * sizeof(Node *);
                release(n->edges);
                heap.bytes -= bytes;
#ifdef BF_STATS
                stats.trimmed_bytes += bytes;
#endif
#ifdef BF_GC_EXTERNAL_EDGES
                n->edges = NULL;
                n->cap = 0;
#else
                n->edges = n->small;
                n->cap = 2;
#endif
            }
            slot = &n->next;
        } else {
            *slot = n->next;
            heap.bytes -= sizeof(Node);
            if (n->text) heap.bytes -= strlen(n->text) + 1;
            release(n->text);
            if (external_edges(n)) {
                heap.bytes -= (size_t)n->cap * sizeof(Node *);
                release(n->edges);
            }
            expire(n);
            release(n);
            --heap.count;
        }
    }
    if (trim && generation_high != UINT32_MAX && bfcore_trim((int32_t)slots_cap,(int32_t)slots_live)) {
#ifdef BF_STATS
        stats.trimmed_bytes += bf_weak_bytes(line);
#endif
        release(slots);
        slots = NULL;
        slots_used = slots_cap = 0;
        free_slot = UINT32_MAX;
        generation_floor = generation_high;
    }
#ifdef BF_STATS
    ++stats.collections;
    stats.reclaimed += before - heap.count;
#endif
    ++heap.collections;
    heap.reclaimed += before - heap.count;
    heap.threshold = bfcore_threshold(heap.count,64);
    heap.byte_limit = bfcore_threshold(heap.bytes,65536);
#ifdef BF_STATS
    uint64_t elapsed = bf_time_ns() - started;
    stats.pause_total_ns += elapsed;
    pauses[(stats.collections - 1) % PAUSE_WINDOW] = elapsed;
    if (elapsed > pause_max) pause_max = elapsed;
#endif
    return before - heap.count;
}

int32_t bf_collect(int line) { return collect_impl(line,false); }
int32_t bf_collect_trim(int line) { return collect_impl(line,true); }

Node *bf_gc(int32_t value, int line) {
    if (heap.count >= heap.threshold || heap.bytes >= heap.byte_limit) bf_collect(line);
    if (heap.count == INT32_MAX) fail(line, "limite do GC");
    Node *n = bf_alloc(sizeof(Node));
    if (!n) fail(line, "memória insuficiente");
    EVENT("ALLOC", n);
    *n = (Node){.value=value, .next=heap.head};
#ifndef BF_GC_EXTERNAL_EDGES
    n->edges = n->small;
    n->cap = 2;
#endif
    heap.head = n;
    ++heap.count;
#ifdef BF_STATS
    if ((uint64_t)heap.count > stats.peak_nodes) stats.peak_nodes = heap.count;
#endif
    heap.bytes += sizeof(Node);
    return n;
}
Node *bf_adopt(char *s, int line) {
    Node *n = bf_gc(0, line);
    n->text = s;
    heap.bytes += strlen(s) + 1;
    return n;
}
const char *bf_copy_text(Node *n, int line) {
    if (!n->text) fail(line, "nó sem String");
    return n->text;
}
char *bf_take_text(Node *n, int line) {
    if (!n->text) fail(line, "nó sem String");
    char *text = n->text;
    n->text = NULL;
    heap.bytes -= strlen(text) + 1;
    return text;
}
void bf_link(Node *a, Node *b, int line) {
    if (a->len == a->cap) {
        int32_t cap = add_i32(a->cap, a->cap / 2 + 2, line);
        Node **edges = allocate_array(cap, sizeof(Node *), line).data;
        if (a->len) memcpy(edges, a->edges, (size_t)a->len * sizeof(Node *));
        COPIED((size_t)a->len * sizeof(Node *));
        if (external_edges(a)) {
            release(a->edges);
            heap.bytes -= (size_t)a->cap * sizeof(Node *);
        }
        heap.bytes += (size_t)cap * sizeof(Node *);
        a->cap = cap;
        a->edges = edges;
    }
    a->edges[a->len++] = b;
}
void bf_unlink(Node *a, int32_t i, int line) {
    checked_index(i, a->len, line);
    --a->len;
    memmove(a->edges+i, a->edges+i+1, (size_t)(a->len-i) * sizeof(Node *));
}
int32_t bf_live(int line) { return heap.count; }
int64_t bf_collections(int line) { return heap.collections; }
int64_t bf_reclaimed(int line) { return heap.reclaimed; }
int64_t bf_gc_bytes(int line) { return heap.bytes; }
bool bf_alive(uint64_t id, int line) { return resolve(id) != NULL; }
Node *bf_upgrade(uint64_t id, int line) {
    Node *n = resolve(id);
    if (!n) fail(line, "referência fraca expirada");
    return n;
}

void bf_shutdown(void) {
    if (heap.count) bf_collect(0);
    release(slots);
}
