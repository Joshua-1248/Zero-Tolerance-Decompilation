#include "bzt/bzt_live_hud_r543.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
static uint16_t r16(void*p,uint32_t a){return (uint16_t)RD16((ZTCpu*)p,a);}
static uint32_t r32(void*p,uint32_t a){return RD32((ZTCpu*)p,a);}
static void w16(void*p,uint32_t a,uint16_t v){WR16((ZTCpu*)p,a,v);}
static void w32(void*p,uint32_t a,uint32_t v){WR32((ZTCpu*)p,a,v);}
static uint32_t observed_cmd;static unsigned observed_writes;
static void inv_write32(void*p,uint32_t a,uint32_t v){(void)p;assert(a==0xc00004);observed_cmd=v;observed_writes++;}
int main(int argc,char**argv){(void)argv;assert(argc==2);
 uint8_t *ram=calloc(1,65536);assert(ram);ZTCpu c={0};c.ram=ram;
 const unsigned permutations[2][5]={{0,1,2,3,4},{4,2,0,3,1}},draw_order[]={3,4,0,1,2},xpos[]={0xa8,0xd8,0x110,0x148,0x178};
 unsigned tested=0;
 for(unsigned p=0;p<2;p++)for(unsigned mask=0;mask<1024;mask++){
  memset(ram,0,65536);unsigned count=7,q=0xff0074;
  WR32(&c,0xff003eu,q);WR32(&c,0xff0036u,0xff0544);WR16(&c,0xff0042u,count);
  for(unsigned i=0;i<5;i++){ram[0x1080+i]=permutations[p][i];ram[0x1088+i]=(mask>>(2*i))&3;}
  assert(!bzt_r543_hud_icons(&c));
  for(unsigned i=0;i<5;i++){
   unsigned slot=permutations[p][draw_order[i]],old=(mask>>(2*slot))&3;
   assert(ram[0x1088+slot]==(old?old-1:0));
   if(old==0||old==2){assert(RD16(&c,q)==0x83&&RD16(&c,q+2)==(0xf00|count)&&RD16(&c,q+4)==0xe49f+16*slot&&RD16(&c,q+6)==xpos[i]);q+=8;count++;}
  }
  for(unsigned i=0;i<4;i++){assert(RD16(&c,q)==(i<2?0xf8:0x88)&&RD16(&c,q+2)==(0x300|count)&&RD16(&c,q+4)==0x8001&&RD16(&c,q+6)==(i%2?0:1));q+=8;count++;}
  assert(RD32(&c,0xff003e)==q&&RD16(&c,0xff0042)==count&&!c.fault);
  tested++;
 }
 printf("PASS %u inventory animation combinations, independent sprite words and counter expectations\n",tested);
 /* Optional sprite and finalization share the original DMA queue writer. */
 ZTBus bus={0};bus.context=&c;bus.read16=r16;bus.read32=r32;bus.write16=w16;bus.write32=w32;
 for(unsigned empty=0;empty<2;empty++){
  memset(ram,0,65536);WR32(&c,0xff0036,0xff0544);WR32(&c,0xff003e,0xff0044);WR16(&c,0xff0042,1);
  uint32_t pc=0xf88e;WR16(&c,0xff5f42,empty?0:1);assert(!bzt_r543_hud_finish(&c,&pc)&&pc==0x1756);
  if(!empty)assert(RD16(&c,0xff0044)==0xb6&&RD16(&c,0xff0046)==0x501&&RD16(&c,0xff0048)==0xe53d&&RD16(&c,0xff004a)==0x89);
  pc=0x1768;assert(!bzt_r543_frame_close(&c,&bus,&pc)&&pc==0x179e);
  assert(RD8(&c,0xff0047)==0&&RD32(&c,0xff0036)==0xff0552&&RD32(&c,0xff0552)==0xffffffffu);
  const unsigned words[]={0x9304,0x9400,0x9522,0x9680,0x977f,0x7800,0x82};
  for(unsigned i=0;i<7;i++)assert(RD16(&c,0xff0544+2*i)==words[i]);
 }
 memset(ram,0,65536);WR32(&c,0xff003e,0xff0044);WR32(&c,0xff0036,0xff0544);WR16(&c,0xff0042,1);ram[0x1080]=5;
 assert(bzt_r543_hud_icons(&c)==-2&&RD32(&c,0xff003e)==0xff0044&&RD16(&c,0xff0042)==1);
 ram[0x1080]=0;ram[0x1088]=4;assert(bzt_r543_hud_icons(&c)==-2);
 WR32(&c,0xff003e,0xff0540);assert(bzt_r543_hud_icons(&c)==-2);
 uint32_t pc=0x1762;WR16(&c,0xff1094,0xffff);WR16(&c,0xff1096,0xffff);WR16(&c,0xff1098,6);WR16(&c,0xff0ee0,80);assert(bzt_r545_inventory_tick(&c,NULL,&pc)==-2&&pc==0x11a5e);
 pc=0x1762;WR16(&c,0xff0ee0,1);assert(!bzt_r545_inventory_tick(&c,NULL,&pc)&&pc==0x1768);
 ZTBus invbus={0};invbus.write32=inv_write32;
 WR16(&c,0xff1078,1);WR16(&c,0xff107a,0x300);WR16(&c,0xff0ee0,80);pc=0x1762;
 assert(!bzt_r545_inventory_tick(&c,&invbus,&pc)&&pc==0x1768&&RD16(&c,0xff107a)==0x200&&observed_writes==1&&observed_cmd==0x60480002);
 WR16(&c,0xff107a,0x100);pc=0x1762;
 assert(!bzt_r545_inventory_tick(&c,&invbus,&pc)&&pc==0x1768&&!RD16(&c,0xff1078)&&!RD16(&c,0xff107a)&&RD16(&c,0xff2a72)==1&&RD16(&c,0xff1098)==0xffff&&observed_writes==2&&observed_cmd==0x5fe00002);
 pc=0x1762;assert(!bzt_r545_inventory_tick(&c,&invbus,&pc)&&pc==0x1768&&observed_writes==2);
 puts("PASS periodic item debit, depletion, VDP address and disabled-slot behavior");
 free(ram);puts("PASS optional/empty sprite queue, original DMA command words and unsupported-state guards");return 0;
}
