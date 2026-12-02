/* ROM-free actor callback and shared pending transition journal. */
#include "../new/multiplayer/zt_mp_actor_pool.h"
#include "../new/multiplayer/zt_mp_transition.h"
#include "../src/native_m68k_rt_r158.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
extern void module_dispatch(ZTCpu *,uint32_t,uint32_t);
static uint8_t ram[65536],old[65536],ref[65536],rom[2097152];
static void put(uint8_t*r,unsigned a,unsigned v){r[a]=v>>8;r[a+1]=v;}
static unsigned word(const uint8_t*r,unsigned a){return r[a]*256u+r[a+1];}
static void lng(uint8_t*r,unsigned a,unsigned v){put(r,a,v>>16);put(r,a+2,v);}
static int route(void *u,const ZtMpActorAttackEvent*e){(void)e;return *(int*)u;}
static unsigned observed;
static void hook(ZTCpu*c){if(zt_mp_transition_actor_producer(c->last_pc))observed++;}
static uint32_t rd(ZTCpu*c,uint32_t a,unsigned n){(void)c;(void)a;(void)n;return 0;}
static void wr(ZTCpu*c,uint32_t a,uint32_t v,unsigned n){(void)c;(void)a;(void)v;(void)n;}
static unsigned fixture(ZtMpActorLife *life,unsigned floor,unsigned cb){
    unsigned slot;uint64_t gen;assert(zt_mp_pool_allocate(ram,life,&slot,&gen)==1);
    unsigned a=0x11e8+76*slot;put(ram,a+32,3200);put(ram,a+34,3200);put(ram,a+54,0xffff);ram[a+50]=(uint8_t)floor;ram[a+52]=(uint8_t)(cb==0x1a324?4:2);ram[a+65]=1;lng(ram,a+18,cb);assert(zt_mp_pool_refresh(ram,life));return a;
}
int main(void){
    unsigned cases=0,rollback=0;const unsigned callbacks[]={0x18bc4,0x19060,0x1a324};
    for(unsigned k=0;k<3;k++)for(unsigned f=0;f<16;f++)for(unsigned prior=0;prior<16;prior++)for(unsigned count=1;count<=2;count++){
        memset(ram,0,sizeof ram);ram[0x28fc]=16;put(ram,0x2724,prior);put(ram,0x2722,2);ZtMpActorLife life={0};assert(zt_mp_pool_refresh(ram,&life));
        unsigned a=fixture(&life,f,callbacks[k]);if(count==2)fixture(&life,f,callbacks[k]);
        memcpy(ref,ram,sizeof ref);put(ref,0x1028,f);lng(ref,0x1024,0xff7cd6+1024*f);
        ZTCpu c={0};c.ram=ref;c.rom=rom;c.rom_len=sizeof rom;c.a[6]=0xff8000;c.a[7]=0xffef00;c.a[0]=0xff0000+a;c.irq_at=INT64_MAX;c.step_limit=500000;c.io_read=rd;c.io_write=wr;c.raster_hook=hook;observed=0;module_dispatch(&c,callbacks[k],0);assert(!c.fault&&c.a[7]==0xffef04&&observed==1&&word(ref,0x2724)==15);
        ZtMpActorPeer peers[ZT_MP_ACTORS]={0};peers[0]=(ZtMpActorPeer){1,1,16,f,3200,3200};peers[1]=peers[0];ZtMpActorAttackPeer profiles[ZT_MP_ACTORS]={0};ZtMpActorClock clock={0};ZtMpActorBehaviorEffects effects={0};int accept=1;
        memcpy(old,ram,sizeof old);ZtMpActorLife before=life;accept=0;assert(zt_mp_actor_behavior_pass_live(ram,&life,&clock,1,rom,sizeof rom,peers,NULL,profiles,route,&accept,&effects)==0);assert(!memcmp(old,ram,sizeof old)&&!memcmp(&before,&life,sizeof life)&&!clock.initialized&&!effects.transition_timer_writes);rollback++;
        accept=1;assert(zt_mp_actor_behavior_pass_live(ram,&life,&clock,1,rom,sizeof rom,peers,NULL,profiles,route,&accept,&effects)==1);assert(effects.transition_timer_writes==count&&effects.transition_timer==15&&word(ram,0x2724)==prior&&word(ram,0x2722)==2);cases++;
        ZtMpTransitionPreview p={.countdown=(uint16_t)prior};p=zt_mp_transition_actor_tail(p,effects.transition_timer_writes,effects.transition_timer,0);assert(p.countdown==14&&!p.request);
        for(unsigned i=14;i;i--){p=zt_mp_transition_actor_tail(p,0,0,0);assert(p.countdown==i-1&&p.request==(i==1));}assert(p.branch==ZT_MP_TRANSITION_CAMPAIGN);
        p=zt_mp_transition_actor_tail(p,1,15,0);assert(p.countdown==14&&p.request==1);
    }
    /* A later unsupported callback must discard an already journaled event. */
    memset(ram,0,sizeof ram);ram[0x28fc]=16;ZtMpActorLife life={0};assert(zt_mp_pool_refresh(ram,&life));fixture(&life,0,0x1a324);fixture(&life,0,0xdead);
    memcpy(old,ram,sizeof old);ZtMpActorLife before=life;ZtMpActorPeer peers[ZT_MP_ACTORS]={0};peers[0]=(ZtMpActorPeer){1,1,16,0,3200,3200};ZtMpActorAttackPeer profiles[ZT_MP_ACTORS]={0};ZtMpActorClock clock={0};ZtMpActorBehaviorEffects effects={0};int accept=1;
    assert(zt_mp_actor_behavior_pass_live(ram,&life,&clock,1,rom,sizeof rom,peers,NULL,profiles,route,&accept,&effects)==0);assert(!memcmp(old,ram,sizeof old)&&!memcmp(&before,&life,sizeof life)&&!clock.initialized&&!effects.transition_timer_writes);
    puts("PASS late unsupported callback rolls back earlier journal");
    assert(!zt_mp_transition_actor_producer(0x1c5f8)&&!zt_mp_transition_actor_producer(0xe634));
    printf("PASS %u canonical actor death journal cases, %u rejected route rollbacks; same-tick decrement and rearm; original RAM untouched\n",cases,rollback);
    return 0;
}
