#include "bzt/bzt_enemy_ai_r566.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
/* Independent LOS arithmetic: all five traces, original DBF count,
 * signed division truncation and shape-specific inclusive edges. */
static int trace(ZTCpu*c,int x,int y,int ex,int ey){
 int n=bzt_r564_distance((int16_t)(x-ex),(int16_t)(y-ey))>>6;
 if(n<=1)return 0;
 int dx=(ex-x)/n,dy=(ey-y)/n;
 for(int i=1;i<n;i++){
  int px=x+dx*i,py=y+dy*i;assert(px>=0&&px<8192&&py>=0&&py<8192);
  unsigned tile=c->ram[0xa5fa+(py>>8)*32+(px>>8)],p=c->ram[0xa4ea+tile],s=c->rom[0xec6c+p];
  unsigned fx=px&255,fy=py&255;
  if(s==1||s>=6||(s==2&&fx>fy)||(s==3&&fx>255-fy)||(s==4&&fx<fy)||(s==5&&fx<255-fy))return 1;
 }
 return 0;
}
static int ref_los(ZTCpu*c,int x,int y,int ex,int ey){return trace(c,x,y,ex,ey)||trace(c,x,y,ex+28,ey)||trace(c,x,y,ex-28,ey)||trace(c,x,y,ex,ey+28)||trace(c,x,y,ex,ey-28);}
static uint32_t rng(uint32_t s){return s*UINT32_C(0xbb40e673)+1u;}
int main(int argc,char**argv){assert(argc==2);FILE*f=fopen(argv[1],"rb");assert(f);uint8_t*rom=malloc(3145728),*ram=calloc(65536,1),*before=malloc(65536);assert(rom&&ram&&before&&fread(rom,1,3145728,f)==3145728);fclose(f);ZTCpu c={0};c.ram=ram;c.rom=rom;c.rom_len=3145728;for(unsigned i=0;i<256;i++)ram[0xa4ea+i]=i;
 unsigned cases=0,blocked=0,clear=0,offset_only=0;
 for(unsigned shape=0;shape<8;shape++)for(unsigned y=0;y<256;y+=31)for(unsigned x=0;x<256;x+=31)for(unsigned dir=0;dir<4;dir++){
  memset(ram+0xa5fa,0,1024);ram[0xa5fa+12*32+12]=shape;
  int tx=dir<2?11*256+128:12*256+x,ty=dir<2?12*256+y:11*256+128;
  int ex=dir<2?13*256+128:12*256+(dir==2?x:255-x),ey=dir<2?12*256+(dir==0?y:255-y):13*256+128;
  int expect=ref_los(&c,tx,ty,ex,ey),got=bzt_r567_los(&c,tx,ty,ex,ey);
  if(got!=expect){fprintf(stderr,"LOS mismatch %u %u %u %u expected %d got %d\n",shape,x,y,dir,expect,got);return 1;}
  cases++;blocked+=got;clear+=!got;offset_only+=got&&!trace(&c,tx,ty,ex,ey);
 }
 assert(bzt_r567_los(&c,0,0,27,100)==-2&&bzt_r567_los(&c,8192,0,100,100)==-2&&bzt_r567_los(&c,0,0,8164,100)==-2);
 unsigned plans=0,miss=0,hits=0,silent=0;uint32_t seed=123;
 memset(ram+0xa5fa,0,1024);
 for(unsigned kind=0;kind<2;kind++){
 uint32_t a;assert(bzt_r552_actor_allocate(&c,&a)==1);WR16(&c,a+4,0xdd);WR32(&c,a+0x16,kind?0x16194:0x15624);WR32(&c,a+0x12,kind?0x164d8:0x15962);WR32(&c,a+0x46,kind?0x1848e2:0x164820);WR32(&c,a+6,0xff11e2);WR16(&c,0xff1206,3000);WR16(&c,0xff1208,3000);WR16(&c,a+0x26,3000);
 for(unsigned dist=128;dist<=1536;dist+=128)for(unsigned crouch=0;crouch<2;crouch++)for(unsigned flag=0;flag<2;flag++)for(unsigned j=0;j<32;j++){
  WR16(&c,a+0x24,3000+dist);WR16(&c,0xff0e28,crouch?0xffff:0);WR16(&c,0xff0edc,flag);WR32(&c,0xff0006,seed);memcpy(before,ram,65536);BZTEnemyAttack567 p;assert(!bzt_r567_attack_plan(&c,a,&p)&&!memcmp(before,ram,65536));
  uint32_t s=rng(seed);unsigned threshold=crouch?(flag?379:512):(flag?768:1024),roll=(s>>8)&1023;assert(!p.blocked&&p.threshold==threshold&&p.roll==roll);
  if(roll>=threshold){assert(p.random_calls==1&&p.seed==s&&p.sounds==2&&!p.damage);miss++;}
  else if(dist>=1024){assert(p.random_calls==1&&p.seed==s&&!p.sounds&&!p.damage&&p.distance==dist);silent++;}
  else{s=rng(s);unsigned dmg=(s>>8)&3;assert(p.random_calls==2&&p.seed==s&&p.damage==dmg&&p.sounds==(dmg?2:0)&&p.distance==dist);hits+=dmg!=0;silent+=dmg==0;}
  seed=rng(seed);plans++;
 }
 WR16(&c,a+0x24,3500);ram[0xa5fa+11*32+12]=1;BZTEnemyAttack567 p;memcpy(before,ram,65536);assert(!bzt_r567_attack_plan(&c,a,&p)&&p.blocked&&!p.random_calls&&p.seed==RD32(&c,0xff0006)&&!memcmp(before,ram,65536));ram[0xa5fa+11*32+12]=0;
 /* Direct integration at the original attack timer: clear/far, obstructed,
  * and audible/damaging paths. Only complete silent branches may commit. */
 WR16(&c,0xff0dfa,3000);WR16(&c,0xff0dfc,3000);WR16(&c,0xff0e28,0);WR16(&c,0xff0edc,0);WR16(&c,0xff0ee0,1);
 WR16(&c,a+0x24,4300);WR16(&c,a+0x3c,4300);WR16(&c,a+0x3e,3000);WR16(&c,a+0x3a,600);WR8(&c,a+0x50,kind?255:1);WR8(&c,a+0x38,1);WR8(&c,a+0x39,6);WR32(&c,0xff0006,seed);
 uint32_t pc;assert(!bzt_r566_enemy_update(&c,a,&pc)&&!pc&&RD8(&c,a+0x38)==1&&RD8(&c,a+0x39)==5&&RD32(&c,0xff0006)==rng(seed));
 WR16(&c,a+0x24,3500);WR16(&c,a+0x3c,3500);WR8(&c,a+0x38,1);WR8(&c,a+0x39,6);WR32(&c,0xff0006,seed);ram[0xa5fa+11*32+12]=1;
 assert(!bzt_r566_enemy_update(&c,a,&pc)&&!pc&&RD8(&c,a+0x38)==0&&RD8(&c,a+0x39)==(kind?5:15)&&RD32(&c,0xff0006)==(kind?seed:rng(rng(seed))));
 ram[0xa5fa+11*32+12]=0;
 WR16(&c,a+0x3c,3500);WR16(&c,a+0x3e,3000);WR8(&c,a+0x38,1);WR8(&c,a+0x39,6);while(!((rng(rng(seed))>>8)&3u))seed=rng(seed);WR32(&c,0xff0006,seed);memcpy(before,ram,65536);
 assert(bzt_r566_enemy_update(&c,a,&pc)==-2&&pc==(kind?0x16360u:0x157eeu)&&!memcmp(before,ram,65536));
 }
 assert(blocked&&clear&&offset_only&&miss&&hits&&silent);printf("PASS %u LOS comparisons (%u blocked, %u clear, %u offset-only), %u attack plans (%u probability misses, %u damage callbacks, %u silent returns), 2 blocked plans, 3 range guards, 6 direct attack-state integration checks\n",cases,blocked,clear,offset_only,plans,miss,hits,silent);free(rom);free(ram);free(before);return 0;}
