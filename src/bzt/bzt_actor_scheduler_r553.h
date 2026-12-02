#ifndef ZT_BZT_ACTOR_SCHEDULER_R553_H
#define ZT_BZT_ACTOR_SCHEDULER_R553_H
#include "bzt_actor_pool_r552.h"
/* July $1BE0C..$1BEBD and retail $131E8..$13299 share the
 * scheduler. This bridge admits only non-linked ordinary impacts, with
 * original update/renderer pointers. Other actor types must not be
 * translated until their original callbacks are recovered. The scratch
 * dispatch includes the original coordinate snapshots, countdown, signed
 * PL branch, saved-next traversal and unlink. No host approximation.
 * Not yet called by the live frame: projection/rendering is still guarded. */
static inline int bzt_r553_impact_scheduler(ZTCpu*c){
 if(!c||!c->ram||RD16(c,0xff2c5cu)||!bzt_r552_pool_valid(c))return -2;
 uint8_t ram[65536]={0};ZTCpu native={0};native.ram=ram;
 static const BZTFrameField in[]={{0xdec,0xdfa,4},{0xe1a,0xe28,2},{0xe00,0xe0e,4},{0x1029,0x1053,1}};
 static const BZTFrameField player[]={{0x11bc,0x1206,4},{0x11c0,0x120a,2},{0x11c6,0x1210,4},{0x11ce,0x1218,1}};
 bzt_r540_fields(ram,c->ram,in,sizeof in/sizeof *in,0);
 bzt_r552_project_pool(c,&native);
 unsigned count=RD16(c,BZT_R552_COUNT),active[64]={0};
 for(unsigned i=0;i<64;i++){
  uint32_t a=BZT_R552_POOL+i*BZT_R552_STRIDE,b=ZT_R552_POOL+i*ZT_R552_STRIDE;
  if(!RD16(c,a+4))continue;
  if(RD16(c,a+4)!=1||RD32(c,a+0x16)!=0x1dc20u||RD32(c,a+0x12)!=0x1dc32u||RD8(c,a+0x38)>3u)return -2;
  active[i]=1;
  WR32(&native,b+18,0x15ac4u);WR8(&native,b+31,RD8(c,a+0x23));
  WR16(&native,b+32,RD16(c,a+0x24));WR16(&native,b+34,RD16(c,a+0x26));
  WR16(&native,b+36,RD16(c,a+0x28));WR8(&native,b+50,RD8(c,a+0x36));WR8(&native,b+52,RD8(c,a+0x38));
 }
 /* Use a bounded host step budget; a full pool may need extra steps,
  * since simultaneous expirations can include repeated unlink
  * searches. Keep a bounded budget for that legitimate worst case. */
 native.a[6]=0xff8000u;native.a[7]=0xfff000u;native.step_limit=32768;
 module_dispatch(&native,0x131e8u,0);
 if(native.fault||native.a[7]!=0xfff004u)return -1;
 unsigned retained=0;uint32_t p=RD32(&native,0xff24eau);
 for(unsigned i=0;i<64;i++){
  uint32_t b=ZT_R552_POOL+i*ZT_R552_STRIDE;unsigned status=RD16(&native,b+4);
  if(status){if(!active[i]||status!=1||p!=b)return -1;p=RD32(&native,b);retained++;}
  else if(active[i]&&RD32(&native,b))return -1;
 }
 if(p||retained>count||RD16(&native,0xff24e8u)!=retained)return -1;
 /* Commit only after validating the whole returned list. Snapshot fields
  * are written even for an actor removed during this scheduler call. */
 bzt_r540_fields(ram,c->ram,in,1,1);
 bzt_r540_fields(ram,c->ram,player,sizeof player/sizeof *player,1);
 WR32(c,0xff11ecu,0xe024u);
 WR16(c,BZT_R552_COUNT,retained);
 WR32(c,BZT_R552_HEAD,bzt_r552_pointer(RD32(&native,0xff24eau),ZT_R552_POOL,ZT_R552_STRIDE,BZT_R552_POOL,BZT_R552_STRIDE));
 for(unsigned i=0;i<64;i++)if(active[i]){
  uint32_t a=BZT_R552_POOL+i*BZT_R552_STRIDE,b=ZT_R552_POOL+i*ZT_R552_STRIDE;
  WR32(c,a,bzt_r552_pointer(RD32(&native,b),ZT_R552_POOL,ZT_R552_STRIDE,BZT_R552_POOL,BZT_R552_STRIDE));
  WR16(c,a+4,RD16(&native,b+4));WR16(c,a+0x2a,RD16(&native,b+38));WR16(c,a+0x2c,RD16(&native,b+40));
  WR8(c,a+0x23,RD8(&native,b+31));WR16(c,a+0x28,RD16(&native,b+36));WR8(c,a+0x38,RD8(&native,b+52));
 }
 return c->fault?-1:0;
}
#endif
