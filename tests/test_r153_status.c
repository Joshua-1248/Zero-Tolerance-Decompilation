#include "native_level_status_r153.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include <stdint.h>

typedef struct {uint8_t ram[65536];unsigned writes,commands;uint32_t last_cmd;uint16_t data[2];unsigned data_n;} Mem;
static uint8_t r8(void*ctx,uint32_t a){Mem*m=ctx;assert(a>=0xff0000u);return m->ram[a&65535u];}
static uint16_t r16(void*ctx,uint32_t a){return (uint16_t)((unsigned)r8(ctx,a)<<8u|r8(ctx,a+1u));}
static uint32_t r32(void*ctx,uint32_t a){return (uint32_t)r16(ctx,a)<<16u|r16(ctx,a+2u);}
static void w8(Mem*m,uint32_t a,uint8_t v){assert(a>=0xff0000u);m->ram[a&65535u]=v;}
static void w16(void*ctx,uint32_t a,uint16_t v){Mem*m=ctx;m->writes++;
  if(a==0xc00000u){if(m->data_n<2u)m->data[m->data_n++]=v;return;}
  w8(m,a,(uint8_t)(v>>8u));w8(m,a+1u,(uint8_t)v);
}
static void w32(void*ctx,uint32_t a,uint32_t v){Mem*m=ctx;m->writes++;
  if(a==0xc00004u){m->commands++;m->last_cmd=v;return;}
  w8(m,a,(uint8_t)(v>>24u));w8(m,a+1u,(uint8_t)(v>>16u));
  w8(m,a+2u,(uint8_t)(v>>8u));w8(m,a+3u,(uint8_t)v);
}
static void set16(Mem*m,uint32_t a,uint16_t v){w8(m,a,(uint8_t)(v>>8u));w8(m,a+1u,(uint8_t)v);}
static void set32(Mem*m,uint32_t a,uint32_t v){set16(m,a,(uint16_t)(v>>16u));set16(m,a+2u,(uint16_t)v);}
static ZTBus bus(Mem*m){ZTBus b={0};b.context=m;b.read8=r8;b.read16=r16;b.read32=r32;b.write16=w16;b.write32=w32;return b;}
static void reset(Mem*m){memset(m,0,sizeof(*m));set16(m,0xff2730u,0xffffu);}
int main(void){
 Mem m;uint8_t rom[0xb9a8u]={0};ZTBus b;unsigned cases=0;
 reset(&m);b=bus(&m);
 /* $57E0C early return when already completed: no RAM/VDP writes. */
 set16(&m,0xff272cu,1u);
 assert(zt_native_level_statistics_57e0c_r153(&b)==0 && m.writes==0u);cases++;
 reset(&m);
 /* Four matchable tiles, one excluded property and two matching actors. */
 for(unsigned j=1u;j<=5u;j++)m.ram[0x7cd6u+j]=(uint8_t)j;
 m.ram[0x7bc7u]=0x29u;m.ram[0x7bc8u]=0x2bu;m.ram[0x7bc9u]=0x65u;
 m.ram[0x7bcau]=0x6au;m.ram[0x7bcbu]=0x6bu;
 set16(&m,0xff24e8u,2u);set32(&m,0xff24eau,0xff11e8u);
 set32(&m,0xff11e8u,0xff1228u);set16(&m,0xff11ecu,0x14u);
 m.ram[0x121au]=0u;
 set32(&m,0xff1228u,0u);set16(&m,0xff122cu,0x14u);m.ram[0x125au]=0u;
 assert(zt_native_level_statistics_57e0c_r153(&b)==0);
 assert(r16(&m,0xff272eu)==6u && r16(&m,0xff272cu)==0u);
 assert(m.commands==1u && m.last_cmd==0x44820003u && m.data_n==2u);
 assert(m.data[0]==0xe58eu&&m.data[1]==0xe594u);cases++;
 /* Same data, previous count unchanged: no VDP writes on recheck. */
 m.writes=m.commands=m.data_n=0u;set16(&m,0xff2730u,6u);
 assert(zt_native_level_statistics_57e0c_r153(&b)==0&&m.commands==0u);
 assert(r16(&m,0xff272eu)==6u);cases++;
 /* Empty level: original $57EAC-> $1E0C2 enqueues a ROM text pointer. */
 reset(&m);assert(zt_native_level_statistics_57e0c_r153(&b)==0);
 assert(r16(&m,0xff272cu)==0xe1u && r16(&m,0xff272eu)==0u);
 assert(r16(&m,0xff090eu)==1u&&r32(&m,0xff08ceu)==0x1e7b8u);cases++;
 m.writes=0u;assert(zt_native_level_statistics_57e0c_r153(&b)==0 && m.writes==0u);cases++;
 /* Full 16-entry queue cannot overwrite the original allocation. */
 reset(&m);set16(&m,0xff090eu,16u);
 assert(zt_native_level_statistics_57e0c_r153(&b)==0);
 assert(r16(&m,0xff090eu)==16u&&r16(&m,0xff272cu)==0xe1u);cases++;
 /* Invalid queue and pending VDP lock are rejected without mutations. */
 reset(&m);set16(&m,0xff090eu,17u);
 assert(zt_native_level_statistics_57e0c_r153(&b)==-5&&m.writes==0u);cases++;
 reset(&m);set16(&m,0xff0002u,1u);
 assert(zt_native_level_statistics_57e0c_r153(&b)==-4&&m.writes==0u);cases++;
 /* Invalid actor pointers fail before touching original state. */
 reset(&m);set16(&m,0xff24e8u,1u);set32(&m,0xff24eau,0x1234u);
 assert(zt_native_level_statistics_57e0c_r153(&b)==-2&&m.writes==0u);cases++;
 /* Native status digit glyphs are taken from cartridge, never recreated. */
 for(unsigned d=0u;d<10u;d++){
  unsigned addr=0xb992u+2u*d;unsigned glyph=d<2u?(0x28u+d):(0x30u+d-2u);
  rom[addr]=(uint8_t)(glyph>>8u);rom[addr+1u]=(uint8_t)glyph;
 }
 for(unsigned index=0u;index<16u;index++){
  uint8_t mode=0u;unsigned value=165u-index;
  reset(&m);m.ram[0x7cc6u+index]=(uint8_t)(index+8u);
  assert(zt_native_level_digits_b910_r153(rom,sizeof(rom),&b,(uint16_t)index,&mode)==0);
  assert(r16(&m,0xff1028u)==index);
  assert(r32(&m,0xff1024u)==0xff7cd6u+index*1024u);
  assert(r16(&m,0xff6506u)==0x29u);
  assert(r16(&m,0xff650au)==(value/10u%10u<2u?0x28u+value/10u%10u:0x2eu+value/10u%10u));
  assert(r16(&m,0xff650eu)==(value%10u<2u?0x28u+value%10u:0x2eu+value%10u));
  assert(mode==(uint8_t)(index+8u));cases++;
 }
 printf("PASS R153 level status $57E0C actor/tile scan, $1E0C2 queue and $B910 digits: %u scenarios\n",cases);
 return 0;
}
