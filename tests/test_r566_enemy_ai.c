#include "bzt/bzt_enemy_ai_r566.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
/* Compare RNG to modular multiplication, and goal selection to the
 * independent formula derived from the original role leaves. */
static uint32_t next_random(uint32_t s){return s*UINT32_C(0xbb40e673)+1u;}
static unsigned make_enemy(ZTCpu*c,unsigned kind){uint32_t a;assert(bzt_r552_actor_allocate(c,&a)==1);WR16(c,a+4,0xdd);WR32(c,a+0x16,kind?0x16194:0x15624);WR32(c,a+0x12,kind?0x164d8:0x15962);WR32(c,a+0x46,kind?0x1848e2:0x164820);WR32(c,a+6,0xff11e2);WR16(c,a+0x24,3000);WR16(c,a+0x26,3200);WR16(c,a+0x3a,600);WR16(c,a+0x3c,3600);WR16(c,a+0x3e,3800);return a;}
static void setup(ZTCpu*c){memset(c->ram,0,65536);for(unsigned i=0;i<256;i++)WR8(c,0xffa4ea+i,i);WR16(c,0xff0dfa,2400);WR16(c,0xff0dfc,2500);WR16(c,0xff1206,2400);WR16(c,0xff1208,2500);WR16(c,0xff1210,(uint16_t)-11);WR16(c,0xff1212,15);WR16(c,0xff0ee0,1);}
int main(int argc,char**argv){assert(argc==2);FILE*f=fopen(argv[1],"rb");assert(f);uint8_t*rom=malloc(3145728),*ram=malloc(65536),*before=malloc(65536),*want=malloc(65536);assert(rom&&ram&&before&&want&&fread(rom,1,3145728,f)==3145728);fclose(f);ZTCpu c={0};c.ram=ram;c.rom=rom;c.rom_len=3145728;setup(&c);uint32_t v,seed=0xdeadbeef;
 for(unsigned i=0;i<4096;i++){WR32(&c,0xff0006,seed);uint32_t n=next_random(seed);assert(!bzt_r566_random(&c,&v)&&v==n&&RD32(&c,0xff0006)==n);seed=n;}
 unsigned goals=0,updates=0,guards=0,refreshes=0;
 for(unsigned kind=0;kind<2;kind++)for(unsigned role=0;role<4;role++)if(kind||role)for(unsigned heading=0;heading<512;heading+=17)for(unsigned offset=0;offset<2;offset++){
  setup(&c);unsigned a=make_enemy(&c,kind);WR8(&c,a+0x50,role);WR8(&c,a+0x38,1);WR8(&c,a+0x39,1);WR16(&c,a+0x54,offset?367:0);WR16(&c,0xff0e12,heading);WR32(&c,0xff0006,seed);memcpy(want,ram,65536);ZTCpu ref=c;ref.ram=want;uint32_t first=next_random(seed),second=next_random(first);WR32(&ref,0xff0006,kind&&!role?first:second);
  if(!kind||role){unsigned x=2400,y=2500;WR8(&ref,a+0x38,0);WR8(&ref,a+0x39,kind?5:15);if(kind){unsigned angle=offset?367:(second>>8)&511u;WR16(&ref,a+0x54,angle);WR8(&ref,a+0x50,0);angle=(heading+angle)&511; x+=RD16(&ref,0x7a4e + 4*angle);y+=RD16(&ref,0x7a50+4*angle);x-=6;y+=7;}else if(role==1){x-=11;y+=15;}else{unsigned angle=(heading+(role==2?168:344))&511;x+=RD16(&ref,0x7a4e + 4*angle);y+=RD16(&ref,0x7a50+4*angle);}WR16(&ref,a+0x3c,x);WR16(&ref,a+0x3e,y);}
  assert(!bzt_r566_choose_goal(&c,a,kind)&&!memcmp(ram,want,65536));goals++;seed=next_random(seed);
 }
 for(unsigned kind=0;kind<2;kind++)for(unsigned state=0;state<2;state++)for(unsigned timer=1;timer<=20;timer++){
  setup(&c);unsigned a=make_enemy(&c,kind);WR8(&c,a+0x38,state);WR8(&c,a+0x39,timer);WR8(&c,a+0x50,kind?255:1);WR8(&c,a+0x23,255);WR32(&c,0xff0006,seed);memcpy(before,ram,65536);uint32_t pc=0;int rc=bzt_r566_enemy_update(&c,a,&pc);
  if(state&&(timer==5||timer==4||(timer==6&&rc))){assert(rc==-2&&pc&&!memcmp(ram,before,65536));guards++;continue;}
  assert(!rc&&!pc&&!RD8(&c,a+0x23));updates++;
  unsigned x=3000,y=3200;if(!kind||!state){x+=kind?25:18;y+=kind?25:18;}if(kind&&!state&&timer>1){x+=25;y+=25;}assert(RD16(&c,a+0x24)==x&&RD16(&c,a+0x26)==y);
  if(!state&&timer==1){assert(RD8(&c,a+0x38)==1&&RD8(&c,a+0x39)==9);}else if(state&&timer==1){assert(!RD8(&c,a+0x38)&&RD8(&c,a+0x39)==(kind?5:15));if(kind)assert(RD8(&c,a+0x50)==255);else assert(RD32(&c,0xff0006)==next_random(next_random(seed)));}else assert(RD8(&c,a+0x39)==timer-1);
 }
 /* Same-floor periodic refresh, lost-target and distant callback guards. */
 for(unsigned i=0;i<64;i++){
  setup(&c);unsigned a=make_enemy(&c,0);WR8(&c,a+0x38,0);WR8(&c,a+0x39,10);WR8(&c,a+0x50,1);WR16(&c,0xff0ee0,(8-RD8(&c,a+0x42))&7);WR32(&c,a+6,0);uint32_t pc;assert(!bzt_r566_enemy_update(&c,a,&pc)&&RD32(&c,a+6)==0xff11e2);refreshes++;
  WR16(&c,0xff0ee0,1);WR16(&c,0xff1206,7000);WR16(&c,0xff1208,7000);memcpy(before,ram,65536);assert(bzt_r566_enemy_update(&c,a,&pc)==-2&&pc==0x1e1f6&&!memcmp(before,ram,65536));guards++;
 }
 setup(&c);unsigned a=make_enemy(&c,1);WR16(&c,a+0x3c,3000);WR16(&c,a+0x3e,3200);WR8(&c,a+0x39,10);WR8(&c,a+0x50,255);WR32(&c,0xff0006,seed);uint32_t pc;assert(!bzt_r566_enemy_update(&c,a,&pc)&&RD8(&c,a+0x39)==5&&RD8(&c,a+0x50)==0&&RD32(&c,0xff0006)==next_random(next_random(seed)));updates++;
 /* Original two-axis bug: both near-goal checks read X. */
 setup(&c);a=make_enemy(&c,1);WR16(&c,a+0x3c,3010);WR16(&c,a+0x3e,3800);WR8(&c,a+0x39,10);WR8(&c,a+0x50,255);WR32(&c,0xff0006,seed);assert(!bzt_r566_enemy_update(&c,a,&pc)&&RD8(&c,a+0x39)==5&&RD8(&c,a+0x50)==0);updates++;
 for(unsigned state=2;state<7;state++){WR8(&c,a+0x38,state);memcpy(before,ram,65536);assert(bzt_r566_enemy_update(&c,a,&pc)==-2&&!memcmp(before,ram,65536));guards++;}
 printf("PASS 4096 RNG states, %u whole-RAM goal fixtures, %u normal state updates, %u target refreshes, %u rollback guards\n",goals,updates,refreshes,guards);free(rom);free(ram);free(before);free(want);return 0;}
