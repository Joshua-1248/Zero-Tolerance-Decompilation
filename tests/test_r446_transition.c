/* Actual generated native frame tail and branch selection; synthetic RAM. */
#include "../new/multiplayer/zt_mp_transition.h"
#include "../src/native_m68k_rt_r158.h"
#include <assert.h>
#include <stdio.h>
extern void module_dispatch(ZTCpu *,uint32_t,uint32_t);
static uint8_t r[65536],rom[2097152];
static unsigned word(unsigned a){return r[a]*256u+r[a+1];}
static void put(unsigned a,unsigned v){r[a]=(uint8_t)(v>>8);r[a+1]=(uint8_t)v;}
static void lng(unsigned a,unsigned v){put(a,v>>16);put(a+2,v);}
static void stop(ZTCpu*c){unsigned pc=c->last_pc;if(pc==0x173a||pc==0x1a5a||pc==0x1ac4||pc==0x1ad6)FAULT(c,pc,0x446);}
static ZTCpu run(unsigned pc){ZTCpu c={0};c.ram=r;c.rom=rom;c.rom_len=sizeof rom;c.a[6]=0xff8000;c.a[7]=0xfff000;c.irq_at=INT64_MAX;c.step_limit=1000;c.raster_hook=stop;module_dispatch(&c,pc,0);return c;}
int main(void){
    unsigned timers=0,branches=0;const uint16_t reqs[]={0,1,2,0xffff};
    for(unsigned t=0;t<65536;t++)for(unsigned j=0;j<4;j++){
        lng(0x36,0xff0544);lng(0x3e,0xff0044);put(0x2724,t);put(0x2722,reqs[j]);
        ZTCpu c=run(0x16ee);assert(c.fault_pc==0x173a&&c.fault_info==0x446);
        ZtMpTransitionPreview p=zt_mp_transition_preview(t,reqs[j],0);
        assert(word(0x2724)==p.countdown&&word(0x2722)==p.request);timers++;
    }
    for(unsigned mode=0;mode<65536;mode++){
        put(0x6dc,mode);ZTCpu c=run(0x1a48);ZtMpTransitionPreview p=zt_mp_transition_preview(0,1,mode);
        assert(c.fault_info==0x446&&c.fault_pc==(unsigned)p.branch);
        assert(zt_mp_transition_preview(0,0,mode).branch==ZT_MP_TRANSITION_NONE);branches++;
    }
    /* The two simple producer entries execute and return without hardware. */
    put(0x2724,0);ZTCpu c=run(0x1c5f8);assert(!c.fault&&c.a[7]==0xfff004&&word(0x2724)==15);
    put(0x2722,0);c=run(0xe634);assert(!c.fault&&c.a[7]==0xfff004&&word(0x2722)==1);
    const unsigned tpc[]={0x18e5c,0x1933c,0x1a696,0x1c5f8},rpc[]={0xd66,0xd78,0xd48,0xe634};
    for(unsigned j=0;j<4;j++){assert(zt_mp_transition_producer(tpc[j])==0x2724&&zt_mp_transition_producer(rpc[j])==0x2722);assert(!zt_mp_transition_producer(tpc[j]+2));}
    assert(!zt_mp_transition_producer(0x1734));
    printf("PASS %u countdown/latch cases; %u consumer mode cases; two native producers and eight producer addresses; consumer execution intentionally stopped\n",timers,branches);return 0;
}
