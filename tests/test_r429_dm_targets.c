/* Direct native $11C2C comparisons: physical scratch records in reference,
 * read-only host aperture in production. Neither changes original code. */
#define main r388_main_unused
#include "test_r388_gameplay.c"
#undef main
#include "../new/multiplayer/zt_mp_weapon.h"
extern void f_011C2C(ZTCpu *);
#define POOL 0x11e8u
#define REC 76u
#define EXTRA 0xe100u
static uint8_t players[36][65536];
static unsigned peers,tail,linked,hit,hitaddr,mag,dx,dy,scan_count;
static uint8_t saved[6],savedlink[4];
static void restore(ZTCpu*c){if(linked){if(tail<64)memcpy(c->ram+POOL+REC*tail,savedlink,4);memcpy(c->ram+0x24e8,saved,6);linked=0;}}
static void hook(ZTCpu*c){
 if(c->last_pc==0x167b0){ZtMpActorSnapshot snap;assert(!linked&&zt_mp_actor_snapshot(c->ram,&snap));tail=snap.count?snap.order[snap.count-1]:64;memcpy(saved,c->ram+0x24e8,6);if(tail<64){memcpy(savedlink,c->ram+POOL+REC*tail,4);lng(c->ram,POOL+REC*tail,0xff0000+EXTRA);}else lng(c->ram,0x24ea,0xff0000+EXTRA);put(c->ram,0x24e8,snap.count+peers);scan_count=snap.count+peers;linked=1;}
 if(c->last_pc==0x16860||c->last_pc==0x1688c||c->last_pc==0x168a8||c->last_pc==0xa8b6||c->last_pc==0x13466)restore(c);
 switch(c->last_pc){case 0x12138:case 0x12f4a:case 0x12fdc:case 0x130c6:case 0x1316a:assert(!hit);hit=1;hitaddr=c->a[0];mag=c->d[0]&65535;dx=c->d[3]&65535;dy=c->d[4]&65535;c->a[1]=0x13298;restore(c);break;default:break;}
}
static void arm(uint8_t*r,unsigned floor,unsigned k,unsigned x,unsigned y){init_member(r,16,floor,0,x,y);put(r,0x1036,k);put(r,0x1038,0x1000);r[0x104f]=1;r[0x1050]=k;r[0x1051]=255;}
static void direct(const uint8_t *world,const uint8_t *player){
 memcpy(ref,player,65536);memcpy(ref+6,world+6,4);memcpy(ref+0xff6,world+0xff6,2);memcpy(ref+POOL,world+POOL,0x24ee - POOL);memcpy(ref+0x272c,world+0x272c,6);memcpy(ref+0x7bc6,world+0x7bc6,0x110+16*1024);memcpy(ref+0x6340,world+0x6340,8);ref[0xccd6]=world[0xccd6];
 put(ref,2,0);put(ref,0xeb6,w(world,0xeb6));lng(ref,0x1024,0xff7cd6);lng(ref,0xe12,0xff7cd6+12*32+12);put(ref,0x1028,0);ref[0x1074]=0;lng(ref,0x3e,0xffe000);put(ref,0x42,0);put(ref,0x2912,0);ref[0x2e]=16;ref[0x32]=0;
 for(unsigned i=0;i<peers;i++){unsigned a=EXTRA+i*REC;memset(ref+a,0,REC);lng(ref,a,i+1<peers?0xff0000+a+REC:0);put(ref,a+4,0x40);lng(ref,a+10,0x13298);put(ref,a+32,w(players[i+1],0xdec));put(ref,a+34,w(players[i+1],0xdee));ref[a+50]=players[i+1][0x1029];}
 ZTCpu c={0};c.ram=ref;c.rom=rom;c.rom_len=sizeof rom;c.a[6]=0xff8000;c.a[7]=0xfff000;c.irq_at=INT64_MAX;c.step_limit=500000;c.io_read=io_read;c.io_write=io_write;c.raster_hook=hook;hit=hitaddr=mag=dx=dy=scan_count=linked=0;f_011C2C(&c);restore(&c);assert(!c.fault&&c.a[7]==0xfff004&&scan_count>=peers);
}
int main(int argc,char **argv){assert(argc==2);FILE*f=fopen(argv[1],"rb");assert(f&&fread(rom,1,sizeof rom,f)==sizeof rom&&fgetc(f)==EOF);fclose(f);assert(zt_test_is_exact_retail_rom(rom,sizeof rom));unsigned cases=0,full=0,wall=0,peerhits=0,nativehits=0,misses=0;
 for(unsigned k=8;k<=14;k+=2)for(unsigned mode=0;mode<5;mode++)for(unsigned size=0;size<3;size++){
  unsigned count=size==0?0:size==1?3:64;peers=size==0?1:35;init_world(world_ram,16);arm(players[0],0,k,3200,3200);put(players[0],0x61a6,mode==2?0xffff:0);
  ZtMpActorLife life={0};assert(zt_mp_pool_refresh(world_ram,&life));unsigned slot;uint64_t gen;
  for(unsigned i=0;i<count;i++){assert(zt_mp_pool_allocate(world_ram,&life,&slot,&gen)==1);unsigned a=POOL+REC*slot;put(world_ram,a+4,0x40);put(world_ram,a+32,i==0&&mode==1?3350:6000);put(world_ram,a+34,3200);world_ram[a+50]=i==0&&mode==1?0:1;assert(zt_mp_pool_refresh(world_ram,&life));}
  ZtMpCombatMember roster[36]={{0}};roster[0]=(ZtMpCombatMember){players[0],NULL,1};for(unsigned i=1;i<=peers;i++){arm(players[i],i==peers?0:1,k,i==peers?(mode==3?4000:3500):6000,3200);roster[i]=(ZtMpCombatMember){players[i],NULL,1};}
  if(mode==3){world_ram[0x7cd6+12*32+13]=1;assert(zt_mp_actor_sight(world_ram,rom,sizeof rom,0,4000,3200,3200,3200)==0);wall++;}
  if(mode==4){players[peers][0x1029]=1;}
  direct(world_ram,players[0]);ZtMpActorLife expected=life;assert(zt_mp_pool_refresh(ref,&expected));ZtMpWeaponEvent e={0};int rc=zt_mp_weapon_step(world_ram,&life,&roster[0],0,(UINT64_C(1)<<(peers+1))-1,roster,1,16,0,rom,sizeof rom,&e);if(rc!=1){fprintf(stderr,"rc=%d k=%u mode=%u size=%u\n",rc,k,mode,size);return 1;}
  assert(e.hit==hit);if(hit){assert(e.magnitude==mag&&e.dx==dx&&e.dy==dy);if(hitaddr>=0xff0000+EXTRA){assert(e.peer==(hitaddr-0xff0000-EXTRA)/REC+1&&e.slot==64);peerhits++;}else{assert(e.peer==36&&e.slot==(hitaddr-0xff0000-POOL)/REC&&e.generation==life.generation[e.slot]);nativehits++;}}else misses++;
  assert(!memcmp(world_ram+POOL,ref+POOL,0x24ee - POOL));assert(!memcmp(world_ram+0x7cd6,ref+0x7cd6,16*1024));assert(!memcmp(world_ram+6,ref+6,4));assert(!memcmp(&life,&expected,sizeof life));assert(w(players[0],0x1038)==w(ref,0x1038));if(size==2){assert(scan_count>=99);full++;}cases++;
 }
 assert(full==20&&wall==12&&peerhits&&nativehits&&misses);printf("PASS %u native DM target comparisons; %u full 64+35 rosters, %u host-LOS disagreement fixtures, %u peer hits, %u native hits, %u misses\n",cases,full,wall,peerhits,nativehits,misses);return 0;
}
