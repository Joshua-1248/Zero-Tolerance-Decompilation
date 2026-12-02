#define main r388_main_unused
#include "test_r388_gameplay.c"
#undef main
#include "../src/multiplayer/zt_mp_weapon.h"
static uint8_t target_ram[65536];
static void armed(uint8_t*r,unsigned level,unsigned floor,unsigned k,unsigned x,unsigned y){init_member(r,level,floor,0,x,y);put(r,0x1036,k);put(r,0x1038,0x1000);r[0x104f]=1;r[0x1050]=(uint8_t)k;r[0x1051]=255;put(r,0x1058,0);put(r,0x105a,0);}
int main(int argc,char **argv){assert(argc==2);FILE*f=fopen(argv[1],"rb");assert(f&&fread(rom,1,sizeof rom,f)==sizeof rom);fclose(f);assert(zt_test_is_exact_retail_rom(rom,sizeof rom));
 for(unsigned k=8;k<=14;k+=2)for(unsigned next=8;next<=14;next+=2)if(next!=k){
    init_world(world_ram,16);armed(private_ram,16,0,k,3200,3200);armed(target_ram,16,0,k,3500,3200);put(private_ram,0x103a,1);put(private_ram,0x103c,100);put(private_ram,0x103e,next);put(private_ram,0x1040,0x1000);private_ram[0x104f]=3;
    ZtMpActorLife life={0};assert(zt_mp_pool_refresh(world_ram,&life));ZtMpCombatMember m[36]={{0}};m[0]=(ZtMpCombatMember){private_ram,NULL,1};m[1]=(ZtMpCombatMember){target_ram,NULL,1};ZtMpWeaponEvent e={0};
    unsigned prev=0;for(unsigned i=0;i<12;i++){unsigned pad=i<3?32:0;int r=zt_mp_weapon_step(world_ram,&life,&m[0],0,3,m,1,pad,prev,rom,sizeof rom,&e);if(r!=1)fprintf(stderr,"cycle %u to %u tick %u rc %d active %u pending %u\n",k,next,i,r,private_ram[0x1050],private_ram[0x1051]);assert(r==1);assert(private_ram[0x104a]==2);assert(w(private_ram,0x1038)==0x1000&&w(private_ram,0x1040)==0x1000);assert(i?e.sound_count==0:(e.sound_count==1&&e.sounds[0]==0x6b));prev=pad;}
    assert(private_ram[0x1050]==next&&private_ram[0x1051]==255&&w(private_ram,0x1058)==0);assert(zt_mp_weapon_step(world_ram,&life,&m[0],0,3,m,1,16,0,rom,sizeof rom,&e)==1&&e.hit&&w(private_ram,0x1040)<0x1000&&w(private_ram,0x1038)==0x1000);
 }
 puts("PASS 12 ordered supported weapon transitions, native settling, held-edge suppression, next-weapon ammo debit");return 0;}
