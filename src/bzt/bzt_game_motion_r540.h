#ifndef ZT_BZT_GAME_MOTION_R540_H
#define ZT_BZT_GAME_MOTION_R540_H
#include "native_m68k_rt_r158.h"
#include <string.h>
/* A layout bridge, not a second actor or camera engine. Invoke the same
 * production native retail dispatcher already used by multiplayer. Its
 * scratch RAM contains only the audited corresponding fields. The only ROM
 * bytes made available are the original BZT direction and bob data tables,
 * placed at their retail logical addresses. No ROM instructions execute. */
extern void module_dispatch(ZTCpu*,uint32_t,uint32_t);
typedef struct {uint16_t retail,bzt;uint8_t bytes;} BZTFrameField;
static inline void bzt_r540_fields(uint8_t *retail,uint8_t *bzt,const BZTFrameField *fields,unsigned n,int back){
 for(unsigned i=0;i<n;i++){
  const BZTFrameField *p=fields+i;
  if(back)memcpy(bzt+p->bzt,retail+p->retail,p->bytes);
  else memcpy(retail+p->retail,bzt+p->bzt,p->bytes);
 }
}
static inline int bzt_r540_native(ZTCpu *c,uint32_t pc){
 c->a[6]=0xff8000u;c->a[7]=0xfff000u;c->step_limit=4096;c->steps=0;c->fault=0;
 module_dispatch(c,pc,0);
 return c->fault||c->a[7]!=0xfff004u?-1:0;
}
static inline int bzt_r540_actor_prefix(ZTCpu*c,uint32_t *next){
 if(!c||!c->ram||!next||*next!=0x16f6u)return -1;
 /* Linked-player branches and live actor callbacks are not yet admitted. */
 if(RD16(c,0xff2c5cu))return -2;
 *next=0x1be0cu;
 if(RD16(c,0xff283au))return -2;
 static const BZTFrameField in[]={{0xdec,0xdfa,4},{0xe1a,0xe28,2},{0xe00,0xe0e,4},{0x1029,0x1053,1},{0x24e8,0x283a,2}};
 /* Actor record base is RAM $119C/$11E2 (A6-relative operands). */
 static const BZTFrameField record[]={{0x11bc,0x1206,4},{0x11c0,0x120a,2},{0x11c6,0x1210,4},{0x11ce,0x1218,1}};
 uint8_t ram[65536]={0};ZTCpu native={0};native.ram=ram;
 bzt_r540_fields(ram,c->ram,in,sizeof in/sizeof *in,0);
 if(bzt_r540_native(&native,0x131e8u))return -1;
 /* Only the shared coordinate/record fields are published. The original
  * BZT record's function pointer differs and must remain BZT's $E024. */
 bzt_r540_fields(ram,c->ram,in,1,1);
 bzt_r540_fields(ram,c->ram,record,sizeof record/sizeof *record,1);
 WR32(c,0xff11ecu,0xe024u);
 *next=0xf772u;return c->fault?-1:0;
}
/* $F772/$F816 use the same camera bob sequence as $EC1C/$ECC0. The
 * footstep table's IDs differ. Determine the original BZT sound edge and
 * route it through the existing BZT sound dispatcher, not retail's IDs. */
static inline int bzt_r540_bob(ZTCpu*c,uint32_t *next,unsigned *sound){
 if(!c||!c->ram||!c->rom||!next||!sound||*next!=0xf772u||c->rom_len<0xf816u)return -1;
 static const BZTFrameField fields[]={{0xe82,0xeac,2},{0xe86,0xeb0,2},{0xe26,0xe4e,14},{0xe04,0xe12,2},{0xe00,0xe0e,4},{0xe1a,0xe28,2}};
 uint8_t ram[65536]={0},tables[0xecc0]={0};ZTCpu native={0};native.ram=ram;native.rom=tables;native.rom_len=sizeof tables;
 bzt_r540_fields(ram,c->ram,fields,sizeof fields/sizeof *fields,0);
 memcpy(tables+0x8124,c->rom+0x7a4e,2048);memcpy(tables+0xeca0,c->rom+0xf7f6,32);memcpy(tables+0xec0c,c->rom+0xf762,16);
 unsigned f=RD16(c,0xff0eacu),l=RD16(c,0xff0eb0u);unsigned mag=(f&0x8000u?(0u-f)&65535u:f)+(l&0x8000u?(0u-l)&65535u:l);
 unsigned phase=(RD16(c,0xff0e4eu)+mag)&65535u;
 unsigned id=c->rom[0xf762u+((phase>>5)&15u)];
 *sound=RD8(c,0xff2a70u)==id?0x100u:id;
 /* The BZT-specific audio callback is serviced by the caller. Preseed the
  * projected retail latch to prevent a second sound dispatch on scratch RAM. */
 ram[0x2726]=id;
 if(bzt_r540_native(&native,0xec1cu))return -1;
 bzt_r540_fields(ram,c->ram,fields,sizeof fields/sizeof *fields,1);
 WR8(c,0xff2a70u,id);*next=0xdcbeu;return c->fault?-1:0;
}
static inline int bzt_r540_bob_restore(ZTCpu*c){
 static const BZTFrameField fields[]={{0xe26,0xe4e,14},{0xe04,0xe12,2},{0xe00,0xe0e,4},{0xe1a,0xe28,2}};
 uint8_t ram[65536]={0};ZTCpu native={0};native.ram=ram;
 bzt_r540_fields(ram,c->ram,fields,sizeof fields/sizeof *fields,0);
 if(bzt_r540_native(&native,0xecc0u))return -1;
 bzt_r540_fields(ram,c->ram,fields,sizeof fields/sizeof *fields,1);return 0;
}
#endif
