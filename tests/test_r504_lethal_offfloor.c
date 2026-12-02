/* Native $1A92A lethal reaction, prior to corpse conversion. */
#include "../src/multiplayer/zt_mp_actor_pool.h"
#include "../src/native_m68k_rt_r158.h"
#include "retail_rom_check.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
extern void module_dispatch(ZTCpu *,uint32_t,uint32_t);
static uint8_t ram[65536],ref[65536],rom[2097152];
static void w(uint8_t*r,unsigned a,unsigned v){r[a]=v>>8;r[a+1]=v;}
static void l(uint8_t*r,unsigned a,unsigned v){w(r,a,v>>16);w(r,a+2,v);}
static int accept(void*u,const ZtMpActorAttackEvent*e){(void)u;(void)e;assert(0);return 0;}
int main(int argc,char**argv){assert(argc==2);FILE*f=fopen(argv[1],"rb");assert(f&&fread(rom,1,sizeof rom,f)==sizeof rom);fclose(f);assert(zt_test_is_exact_retail_rom(rom,sizeof rom));unsigned cases=0;
 for(unsigned floor=0;floor<16;floor++)for(unsigned timer=2;timer<6;timer++)for(unsigned variant=0;variant<5;variant++)for(unsigned owner=0;owner<3;owner++){
  memset(ram,0,sizeof ram);ram[0x28fc]=16;ram[0x1029]=(floor+1)%16;l(ram,6,0x12345678u+variant*777777u);
  ZtMpActorLife life={0};unsigned slot,other;uint64_t gen,ogen;
  assert(zt_mp_pool_refresh(ram,&life)&&zt_mp_pool_allocate(ram,&life,&slot,&gen)==1&&zt_mp_pool_allocate(ram,&life,&other,&ogen)==1);
  unsigned a=0x11e8+76*slot,o=0x11e8+76*other;
  w(ram,a+32,3200);w(ram,a+34,3200);w(ram,a+38,3200);w(ram,a+40,3200);w(ram,a+54,65535);ram[a+50]=floor;ram[a+52]=10;ram[a+53]=timer;ram[a+31]=0;
  w(ram,a+42,(uint16_t)((int)variant*17-33));w(ram,a+44,(uint16_t)(31-(int)variant*16));l(ram,a+18,0x1a92a);l(ram,a+22,0x13298);
  w(ram,o+32,3800);w(ram,o+34,3320);w(ram,o+38,3800);w(ram,o+40,3320);ram[o+50]=floor;ram[o+31]=5;
  l(ram,a+6,owner==0?0xff119c:owner==1?0xff0000+a:0xff0000+o);assert(zt_mp_pool_refresh(ram,&life));
  ZtMpActorPeer p[36]={{0}};ZtMpActorAttackPeer prof[36]={{0}};p[0]=(ZtMpActorPeer){1,1,16,(floor+1)%16,7000,7000};
  memcpy(ref,ram,sizeof ref);w(ref,0xdec,7000);w(ref,0xdee,7000);
  ZTCpu c={0};c.ram=ref;c.rom=rom;c.rom_len=sizeof rom;c.a[6]=0xff8000;c.a[7]=0xffef00;c.a[0]=0xff0000+a;c.irq_at=INT64_MAX;c.step_limit=500000;
  module_dispatch(&c,0x1a92a,0);assert(!c.fault&&c.a[7]==0xffef04);
  ZtMpActorClock clock={0};ZtMpActorBehaviorEffects e={0};assert(zt_mp_actor_behavior_pass_live(ram,&life,&clock,1,rom,sizeof rom,p,NULL,prof,accept,NULL,&e)==1);
  if(memcmp(ram+a,ref+a,76))fprintf(stderr,"mismatch floor=%u timer=%u variant=%u owner=%u\n",floor,timer,variant,owner);
  assert(!memcmp(ram+a,ref+a,76)&&!memcmp(ram+6,ref+6,4));assert(ram[a+53]==timer-1&&(e.reactions&(UINT64_C(1)<<slot))&&!e.attack_count);cases++;
 }
 printf("PASS %u exact lethal reaction actor/RNG comparisons across all floors and owner types\n",cases);return 0;}
