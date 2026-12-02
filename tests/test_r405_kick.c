#define main r388_main_unused
#include "test_r388_gameplay.c"
#undef main
#include "../src/multiplayer/zt_mp_weapon.h"
static uint8_t target_ram[65536];
static void armed(uint8_t*r,unsigned level,unsigned floor,unsigned k,unsigned x,unsigned y){init_member(r,level,floor,0,x,y);put(r,0x1036,k);put(r,0x1038,0x1000);r[0x104f]=1;r[0x1050]=(uint8_t)k;r[0x1051]=255;}
int main(int argc,char **argv){
 assert(argc==2);FILE*f=fopen(argv[1],"rb");assert(f&&fread(rom,1,sizeof rom,f)==sizeof rom);fclose(f);assert(zt_test_is_exact_retail_rom(rom,sizeof rom));
 for(unsigned ch=0;ch<5;ch++)for(unsigned scenario=0;scenario<4;scenario++){
  init_world(world_ram,16);armed(private_ram,16,0,8,4096,4096);armed(target_ram,16,scenario==3?1:0,8,4096,scenario==2?4160:4032);put(private_ram,0x1030,ch);put(private_ram,0xe04,0);put(private_ram,0xe00,0);put(private_ram,0xe02,0xff00);
  ZtMpActorLife life={0};assert(zt_mp_pool_refresh(world_ram,&life));ZtMpCombatMember m[36]={{0}};m[0]=(ZtMpCombatMember){private_ram,NULL,1};m[1]=(ZtMpCombatMember){target_ram,NULL,1};ZtMpWeaponEvent e={0};memcpy(old_member,private_ram,65536);memcpy(old_world,world_ram,65536);
  int rc=zt_mp_quick_kick_step(world_ram,&life,&m[0],0,3,m,1,2,rom,sizeof rom,&e);assert(rc==1&&e.sound_count==1&&e.sounds[0]==27&&!e.hit);
  rc=zt_mp_quick_kick_step(world_ram,&life,&m[0],0,3,m,scenario!=1,1,rom,sizeof rom,&e);printf("kick char=%u scenario=%u rc=%d hit=%u target=%u mag=%u\n",ch,scenario,rc,e.hit,e.peer,e.magnitude);fflush(stdout);assert(rc==1&&e.hit==(scenario==0));if(e.hit)assert(e.peer==1);
  assert(!memcmp(private_ram,old_member,65536)&&!memcmp(world_ram,old_world,65536));
 }
 puts("PASS native kick contact, sound, direction, Co-Op and floor exclusion, no weapon inventory changes");return 0;
}
