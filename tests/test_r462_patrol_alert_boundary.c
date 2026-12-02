/* R462: native reaction comparisons at the inclusive alert-distance boundary. */
#include "../src/multiplayer/zt_mp_actor_pool.h"
#include "../src/native_m68k_rt_r158.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
extern void module_dispatch(ZTCpu *,uint32_t,uint32_t);
static uint8_t ram[65536],ref[65536],rom[2097152];
static void w(uint8_t*r,unsigned a,unsigned v){r[a]=v>>8;r[a+1]=v;}
static void l(uint8_t*r,unsigned a,unsigned v){w(r,a,v>>16);w(r,a+2,v);}
static int accept(void*u,const ZtMpActorAttackEvent*e){(void)u;assert(e->kind==ZT_MP_ATTACK_ALERT);return 1;}
static void native_reaction(unsigned a,const ZtMpActorPeer*p,const ZtMpActorPeerVelocity*v){
    w(ref,0x119c+32,p->x);w(ref,0x119c+34,p->y);w(ref,0x119c+42,v->dx);w(ref,0x119c+44,v->dy);
    ZTCpu c={0};c.ram=ref;c.rom=rom;c.rom_len=sizeof rom;c.a[6]=0xff8000;c.a[7]=0xffef00;c.a[0]=0xff0000+a;c.irq_at=INT64_MAX;c.step_limit=500000;
    module_dispatch(&c,0x1abe0,0);assert(!c.fault&&c.a[7]==0xffef04);
}
int main(void){unsigned cases=0;
 for(unsigned floor=0;floor<16;floor++)for(unsigned swap=0;swap<2;swap++)for(unsigned variant=0;variant<1;variant++)for(unsigned seed=0;seed<4;seed++)for(unsigned edge=1023;edge<=1025;edge++)for(unsigned axis=0;axis<4;axis++){
    memset(ram,0,sizeof ram);ram[0x28fc]=16;l(ram,6,0x12345678u+seed*777777u);w(ram,0xeb6,1);
    ZtMpActorLife life={0};unsigned slot[2];uint64_t gen[2];assert(zt_mp_pool_refresh(ram,&life));
    for(unsigned i=0;i<2;i++){
       assert(zt_mp_pool_allocate(ram,&life,&slot[i],&gen[i])==1);unsigned a=0x11e8+76*slot[i];
       w(ram,a+32,3200);w(ram,a+34,3200);if(i)w(ram,a+(axis<2?32:34),3200+((axis&1)?edge:0u-edge));w(ram,a+54,100);ram[a+50]=floor;ram[a+52]=3;ram[a+31]=i?5:0;l(ram,a+18,0x1a92a);l(ram,a+6,0xff119c);l(ram,a+22,0x13298);assert(zt_mp_pool_refresh(ram,&life));
    }
    unsigned a=0x11e8+76*slot[0],b=0x11e8+76*slot[1];
    unsigned first=swap?35:0,other=swap?0:35;
    ZtMpActorPeer p[36]={{0}};ZtMpActorPeerVelocity vel[36]={{0}};ZtMpActorAttackPeer prof[36]={{0}};
    p[first]=(ZtMpActorPeer){1,1,16,floor,3300,3200};p[other]=(ZtMpActorPeer){1,1,16,floor,4200,3300};
    vel[first]=(ZtMpActorPeerVelocity){16,32};vel[other]=(ZtMpActorPeerVelocity){(uint16_t)-24,48};
    life.owner_peer[slot[0]]=first+1;life.owner_generation[slot[0]]=gen[0];life.owner_peer[slot[1]]=other+1;life.owner_generation[slot[1]]=gen[1];
    if(variant==1)p[other].alive=0;
    if(variant==2)p[other].floor=(floor+1)%16;
    if(variant==3)life.owner_generation[slot[1]]=0;
    unsigned neighbor=variant?first:other;
    memcpy(ref,ram,sizeof ram);if(edge<=1024)native_reaction(b,&p[neighbor],&vel[neighbor]);native_reaction(a,&p[first],&vel[first]);
    ZtMpActorClock clock={0};ZtMpActorBehaviorEffects e={0};
    assert(zt_mp_actor_behavior_pass_live(ram,&life,&clock,1,rom,sizeof rom,p,vel,prof,accept,NULL,&e)==1);
    assert(e.alerted==((UINT64_C(1)<<slot[0])|(edge<=1024?(UINT64_C(1)<<slot[1]):0))&&e.attack_count==1);
    assert(life.owner_peer[slot[1]]==neighbor+1&&life.owner_generation[slot[1]]==gen[1]);
    assert(!memcmp(ram+a+52,ref+a+52,8)&&!memcmp(ram+b+52,ref+b+52,8)&&!memcmp(ram+6,ref+6,4));cases++;
 }
 printf("PASS %u native neighbor alert comparisons: 1023/1024/1025 native distance, four axial directions, distinct retained owners, both peer slot orderings, all floors\n",cases);return 0;
}
