/* R459: live standard soldier ownership. Native callback is the gate oracle;
 * the System Link selector is supplied with two host participants. */
#include "../src/multiplayer/zt_mp_actor_pool.h"
#include "../src/native_m68k_rt_r158.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
extern void module_dispatch(ZTCpu *,uint32_t,uint32_t);
static uint8_t ram[65536],ref[65536],rom[2097152];
static unsigned selected,assignments,tail_calls,actor_offset;
static const ZtMpActorPeer *oracle_peers;
static void w(uint8_t*r,unsigned a,unsigned v){r[a]=v>>8;r[a+1]=v;}
static void l(uint8_t*r,unsigned a,unsigned v){w(r,a,v>>16);w(r,a+2,v);}
static unsigned word(const uint8_t*r,unsigned a){return r[a]*256u+r[a+1];}
static int accept(void*u,const ZtMpActorAttackEvent*e){(void)u;(void)e;return 1;}
static void project(uint8_t*r,const ZtMpActorPeer*p){unsigned f=p->floor;w(r,0x1028,f);l(r,0x1024,0xff7cd6+1024*f);w(r,0xdec,p->x);w(r,0xdee,p->y);w(r,0xe06,p->x>>8);w(r,0xe08,p->y>>8);l(r,0xe12,0xff7cd6+1024*f+(p->y>>8)*32+(p->x>>8));w(r,0x119c+32,p->x);w(r,0x119c+34,p->y);r[0x119c+50]=f;l(r,0x119c+10,0xd800);}
static void hook(ZTCpu*c){
    if(c->last_pc==0x16084)tail_calls++;
    if(c->last_pc==0x1642c){
        /* Independent distance ordering for these same-Y fixtures. */
        unsigned x=word(c->ram,actor_offset+32),best=65536;
        for(unsigned j=0;j<36;j++){const ZtMpActorPeer*p=&oracle_peers[j];if(!p->active||!p->alive||p->floor!=c->ram[actor_offset+50])continue;unsigned d=x>p->x?x-p->x:p->x-x;if(d<best){best=d;selected=j;}}
        assert(best<65536);project(c->ram,&oracle_peers[selected]);
    }
    if(c->last_pc==0x16096)assignments++;
}
static void oracle(unsigned peer,const ZtMpActorPeer*p){
    memcpy(ref,ram,sizeof ref);project(ref,&p[peer]);oracle_peers=p;selected=peer;assignments=tail_calls=0;
    ZTCpu c={0};c.ram=ref;c.rom=rom;c.rom_len=sizeof rom;c.a[6]=0xff8000;c.a[7]=0xffef00;c.a[0]=0xff0000+actor_offset;c.irq_at=INT64_MAX;c.step_limit=500000;c.raster_hook=hook;
    module_dispatch(&c,0x1a92a,0);if(c.fault||c.a[7]!=0xffef04)fprintf(stderr,"native fault=%x info=%x sp=%x\n",c.fault_pc,c.fault_info,c.a[7]);assert(!c.fault&&c.a[7]==0xffef04&&tail_calls==1);
}
int main(void){unsigned cases=0,gate=0;
    for(unsigned f=0;f<16;f++)for(unsigned swap=0;swap<2;swap++)for(unsigned phase=0;phase<8;phase++)for(unsigned variant=0;variant<3;variant++){
        memset(ram,0,sizeof ram);ram[0x28fc]=16;
        ZtMpActorLife life={0};unsigned slot;uint64_t gen;assert(zt_mp_pool_refresh(ram,&life)&&zt_mp_pool_allocate(ram,&life,&slot,&gen)==1);
        unsigned a=0x11e8+76*slot;actor_offset=a;w(ram,a+32,3200);w(ram,a+34,3200);w(ram,a+56,3456);w(ram,a+58,3200);w(ram,a+54,100);ram[a+50]=f;ram[a+52]=8;ram[a+53]=20;l(ram,a+18,0x1a92a);l(ram,a+22,0x13298);l(ram,a+6,0xff119c);w(ram,0xeb6,(uint16_t)(phase-ram[a+62]));
        unsigned old=swap?35:0,newer=swap?0:35;
        ZtMpActorPeer p[36]={{0}};ZtMpActorAttackPeer prof[36]={{0}};
        p[old]=(ZtMpActorPeer){1,1,16,f,4000,3200};p[newer]=(ZtMpActorPeer){1,1,16,f,3500,3200};
        if(variant==1)p[old].alive=0;
        if(variant==2)p[old].floor=(f+1)%16;
        assert(zt_mp_pool_refresh(ram,&life));life.owner_peer[slot]=(uint8_t)(old+1);life.owner_generation[slot]=gen;
        unsigned initial=variant?newer:old;
        oracle(initial,p);assert(assignments==!phase);gate+=assignments;
        ZtMpActorClock clock={0};ZtMpActorBehaviorEffects e={0};
        int rc=zt_mp_actor_behavior_pass_live(ram,&life,&clock,1,rom,sizeof rom,p,NULL,prof,accept,NULL,&e);
        if(rc!=1||e.peer[slot]!=initial||life.owner_peer[slot]!=selected+1)fprintf(stderr,"f=%u swap=%u phase=%u variant=%u rc=%d pre=%u/%u owner=%u/%u\n",f,swap,phase,variant,rc,e.peer[slot],initial,life.owner_peer[slot],selected+1);
        assert(rc==1&&e.peer[slot]==initial&&life.owner_peer[slot]==selected+1&&life.owner_generation[slot]==gen);
        assert(!!(e.rescanned&(UINT64_C(1)<<slot))==!phase&&life.snapshot.count==1);
        assert(word(ram,a+32)==word(ref,a+32)&&word(ram,a+34)==word(ref,a+34));cases++;
    }
    printf("PASS %u native soldier pursuit cases, %u original owner-assignment gates, retained/invalidated targets and movement, slots 0/35, all floors and phases\n",cases,gate);return 0;
}
