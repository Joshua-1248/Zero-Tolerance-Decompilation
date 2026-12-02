#define main r388_main_unused
#include "test_r388_gameplay.c"
#undef main
#include "../src/multiplayer/zt_mp_weapon.h"
static uint8_t target_ram[65536];
int main(int argc,char **argv){assert(argc==2);FILE*f=fopen(argv[1],"rb");assert(f&&fread(rom,1,sizeof rom,f)==sizeof rom);fclose(f);assert(zt_test_is_exact_retail_rom(rom,sizeof rom));
 init_world(world_ram,16);init_member(private_ram,16,0,0,3200,3200);init_member(target_ram,16,0,0,3500,3200);
 put(private_ram,0x1036,8);put(private_ram,0x1038,0x1000);private_ram[0x104f]=1;private_ram[0x1050]=8;private_ram[0x1051]=255;
 struct zt_native_bank bank;assert(!zt_native_import(&bank,private_ram,65536,rom,sizeof rom));bank.bank.items[8]=(struct zt_scroll_item){10,0x1000,0};bank.bank.cursor.first=(bank.bank.cursor.selected+13)%15;assert(!zt_native_publish(&bank,private_ram,65536,rom,sizeof rom));private_ram[0x1051]=255;
 ZtMpActorLife life={0};assert(zt_mp_pool_refresh(world_ram,&life));ZtMpCombatMember m[36]={{0}};m[0]=(ZtMpCombatMember){private_ram,&bank,1};m[1]=(ZtMpCombatMember){target_ram,NULL,1};ZtMpWeaponEvent e={0};
 for(unsigned sel=1;sel<=8;sel++)for(unsigned i=0;i<12;i++){unsigned pad=i<3?32:0;int rc=zt_mp_weapon_step(world_ram,&life,&m[0],0,3,m,1,pad,i>0&&i<=3?32:0,rom,sizeof rom,&e);if(rc!=1)fprintf(stderr,"logical %u tick %u rc=%d active=%u attr=%u selected=%u logical=%u\n",sel,i,rc,private_ram[0x1050],private_ram[0x1051],private_ram[0x104a],bank.bank.cursor.selected);assert(rc==1);assert(bank.bank.cursor.selected==sel);}
 assert(bank.bank.cursor.selected==8&&private_ram[0x1050]==10&&private_ram[0x1051]==255);assert(zt_mp_weapon_step(world_ram,&life,&m[0],0,3,m,1,16,0,rom,sizeof rom,&e)==1&&e.hit&&bank.bank.items[8].amount<0x1000&&bank.bank.items[0].amount==0x1000);puts("PASS hidden weapon selected and fired; native ammo debit committed to logical slot; old weapon preserved");
 init_member(private_ram,16,0,0,3200,3200);put(private_ram,0x1036,1);put(private_ram,0x1038,0x1000);private_ram[0x104f]=1;private_ram[0x1051]=255;assert(!zt_native_import(&bank,private_ram,65536,rom,sizeof rom));for(unsigned i=1;i<14;i++)bank.bank.items[i]=(struct zt_scroll_item){i+1,0x1000,0};bank.bank.cursor.first=13;assert(!zt_native_publish(&bank,private_ram,65536,rom,sizeof rom));private_ram[0x1051]=255;
 for(unsigned sel=1;sel<=15;sel++){for(unsigned i=0;i<12;i++){unsigned pad=i==0?32:0;assert(zt_mp_weapon_step(world_ram,&life,&m[0],0,3,m,1,pad,0,rom,sizeof rom,&e)==1);}unsigned k=sel==14?0:sel==15?1:sel+1;assert(bank.bank.cursor.selected==sel%15&&private_ram[0x1050]==rom[0x11c1c+k]&&private_ram[0x1051]==255);if(k==2||k==4||k==7||k==11||k==13){unsigned q=bank.bank.items[sel].amount;assert(zt_mp_weapon_step(world_ram,&life,&m[0],0,3,m,1,16,0,rom,sizeof rom,&e)==1&&!e.hit&&!e.sound_count&&bank.bank.items[sel].amount==q);}}
 puts("PASS all 15 carousel positions, passive/fists attributes and unsupported firing without ammo loss");return 0;}
