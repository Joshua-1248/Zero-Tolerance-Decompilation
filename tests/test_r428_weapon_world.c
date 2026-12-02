#define main r388_main_unused
#include "test_r388_gameplay.c"
#undef main
#include "../src/multiplayer/zt_mp_weapon.h"
extern void f_011C2C(ZTCpu *);
static uint8_t target_ram[65536];
static unsigned hits,hit_address;
static void observe_hit(ZTCpu*c){switch(c->last_pc){case 0x12138:case 0x12f4a:case 0x12fdc:case 0x130c6:case 0x1316a:hits++;hit_address=c->a[0];break;default:break;}}
static void arm(uint8_t*r,unsigned floor,unsigned k,unsigned x,unsigned y){init_member(r,16,floor,0,x,y);put(r,0x1036,k);put(r,0x1038,0x1000);r[0x104f]=1;r[0x1050]=k;r[0x1051]=255;}
static void direct(const uint8_t *world,const uint8_t *player,unsigned floor){
 memcpy(ref,player,65536);memcpy(ref+6,world+6,4);memcpy(ref+0xff6,world+0xff6,2);memcpy(ref+0x11e8,world+0x11e8,0x24ee - 0x11e8);memcpy(ref+0x272c,world+0x272c,6);memcpy(ref+0x7bc6,world+0x7bc6,0x110+16*1024);memcpy(ref+0x6340,world+0x6340,8);ref[0xccd6]=world[0xccd6];
 put(ref,2,0);put(ref,0xeb6,w(world,0xeb6));unsigned grid=0x7cd6+1024*floor;lng(ref,0x1024,0xff0000+grid);lng(ref,0xe12,0xff0000+grid+12*32+12);put(ref,0x1028,floor);ref[0x1074]=0;lng(ref,0x3e,0xffe000);put(ref,0x42,0);put(ref,0x2912,0);ref[0x2e]=16;ref[0x32]=0;
 ZTCpu c={0};c.ram=ref;c.rom=rom;c.rom_len=sizeof rom;c.a[6]=0xff8000;c.a[7]=0xfff000;c.irq_at=INT64_MAX;c.step_limit=500000;c.io_read=io_read;c.io_write=io_write;c.raster_hook=observe_hit;hits=hit_address=0;f_011C2C(&c);assert(!c.fault&&c.a[7]==0xfff004);
}
static void coop_native_targets(void){
 unsigned cases=0;
 for(unsigned k=8;k<=14;k+=2)for(unsigned depth=0;depth<2;depth++){
  init_world(world_ram,16);arm(private_ram,0,k,3200,3200);put(private_ram,0x61a6,depth?0xffff:0);
  ZtMpActorLife life={0};assert(zt_mp_pool_refresh(world_ram,&life));unsigned slot;uint64_t gen;
  for(unsigned j=0;j<3;j++){
   assert(zt_mp_pool_allocate(world_ram,&life,&slot,&gen)==1);unsigned a=0x11e8+76*slot;put(world_ram,a+4,0x40);world_ram[a+50]=j==1?0:1;put(world_ram,a+32,j==1?3500:3300);put(world_ram,a+34,3200);assert(zt_mp_pool_refresh(world_ram,&life));
  }
  assert(zt_mp_pool_remove(world_ram,&life,16,0,life.generation[0])==1);
  direct(world_ram,private_ram,0);assert(hits==!depth);if(hits)assert(hit_address==0xff11e8+76);
  ZtMpCombatMember m[36]={{0}};m[0]=(ZtMpCombatMember){private_ram,NULL,1};ZtMpWeaponEvent e={0};assert(zt_mp_weapon_step(world_ram,&life,&m[0],0,1,m,0,16,0,rom,sizeof rom,&e)==1);assert(e.hit==hits);if(hits)assert(e.peer==36&&e.slot==1&&e.generation==life.generation[1]);assert(w(private_ram,0x1038)==w(ref,0x1038));cases++;
 }
 printf("PASS %u co-op native target comparisons, sparse original actor list, same-floor selection and original depth cutoff\n",cases);
}
int main(int argc,char**argv){assert(argc==2);FILE*f=fopen(argv[1],"rb");assert(f&&fread(rom,1,sizeof rom,f)==sizeof rom&&fgetc(f)==EOF);fclose(f);assert(zt_test_is_exact_retail_rom(rom,sizeof rom));
 unsigned cases=0,mutations=0,allocs=0,fullcases=0;
 for(unsigned dm=0;dm<2;dm++)for(unsigned k=8;k<=14;k+=2)for(unsigned type=0;type<4;type++)for(unsigned full=0;full<2;full++){
  unsigned floor=6,grid=0x7cd6+1024*floor,cell=12*32+13;unsigned cls=type==3?127:type?119+2*type:1;init_world(world_ram,16);arm(private_ram,floor,k,3200,3200);arm(target_ram,floor,k,3000,3200);world_ram[0x7bc6+110]=cls;world_ram[0x7bc6+2]=1;world_ram[grid+cell]=type?110:2;world_ram[0x6340]=2;world_ram[0x6342]=3;world_ram[0x6346]=4;put(private_ram,0x61a6,0xffff);
  ZtMpActorLife life={0};assert(zt_mp_pool_refresh(world_ram,&life));unsigned slot;uint64_t gen;unsigned n=full?64:3;for(unsigned i=0;i<n;i++){assert(zt_mp_pool_allocate(world_ram,&life,&slot,&gen)==1);unsigned a=0x11e8+76*slot;world_ram[a+50]=5;put(world_ram,a+32,3500);put(world_ram,a+34,3200);assert(zt_mp_pool_refresh(world_ram,&life));}
  if(!full)assert(zt_mp_pool_remove(world_ram,&life,16,1,life.generation[1])==1);
  memcpy(old_world,world_ram,65536);direct(world_ram,private_ram,floor);ZtMpActorLife expected=life;assert(zt_mp_pool_refresh(ref,&expected));ZtMpCombatMember m[36]={{0}};m[0]=(ZtMpCombatMember){private_ram,NULL,1};m[1]=(ZtMpCombatMember){target_ram,NULL,1};ZtMpWeaponEvent e={0};int ok=zt_mp_weapon_step(world_ram,&life,&m[0],0,3,m,dm,16,0,rom,sizeof rom,&e);if(ok!=1){fprintf(stderr,"weapon=%u dm=%u type=%u full=%u result=%d\n",k,dm,type,full,ok);return 1;}assert(!e.hit);
  assert(!memcmp(world_ram+0x11e8,ref+0x11e8,0x24ee - 0x11e8));assert(!memcmp(world_ram+0x7cd6,ref+0x7cd6,16*1024));assert(!memcmp(world_ram+6,ref+6,4));assert(!memcmp(&life,&expected,sizeof life));assert(w(private_ram,0x1038)==w(ref,0x1038));
  mutations+=world_ram[grid+cell]!=old_world[grid+cell];allocs+=life.snapshot.count>n-(full?0:1);fullcases+=full;cases++;
 }
 printf("PASS %u direct native shared-world comparisons, %u wall mutations, %u impact allocations, %u full-pool cases\n",cases,mutations,allocs,fullcases);assert(mutations==48&&allocs==10&&fullcases==32);coop_native_targets();return 0;
}
