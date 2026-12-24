// Same implementation, directly callable from C. Isolates frontend overhead.
#include "../../src/runtime.h"
#include "../../src/matrix.h"
int main(int argc, char **argv) {
    if(argc!=2) return 2;
    int n=atoi(argv[1]);
    if(n!=224 && n!=385) return 2;
    Array a=allocate_array(n*n,4,0),b=allocate_array(n*n,4,0),c=allocate_array(n*n,4,0);
    for(int i=0;i<n*n;i++){
        ((int32_t*)a.data)[i]=i%7;
        ((int32_t*)b.data)[i]=i%5;
    }
    bf_matmul(c,a,b,n,n,n,0);
    int sum=0;
    for(int i=0;i<n*n;i++) sum+=((int32_t*)c.data)[i];
    printf("%d\n",sum);
    release(a.data); release(b.data); release(c.data);
}
