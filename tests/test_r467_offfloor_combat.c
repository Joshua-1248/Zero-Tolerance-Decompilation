/* Compare full $1A92A callback against detached soldier scheduler. */
#include "../new/multiplayer/zt_mp_actor_pool.h"
#include "../src/native_m68k_rt_r158.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
extern void module_dispatch(ZTCpu *,uint32_t,uint32_t);
static uint8_t ram[65536],ref[65536],rom[2097152];
static unsigned calls, sounds, expected_slot, expected_peer, emitted, reject;
static void w(uint8_t*r,unsigned a,unsigned v){r[a]=v>>8;r[a+1]=v;}
static void l(uint8_t*r,unsigned a,unsigned v){w(r,a,v>>16);w(r,a+2,v);}
static void hook(ZTCpu*c){if(c->last_pc==0xd740)sounds++;}
static int accept(void*u,const ZtMpActorAttackEvent*e){(void)u;assert(e->peer==expected_peer&&e->slot==expected_slot);if(e->hit)assert(e->target_generation&&e->target_slot!=expected_slot);calls++;emitted+=!!e->sound;return !reject;}
int main(void){unsigned n=0, counts[8]={0},hits=0,retarget=0,rollback=0;
 for(unsigned f=0;f<16;f++)for(unsigned scenario=0;scenario<8;scenario++)for(unsigned seed=0;seed<4;seed++)for(unsigned gate=0;gate<2;gate++)for(unsigned modifier=0;modifier<4;modifier++)for(unsigned damage=0;damage<2;damage++){
  memset(ram,0,sizeof ram);ram[0x28fc]=16;ram[0x1029]=f;l(ram,6,0x12345678u+seed*777777u);
  ZtMpActorLife life={0};unsigned slot,owner;uint64_t gen,ogen;
  assert(zt_mp_pool_refresh(ram,&life)&&zt_mp_pool_allocate(ram,&life,&slot,&gen)==1&&zt_mp_pool_allocate(ram,&life,&owner,&ogen)==1);
  unsigned a=0x11e8+76*slot,o=0x11e8+76*owner;
  unsigned x=3200,y=3200,ox=3800,oy=3200,wx=3600,wy=3200,state=8,timer=5;
  switch(scenario){case 0:state=6;ox=4500;break;case 1:state=6;ox=3400;break;case 2:state=8;break;case 3:state=8;ox=3250;break;case 4:state=9;timer=7;ox=3500;break;case 5:state=9;timer=6;break;case 6:state=9;timer=1;break;case 7:state=9;timer=7;ox=4100;break;}
  w(ram,a+32,x);w(ram,a+34,y);w(ram,a+38,x);w(ram,a+40,y);w(ram,a+54,2048);ram[a+50]=f;ram[a+52]=state;ram[a+53]=timer;ram[a+31]=0;
  w(ram,a+56,wx);w(ram,a+58,wy);l(ram,a+18,0x1a92a);l(ram,a+22,0x13298);l(ram,a+6,0xff0000+o);
  w(ram,o+32,ox);w(ram,o+34,oy);w(ram,o+38,ox);w(ram,o+40,oy);w(ram,o+42,(uint16_t)-24);w(ram,o+44,48);ram[o+50]=f;ram[o+31]=5;w(ram,o+54,2048);if(damage)l(ram,o+10,0x1570c);
  w(ram,0xeb6,(uint16_t)((gate?0:1)-ram[a+62]));assert(zt_mp_pool_refresh(ram,&life));
  ZtMpActorPeer p[36]={{0}};ZtMpActorAttackPeer prof[36]={{0}};unsigned j=seed?35:0;
  p[j]=(ZtMpActorPeer){1,1,16,(f+1)%16,7000,7000};prof[j].modifier=modifier&1?0x8000:0;prof[j].status=modifier&2?1:0;
  memcpy(ref,ram,sizeof ref);w(ref,0x1028,p[j].floor);l(ref,0x1024,0xff7cd6+1024*p[j].floor);w(ref,0xdec,7000);w(ref,0xdee,7000);w(ref,0xe1a,prof[j].modifier);w(ref,0xeb2,prof[j].status);
  ZTCpu c={0};c.ram=ref;c.rom=rom;c.rom_len=sizeof rom;c.a[6]=0xff8000;c.a[7]=0xffef00;c.a[0]=0xff0000+a;c.irq_at=INT64_MAX;c.step_limit=500000;c.raster_hook=hook;
  sounds=0;module_dispatch(&c,0x1a92a,0);assert(!c.fault&&c.a[7]==0xffef04);
  /* The target is scheduled after the soldier, but its timer remains positive. */
  ref[o+31]--;
  ZtMpActorClock clock={0};ZtMpActorBehaviorEffects e={0};calls=emitted=reject=0;expected_slot=slot;expected_peer=ZT_MP_ACTORS;
  if(sounds&&scenario!=0){uint8_t before[65536];memcpy(before,ram,sizeof before);ZtMpActorLife saved=life;reject=1;
    assert(zt_mp_actor_behavior_pass_live(ram,&life,&clock,1,rom,sizeof rom,p,NULL,prof,accept,NULL,&e)==0);
    assert(!memcmp(before,ram,sizeof before)&&!memcmp(&saved,&life,sizeof life)&&!clock.initialized&&!e.attack_count);
    reject=0;calls=emitted=0;rollback++;
  }
  int rc=zt_mp_actor_behavior_pass_live(ram,&life,&clock,1,rom,sizeof rom,p,NULL,prof,accept,NULL,&e);
  if(rc!=1||memcmp(ram+a,ref+a,76)||memcmp(ram+o,ref+o,76)||memcmp(ram+6,ref+6,4)){
    fprintf(stderr,"mismatch scenario=%u floor=%u seed=%u gate=%u modifier=%u rc=%d sounds=%u calls=%u\n",scenario,f,seed,gate,modifier,rc,sounds,calls);
    for(unsigned i=0;i<76;i++){if(ram[a+i]!=ref[a+i])fprintf(stderr,"record %u %02x/%02x\n",i,ram[a+i],ref[a+i]);}assert(0);
  }
  assert(emitted==sounds&&calls==e.attack_count&&e.peer[slot]==ZT_MP_ACTORS&&!life.owner_peer[slot]);
  for(unsigned i=0;i<e.attack_count;i++){assert(e.attack[i].floor==f);hits+=e.attack[i].hit;}
  retarget+=!!e.rescanned;counts[scenario]++;n++;
 }
 printf("PASS %u full native callback cases; patrol %u, immediate alert %u, pursuit %u, melee %u, ranged %u, windup %u, recovery %u, distant ranged %u; %u NPC hits, %u native retargets, %u rejected-route rollbacks\n",n,counts[0],counts[1],counts[2],counts[3],counts[4],counts[5],counts[6],counts[7],hits,retarget,rollback);return 0;
}
