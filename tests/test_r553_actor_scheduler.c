#include "bzt/bzt_actor_scheduler_r553.h"
#include "bzt/bzt_special_trigger_r553.h"
#include "bzt/bzt_actor_projection_r553.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
int main(int argc,char **argv){
 assert(argc==2);uint8_t *ram=calloc(65536,1),*before=malloc(65536);assert(ram&&before);
 ZTCpu c={0};c.ram=ram;uint32_t a[64];
 WR16(&c,0xff0dfa,0xe123);WR16(&c,0xff0dfc,0x8234);WR16(&c,0xff0e28,17);WR16(&c,0xff0e0e,255);WR16(&c,0xff0e10,0xfffe);
 WR8(&c,0xff1053,4);
 for(unsigned i=0;i<64;i++){
  assert(bzt_r552_impact_record(&c,0x1000+i,0x1200+i,&a[i])==1);
  WR8(&c,a[i]+0x23,i%4);WR8(&c,a[i]+0x38,i%4);
 }
 unsigned remaining=64,updates=0,removed=0;
 unsigned counter[64],phase[64],height[64],alive[64];
 for(unsigned i=0;i<64;i++){counter[i]=phase[i]=i%4;height[i]=17;alive[i]=1;}
 for(unsigned tick=0;tick<8;tick++){
  assert(!bzt_r553_impact_scheduler(&c));assert(bzt_r552_pool_valid(&c));
  assert(RD16(&c,0xff0dfa)==0x123&&RD16(&c,0xff0dfc)==0x234);
  assert(RD16(&c,0xff1206)==0x123&&RD16(&c,0xff1208)==0x234&&RD16(&c,0xff120a)==17&&RD16(&c,0xff1210)==255&&RD16(&c,0xff1212)==0xfffe&&RD8(&c,0xff1218)==4&&RD32(&c,0xff11ec)==0xe024);
  for(unsigned i=0;i<64;i++)if(alive[i]){
   if(counter[i])counter[i]--;else{updates++;if(phase[i]){phase[i]--;height[i]+=2;}else{phase[i]=255;alive[i]=0;remaining--;removed++;}}
   assert(RD16(&c,a[i]+4)==alive[i]&&RD8(&c,a[i]+0x23)==counter[i]&&RD8(&c,a[i]+0x38)==phase[i]&&RD16(&c,a[i]+0x28)==height[i]);
   assert(RD16(&c,a[i]+0x2a)==0x1000+i&&RD16(&c,a[i]+0x2c)==0x1200+i);
  }
  assert(RD16(&c,BZT_R552_COUNT)==remaining);
 }
 assert(!remaining&&removed==64&&updates==160&&!RD32(&c,BZT_R552_HEAD));
 /* Simultaneous expiry and reuse, invalid-owner removal, negative due count,
  * unknown callbacks and linked mode must not publish partial state. */
 for(unsigned i=0;i<64;i++){assert(bzt_r552_impact_record(&c,0x1000,0x1000,&a[i])==1);WR8(&c,a[i]+0x38,0);}
 assert(!bzt_r553_impact_scheduler(&c)&&!RD16(&c,BZT_R552_COUNT));
 assert(bzt_r552_impact_record(&c,0x1000,0x1000,&a[0])==1);WR8(&c,a[0]+0x36,16);
 assert(!bzt_r553_impact_scheduler(&c)&&!RD16(&c,BZT_R552_COUNT));
 assert(bzt_r552_impact_record(&c,0x1000,0x1000,&a[0])==1);WR8(&c,a[0]+0x23,255);
 assert(!bzt_r553_impact_scheduler(&c)&&RD8(&c,a[0]+0x38)==2&&RD8(&c,a[0]+0x23)==0);
 WR32(&c,a[0]+0x16,0x123456);memcpy(before,ram,65536);assert(bzt_r553_impact_scheduler(&c)==-2&&!memcmp(before,ram,65536));
 WR32(&c,a[0]+0x16,0x1dc20);WR16(&c,0xff2c5c,1);memcpy(before,ram,65536);assert(bzt_r553_impact_scheduler(&c)==-2&&!memcmp(before,ram,65536));
 WR16(&c,0xff2c5c,0);WR32(&c,BZT_R552_HEAD,a[0]+1);memcpy(before,ram,65536);assert(bzt_r553_impact_scheduler(&c)==-2&&!memcmp(before,ram,65536));
 puts("PASS shared native scheduler: 64 staggered actors, 160 due callbacks, 64 simultaneous expirations, invalid owner, signed counter, guards");
 FILE *f=fopen(argv[1],"rb");assert(f);uint8_t *rom=malloc(3145728);assert(rom&&fread(rom,1,3145728,f)==3145728);fclose(f);c.rom=rom;c.rom_len=3145728;
 memset(ram,0,65536);BZTSpecialTrigger553 t={0};
 assert(!bzt_r553_special_scan(&c,0x1a80,0x0900,&t));
 unsigned center=9*32+26,checks=0;static const unsigned order[]={0,4,1,5,2,6,3,7};
 for(unsigned k=0;k<8;k++)for(int dy=-1;dy<=1;dy++)for(int dx=-1;dx<=1;dx++){
  unsigned cell=(unsigned)((int)center+32*dy+dx);ram[0xa5fa+cell]=rom[0x149f0+order[k]];memcpy(before,ram,65536);
  assert(bzt_r553_special_scan(&c,0x1a80,0x0900,&t)==1&&t.cell==cell&&t.tile==rom[0x149f0+order[k]]&&t.comparison==k&&!memcmp(before,ram,65536));
  ram[0xa5fa+cell]=0;checks++;
 }
 ram[0xa5fa+center]=rom[0x149f0];ram[0xa5fa+center-33]=rom[0x149f7];
 assert(bzt_r553_special_scan(&c,0x1a80,0x0900,&t)==1&&t.cell==center-33);
 WR16(&c,0xff3c70,1);assert(!bzt_r553_special_scan(&c,0x1a80,0x0900,&t));WR16(&c,0xff3c70,0);
 assert(bzt_r553_special_scan(&c,0,0,&t)==-1&&bzt_r553_special_scan(&c,8191,8191,&t)==-1);
 printf("PASS original July trigger table: %u radius-one matches, ordering, suppression, edges\n",checks);
 /* Cardinal projection and signed depth/cross-product cases. */
 memset(ram,0,65536);WR16(&c,0xff0dfa,0x1000);WR16(&c,0xff0dfc,0x1000);
 assert(bzt_r552_impact_record(&c,0x1100,0x1000,&a[0])==1);
 BZTActorProjection553 pr;unsigned proj=0;
 static const int dir[4][2]={{256,0},{0,256},{-256,0},{0,-256}};
 for(unsigned heading=0;heading<4;heading++){
  int vx=dir[heading][0],vy=dir[heading][1];WR16(&c,0xff0e0e,vx);WR16(&c,0xff0e10,vy);
  for(int forward=-256;forward<=1024;forward+=32)for(int side=-128;side<=128;side+=16){
   int x=4096+forward*vx/256-side*vy/256,y=4096+forward*vy/256+side*vx/256;
   WR16(&c,a[0]+0x24,x);WR16(&c,a[0]+0x26,y);
   int rc=bzt_r553_actor_project(&c,a[0],&pr);
   if(forward<=0)assert(rc==0);else{
    int scale=65536/(4*forward);if(scale>300)scale=300;
    assert(rc==1&&pr.scale==scale&&pr.center==64+64*side/forward);
   }proj++;
  }
 }
 WR8(&c,a[0]+0x36,1);assert(!bzt_r553_actor_project(&c,a[0],&pr));
 printf("PASS %u cardinal actor projection fixtures and owner mismatch\n",proj);
 free(rom);free(before);free(ram);return 0;
}
