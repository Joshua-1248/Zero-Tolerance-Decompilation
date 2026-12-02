#ifndef ZT_BZT_AUTOMAP_R531_H
#define ZT_BZT_AUTOMAP_R531_H
#include "native_shared_automap_r531.h"
/* July $F216/$F24C: D2=$1B00 unless the corresponding dimension is
 * signed less than 32; then D2=(dimension-5)<<8. */
static inline void bzt_automap_limit(ZTCpu*c,uint32_t pc,int dimension){
 STEP(c,pc,8);c->d[2]=(c->d[2]&0xffff0000u)|0x1b00u;FLAGS_NZ(c,0x1b00u,2);c->v=0;c->cf=0;
 STEP(c,pc+4,16);(void)SUB_FLAGS(c,RD16(c,c->a[6]+(uint32_t)dimension),32u,2,0);
 STEP(c,pc+10,10);if(CC_GE(c))return;c->cycles-=2;
 STEP(c,pc+12,12);uint32_t value=RD16(c,c->a[6]+(uint32_t)dimension);c->d[2]=(c->d[2]&0xffff0000u)|value;FLAGS_NZ(c,value,2);c->v=0;c->cf=0;
 STEP(c,pc+16,4);value=SUB_FLAGS(c,c->d[2]&65535u,5u,2,1);c->d[2]=(c->d[2]&0xffff0000u)|(value&65535u);
 STEP(c,pc+18,6);value=SHIFT_LSL(c,c->d[2]&65535u,8u,2);c->d[2]=(c->d[2]&0xffff0000u)|(value&65535u);
}
static inline int bzt_automap_prefix_to(uint8_t *ram,uint32_t *next,uint32_t entry_pc){
 if(!ram||!next||*next!=entry_pc||(entry_pc!=0x139au&&entry_pc!=0x174au))return -1;
 /* Wait at $F282 is not simulated: allow the branch only if the
  * original VDP transfer flag is already zero. */
 ZTCpu c={0};c.ram=ram;c.a[6]=0xff8000u;c.step_limit=64;
 bzt_automap_limit(&c,0xf216,-17284);if(c.fault)return -1;
 zt_automap_clamp_axis(&c,0xf22a,-29190,-29194,1);if(c.fault)return -1;
 bzt_automap_limit(&c,0xf24c,-17282);if(c.fault)return -1;
 zt_automap_clamp_axis(&c,0xf260,-29188,-29192,1);if(c.fault)return -1;
 *next=(ram[2]||ram[3])?0xf282u:0xf35au;return 0;
}
static inline int bzt_automap_prefix(uint8_t *ram,uint32_t *next){return bzt_automap_prefix_to(ram,next,0x139au);}
/* July $F35A..$F3DA. The original persistent map uses variable row
 * width; the local map still uses 32. Admit a bounded item callback in
 * live gameplay, and retain the legacy cold-only test entry. */
typedef int (*BZTPickupR551)(void *ctx,uint32_t local,uint32_t persistent,unsigned prop);
static inline int bzt_automap_cells_to(uint8_t *ram,const uint8_t *rom,size_t size,uint32_t *next,BZTPickupR551 pickup,void *ctx){
 if(!ram||!rom||!next||*next!=0xf35au||size<0xf542u)return -1;
 ZTCpu c={0};c.ram=ram;c.rom=rom;c.rom_len=(uint32_t)size;c.a[6]=0xff8000u;c.step_limit=128;
 if(!(RD16(&c,0xff5eb6)&0x8000u))return -2; /* other automap branch $F552 */
 unsigned x=RD16(&c,0xff0dfa)>>8,y=RD16(&c,0xff0dfc)>>8;
 unsigned ox=RD16(&c,0xff3c72),oy=RD16(&c,0xff3c74),width=RD16(&c,0xff3c7c),height=RD16(&c,0xff3c7e),base=RD16(&c,0xff3c7a);
 if(x>=32||y>=32||!width||!height||x+ox>=width||y+oy>=height||base>=0x4000u||(uint64_t)base+(uint64_t)(y+oy)*width+x+ox>=0x4000u)return -2;
 zt_automap_heading_marker(&c,0xf362,-28960,0xf532);if(c.fault)return -1;
 uint32_t persistent=0xffb9fcu+base+(y+oy)*width+x+ox;
 WR32(&c,0xff0e20,persistent);
 c.a[0]=0xffa5fau;zt_automap_local_cell(&c,0xf3a6,-29190,-29188);if(c.fault)return -1;
 WR16(&c,0xff2a72,0);zt_automap_cell_property(&c,0xed70,9450);if(c.fault)return -1;
 int local_pickup=0;
 unsigned prop=c.d[3]&255u;if(prop==133)prop=37;
 if(prop>5&&prop<=148){uint32_t target=RD32(&c,0xeddcu+4u*prop);if(c.fault)return -1;
  /* ED9A compares to the original item-event entry $126AE. */
  if(target==0x126aeu){
   if(!pickup||pickup(ctx,c.a[0],persistent,prop)){*next=0xed9eu;return 0;}
   local_pickup=1;
  }
 }
 if(persistent!=RD32(&c,0xff0e24)){
  WR32(&c,0xff0e24,persistent);c.a[0]=persistent;
  zt_automap_cell_property(&c,0xedaa,9450);if(c.fault)return -1;
  prop=c.d[3]&255u;if(prop==133)prop=37;
  if(prop>5&&prop<=148){uint32_t target=RD32(&c,0xeddcu+4u*prop);if(c.fault)return -1;
   if(target==0x126aeu&&pickup&&RD16(&c,0xff0df0u)){ /* original pickup early return */ }
   else if(target==0x126aeu&&local_pickup&&RD8(&c,persistent)==RD8(&c,0xffa5fau+x+32u*y)){ /* local callback already rejected a full inventory; repeating is a no-op */ }
   else if(target!=0x1bebcu||RD16(&c,target)!=0x4e75u){*next=0xedd4u;return 0;}
  }
 }
 *next=0xf3dcu;return 0;
}
static inline int bzt_automap_cold_cells(uint8_t *ram,const uint8_t *rom,size_t size,uint32_t *next){return bzt_automap_cells_to(ram,rom,size,next,0,0);}
#endif
