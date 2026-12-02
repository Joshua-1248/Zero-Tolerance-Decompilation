/* Linked CPU fixtures: long, valid terminated streams; synthetic inputs only. */
#include "native_m68k_rt_r158.h"
#include <assert.h>
#include <inttypes.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
extern void f_000422(ZTCpu *);
extern void f_0023F0(ZTCpu *);
static unsigned count, goal, animation;
static uintptr_t lo=UINTPTR_MAX,hi;
static uint64_t hash=1469598103934665603ull;
static uint32_t rd(ZTCpu *c,uint32_t a,unsigned size){
    (void)c;
    if(!animation){assert(size==1&&a>=0x400000&&a<=0x400000+goal);return a==0x400000+goal?0:32+(a%95);}
    assert(size==2);
    if(a==0x600000)return 0;
    assert(a>=0x400000&&a<=0x400000+4*goal);
    unsigned i=(a-0x400000)/2;
    if(i==2*goal-1)return 0xffff;
    if(i==2*goal)return 0x1234;
    return i%2?2:0x3456;
}
static void wr(ZTCpu *c,uint32_t a,uint32_t v,unsigned size){
    (void)c;volatile unsigned char marker=0; uintptr_t sp=(uintptr_t)&marker;
    assert(size==2);
    if(animation&&a==0x600004){assert(v==0x1234);return;}
    assert(a==(animation?0x500002:0xc00000));
    if(sp<lo)lo=sp;
    if(sp>hi)hi=sp;
    count++;
    hash=(hash^v)*1099511628211ull;
}
int main(int argc,char **argv){
    assert(argc==3);animation=!strcmp(argv[1],"animation");assert(animation||!strcmp(argv[1],"text"));goal=strtoul(argv[2],0,10);assert(goal>0&&goal<=100000);
    ZTCpu c={0};c.io_read=rd;c.io_write=wr;c.step_limit=UINT64_MAX;c.a[7]=0xfff000;
    if(animation){c.a[0]=0x600000;c.a[1]=0x500000;c.a[2]=0x400000;c.d[0]=2;f_0023F0(&c);assert(c.a[2]==0x400000+4*goal+2);}
    else{c.a[0]=0x400000;c.a[4]=0xc00000;f_000422(&c);assert(c.a[0]==0x400000+goal);}
    assert(count==goal&&!c.fault&&c.a[7]==0xfff004);
    printf("PASS %s count=%u steps=%" PRIu64 " cycles=%" PRId64 " hash=%016" PRIx64 " d0=%x d2=%x flags=%u%u%u%u%u stack_span=%" PRIuPTR "\n",argv[1],count,c.steps,c.cycles,hash,c.d[0],c.d[2],c.x,c.n,c.z,c.v,c.cf,hi-lo);
}
