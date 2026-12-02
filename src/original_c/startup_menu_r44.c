#include "startup_menu_r44.h"
#include <stdint.h>
#define W16(d,v) zt41_w16(b,d,v)
#define W32(d,v) zt41_w32(b,d,v)
#define R16(d) zt41_r16(b,d)
#define R8(d) zt41_r8(b,d)
#define CALL(pc) do{if(call(user,b,(pc),&r))return -3;}while(0)
#define VDP_CMD 0xC00004u
#define VDP_DATA 0xC00000u
static uint32_t cmd(uint16_t val){return ((uint32_t)(0x4000u|(val&0x3FFFu))<<16)|(val>>14);}
static void upload(const ZTBus*b,uint32_t vdp,uint32_t addr,unsigned words){
 b->write32(b->context,VDP_CMD,vdp);
 for(unsigned i=0;i<words;i++)b->write32(b->context,VDP_DATA,b->read32(b->context,addr+4u*i));
}
int zt44_menu_tile_painter(const ZTBus*b,ZT44StartupCall call,void*user){
 ZT44MenuRegs r={0};uint32_t map,lookup=zt41_addr(-1082);unsigned row,col;
 if(!zt41_writer(b)||!call)return -1;
 b->write32(b->context,VDP_CMD,0x4CE00001u);
 map=zt41_r32(b,-28636);
 for(row=0;row<16u;row++){
  for(col=0;col<16u;col++){
   uint32_t pos=map+row*64u+col*2u;
   for(unsigned pass=0;pass<2u;pass++){
    uint32_t a1,a2;
    r.d0=b->read8(b->context,pos+pass*32u);
    r.d3=b->read8(b->context,lookup+(uint8_t)r.d0);
    CALL(0x000E238u);
    a1=b->read32(b->context,0x3372u+4u*(uint16_t)r.d3);
    r.d0=b->read8(b->context,pos+pass*32u+1u);
    r.d3=b->read8(b->context,lookup+(uint8_t)r.d0);
    CALL(0x000E238u);
    a2=b->read32(b->context,0x3372u+4u*(uint16_t)r.d3);
    for(unsigned i=0;i<4u;i++){
     b->write16(b->context,VDP_DATA,b->read16(b->context,a1+4u*i));
     b->write16(b->context,VDP_DATA,b->read16(b->context,a2+4u*i));
    }
   }
  }
 }
 b->write32(b->context,VDP_CMD,0x4D180003u);
 {uint16_t offs=(uint16_t)((uint16_t)((uint16_t)(R16(-22756)<<4u)+R16(-28632))<<4u);
  uint32_t a=zt41_addaw(0x30B2u,offs);
  for(unsigned i=0;i<16;i++){
   uint8_t x=b->read8(b->context,a+i);uint16_t t;
   if(x<0x30u)t=0x8000u;
   else if(x<=0x39u)t=(uint16_t)(0xE243u+(uint16_t)(x-0x30u));
   else t=(uint16_t)(0xE24Du+(uint8_t)(x-0x41u));
   b->write16(b->context,VDP_DATA,t);
  }
 }
 return 0;
}
int zt44_startup_menu(const ZTBus*b,ZT44StartupCall call,void*user,unsigned max_frames){
 ZT44MenuRegs r={0};uint16_t d2,d3,cur;unsigned frame;
 if(!zt41_writer(b)||!call||!max_frames)return -1;
 W16(-32766,0u);CALL(0x1A34u);
 b->write16(b->context,VDP_CMD,0x8124u);CALL(0x1A0Cu);
 b->write32(b->context,VDP_CMD,0xC07E0000u);b->write16(b->context,VDP_DATA,0u);
 CALL(0xC633Au);CALL(0x0CAAu);CALL(0x0C5Au);
 r.d0=0x2820u;r.d1=0xE000u;r.d2=0x18u;r.d3=0x6000u;r.a0=0x12D43Eu;
 CALL(0x1F72u);
 upload(b,0x73600000u,0x12E846u,144u);
 upload(b,0x75A00000u,0x125116u,1200u);
 upload(b,0x48600001u,0x12EAA6u,288u);
 d2=0xC518u;d3=0xE267u;
 for(unsigned col=0;col<16;col++){
  uint16_t code=d2;d2=(uint16_t)(d2+128u);
  b->write32(b->context,VDP_CMD,cmd(code));
  for(unsigned row=0;row<16;row++){
   b->write16(b->context,VDP_DATA,d3);d3=(uint16_t)(d3+1u);
  }
 }
 b->write32(b->context,VDP_CMD,0x40000010u);
 b->write16(b->context,VDP_DATA,0);b->write16(b->context,VDP_DATA,0xFFFCu);
 upload(b,0xC0400000u,0x1CDAEu,8u);
 if(zt44_menu_tile_painter(b,call,user))return -3;
 r.a0=zt41_addr(-31420);b->write32(b->context,r.a0,0xFFFFFFFFu);
 W32(-32714,r.a0);W16(-32702,1u);W32(-32706,0xFF0044u);
 W16(-28630,R16(-22742));r.d1=R16(-28630);CALL(0x5755Eu);
 W16(-28628,0u);CALL(0x1A34u);
 b->write16(b->context,VDP_CMD,0x8164u);CALL(0x1A34u);
 for(frame=0;frame<max_frames;frame++){
  uint8_t buttons,old;
  CALL(0x079Au);CALL(0x0D36u);
  buttons=R8(-32722);old=R8(-32718);
  if(buttons&1u){
   if(!(old&1u))zt41_w8(b,-28628,0x10u);
   else{
    zt41_w8(b,-28628,(uint8_t)(R8(-28628)-1u));
    if(R8(-28628)!=1u)goto forward;
    zt41_w8(b,-28628,4u);
   }
   if(R16(-28630)!=0u){
    cur=(uint16_t)(R16(-28630)-1u);W16(-28630,cur);
    r.d1=cur;CALL(0x5755Eu);r.d0=0x6Bu;CALL(0xD760u);
   }else zt41_w8(b,-28628,0u);
  }else zt41_w8(b,-28628,0u);
forward:
  if(buttons&2u){
   if(!(old&2u))zt41_w8(b,-28627,0x10u);
   else{
    zt41_w8(b,-28627,(uint8_t)(R8(-28627)-1u));
    if(R8(-28627)!=1u)goto finalize;
    zt41_w8(b,-28627,4u);
   }
   if(R16(-28630)!=R16(-22742)){
    cur=(uint16_t)(R16(-28630)+1u);W16(-28630,cur);
    r.d1=cur;CALL(0x5755Eu);r.d0=0x6Bu;CALL(0xD760u);
   }else zt41_w8(b,-28627,0u);
  }else zt41_w8(b,-28627,0u);
finalize:
  W16(-32702,1u);W32(-32706,0xFF0044u);
  if(R8(-32767)&0x10u){
   uint32_t a=zt41_r32(b,-32706);
   int16_t s=(int16_t)R16(-29202),t=(int16_t)R16(-29204);
   b->write16(b->context,a,(uint16_t)((s>>6)+0xD1));a+=2u;
   b->write16(b->context,a,R16(-32702));a+=2u;
   W16(-32702,(uint16_t)(R16(-32702)+1u));
   b->write16(b->context,a,0xE19Du);a+=2u;
   b->write16(b->context,a,(uint16_t)((t>>6)+0xDD));a+=2u;
   W32(-32706,a);
  }
  CALL(0x1D18u);
  r.a0=zt41_r32(b,-32714);b->write32(b->context,r.a0,0xFFFFFFFFu);
  if(R16(-22254)!=0u){if(R16(-22254)==1u)CALL(0x1C0F6u);CALL(0x1C52Cu);}
  if((R8(-31018)&1u)&&(R8(-32722)&0x80u)&&!(R8(-32718)&0x80u)){
   zt41_w8(b,-31018,(uint8_t)(R8(-31018)&~1u));
   r.a0=zt41_addr(-28678);b->write8(b->context,r.a0,0x15u);CALL(0x1C03Au);
  }
  if(!R8(-31018)){
   CALL(0xC6344u);CALL(0x29DAu);return 0;
  }
 }
 return 1;
}
