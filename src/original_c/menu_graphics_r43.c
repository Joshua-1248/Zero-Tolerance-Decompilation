#include "menu_graphics_r43.h"
#include <stdint.h>
/* All VDP source addresses/counts and A6 displacements come from verified
 * 68000 opcode bytes; no artwork or ROM data is bundled with the model. */
static uint32_t mask24(uint32_t a){return a&0xFFFFFFu;}
static uint16_t u16(const ZTBus*b,uint32_t a){return b->read16(b->context,mask24(a));}
static uint32_t u32(const ZTBus*b,uint32_t a){return b->read32(b->context,mask24(a));}
static void w16(const ZTBus*b,uint32_t a,uint16_t v){b->write16(b->context,mask24(a),v);}
static void w32(const ZTBus*b,uint32_t a,uint32_t v){b->write32(b->context,mask24(a),v);}
static uint32_t command(uint16_t v){return ((uint32_t)(0x4000u|(v&0x3FFFu))<<16u)|(uint32_t)(v>>14);}
static void transfer(const ZTBus*b,uint32_t vdp,uint32_t source,unsigned longs){
 unsigned i;
 w32(b,0xC00004u,vdp);
 for(i=0;i<longs;i++)w32(b,0xC00000u,u32(b,source+4u*i));
}
#define CB(pc) do {if(cb(user,b,(pc),&a0,&d0,&d1,&d2,&d3,&d6))return -3;}while(0)
int zt43_menu_graphics_setup(const ZTBus*b,ZT43GraphicsHook cb,void*user){
 uint32_t a0=0,d0=0,d1=0,d2=0,d3=0,d6=0;
 uint16_t sel,d4;
 unsigned row,col,i;
 if(!zt41_writer(b)||!cb)return -1;
 CB(0x1A34u);
 w16(b,0xC00004u,0x8124u);
 zt41_w16(b,-32766,0);
 CB(0x1A0Cu);
 /* Original conditional four-way palette/VDP register bank selection. */
 sel=zt41_r16(b,-28578)==0xFFFFu?1u:0u;
 d0=zt41_r16(b,-22758)?1u:0u;
 a0=(sel?0x20F2u:0x2072u)+(d0?0x100u:0u);
 transfer(b,0xC0000000u,a0,32u);
 CB(0x0CAAu);CB(0x0C5Au);
 d0=0x6B20u;d1=0xC000u;d2=0x18u;d3=0xE000u;a0=0x1563E6u;
 CB(0x1F72u);
 w32(b,0xC00004u,0x0B100003u);
 zt41_w32(b,-29236,u32(b,0xC00000u));
 CB(0x2CDCu);
 w32(b,0xC00004u,0x04CA0003u);
 d0=u16(b,0xC00000u);
 CB(0x2CDCu);
 d0=(uint16_t)((uint16_t)(d0&0x7FFu)<<5u);
 w32(b,0xC00004u,command((uint16_t)d0));
 for(i=0;i<8u;i++)w32(b,0xC00000u,0xFFFFFFFFu);
 CB(0xD98Eu);
 d6=zt41_r16(b,-22738);
 CB(0x1E00Eu);
 sel=zt41_r16(b,-28624);
 if(sel>4u)sel=0u;
 zt41_w16(b,-28624,sel);
 a0=u32(b,0x2CC8u+sel*4u);
 d0=0x80A0u;d1=0xC830u;d2=0x30u;d3=0xE000u;
 CB(0x1F72u);
 w32(b,0xC00004u,0x6E600002u);
 for(i=0;i<8u;i++)w32(b,0xC00000u,0xFFFFFFFFu);
 for(i=0;i<0x140u;i++)w32(b,0xC00000u,u32(b,0x16E758u+i*4u));
 if(zt41_r16(b,-22758))transfer(b,0x68200000u,0x154406u,0x3F8u);
 else transfer(b,0x68200000u,0x14F046u,0x1030u);
 /* 32 columns x 10 rows: original MOVEM-backed VDP command writer. */
 d1=0xC288u;d4=0x8001u;
 for(col=0;col<32u;col++){
  d0=d1;
  for(row=0;row<10u;row++){
   w32(b,0xC00004u,command((uint16_t)d0));
   w16(b,0xC00000u,d4);
   d0+=0x80u;
   d4=(uint16_t)(d4+1u);
  }
  d1+=2u;
 }
 transfer(b,0x68E00001u,0x15822Eu,0x90u);
 transfer(b,0x62A00002u,0x16DA58u,0x180u);
 w16(b,0xC00004u,0x8F80u);
 d3=zt41_r16(b,-29218);d4=(uint16_t)d3;
 for(col=0;col<42u;col++){
  d3&=0xFFu;d4&=0x7Fu;
  d0=(uint16_t)(0xE000u+(uint16_t)d4);
  w32(b,0xC00004u,command((uint16_t)d0));
  a0=mask24(zt41_r32(b,-22754)+(uint16_t)d3);
  d3=(uint16_t)(d3+2u);d4=(uint16_t)(d4+2u);
  for(row=0;row<16u;row++){
   w16(b,0xC00000u,u16(b,a0));
   a0=mask24(a0+0x100u);
  }
 }
 w16(b,0xC00004u,0x8F02u);
 w32(b,0xC00004u,0x40000010u);
 d2=(uint16_t)(zt41_r16(b,-28632)<<2u);
 d0=(uint16_t)((int16_t)zt41_r16(b,-28306)>>5u);
 d2=(uint16_t)((uint16_t)d2+(uint16_t)d0-0x20u);
 w32(b,0xC00004u,0x40000010u);
 w16(b,0xC00000u,(uint16_t)d2);
 d2=(uint16_t)(zt41_r16(b,-29150)+0x10u);
 w32(b,0xC00004u,0x7C000002u);
 w16(b,0xC00000u,(uint16_t)d2);
 zt41_w16(b,-29000,1u);
 d0=zt41_r16(b,-29006);
 zt41_w16(b,-29006,0xFFFFu);
 CB(0x1D46u);
 a0=zt41_addr(-31420);
 w32(b,a0,0xFFFFFFFFu);
 zt41_w32(b,-32714,a0);
 zt41_w16(b,-32702,1u);
 zt41_w32(b,-32706,0xFF0044u);
 zt41_w16(b,-31020,2u);
 return 0;
}
