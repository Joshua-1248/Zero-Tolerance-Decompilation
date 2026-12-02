#include "bzt/bzt_player_damage_r568.h"
#include "native_game_r158_gen.h"
extern void module_dispatch(ZTCpu*,uint32_t,uint32_t);
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
/* Stop retail native reconstruction at the first deferred callback. It
 * provides an independently executed reference for the shared arithmetic,
 * not an emulator trace. July's unconditional ground clear is separately
 * checked from its opcode bytes. */
static void stop_callback(ZTCpu*c){if(c->last_pc==0xd940)FAULT(c,0xd940,0x568);}
static uint8_t*load(const char*path,size_t n){FILE*f=fopen(path,"rb");assert(f);uint8_t*p=malloc(n);assert(p&&fread(p,1,n,f)==n&&fgetc(f)==EOF);fclose(f);return p;}
int main(int argc,char**argv){assert(argc==3);uint8_t*rom=load(argv[1],3145728),*retail=load(argv[2],2097152),*ram=calloc(65536,1),*ref=calloc(65536,1);assert(ram&&ref);assert(!memcmp(rom+0xe154,retail+0xd900,64));assert(!memcmp(rom+0xdfe4,retail+0xd7c0,28));assert(!memcmp(rom+0xe0d0,"\x42\x6e\x8e\x2e",4));
 ZTCpu c={0};c.rom=rom;c.rom_len=3145728;c.ram=ram;
 unsigned cases=0,damaged=0,armored=0,depleted=0,misses=0,cheats=0,messages=0;
 int xy[][2]={{0,0},{1,0},{64,0},{-63,12},{150,-75},{-250,-250},{500,300},{-600,0},{900,-100},{682,0},{683,0},{1023,0}};
 unsigned hp[]={1,8,15,16,25,50,51,65,100},charge[]={1,0x100,0x101,0x500};
 for(unsigned ch=0;ch<5;ch++)for(int stance=-1;stance<=1;stance++)for(unsigned h=0;h<sizeof hp/sizeof *hp;h++)for(unsigned i=0;i<sizeof xy/sizeof *xy;i++)for(unsigned armor=0;armor<5;armor++){
  int dx=xy[i][0],dy=xy[i][1],dist=bzt_r568_distance(dx,dy);if(dist>=1024)continue;
  memset(ram,0,65536);memset(ref,0,65536);WR16(&c,0xff0df2,hp[h]);WR16(&c,0xff0df4,hp[h]);WR16(&c,0xff105a,ch);WR16(&c,0xff0e28,(uint16_t)stance);WR16(&c,0xff109a,armor?7:0xffff);WR16(&c,0xff107c,armor?3:0);WR16(&c,0xff107e,armor?charge[armor-1]:0);WR16(&c,0xff10a8,3);WR16(&c,0xff0e2e,19);WR16(&c,0xff0dfe,41);WR16(&c,0xff0e00,-17);
  ZTCpu r={0};r.ram=ref;r.rom=retail;r.rom_len=2097152;r.a[6]=0xff8000;r.a[7]=0xfff000;r.step_limit=1000;r.raster_hook=stop_callback;r.d[0]=dist;r.d[3]=(uint16_t)dx;r.d[4]=(uint16_t)dy;
  WR16(&r,0xff0de4,hp[h]);WR16(&r,0xff0de6,hp[h]);WR16(&r,0xff1030,ch);WR16(&r,0xff0e1a,(uint16_t)stance);WR16(&r,0xff1064,armor?7:0xffff);WR16(&r,0xff1072,3);WR16(&r,0xff0e20,19);WR16(&r,0xff0df0,41);WR16(&r,0xff0df2,-17);
  BZTPlayerDamage568 p;assert(!bzt_r568_damage_plan(&c,dist,dx,dy,NULL,0,&p));module_dispatch(&r,0xd800,0);
  if(p.processed){assert(r.fault&&r.fault_pc==0xd940&&r.fault_info==0x568);assert(p.health==RD16(&r,0xff0de4));assert(p.previous_health==RD16(&r,0xff0de6));assert(p.flash==RD16(&r,0xff1072));int divisor=p.health>>3;int rx=(int16_t)RD16(&r,0xff0df0),ry=(int16_t)RD16(&r,0xff0df2);if(divisor){rx/=divisor;ry/=divisor;}assert(p.residual_x==rx&&p.residual_y==ry);assert(p.vertical_impulse==RD16(&r,0xff0e1c));assert(p.vertical_timer==RD16(&r,0xff0e24));assert(p.ground_reaction==0);damaged+=!armor;armored+=!!armor;depleted+=p.vest_depleted;messages+=!!p.message;
   if(armor){assert(p.health==hp[h]&&p.display_callback==0x11b0c);assert(p.vest_charge==(charge[armor-1]>256?charge[armor-1]-256:0));}else assert(p.display_callback==0xe1e2);
   ZTR165Cheats cheat={0};cheat.infinite_health=1;BZTPlayerDamage568 q;assert(!bzt_r568_damage_plan(&c,dist,dx,dy,&cheat,1,&q)&&q.health==hp[h]&&q.processed&&q.damage==p.damage&&!q.residual_x&&!q.residual_y);cheat.invincibility=1;assert(!bzt_r568_damage_plan(&c,dist,dx,dy,&cheat,0,&q)&&!q.processed&&q.health==hp[h]&&q.residual_x==41&&q.residual_y==-17);cheats+=2;
  }else{assert(!r.fault&&r.a[7]==0xfff004&&p.health==hp[h]);misses++;}
  assert(RD16(&c,0xff0df2)==hp[h]&&RD16(&c,0xff0dfe)==41);bzt_r568_damage_ram(&c,&p);assert(RD16(&c,0xff0df2)==p.health&&RD16(&c,0xff0dfe)==(uint16_t)p.residual_x);cases++;
 }
 WR8(&c,0xff0915,1);BZTPlayerDamage568 p;assert(!bzt_r568_damage_plan(&c,64,64,0,NULL,0,&p)&&p.flash_only&&p.flash==15&&!p.processed);WR8(&c,0xff0915,0);WR16(&c,0xff0df0,1);assert(!bzt_r568_damage_plan(&c,64,64,0,NULL,0,&p)&&!p.processed&&!p.flash_only);assert(bzt_r568_damage_plan(&c,1024,0,0,NULL,0,&p)==-2);unsigned sound=0;for(unsigned a=0;a<16;a++)for(unsigned b=0;b<16;b++)for(unsigned link=0;link<2;link++){uint16_t ids[2]={0};unsigned n=bzt_r568_attack_sounds(a,b,link,ids);assert(n==(a==b&&!link?2u:0u));if(n)assert(ids[0]==0x5f&&ids[1]==0x83);sound++;}
 printf("PASS %u damage/stance/character/vest comparisons (%u unarmored, %u armored, %u stance misses, %u vest depletion plans, %u message plans), %u cheat policy tests, %u sound routing cases\n",cases,damaged,armored,misses,depleted,messages,cheats,sound);free(rom);free(retail);free(ram);free(ref);return 0;}
