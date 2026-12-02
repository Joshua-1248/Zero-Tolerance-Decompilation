/* Direct native inventory sprite timing and descriptor comparison. */
#define main r388_main_unused
#include "test_r388_gameplay.c"
#undef main
#include "../src/multiplayer/zt_mp_weapon.h"
extern void f_0108D6(ZTCpu *);
int main(int argc,char **argv){
 assert(argc==2);FILE*f=fopen(argv[1],"rb");assert(f&&fread(rom,1,sizeof rom,f)==sizeof rom&&fgetc(f)==EOF);fclose(f);assert(zt_test_is_exact_retail_rom(rom,sizeof rom));
 unsigned cases=0,hidden=0,zero=0;
 for(unsigned permutation=0;permutation<24;permutation++)for(unsigned phase=0;phase<8;phase++){
  init_world(world_ram,16);init_member(private_ram,16,0,0,3200,3200);
  put(private_ram,0x1036,8);put(private_ram,0x1038,1024);private_ram[0x104f]=1;private_ram[0x1050]=8;private_ram[0x1051]=255;
  unsigned choices[]={1,2,3,4},n=4,code=permutation;
  for(unsigned j=1;j<5;j++){unsigned k=code%n;code/=n;private_ram[0x104a+j]=(uint8_t)choices[k];choices[k]=choices[--n];}
  for(unsigned j=0;j<5;j++)private_ram[0x1052+j]=(uint8_t)((phase+j)%8);
  if(phase==7)memset(private_ram+0x1052,3,5);
  memcpy(ref,private_ram,65536);put(ref,0x42,1);ZTCpu c={0};c.ram=ref;c.rom=rom;c.rom_len=sizeof rom;c.a[6]=0xff8000;c.a[7]=0xfff000;c.a[2]=0xffe100;c.irq_at=INT64_MAX;c.step_limit=500000;c.io_read=io_read;c.io_write=io_write;
  f_0108D6(&c);assert(!c.fault&&c.a[7]==0xfff004);unsigned count=(c.a[2]-0xffe100)/8;
  ZtMpActorLife life={0};assert(zt_mp_pool_refresh(world_ram,&life));ZtMpCombatMember roster[36]={{0}};roster[0]=(ZtMpCombatMember){private_ram,NULL,1};ZtMpWeaponEvent e={0};
  assert(zt_mp_weapon_step(world_ram,&life,&roster[0],0,1,roster,0,0,0,rom,sizeof rom,&e)==1);
  assert(e.inventory_valid&&e.inventory_count==count&&!memcmp(e.inventory_sat,ref+0xe100,count*8));assert(!memcmp(private_ram+0x1052,ref+0x1052,5));
  cases++;hidden+=5-count;zero+=!count;
 }
 assert(hidden&&zero==24);printf("PASS %u native inventory SAT/timer comparisons, %u hidden descriptors, %u entirely hidden frames\n",cases,hidden,zero);return 0;
}
