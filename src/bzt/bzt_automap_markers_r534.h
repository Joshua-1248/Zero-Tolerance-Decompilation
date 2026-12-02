#ifndef ZT_BZT_AUTOMAP_MARKERS_R534_H
#define ZT_BZT_AUTOMAP_MARKERS_R534_H
#include "bzt_automap_draw_r533.h"
#include "bzt_impact_render_r554.h"
#include <string.h>
/* July $F6B0 uses signed word comparisons against a ten-cell rectangle
 * centered on the map origin, with status bit $10 and a floor match.
 * Count exactly the records the shared marker leaf will emit before it
 * can write to the VDP sprite queue. Only recovered actor tuples enter. */
static inline int bzt_r566_count_actor_markers(ZTCpu*c,unsigned*out){
 if(!out||!bzt_r552_pool_valid(c))return -2;
 int16_t xlo=(int16_t)((RD16(c,0xff0df6)&0xff00u)-0x500u),xhi=(int16_t)(xlo+0xa00);
 int16_t ylo=(int16_t)((RD16(c,0xff0df8)&0xff00u)-0x500u),yhi=(int16_t)(ylo+0xa00);
 unsigned count=0;
 for(uint32_t a=RD32(c,BZT_R552_HEAD);a;a=RD32(c,a)){
  if(!bzt_r565_render_actor_kind(c,a))return -2;
  if(!(RD16(c,a+4)&0x10u)||RD8(c,a+0x36)!=RD8(c,0xff1053))continue;
  int16_t x=(int16_t)RD16(c,a+0x24),y=(int16_t)RD16(c,a+0x26);
  if(x>=xlo&&x<xhi&&y>=ylo&&y<yhi)count++;
 }
 *out=count;return 0;
}
/* July $F520..$F530. The preceding draw stage retained A2 and D5.
 * Unknown actor types remain guarded. The shared player marker routine also
 * supports the three projected markers using bounded stack scratch. */
static inline int bzt_automap_finish_to(ZTCpu*c,uint32_t*next,BZTAutomapDraw*out,uint32_t return_pc){
 if(!c||!c->ram||!c->rom||!next||!out||*next!=0xf520u||(return_pc!=0x13a0u&&return_pc!=0x1750u)||c->rom_len<0xf736u)return -1;
 uint32_t queue=out->queue_end,limit=RD32(c,0xff0036u),start=RD32(c,0xff003eu);
 unsigned count=RD16(c,0xff0042u),added=(RD8(c,0xff0ee1u)&1u)?4u:1u,actors=0;
 if(bzt_r566_count_actor_markers(c,&actors))return -2;
 added+=actors;
 if(c->fault||out->tiles!=100||start<0xff0044u||limit!=0xff0544u||queue<start||queue>limit-8u*added||((queue-start)&7u)||queue-start!=8u*out->markers||count>65535u-added)return -2;
 c->a[6]=0xff8000u;c->a[2]=queue;c->d[5]=out->marker_word;
 /* Projected markers use MOVEM stack temporaries. Keep a bounded private
  * scratch stack and restore the original game RAM after both calls. */
 uint8_t saved[16];memcpy(saved,c->ram+0xeff0,sizeof saved);c->a[7]=0xffeffcu;
 /* F520 subtracts five before the player marker, F526 adds five for actors.
  * No actual guest call frame is retained by this adapter. */
 c->d[5]=(c->d[5]&0xffff0000u)|SUB_FLAGS(c,c->d[5]&65535u,5u,2,1);
 zt_automap_player_marker_r534(c,0xf28cu,0,1);memcpy(c->ram+0xeff0,saved,sizeof saved);if(c->fault||c->a[7]!=0xfff000u)return -1;
 c->d[5]=(c->d[5]&0xffff0000u)|ADD_FLAGS(c,c->d[5]&65535u,5u,2);
 zt_automap_actor_marker_r534(c,0xf6b0u,0,1);if(c->fault)return -1;
 if(c->a[2]!=queue+8u*added||RD16(c,0xff0042u)!=count+added)return -1;
 WR32(c,0xff003eu,c->a[2]);if(c->fault)return -1;
 *next=return_pc;return 0;
}
static inline int bzt_automap_finish_cold(ZTCpu*c,uint32_t*next,BZTAutomapDraw*out){return bzt_automap_finish_to(c,next,out,0x13a0u);}
#endif
