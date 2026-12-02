#ifndef ZT_BZT_SPECIAL_TRIGGER_R553_H
#define ZT_BZT_SPECIAL_TRIGGER_R553_H
#include "native_m68k_rt_r158.h"
/* Original July $14A10 scans the square of cells around D1/D2, radius D0.
 * Both type-8 call sites ($1426E and $1464E) set D0 to 1. The early
 * $FF3C70 word suppresses the scan. Return the first matched cell in
 * original row-major order; the actual $14AE6 callback is NOT executed.
 * Guard edges where the original flat scan could leave the local map.
 * 0 no trigger, 1 trigger, -1 invalid/unsupported. */
typedef struct {uint16_t cell;uint8_t tile,comparison;} BZTSpecialTrigger553;
typedef struct {unsigned count;BZTSpecialTrigger553 hit[9];} BZTSpecialScan562;
/* $14A10 continues after every callback; enumerate the complete original
 * row-major radius-one scan, without applying mutations. */
static inline int bzt_r562_special_scan_all(ZTCpu*c,int x,int y,BZTSpecialScan562*out){
 if(!c||!c->ram||!c->rom||c->rom_len<0x149f8u||!out)return -1;
 BZTSpecialScan562 plan={0};
 if(RD16(c,0xff3c70u)){*out=plan;return 0;}
 if(x<256||x>=7936||y<256||y>=7936)return -1;
 unsigned tx=(unsigned)x>>8,ty=(unsigned)y>>8;
 static const uint8_t order[]={0,4,1,5,2,6,3,7};
 for(unsigned row=ty-1;row<=ty+1;row++)for(unsigned col=tx-1;col<=tx+1;col++){
  unsigned cell=row*32u+col,tile=RD8(c,0xffa5fau+cell);
  for(unsigned k=0;k<8;k++)if(tile==c->rom[0x149f0u+order[k]]){
   plan.hit[plan.count++]=(BZTSpecialTrigger553){(uint16_t)cell,(uint8_t)tile,(uint8_t)k};break;
  }
 }
 *out=plan;return (int)plan.count;
}
static inline int bzt_r553_special_scan(ZTCpu*c,int x,int y,BZTSpecialTrigger553*out){
 if(!out)return -1;
 BZTSpecialScan562 plan;int rc=bzt_r562_special_scan_all(c,x,y,&plan);
 if(rc>0){*out=plan.hit[0];return 1;}return rc;
}
#endif
