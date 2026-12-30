#include <pthread.h>
#include <time.h>
// Single submitting thread. Workers receive copied scalars only. Ring entries
// remain owned by their channel until completion, including on early return.
typedef struct Job {
    int32_t (*fn)(int32_t);
    int32_t value;
    bool ready,cancelled;
    struct Job *next;
} Job;
typedef struct { int32_t capacity,head,count; Job slots[]; } Channel;
static struct {
    pthread_mutex_t lock;
    pthread_cond_t jobs,done;
    pthread_t workers[64];
    int count;
    bool stop;
    Job *first,*last;
} pool = {.lock=PTHREAD_MUTEX_INITIALIZER,.jobs=PTHREAD_COND_INITIALIZER,.done=PTHREAD_COND_INITIALIZER};

static void *bf_worker(void *unused) {
    (void)unused;
    pthread_mutex_lock(&pool.lock);
    for (;;) {
        while (!pool.first && !pool.stop) pthread_cond_wait(&pool.jobs,&pool.lock);
        if (!pool.first) break;
        Job *job=pool.first;
        pool.first=job->next;
        if (!pool.first) pool.last=NULL;
        pthread_mutex_unlock(&pool.lock);
        int32_t result=job->fn(job->value);
        pthread_mutex_lock(&pool.lock);
        job->value=result;
        job->ready=true;
        pthread_cond_signal(&pool.done);
    }
    pthread_mutex_unlock(&pool.lock);
    return NULL;
}
static void bf_pool_shutdown(void);
static int32_t bf_task_try_pool(int32_t n,int32_t *out) {
    if (n<1 || n>64 || (pool.count && pool.count!=n)) return 24;
    while (pool.count<n) {
        if (pthread_create(&pool.workers[pool.count],NULL,bf_worker,NULL)) {
            // No submissions are possible until this single producer returns.
            // Reap any partial pool before allowing a retry at a different size.
            bf_pool_shutdown();
            return 25;
        }
        ++pool.count;
    }
    *out=pool.count;
    return 0;
}
static void bf_task_pool(int32_t n,int line) {
    int32_t count;
    int err=bf_task_try_pool(n,&count);
    if(err==24)fail(line,"pool requer tamanho fixo entre 1 e 64");
    if(err)fail(line,"falha ao iniciar pool");
}
static void bf_pool_shutdown(void) {
    pthread_mutex_lock(&pool.lock);
    pool.stop=true;
    pthread_cond_broadcast(&pool.jobs);
    pthread_mutex_unlock(&pool.lock);
    for(int i=0;i<pool.count;i++) if (pthread_join(pool.workers[i],NULL)) fail(0,"falha ao encerrar pool");
    pool.count=0;
    pool.stop=false;
}
static Channel *bf_task_channel(int32_t n,int line) {
    if (n<1 || (size_t)n>(SIZE_MAX-sizeof(Channel))/sizeof(Job)) fail(line,"capacidade inválida");
    Channel *ch=bf_alloc(sizeof(Channel)+(size_t)n*sizeof(Job));
    if(!ch) fail(line,"memória insuficiente");
    EVENT("ALLOC",ch);
    ch->capacity=n;
    ch->head=ch->count=0;
    return ch;
}
static bool bf_task_spawn(Channel *ch,int32_t x,int32_t (*f)(int32_t),int line) {
    if (ch->count==ch->capacity) return false;
    if (f && !pool.count) bf_task_pool(4,line);
    Job *slot=&ch->slots[((int64_t)ch->head+ch->count++)%ch->capacity];
    *slot=(Job){.value=x,.fn=f,.ready=!f};
    if(f) {
        pthread_mutex_lock(&pool.lock);
        if(pool.last) pool.last->next=slot;
        else pool.first=slot;
        pool.last=slot;
        pthread_cond_signal(&pool.jobs);
        pthread_mutex_unlock(&pool.lock);
    }
    return true;
}
static bool bf_task_send(Channel *ch,int32_t x,int line) { return bf_task_spawn(ch,x,NULL,line); }
static int32_t bf_task_pending(Channel *ch,int line) { return ch->count; }
// Cancellation affects only jobs that have not been claimed by workers.
// Disconnect them under the same mutex as dequeue. Completed slots remain
// in submission order until consumed, so no worker can observe freed storage.
static int32_t bf_task_cancel(Channel *ch,int line) {
    (void)line;
    pthread_mutex_lock(&pool.lock);
    for(int32_t i=0;i<ch->count;i++){
        Job *slot=&ch->slots[((int64_t)i+ch->head)%ch->capacity];
        if(!slot->ready) slot->cancelled=true;
    }
    int32_t removed=0;
    Job **link=&pool.first;
    pool.last=NULL;
    while(*link){
        Job *slot=*link;
        if(slot->cancelled){
            *link=slot->next;
            slot->ready=true;
            ++removed;
        }else{
            pool.last=slot;
            link=&slot->next;
        }
    }
    for(int32_t i=0;i<ch->count;i++){
        Job *slot=&ch->slots[((int64_t)i+ch->head)%ch->capacity];
        if(!slot->ready) slot->cancelled=false;
    }
    pthread_mutex_unlock(&pool.lock);
    return removed;
}
static int32_t bf_task_receive(Channel *ch,int32_t timeout,int32_t *out){
    if(timeout < -1)return 23;
    if(!ch->count)return 20;
    Job *slot=&ch->slots[ch->head];
    struct timespec until={0};
    if(timeout>0){
        if(clock_gettime(CLOCK_REALTIME,&until))return 26;
        until.tv_sec+=timeout/1000;
        until.tv_nsec+=(timeout%1000)*1000000L;
        if(until.tv_nsec>=1000000000L){++until.tv_sec;until.tv_nsec-=1000000000L;}
    }
    pthread_mutex_lock(&pool.lock);
    while(!slot->ready) {
        int err=timeout==0 ? ETIMEDOUT : timeout<0 ? pthread_cond_wait(&pool.done,&pool.lock)
            : pthread_cond_timedwait(&pool.done,&pool.lock,&until);
        if(err && !slot->ready){pthread_mutex_unlock(&pool.lock);return err==ETIMEDOUT ? 21 : 26;}
    }
    bool cancelled=slot->cancelled;
    if(!cancelled)*out=slot->value;
    pthread_mutex_unlock(&pool.lock);
    ch->head=(ch->head+1)%ch->capacity;
    --ch->count;
    return cancelled ? 22 : 0;
}
static int32_t bf_task_await(Channel *ch,int line){
    int32_t v;
    int error=bf_task_receive(ch,-1,&v);
    if(error==20)fail(line,"canal vazio");
    if(error)fail(line,"tarefa cancelada ou falha de espera");
    return v;
}
static void bf_task_drop(Channel **ch){
    int32_t ignored;
    while((*ch)->count) {
        int error=bf_task_receive(*ch,-1,&ignored);
        if(error && error!=22)fail(0,"falha ao drenar canal");
    }
    release(*ch);
}
