#ifndef ZT_BZT_AUTOMAP_DRAW_R533_H
#define ZT_BZT_AUTOMAP_DRAW_R533_H
#include "native_shared_automap_r531.h"
/* July-only packed visibility / persistent map traversal ($F3DC..$F51F).
 * Reuses retail VDP row commands, tile-class lookup and tile writes.
 * Only the bounded negative-flag cold path is admitted. Retain the actual
 * queue cursor and heading marker for the following marker calls; do not
 * commit the original RAM queue pointer before $F52C. */
typedef struct {
 uint32_t queue_end;
 uint16_t marker_word,tiles,markers;
} BZTAutomapDraw;
static inline int bzt_automap_draw_cold(ZTCpu*c,uint32_t*next,BZTAutomapDraw*out){
 if(!c||!c->ram||!c->rom||!c->io_write||!next||!out||*next!=0xf3dcu||c->rom_len<0xf542u)return -1;
 if(!(RD16(c,0xff5eb6)&0x8000u))return -2;
 unsigned width=RD16(c,0xff3c7c),height=RD16(c,0xff3c7e),base=RD16(c,0xff3c7a);
 unsigned cx=RD16(c,0xff0df6)>>8,cy=RD16(c,0xff0df8)>>8;
 if(cx<5||cy<5||!width||!height||width>127||height>127)return -2;
 unsigned x=cx-5+RD16(c,0xff3c72),y=cy-5+RD16(c,0xff3c74);
 if(x+10>width||y+10>height||base+(y+9)*width+x+9>=0x4000u)return -2;
 /* Original divides base, X, and Y*width separately (word LSR),
  * then increments by width/2 on each row, including odd widths. */
 unsigned visibility=(base>>1)+(x>>1)+((y*width)>>1);
 if(visibility+9*(width>>1)+5>=0x2000u)return -2;
 uint32_t queue=RD32(c,0xff003e),limit=RD32(c,0xff0036);
 unsigned count=RD16(c,0xff0042),scanner=!(RD16(c,0xff1098)&0x8000u);
 if(queue<0xff0044u||limit!=0xff0544u||queue>limit||(queue&1u))return -2;
 unsigned markers=0;
 for(unsigned row=0;row<10;row++)for(unsigned col=0;col<10;col++){
  unsigned prop=RD8(c,0xffa4eau+RD8(c,0xffb9fcu+base+(y+row)*width+x+col));
  markers+=prop==133u||(scanner&&((prop>=41&&prop<=43)||(prop>=101&&prop<=107)));
 }
 if(c->fault||markers>(limit-queue)/8u||count+markers>65535u)return -2;
 c->a[6]=0xff8000u;
 zt_automap_heading_marker(c,0xf362,-28960,0xf532);
 if(c->fault)return -1;
 uint16_t marker=(uint16_t)c->d[5];
 c->d[2]=0xc81au;c->a[2]=queue;
 WR8(c,0xff3d5cu,x&1u);
 for(unsigned row=0;row<10;row++){
  zt_automap_row_control(c,0xf446);if(c->fault)return -1;
  unsigned vp=visibility+row*(width>>1);
  for(unsigned col=0;col<10;col++){
   unsigned parity=RD8(c,0xff3d5cu)&1u;
   WR8(c,0xff3d5cu,parity^1u);
   unsigned packed=RD8(c,0xff3d9eu+vp);
   unsigned nibble=parity?(packed&15u):(packed>>4);
   if(parity)vp++;
   unsigned tile=RD8(c,0xffb9fcu+base+(y+row)*width+x+col);
   unsigned prop=RD8(c,0xffa4eau+tile);
   WR8(c,0xff0e64u,prop);
   if(prop==133u||(scanner&&((prop>=41&&prop<=43)||(prop>=101&&prop<=107)))){
    WR16(c,c->a[2],266u+8u*row);WR16(c,c->a[2]+2,count++);
    WR16(c,c->a[2]+4,marker+(prop==133u?10u:5u));
    WR16(c,c->a[2]+6,234u+8u*col);c->a[2]+=8;
    WR16(c,0xff0042u,count);
   }
   c->d[3]=nibble;
   zt_automap_tile_class(c,0xec66,0xec6c);if(c->fault)return -1;
   zt_automap_tile_write(c,0xf50a,0xe2eau);if(c->fault)return -1;
  }
 }
 *out=(BZTAutomapDraw){c->a[2],(uint16_t)(marker+5u),100,(uint16_t)markers};
 *next=0xf520u;return 0;
}
#endif
