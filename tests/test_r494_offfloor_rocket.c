/* Native explosion animation and removal on a floor with no participant. */
#define main r388_main_unused
#include "test_r388_gameplay.c"
#undef main
#include "../src/multiplayer/zt_mp_weapon.h"
extern void module_dispatch(ZTCpu *,uint32_t,uint32_t);
int main(int argc,char **argv){assert(argc==2);FILE*f=fopen(argv[1],"rb");assert(f&&fread(rom,1,sizeof rom,f)==sizeof rom&&fgetc(f)==EOF);fclose(f);assert(zt_test_is_exact_retail_rom(rom,sizeof rom));
 unsigned cases=0,ticks=0;
 for(unsigned fl=0;fl<16;fl++)for(unsigned live=0;live<2;live++){
  unsigned pf=(fl+1)%16;init_world(world_ram,16);init_member(private_ram,16,pf,0,3200,3200);ZtMpActorLife life={0};assert(zt_mp_pool_refresh(world_ram,&life));unsigned slot;uint64_t gen;assert(zt_mp_pool_allocate(world_ram,&life,&slot,&gen)==1);unsigned a=0x11e8+76*slot;put(world_ram,a+32,3200);put(world_ram,a+34,3200);world_ram[a+50]=fl;world_ram[a+30]=1;lng(world_ram,a+18,0x14196);assert(zt_mp_pool_refresh(world_ram,&life));
  memcpy(ref,private_ram,65536);memcpy(ref+0x11e8,world_ram+0x11e8,0x24ee - 0x11e8);memcpy(ref+0x7bc6,world_ram+0x7bc6,0x110+16*1024);memcpy(ref+6,world_ram+6,4);put(ref,0x1028,pf);lng(ref,0x1024,0xff7cd6+1024*pf);
  ZtMpCombatMember m[36]={0};m[0]=(ZtMpCombatMember){private_ram,NULL,1};ZtMpActorClock clock={0};ZtMpCombatResult out={0};ZtMpCommand cmds[36]={0};
  for(unsigned n=1;n<=5;n++){
   ZTCpu c={0};c.ram=ref;c.rom=rom;c.rom_len=sizeof rom;c.a[6]=0xff8000;c.a[7]=0xfff000;c.irq_at=INT64_MAX;c.step_limit=500000;c.io_read=io_read;c.io_write=io_write;module_dispatch(&c,0x131e8,0);assert(!c.fault&&c.a[7]==0xfff004);
   int rc=live?zt_mp_gameplay_armed_tick(world_ram,&life,&clock,n,1,m,cmds,rom,sizeof rom,zt_mp_combat_native_hit,NULL,zt_mp_weapon_step,1,&out):zt_mp_combat_tick(world_ram,&life,&clock,n,1,m,rom,sizeof rom,zt_mp_combat_native_hit,NULL,&out);
   if(rc!=1||world_ram[a+30]!=ref[a+30])fprintf(stderr,"floor=%u live=%u tick=%u rc=%d mp frame=%u native frame=%u\n",fl,live,n,rc,world_ram[a+30],ref[a+30]);
   assert(rc==1&&world_ram[a+30]==ref[a+30]&&w(private_ram,0xde4)==100&&!out.injured);assert(!memcmp(world_ram+0x7cd6,ref+0x7cd6,16*1024));assert(w(world_ram,0x24e8)==w(ref,0x24e8));ticks++;
  }
  assert(!life.snapshot.count);cases++;
 }
 printf("PASS %u off-floor native rocket explosion cases, %u ticks, native map/frame/removal parity and no cross-floor injury\n",cases,ticks);return 0;
}
