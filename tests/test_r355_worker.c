#define _GNU_SOURCE
#include "native_crash_r321.h"
#include "native_crash_worker_r355.h"
#include <assert.h>
#include <signal.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
#include <unistd.h>
static volatile unsigned sink;
/* Indirect call and post-call use prevent tail recursion elimination. */
static void exhaust(unsigned n);
static void (*volatile next)(unsigned)=exhaust;
static void exhaust(unsigned n){volatile unsigned char block[4096];for(unsigned i=0;i<sizeof block;i+=64)block[i]=(unsigned char)n;next(n+1);sink+=block[n%4096];}
static void *worker(void *arg){
    stack_t s;assert(sigaltstack(NULL,&s)==0);assert(!(s.ss_flags&SS_DISABLE)&&s.ss_size>=65536);
    if(arg==(void *)1)exhaust(0);
    if(arg==(void *)2){void *p=mmap(NULL,4096,PROT_NONE,MAP_PRIVATE|MAP_ANONYMOUS,-1,0);assert(p!=MAP_FAILED);*(volatile char*)p=1;}
    return arg;
}
int main(int argc,char **argv){assert(argc==3);int status=zt_crash_supervise();if(status>=0)return status;
    zt_crash_init("R355-test");unsigned role=(unsigned)atoi(argv[1]);pthread_attr_t attr;assert(!pthread_attr_init(&attr));assert(!pthread_attr_setstacksize(&attr,128*1024));
    pthread_t t;void *result;unsigned mode=(unsigned)atoi(argv[2]);
    if(!mode){for(unsigned i=0;i<128;i++){assert(!zt_crash_worker_create(&t,&attr,worker,(void *)3,role));assert(!pthread_join(t,&result)&&result==(void *)3);}zt_crash_finish(0);return 0;}
    assert(!zt_crash_worker_create(&t,&attr,worker,(void *)(uintptr_t)mode,role));pthread_join(t,NULL);return 9;
}
