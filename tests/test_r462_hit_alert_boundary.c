#include "../src/multiplayer/zt_mp_actor_pool.h"
#include "../src/native_m68k_rt_r158.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
extern void module_dispatch(ZTCpu *,uint32_t,uint32_t);
static uint8_t ram[65536],ref[65536],before[65536],rom[2097152];
static void w(uint8_t*r,unsigned a,unsigned v){r[a]=v>>8;r[a+1]=v;}
static void l(uint8_t*r,unsigned a,unsigned v){w(r,a,v>>16);w(r,a+2,v);}
static unsigned at(unsigned i){return 0x11e8+76*i;}
int main(void){unsigned cases=0,rollbacks=0,baseline=0;
 for(unsigned floor=0;floor<16;floor++)for(unsigned swap=0;swap<2;swap++)for(unsigned variant=0;variant<1;variant++)for(unsigned seed=0;seed<4;seed++)for(unsigned edge=1023;edge<=1025;edge++)for(unsigned axis=0;axis<4;axis++){
  memset(ram,0,sizeof ram);ram[0x28fc]=16;ram[0x1029]=floor;l(ram,6,0x12345678u+seed*777777u);
  ZtMpActorLife life={0};unsigned slot;uint64_t gen;assert(zt_mp_pool_refresh(ram,&life));
  for(unsigned i=0;i<3;i++){
   assert(zt_mp_pool_allocate(ram,&life,&slot,&gen)==1&&slot==i);unsigned a=at(i);
   w(ram,a+32,3200+i*100);w(ram,a+34,3200);if(i==2){w(ram,a+32,3200);w(ram,a+(axis<2?32:34),3200+((axis&1)?edge:0u-edge));}w(ram,a+54,2048);ram[a+50]=floor;ram[a+52]=3;
   l(ram,a+10,0x1afc6);l(ram,a+18,0x1a92a);l(ram,a+6,0xff119c);assert(zt_mp_pool_refresh(ram,&life));
  }
  unsigned first=swap?35:0,other=swap?0:35;
  ZtMpActorPeer peers[36]={{0}};ZtMpActorPeerVelocity vel[36]={{0}};
  peers[first]=(ZtMpActorPeer){1,1,16,floor,3300,3200};peers[other]=(ZtMpActorPeer){1,1,16,floor,4200,3300};
  vel[first]=(ZtMpActorPeerVelocity){16,32};vel[other]=(ZtMpActorPeerVelocity){(uint16_t)-24,48};
  life.owner_peer[1]=first+1;life.owner_generation[1]=life.generation[1];life.owner_peer[2]=other+1;life.owner_generation[2]=life.generation[2];
  if(variant==1)peers[other].alive=0;
  if(variant==2)peers[other].floor=(floor+1)%16;
  if(variant==3)life.owner_generation[2]=0;
  unsigned chosen=variant?first:other;
  ZtMpHitPacket packet={ZT_MP_HIT_ORDINARY,1,256,128,(uint16_t)(seed*100)};ZtMpHitTarget target;assert(zt_mp_hit_resolve(&life,16,&packet,&target)==1);
  memcpy(ref,ram,sizeof ram);memcpy(before,ram,sizeof ram);ZtMpActorLife prior=life;
  /* Give the native hit routine separate RAM owner records. This is a reference-only
     projection, never installed in the real actor pool. */
  for(unsigned i=1;i<3;i++){unsigned p=i==1?first:chosen,o=0x6000+i*80;l(ref,at(i)+6,0xff0000u+o);w(ref,o+32,peers[p].x);w(ref,o+34,peers[p].y);w(ref,o+42,vel[p].dx);w(ref,o+44,vel[p].dy);}
  ZTCpu c={0};c.ram=ref;c.rom=rom;c.rom_len=sizeof rom;c.a[6]=0xff8000;c.a[7]=0xffef00;c.a[0]=0xff0000+at(0);c.d[0]=packet.magnitude;c.d[3]=packet.dx;c.d[4]=packet.dy;c.irq_at=INT64_MAX;c.step_limit=500000;
  module_dispatch(&c,0x1afc6,0);assert(!c.fault&&c.a[7]==0xffef04);
  ZtMpHitEffects e={123,456,789};
  assert(zt_mp_hit_npc_world(ram,&life,&packet,&target,&e)==0&&!memcmp(ram,before,sizeof ram)&&!memcmp(&life,&prior,sizeof life)&&e.spawned==123&&e.alerted==456&&e.sound==789);baseline++;
  /* Reject an invalid later owner after processing an earlier valid neighbor. */
  l(ram,at(1)+6,0xff0001);assert(zt_mp_pool_refresh(ram,&life));ZtMpActorLife invalid=life;uint8_t saved[65536];memcpy(saved,ram,sizeof ram);
  assert(zt_mp_hit_npc_world_live(ram,&life,&packet,&target,&e,peers,vel)==0&&!memcmp(ram,saved,sizeof ram)&&!memcmp(&life,&invalid,sizeof life)&&e.spawned==123&&e.alerted==456&&e.sound==789);rollbacks++;
  memcpy(ram,before,sizeof ram);life=prior;
  assert(zt_mp_hit_npc_world_live(ram,&life,&packet,&target,&e,peers,vel)==1);
  assert(e.alerted==(edge<=1024?6u:2u)&&e.spawned==0&&e.sound==113);assert(life.owner_peer[1]==first+1&&life.owner_peer[2]==chosen+1&&life.owner_generation[2]==life.generation[2]);
  for(unsigned i=1;i<3;i++)l(ref,at(i)+6,0xff119c);
  assert(!memcmp(ram+at(0),ref+at(0),76*3)&&!memcmp(ram+6,ref+6,4));
  cases++;
 }
 printf("PASS %u native hit/neighbor boundary comparisons (1023/1024/1025, four axial directions), %u legacy proxy rejections, %u invalid-owner rollbacks\n",cases,baseline,rollbacks);return 0;
}
