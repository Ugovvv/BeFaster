static int32_t bf_text_bytes(const char *s, int line) {
    size_t len = strlen(s);
    if (len > INT32_MAX) fail(line,"texto longo demais");
    return (int32_t)len;
}
static int32_t bf_text_chars(const char *s, int line) {
    int32_t len=bf_text_bytes(s,line);
    int32_t n=0;
    for (int32_t i=0;i<len;++i) n+=((unsigned char)s[i]&192)!=128;
    return n;
}
static int32_t bf_text_byte(const char *s, int32_t i, int line) {
    return (unsigned char)s[checked_index(i,bf_text_bytes(s,line),line)];
}
static bool bf_text_contains(const char *s, const char *part, int line) {
    return strstr(s,part) != NULL;
}
static bool bf_text_starts(const char *s, const char *part, int line) {
    return strncmp(s,part,strlen(part)) == 0;
}
static bool bf_text_ends(const char *s, const char *part, int line) {
    size_t n=strlen(s), m=strlen(part);
    return m<=n && !memcmp(s+(n-m),part,m);
}
// Result operations commit the output only after all fallible work succeeds.
static int32_t bf_text_try_concat(const char *a,const char *b,char **out) {
    size_t n=strlen(a), m=strlen(b);
    if (n>INT32_MAX || m>INT32_MAX-n) return 12;
    char *s=bf_alloc(n+m+1);
    if (!s) return 15;
    EVENT("ALLOC",s);
    COPIED(n+m+1);
    memcpy(s,a,n);
    memcpy(s+n,b,m+1);
    *out=s;
    return 0;
}
static char *bf_text_concat(const char *a,const char *b,int line) {
    char *s=NULL;
    int32_t err=bf_text_try_concat(a,b,&s);
    if (err) fail(line,err==15 ? "memória insuficiente" : "texto longo demais");
    return s;
}

static bool bf_utf8(const unsigned char *s,size_t n) {
    for (size_t i=0;i<n;) {
        // Skip groups of eight ASCII bytes without crossing the buffer.
        if (n-i>=8) {
            uint64_t w;
            memcpy(&w,s+i,sizeof w);
            const uint64_t high=UINT64_C(0x8080808080808080);
            if (!(w&high) && !((w-UINT64_C(0x0101010101010101))&~w&high)) {
                i+=8;
                continue;
            }
        }
        unsigned c=s[i++];
        if (!c) return false;
        if (c<128) continue;
        if (c<194 || c>244) return false;
        unsigned k=c<224 ? 1 : c<240 ? 2 : 3;
        if (n-i<k) return false;
        if ((c==224 && s[i]<160) || (c==237 && s[i]>=160) ||
            (c==240 && s[i]<144) || (c==244 && s[i]>=144)) return false;
        while (k--) if ((s[i++] & 192)!=128) return false;
    }
    return true;
}
static char *bf_text_argument(int32_t i,const char *fallback,int line) {
    if (i<0) fail(line,"índice de argumento negativo");
    const char *s=i<bf_argc-1 ? bf_argv[i+1] : fallback;
    if (!bf_utf8((const unsigned char*)s,strlen(s))) fail(line,"argumento não é UTF-8");
    return copy_text(s,line);
}
// Stable error numbers; errno values are platform-specific.
static int32_t bf_text_try_read_limit(const char *path,int32_t limit,char **out) {
    if(limit<0)return 17;
    FILE *f=fopen(path,"rb");
    if(!f) return errno==ENOENT ? 10 : 11;
    if(fseek(f,0,SEEK_END)){fclose(f);return 12;}
    long n=ftell(f);
    if(n<0 || n>INT32_MAX){fclose(f);return 12;}
    if(n>limit){fclose(f);return 17;}
    if(fseek(f,0,SEEK_SET)){fclose(f);return 12;}
    char *s=bf_alloc((size_t)n+1);
    if(!s){fclose(f);return 15;}
    EVENT("ALLOC",s);
    size_t got=fread(s,1,(size_t)n,f);
    bool ok=got==(size_t)n && fgetc(f)==EOF && !ferror(f);
    if(fclose(f) || !ok){release(s);return 13;}
    if(!bf_utf8((const unsigned char*)s,got)){release(s);return 14;}
    s[got]=0;
    *out=s;
    return 0;
}
static int32_t bf_text_try_read(const char *path,char **out) {
    return bf_text_try_read_limit(path,INT32_MAX,out);
}
static int32_t bf_text_try_clone(const char *src,char **out) {
    size_t n=strlen(src)+1;
    if(n-1>INT32_MAX)return 12;
    char *s=bf_alloc(n);
    if(!s)return 15;
    EVENT("ALLOC",s);
    COPIED(n);
    *out=memcpy(s,src,n);
    return 0;
}
static int32_t bf_text_try_save(const char *path,const char *s,const char *mode,int32_t *out){
    size_t n=strlen(s);
    if(n>INT32_MAX)return 12;
    FILE *f=fopen(path,mode);
    if(!f)return 11;
    // Resume only a progressing short transfer without an error indicator.
    // An error can leave a prefix on disk. Never retry the whole append.
    size_t written=0;
    while(written<n) {
        size_t part=fwrite(s+written,1,n-written,f);
        if(!part || ferror(f)){fclose(f);return 16;}
        written+=part;
    }
    if(fclose(f))return 16;
    *out=(int32_t)n;
    return 0;
}
static int32_t bf_text_try_write(const char *path,const char *s,int32_t *out){
    return bf_text_try_save(path,s,"wb",out);
}
static int32_t bf_text_try_append(const char *path,const char *s,int32_t *out){
    return bf_text_try_save(path,s,"ab",out);
}
static char *bf_text_read(const char *path,int line){
    char *data=NULL;
    int err=bf_text_try_read(path,&data);
    if(err==10 || err==11) fail(line,"falha ao abrir arquivo");
    if(err==15) fail(line,"memória insuficiente");
    if(err)fail(line,"erro de leitura ou UTF-8 inválido");
    return data;
}
static bool bf_text_write(const char *path,const char *s,int line) {
    int32_t out;
    return bf_text_try_write(path,s,&out)==0;
}
static bool bf_text_append(const char *path,const char *s,int line) {
    int32_t out;
    return bf_text_try_append(path,s,&out)==0;
}
static int32_t bf_text_try_substring(const char *s,int32_t start,int32_t end,char **out) {
    if (start<0 || start>end || (size_t)end>strlen(s) ||
        (s[start]&192)==128 || (s[end]&192)==128) return 18;
    size_t n=(size_t)(end-start);
    char *p=bf_alloc(n+1);
    if (!p) return 15;
    EVENT("ALLOC",p);
    memcpy(p,s+start,n);
    COPIED(n);
    p[n]=0;
    *out=p;
    return 0;
}
static char *bf_text_substring(const char *s,int32_t start,int32_t end,int line) {
    char *p=NULL;
    int32_t err=bf_text_try_substring(s,start,end,&p);
    if (err) fail(line,err==15 ? "memória insuficiente" : "fatia UTF-8 inválida");
    return p;
}
static inline unsigned bf_is_word(unsigned char c) {
    return (c!=32) & ((unsigned)(c-9)>4);
}
