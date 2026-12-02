/* Native $1A92A oracle, distant remote player makes separation a no-op. */
#include "../new/multiplayer/zt_mp_actor_pool.h"
#include "../src/native_m68k_rt_r158.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
extern void module_dispatch(ZTCpu *,uint32_t,uint32_t);
static uint8_t ram[65536],ref[65536],rom[2097152];
static void w(uint8_t*r,unsigned a,unsigned v){r[a]=v>>8;r[a+1]=v;}
static void l(uint8_t*r,unsigned a,unsigned v){w(r,a,v>>16);w(r,a+2,v);}
static int accept(void*u,const ZtMpActorAttackEvent*e){(void)u;(void)e;assert(0);return 0;}
int main(void){unsigned cases=0,recovered=0,moved=0,deferred=0;
 for(unsigned f=0;f<16;f++)for(unsigned timer=0;timer<4;timer++)for(unsigned seed=0;seed<4;seed++)for(unsigned variant=0;variant<5;variant++)for(unsigned invalid=0;invalid<4;invalid++){
  memset(ram,0,sizeof ram);ram[0x28fc]=16;ram[0x1029]=f;l(ram,6,0x12345678u+seed*777777u);
  ZtMpActorLife life={0};unsigned slot,owner;uint64_t gen,ogen;
  assert(zt_mp_pool_refresh(ram,&life)&&zt_mp_pool_allocate(ram,&life,&slot,&gen)==1&&zt_mp_pool_allocate(ram,&life,&owner,&ogen)==1);
  unsigned a=0x11e8+76*slot,o=0x11e8+76*owner;
  w(ram,a+32,3200);w(ram,a+34,3200);w(ram,a+38,3200);w(ram,a+40,3200);w(ram,a+54,2048);ram[a+50]=f;ram[a+52]=10;ram[a+53]=timer;ram[a+31]=0;
  w(ram,a+42,(uint16_t)((int)variant*17-33));w(ram,a+44,(uint16_t)(31-(int)variant*16));l(ram,a+18,0x1a92a);l(ram,a+22,0x13298);
  w(ram,o+32,3800+variant*64);w(ram,o+34,3320);w(ram,o+38,3800+variant*64);w(ram,o+40,3320);w(ram,o+42,(uint16_t)-24);w(ram,o+44,48);ram[o+50]=f;ram[o+31]=5;
  l(ram,a+6,invalid==1?0xff119c:invalid==2?0xff0000+a:0xff0000+o);if(invalid==3)ram[o+50]=(f+1)%16;
  assert(zt_mp_pool_refresh(ram,&life));
  ZtMpActorPeer p[36]={{0}};ZtMpActorAttackPeer prof[36]={{0}};
  p[seed?35:0]=(ZtMpActorPeer){1,1,16,(f+1)%16,7000,7000};
  memcpy(ref,ram,sizeof ref);w(ref,0xdec,7000);w(ref,0xdee,7000);
  if(!invalid){
   ZTCpu c={0};c.ram=ref;c.rom=rom;c.rom_len=sizeof rom;c.a[6]=0xff8000;c.a[7]=0xffef00;c.a[0]=0xff0000+a;c.irq_at=INT64_MAX;c.step_limit=500000;
   module_dispatch(&c,0x1a92a,0);assert(!c.fault&&c.a[7]==0xffef04);
  }
  ZtMpActorClock clock={0};ZtMpActorBehaviorEffects e={0};assert(zt_mp_actor_behavior_pass_live(ram,&life,&clock,1,rom,sizeof rom,p,NULL,prof,accept,NULL,&e)==1);
  if(memcmp(ram+a,ref+a,76)||memcmp(ram+6,ref+6,4))fprintf(stderr,"mismatch floor=%u timer=%u seed=%u variant=%u invalid=%u\n",f,timer,seed,variant,invalid);
  assert(!memcmp(ram+a,ref+a,76)&&!memcmp(ram+6,ref+6,4));
  assert(e.peer[slot]==ZT_MP_ACTORS&&!e.attack_count&&!life.owner_peer[slot]&&!life.owner_generation[slot]);
  assert(!!(e.reactions&(UINT64_C(1)<<slot))==!invalid);
  assert(!!(e.recovered&(UINT64_C(1)<<slot))==(!invalid&&timer==1));
  if(invalid)deferred++;else if(timer==1)recovered++;else moved++;cases++;
 }
 printf("PASS %u cases, %u native recovery, %u native movement, %u invalid/proxy owner deferrals; full actor and RNG comparison\n",cases,recovered,moved,deferred);return 0;
}
