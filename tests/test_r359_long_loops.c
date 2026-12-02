/* Actual generated CPU entries, deterministic synthetic bus, stop before
 * the post-loop instructions. No retail reachability claim. */
#include "native_m68k_rt_r158.h"
#include <assert.h>
#include <inttypes.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
extern void f_00113E(ZTCpu *);
extern void f_00F118(ZTCpu *);
static unsigned goal, lookup, count,heads;
static uintptr_t lo=UINTPTR_MAX,hi;
static uint64_t hash=UINT64_C(1469598103934665603);
static uint32_t rd(ZTCpu *c,uint32_t a,unsigned size){
    (void)c;assert(lookup&&size==1&&a>=0x600000&&a<0x600100);return a-0x600000;
}
static void wr(ZTCpu *c,uint32_t a,uint32_t v,unsigned size){
    (void)c;assert(size==1&&count<goal);
    if(lookup){assert(a==0x500000u+(uint32_t)(int32_t)(int16_t)(goal-1-count));assert(v==((goal-1-count)&255u));}
    else {assert(a==0x500004+4*count&&v==0x7f);}
    count++;hash=(hash^a)*UINT64_C(1099511628211);hash=(hash^v)*UINT64_C(1099511628211);
}
static void trace(ZTCpu *c){
    if(c->last_pc==(lookup?0x113eu:0xf118u)){
        volatile unsigned char probe=0;uintptr_t p=(uintptr_t)&probe;
        if(p<lo)lo=p;
        if(p>hi)hi=p;
        heads++;
    }
    if(c->last_pc==(lookup?0x1154u:0xf13cu))FAULT(c,c->last_pc,0x35900002u);
}
int main(int argc,char **argv){
    assert(argc==3);lookup=!strcmp(argv[1],"lookup");assert(lookup||!strcmp(argv[1],"raster"));goal=(unsigned)strtoul(argv[2],0,10);assert(goal&&goal<=65536);
    ZTCpu c={0};c.io_read=rd;c.io_write=wr;c.raster_hook=trace;c.a[7]=0xfff000;c.a[0]=0x500000;c.step_limit=UINT64_C(100000000);
    if(lookup){c.a[6]=0x600000+1082;c.d[7]=goal-1;f_00113E(&c);assert(c.d[7]==0xffff);}
    else{c.d[6]=goal-1;c.d[1]=0x7f;f_00F118(&c);assert(c.d[6]==0xffff&&c.a[0]==0x500000+4*goal);}
    assert(c.fault&&c.fault_info==0x35900002u&&c.fault_pc==(lookup?0x1154u:0xf13cu)&&count==goal&&heads==goal&&c.a[7]==0xfff000);
    printf("PASS %s iterations=%u writes=%u steps=%" PRIu64 " cycles=%" PRId64 " hash=%016" PRIx64 " d6=%x d7=%x flags=%u%u%u%u%u stack_span=%" PRIuPTR "\n",argv[1],goal,count,c.steps,c.cycles,hash,c.d[6],c.d[7],c.x,c.n,c.z,c.v,c.cf,hi-lo);
}
