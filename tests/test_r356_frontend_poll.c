/* Controlled busy-VDP fixture, using the actual generated CPU object.
 * Stop after N status reads; no guessed guest instruction or host timing. */
#include "native_m68k_rt_r158.h"
#include <assert.h>
#include <inttypes.h>
#include <stdio.h>
#include <stdlib.h>
extern void f_000A00(ZTCpu *);
static uintptr_t lo,hi,first,last;
static unsigned reads,goal;
static uint32_t poll(ZTCpu *c,uint32_t addr,unsigned size){
    volatile unsigned char marker=0;
    uintptr_t sp=(uintptr_t)&marker;
    assert(addr==0xc00004u&&size==2);
    if(!reads)first=lo=hi=sp;
    if(sp<lo)lo=sp;
    if(sp>hi)hi=sp;
    last=sp;
    if(++reads==goal)zt_cpu_fault(c,c->last_pc,0x356u);
    return 2u;
}
int main(int argc,char **argv){
    assert(argc==2);goal=(unsigned)strtoul(argv[1],NULL,10);assert(goal>0);
    ZTCpu c={0};c.d[0]=2;c.step_limit=UINT64_MAX;c.io_read=poll;
    f_000A00(&c);
    assert(reads==goal&&c.fault&&c.fault_pc==0x9fau&&c.fault_info==0x356u);
    assert(c.steps==3ull*goal&&c.cycles==34ll*goal+8&&c.d[0]==2&&c.z==0);
    printf("PASS reads=%u steps=%" PRIu64 " cycles=%" PRId64 " d0=%x fault_pc=%x stack_span=%" PRIuPTR " first_minus_last=%" PRIdPTR "\n",reads,c.steps,c.cycles,c.d[0],c.fault_pc,hi-lo,(intptr_t)(first-last));
    return 0;
}
