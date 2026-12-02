/* Actual linked generated CPU, synthetic bus; stop on first post-loop instruction. */
#include "native_m68k_rt_r158.h"
#include <assert.h>
#include <inttypes.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
extern void f_000C0C(ZTCpu *);
extern void f_00BA00(ZTCpu *);
static unsigned goal, fill, count;
static uintptr_t lo=UINTPTR_MAX,hi;
static uint64_t hash=1469598103934665603ull;
static uint32_t rd(ZTCpu *c,uint32_t a,unsigned size){
    (void)c;assert(!fill&&size==2&&a>=0x400000&&a<0x400000+2*goal);
    return (a>>1)^0xa5a5;
}
static void wr(ZTCpu *c,uint32_t a,uint32_t v,unsigned size){
    (void)c;volatile unsigned char marker=0;uintptr_t sp=(uintptr_t)&marker;
    assert(size==2);
    if(fill){assert(a==0x500000+count*2);assert(v==(count%2?0x5678:0x1234));}
    else{assert(a==0xc00000);assert(v==(((0x400000>>1)+count)^0xa5a5)%65536);}
    if(sp<lo)lo=sp;
    if(sp>hi)hi=sp;
    count++;hash=(hash^v)*1099511628211ull;
}
int main(int argc,char **argv){
    assert(argc==3);fill=!strcmp(argv[1],"fill");assert(fill||!strcmp(argv[1],"copy"));goal=strtoul(argv[2],0,10);assert(goal&&goal<=65536);
    ZTCpu c={0};c.io_read=rd;c.io_write=wr;c.a[7]=0xfff000;
    c.step_limit=(uint64_t)goal*(fill?17:2);
    if(fill){c.d[0]=0x12345678;c.d[1]=goal-1;c.a[5]=0x500000;f_00BA00(&c);assert(c.a[5]==0x500000+64*goal&&c.d[1]==0xffff);}
    else{c.a[2]=0x400000;c.a[0]=0xc00000;c.d[7]=goal-1;f_000C0C(&c);assert(c.a[2]==0x400000+2*goal&&c.d[7]==0xffff);}
    assert(count==goal*(fill?32:1)&&c.fault&&c.fault_info==0xdead&&c.fault_pc==(fill?0xba24:0xc12)&&c.steps==c.step_limit+1&&c.a[7]==0xfff000);
    printf("PASS %s iterations=%u writes=%u steps=%" PRIu64 " cycles=%" PRId64 " hash=%016" PRIx64 " d0=%x d1=%x d7=%x flags=%u%u%u%u%u stack_span=%" PRIuPTR "\n",argv[1],goal,count,c.steps,c.cycles,hash,c.d[0],c.d[1],c.d[7],c.x,c.n,c.z,c.v,c.cf,hi-lo);
}
