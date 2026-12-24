// Avoid inheriting Python's RSS high-water mark across fork/exec.
#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <sys/resource.h>
#include <sys/wait.h>
#include <unistd.h>
int main(int argc, char **argv) {
    if(argc<2) return 2;
    struct timespec a,b;
    struct rusage usage;
    int status;
    if(clock_gettime(CLOCK_MONOTONIC,&a)) return 2;
    pid_t pid=fork();
    if(pid==0) { execv(argv[1],argv+1); _exit(127); }
    if(pid<0 || wait4(pid,&status,0,&usage)<0 || clock_gettime(CLOCK_MONOTONIC,&b)) return 2;
    if(!WIFEXITED(status) || WEXITSTATUS(status)) return 1;
    fprintf(stderr,"\n%lld %ld\n",1000000000LL*(b.tv_sec-a.tv_sec)+b.tv_nsec-a.tv_nsec,usage.ru_maxrss);
}
