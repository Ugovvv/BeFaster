// One specialization per callback allows inlining in the hot loop.

// Stripes of fixed-size blocks balance uneven predicates without shared writes.
typedef struct {
    int64_t start, end, step;
    int64_t total;
} Stripe_CALLBACK;
static void *stripe_CALLBACK(void *arg) {
    Stripe_CALLBACK *s = arg;
    int64_t count = 0;
    for (int64_t begin = s->start; begin < s->end; begin += s->step) {
        int64_t end = begin + 2048 < s->end ? begin + 2048 : s->end;
        for (int32_t i = (int32_t)begin; i < (int32_t)end; ++i)
            count += CALLBACK(i);
    }
    s->total = count;
    return NULL;
}
static int64_t parallel_CALLBACK(int32_t start, int32_t end, int32_t workers,
                              int line) {
    if (workers < 1 || workers > 64) fail(line, "esperava 1 a 64 threads");
    if (end <= start) return 0;
    int64_t len = (int64_t)end - start;
    if (len > INT32_MAX) fail(line, "intervalo paralelo grande demais");
    int64_t chunks = (len + 2047) / 2048;
    if (workers > chunks) workers = (int32_t)chunks;
    Stripe_CALLBACK jobs[64];
    pthread_t threads[64];
    for (int i = 0; i < workers; ++i) {
        jobs[i] = (Stripe_CALLBACK){(int64_t)start + i * 2048, end, workers * 2048, 0};
        if (i && pthread_create(&threads[i], NULL, stripe_CALLBACK, &jobs[i]))
            fail(line, "falha ao iniciar thread");
    }
    stripe_CALLBACK(&jobs[0]);
    int64_t result = jobs[0].total;
    for (int i = 1; i < workers; ++i) {
        if (pthread_join(threads[i], NULL)) fail(line, "falha ao aguardar thread");
        result += jobs[i].total;
    }
    return result;
}
