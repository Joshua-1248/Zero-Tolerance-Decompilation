#include "bzt/bzt_automap_markers_r534.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
static unsigned enemy(ZTCpu*c,unsigned kind,int x,int y,unsigned floor){uint32_t a;assert(bzt_r552_actor_allocate(c,&a)==1);WR16(c,a+4,0xdd);WR32(c,a+0x16,kind?0x16194:0x15624);WR32(c,a+0x12,kind?0x164d8:0x15962);WR32(c,a+0x46,kind?0x1848e2:0x164820);WR16(c,a+0x24,x);WR16(c,a+0x26,y);WR8(c,a+0x36,floor);return a;}
int main(int argc,char**argv){assert(argc==2);FILE*f=fopen(argv[1],"rb");assert(f);uint8_t*rom=malloc(3145728),*ram=malloc(65536),*before=malloc(65536);assert(rom&&ram&&before&&fread(rom,1,3145728,f)==3145728);fclose(f);ZTCpu c={0};c.ram=ram;c.rom=rom;c.rom_len=3145728;unsigned cases=0,markers=0,guards=0;
 for(unsigned k=0;k<2;k++)for(unsigned extra=0;extra<2;extra++)for(unsigned floor=0;floor<4;floor++)for(unsigned count=0;count<=64;count++){
  memset(ram,0,65536);c.steps=0;c.fault=0;c.step_limit=4096;WR16(&c,0xff0df6,0x1000);WR16(&c,0xff0df8,0x1000);WR16(&c,0xff0dfa,0x1000);WR16(&c,0xff0dfc,0x1000);WR16(&c,0xff0e0e,256);WR8(&c,0xff1053,floor);WR8(&c,0xff0ee1,extra);WR32(&c,0xff0036,0xff0544);WR32(&c,0xff003e,0xff0044);WR16(&c,0xff0042,0);
  unsigned expected=0;int xx[]={0xaff,0xb00,0xb01,0x14ff,0x1500,0x1000,0x1000,0x1000};int yy[]={0x1000,0x1000,0x1000,0x1000,0x1000,0xaff,0x1500,0x1000};
  for(unsigned i=0;i<count;i++){unsigned ix=i%8u,fl=(i%5u)?floor:(floor+1)%4;if(i%7u==0){uint32_t a;assert(bzt_r552_impact_record(&c,xx[ix],yy[ix],&a)==1);WR8(&c,a+0x36,fl);}else{enemy(&c,k,xx[ix],yy[ix],fl);if(fl==floor&&xx[ix]>=0xb00&&xx[ix]<0x1500&&yy[ix]>=0xb00&&yy[ix]<0x1500)expected++;}}
  unsigned planned=999;assert(!bzt_r566_count_actor_markers(&c,&planned)&&planned==expected);BZTAutomapDraw d={0xff0044,0xe2f7,100,0};uint32_t pc=0xf520;assert(!bzt_automap_finish_to(&c,&pc,&d,0x1750)&&pc==0x1750);unsigned player=extra?4:1;assert(RD16(&c,0xff0042)==expected+player&&RD32(&c,0xff003e)==0xff0044+8*(expected+player));
  unsigned idx=0;for(uint32_t a=RD32(&c,BZT_R552_HEAD);a;a=RD32(&c,a)){int x=RD16(&c,a+0x24),y=RD16(&c,a+0x26);if(RD16(&c,a+4)==0xdd&&RD8(&c,a+0x36)==floor&&x>=0xb00&&x<0x1500&&y>=0xb00&&y<0x1500){unsigned addr=0xff0044+8*(player+idx);assert(RD16(&c,addr)==0x106+(unsigned)(y-0xb00)/32&&RD16(&c,addr+2)==player+idx&&RD16(&c,addr+4)==0xe2f7&&RD16(&c,addr+6)==0xe6+(unsigned)(x-0xb00)/32);idx++;}}
  assert(idx==expected);cases++;markers+=expected;
  WR32(&c,0xff003e,0xff0544-8*player);d.queue_end=0xff0544-8*player;pc=0xf520;memcpy(before,ram,65536);if(expected){assert(bzt_automap_finish_to(&c,&pc,&d,0x1750)==-2&&!memcmp(before,ram,65536));guards++;}
  if(count){WR32(&c,RD32(&c,BZT_R552_HEAD)+0x16,0x123456);memcpy(before,ram,65536);assert(bzt_automap_finish_to(&c,&pc,&d,0x1750)==-2&&!memcmp(before,ram,65536));guards++;}
 }
 printf("PASS %u mixed actor automap fixtures, %u actual enemy marker records, %u capacity/unknown-actor guards\n",cases,markers,guards);free(rom);free(ram);free(before);return 0;}
