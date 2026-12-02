/* Verify actual original depth output, its per-participant ownership and
 * its effect on the original hitscan call. No original code is modified. */
#define main r388_main_unused
#include "test_r388_gameplay.c"
#undef main
#include "../new/multiplayer/zt_mp_boot.h"
#include "../new/multiplayer/zt_mp_spawn.h"
#include "../new/multiplayer/zt_mp_hud.h"
#include "../new/multiplayer/zt_mp_weapon.h"
#include "native_game_r158_gen.h"
extern void f_011C2C(ZTCpu *);
static uint8_t target_ram[65536];
static unsigned hits;
static void observe_hit(ZTCpu*c){switch(c->last_pc){case 0x12138:case 0x12f4a:case 0x12fdc:case 0x130c6:case 0x1316a:hits++;break;default:break;}}
static void armed(uint8_t*r,unsigned k){init_member(r,16,0,0,3200,3200);put(r,0x1036,k);put(r,0x1038,0x1000);r[0x104f]=1;r[0x1050]=k;r[0x1051]=255;}
static void compare_weapon(void){
 for(unsigned k=8;k<=14;k+=2)for(unsigned d=0;d<2;d++){
  init_world(world_ram,16);armed(private_ram,k);armed(target_ram,k);put(target_ram,0xdec,3500);put(private_ram,0x61a6,d?0xffff:0);
  ZtMpActorLife life={0};assert(zt_mp_pool_refresh(world_ram,&life));ZtMpCombatMember m[36]={{0}};m[0]=(ZtMpCombatMember){private_ram,NULL,1};m[1]=(ZtMpCombatMember){target_ram,NULL,1};
  memcpy(ref,private_ram,65536);memcpy(ref+0x7bc6,world_ram+0x7bc6,0x110+16*1024);put(ref,0xeb6,w(world_ram,0xeb6));lng(ref,0xe12,0xff7cd6+12*32+12);lng(ref,0x3e,0xffe000);ref[0x2e]=16;
  /* One original target record, inert hit callback for measurement. */
  put(ref,0x11e8+4,0x40);lng(ref,0x11e8+10,0x13298);put(ref,0x11e8+32,3500);put(ref,0x11e8+34,3200);put(ref,0x24e8,1);lng(ref,0x24ea,0xff11e8);
  ZTCpu c={0};c.ram=ref;c.rom=rom;c.rom_len=sizeof rom;c.a[6]=0xff8000;c.a[7]=0xfff000;c.irq_at=INT64_MAX;c.step_limit=500000;c.io_read=io_read;c.io_write=io_write;c.raster_hook=observe_hit;hits=0;f_011C2C(&c);assert(!c.fault&&c.a[7]==0xfff004&&hits==!d);
  ZtMpWeaponEvent e={0};assert(zt_mp_weapon_step(world_ram,&life,&m[0],0,3,m,1,16,0,rom,sizeof rom,&e)==1);assert(e.hit==hits&&w(private_ram,0x1038)==w(ref,0x1038)&&w(private_ram,0x61a6)==(d?0xffff:0));
  printf("weapon %u depth=%04x original hit=%u bridge hit=%u\n",k,d?0xffff:0,hits,e.hit);
 }
}
static void direct_geometry(const uint8_t *world,const uint8_t *r,uint8_t *out){
 ZTR158Game*g=calloc(1,sizeof*g);assert(g);memcpy(ref,world,65536);unsigned floor=r[0x1029],grid=0x7cd6+1024*floor,x=w(r,0xdec),y=w(r,0xdee),angle=w(r,0xe04);
 put(ref,2,0);put(ref,0x1028,floor);lng(ref,0x1024,0xff0000+grid);lng(ref,0xe12,0xff0000+grid+(y>>8)*32+(x>>8));put(ref,0xdec,x);put(ref,0xdee,y);put(ref,0xe04,angle);put(ref,0xe00,w(rom,0x8124+4*angle));put(ref,0xe02,w(rom,0x8126+4*angle));put(ref,0xe1a,w(r,0xe1a));put(ref,0x116e,w(r,0x116e));put(ref,0x1170,0);memcpy(ref+0x105e,r+0x105e,6);
 assert(zt_mp_view_environment(ref,rom,sizeof rom,&g->vdp,floor,(int16_t)w(r,0xe1a)));ZTCpu c={0};c.ram=ref;c.rom=rom;c.rom_len=sizeof rom;c.user=g;c.a[6]=0xff8000;c.a[7]=0xffef00;c.irq_at=INT64_MAX;c.step_limit=20000000;c.io_read=io_read;c.io_write=io_write;PUSH32(&c,0x16d4);zt_r158_game_00B9A6(&c);assert(!c.fault&&c.a[7]==0xffef00);memcpy(out,ref+0x6126,256);free(g);
}
static void compare_geometry(void){
 unsigned cases=0,nonzero=0,distinct=0;
 for(unsigned env=0;env<3;env++){
  ZTR158Game*g=calloc(1,sizeof*g);assert(g&&zt_mp_boot_match(g,rom,sizeof rom,env*16,0));memcpy(world_ram,g->head_ram,65536);memcpy(private_ram,world_ram,65536);memcpy(target_ram,world_ram,65536);zt_r158_game_stop(g);free(g);
  /* Remove enemy discovery tiles only from the controlled map fixture, so
   * every geometry pass is exercised even without discoverable enemies. */
  for(unsigned i=0;i<16*1024;i++){unsigned cls=world_ram[0x7bc6+world_ram[0x7cd6+i]];if((cls>=0x29&&cls<=0x2b)||(cls>=0x65&&cls<=0x6b))world_ram[0x7cd6+i]=0;}
  ZtMpCombatWorld world={.ram=world_ram};assert(zt_mp_pool_refresh(world_ram,&world.life));ZtMpCombatMember m[36]={{0}};m[0]=(ZtMpCombatMember){private_ram,NULL,1};m[35]=(ZtMpCombatMember){target_ram,NULL,1};
  for(unsigned full=0;full<2;full++){
   if(full)while(world.life.snapshot.count<64){unsigned slot;uint64_t gen;assert(zt_mp_pool_allocate(world_ram,&world.life,&slot,&gen)==1);}
   for(unsigned h=0;h<512;h+=128){
    put(private_ram,0xe04,h);put(target_ram,0xe04,(h+128)&511);uint8_t expected[2][256];direct_geometry(world_ram,private_ram,expected[0]);direct_geometry(world_ram,target_ram,expected[1]);
    memset(private_ram+0x6126,0xa5,256);memset(target_ram+0x6126,0x5a,256);memcpy(old_world,world_ram,65536);
    assert(zt_mp_spawn_enemies(&world,UINT64_C(1)|(UINT64_C(1)<<35),m,rom,sizeof rom));assert(!world.result.spawn_count&&!memcmp(old_world,world_ram,65536));assert(!memcmp(private_ram+0x6126,expected[0],256)&&!memcmp(target_ram+0x6126,expected[1],256));cases+=2;nonzero+=!!w(expected[0],128)+!!w(expected[1],128);distinct+=memcmp(expected[0],expected[1],256)!=0;
   }
  }
 }
 assert(nonzero&&distinct);printf("PASS %u full 128-word native geometry comparisons, all environments, no spawn tiles, empty/nonfull and full actor pools, slots 0/35; %u nonzero center depths, %u distinct participant pairs\n",cases,nonzero,distinct);
}
int main(int argc,char**argv){assert(argc==2);FILE*f=fopen(argv[1],"rb");assert(f&&fread(rom,1,sizeof rom,f)==sizeof rom&&fgetc(f)==EOF);fclose(f);assert(zt_test_is_exact_retail_rom(rom,sizeof rom));compare_weapon();compare_geometry();return 0;}
