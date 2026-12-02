#ifndef ZT_BZT_GAME_ENTRY_R536_H
#define ZT_BZT_GAME_ENTRY_R536_H
#include "native_shared_counter_r536.h"
#include "native_original_counter_1e00e.h"
#include "bzt_weapon_r546.h"
/* July region zero, including the original recurring scroll branches.
 * Other regions, nonempty actor lists and active message callbacks remain guarded. */
static inline int bzt_july_game_entry(ZTCpu *c,const ZTBus *bus,uint32_t *next,int *column){
 if(!c||!bus||!next||*next!=0x13e0u||!c->ram||!c->rom||!column)return -1;
 *column=-1;
 if(RD16(c,0xff3c70u)!=0)return -2;
 /* $9813A -> $98322 RTS; $13E6 branches to $1402. */
 *next=0x1402u;
 unsigned sc=(uint16_t)(RD16(c,0xff3d08u)+1u);WR16(c,0xff3d08u,sc);
 if(sc==3u){
  WR16(c,0xff3d0eu,RD16(c,0xff3d0eu)+1u);WR16(c,0xff3d08u,0);
  bus->write32(bus->context,0xc00004u,0x40000010u);
  unsigned pos=RD16(c,0xff3d0cu);bus->write16(bus->context,0xc00000u,(uint16_t)pos);
  pos=(pos+RD16(c,0xff3d0au))&65535u;WR16(c,0xff3d0cu,pos);
  if(pos==0xffe2u||pos==0xffdeu)WR16(c,0xff3d0au,0u-RD16(c,0xff3d0au));
 }
 *next=0x144eu;
 if(!RD16(c,0xff2a76u)&&!(RD16(c,0xff0ee0u)&63u)){
  *next=0x293deu;
  unsigned floor=RD16(c,0xff2a74u);
  if(floor>=5u||RD16(c,0xff283au))return -2;
  zt_shared_floor_count(c,0x293eau,-21900,-22470,-22468,54,9722,9450);
  if(c->fault)return -1;
  unsigned count=c->d[6]&65535u;
  if(count!=RD16(c,0xff2a7au)){
   int rc=zt_native_original_counter_draw(bus,(uint16_t)count,0xe52fu);if(rc)return -2;
  }
  WR16(c,0xff2a78u,count);
  if(!count){*next=0x2947eu;return 0;}
 }
 /* $21A0 is RTS in July; $20AEA -> $20B1E -> $20B9A -> RTS
  * only when both message timers and the queue flag are zero. */
 *next=0x1470u;
 if(RD16(c,0xff2a76u))return -2;
 int message=bzt_r546_messages(c,bus);if(message)return message;
 WR16(c,0xff0002u,2);
 unsigned heading=RD16(c,0xff0e12u);
 unsigned d2=((0u-heading)*2u+RD16(c,0xff3d0eu))&1023u;
 unsigned prior=RD16(c,0xff0e30u);*next=0x1662u;
 if(d2!=prior){
  unsigned delta=(prior-d2)&1023u;int d=delta>=512u?(int)delta-1024:(int)delta;
  WR16(c,0xff0e30u,d2);WR16(c,0xff10b4u,RD16(c,0xff10b4u)-2u*(unsigned)d);
  unsigned n=(RD16(c,0xff0deeu)+(unsigned)d)&65535u;
  if(d<0&&(n&0x8000u)){n=(n+32u)&65535u;WR16(c,0xff0decu,RD16(c,0xff0decu)-8u);*column=0;}
  else if(d>=0&&n<32768u&&n>=32u){n-=32u;WR16(c,0xff0decu,RD16(c,0xff0decu)+8u);*column=72;}
  WR16(c,0xff0deeu,n);*next=*column<0?0x14d4u:0x1538u;
 }
 return c->fault?-1:0;
}
#endif
