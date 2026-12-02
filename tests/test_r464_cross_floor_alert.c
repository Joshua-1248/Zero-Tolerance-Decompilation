/* R464: exercise the recovered full hit and patrol callbacks on two floors.
 * Distinct reference-only owner records stand in for independent participants. */
#include "../src/multiplayer/zt_mp_actor_pool.h"
#include "../src/native_m68k_rt_r158.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
extern void module_dispatch(ZTCpu *,uint32_t,uint32_t);
static uint8_t ram[65536],ref[65536],rom[2097152];
static unsigned sound_count,muted,saved_floor;
static void w(uint8_t*r,unsigned a,unsigned v){r[a]=v>>8;r[a+1]=v;}
static void l(uint8_t*r,unsigned a,unsigned v){w(r,a,v>>16);w(r,a+2,v);}
static void project(uint8_t*r,unsigned o,const ZtMpActorPeer*p,const ZtMpActorPeerVelocity*v){
 w(r,o+32,p->x);w(r,o+34,p->y);w(r,o+42,v->dx);w(r,o+44,v->dy);r[o+50]=p->floor;
}
static void hook(ZTCpu*c){
 if(c->last_pc==0xd740){assert((c->d[0]&65535u)==113&&!muted);sound_count++;saved_floor=c->ram[0x1029];c->ram[0x1029]=(saved_floor+1)%16;muted=1;}
 if(c->last_pc==0xd75c&&muted){c->ram[0x1029]=saved_floor;muted=0;}
}
static int accept(void*u,const ZtMpActorAttackEvent*e){(void)u;assert(e->kind==ZT_MP_ATTACK_ALERT&&e->sound==113);return 1;}
int main(void){unsigned cases[2]={0},alerts[2]={0},skipped[2]={0};
 for(unsigned mode=0;mode<2;mode++)for(unsigned f=0;f<16;f++)for(unsigned swap=0;swap<2;swap++)for(unsigned seed=0;seed<4;seed++)for(unsigned edge=1023;edge<=1025;edge++)for(unsigned variant=0;variant<4;variant++){
  unsigned g=(f+1)%16,first=swap?35:0,other=swap?0:35,alternate=17;
  memset(ram,0,sizeof ram);ram[0x28fc]=16;ram[0x1029]=f;l(ram,6,0x12345678u+seed*777777u);
  ZtMpActorLife life={0};unsigned slot[2];uint64_t gen[2];assert(zt_mp_pool_refresh(ram,&life));
  for(unsigned i=0;i<2;i++){
   assert(zt_mp_pool_allocate(ram,&life,&slot[i],&gen[i])==1);
   unsigned a=0x11e8+76*slot[i],x=3200+(i?edge:0);w(ram,a+32,x);w(ram,a+34,3200);w(ram,a+38,x);w(ram,a+40,3200);w(ram,a+54,2048);ram[a+50]=i?g:f;ram[a+52]=3;ram[a+31]=i?5:0;l(ram,a+6,0xff119c);l(ram,a+10,0x1afc6);l(ram,a+18,0x1a92a);l(ram,a+22,0x13298);assert(zt_mp_pool_refresh(ram,&life));
  }
  unsigned a=0x11e8+76*slot[0],b=0x11e8+76*slot[1];
  ZtMpActorPeer p[36]={{0}};ZtMpActorPeerVelocity v[36]={{0}};ZtMpActorAttackPeer prof[36]={{0}};
  p[first]=(ZtMpActorPeer){1,1,16,f,3300,3200};p[other]=(ZtMpActorPeer){1,1,16,g,4800,3320};p[alternate]=(ZtMpActorPeer){1,1,16,g,4300,3200};
  v[first]=(ZtMpActorPeerVelocity){16,32};v[other]=(ZtMpActorPeerVelocity){(uint16_t)-24,48};v[alternate]=(ZtMpActorPeerVelocity){48,(uint16_t)-16};
  life.owner_peer[slot[0]]=first+1;life.owner_generation[slot[0]]=gen[0];life.owner_peer[slot[1]]=other+1;life.owner_generation[slot[1]]=gen[1];
  if(variant==1)p[other].alive=0;
  if(variant==2)life.owner_generation[slot[1]]=0;
  if(variant==3){p[other].alive=0;p[alternate].alive=0;}
  unsigned chosen=variant?alternate:other,eligible=variant!=3,expected=eligible&&edge<=1024;
  memcpy(ref,ram,sizeof ram);project(ref,0x119c,&p[first],&v[first]);project(ref,0x6000,&p[chosen],&v[chosen]);l(ref,b+6,0xff6000);
  /* A floor without a living participant is a deliberate host policy: no
     valid native proxy exists. Mask the neighbor only in this oracle case. */
  if(!eligible)l(ref,b+18,0x13298);
  if(!mode)ref[b+31]--;
  sound_count=muted=0;ZTCpu c={0};c.ram=ref;c.rom=rom;c.rom_len=sizeof rom;c.a[6]=0xff8000;c.a[7]=0xffef00;c.a[0]=0xff0000+a;c.irq_at=INT64_MAX;c.step_limit=500000;c.raster_hook=hook;
  ZtMpHitPacket packet={ZT_MP_HIT_ORDINARY,ram[a+62],256,128,(uint16_t)(seed*100)};
  c.d[0]=packet.magnitude;c.d[3]=packet.dx;c.d[4]=packet.dy;
  module_dispatch(&c,mode?0x1afc6:0x1a92a,0);assert(!c.fault&&c.a[7]==0xffef04&&!muted&&sound_count==1);
  l(ref,b+6,0xff119c);l(ref,b+18,0x1a92a);
  uint64_t neighbor=UINT64_C(1)<<slot[1];
  if(mode){ZtMpHitTarget target;ZtMpHitEffects e={0};assert(zt_mp_hit_resolve(&life,16,&packet,&target)==1);assert(zt_mp_hit_npc_world_live(ram,&life,&packet,&target,&e,p,v)==1);assert(e.alerted==(expected?neighbor:0)&&e.sound==113);}
  else{ZtMpActorClock clock={0};ZtMpActorBehaviorEffects e={0};assert(zt_mp_actor_behavior_pass_live(ram,&life,&clock,1,rom,sizeof rom,p,v,prof,accept,NULL,&e)==1);assert(e.alerted==((UINT64_C(1)<<slot[0])|(expected?neighbor:0))&&e.attack_count==1);}
  assert(!memcmp(ram+a,ref+a,76)&&!memcmp(ram+b,ref+b,76)&&!memcmp(ram+6,ref+6,4));
  if(expected)assert(life.owner_peer[slot[1]]==chosen+1&&life.owner_generation[slot[1]]==gen[1]);
  cases[mode]++;alerts[mode]+=expected;skipped[mode]+=!eligible;
 }
 printf("PASS patrol %u cases (%u cross-floor alerts, %u no-target skips); hit %u cases (%u cross-floor alerts, %u no-target skips); 16 floors, 2 slot orders, 4 RNG seeds, distance 1023/1024/1025, retained/dead/stale owners\n",cases[0],alerts[0],skipped[0],cases[1],alerts[1],skipped[1]);return 0;
}
