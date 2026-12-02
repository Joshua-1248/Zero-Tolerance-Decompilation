#ifndef ZT_BZT_WALL_QUEUE_R561_H
#define ZT_BZT_WALL_QUEUE_R561_H
#include "bzt_special_trigger_r553.h"
#include "bzt_map.h"
#include <string.h>
/* Detached model: July $14FD4..$15000 and $15002..$1547E.
 * Scratch RAM only. External effects ($20910 persistent tile publication
 * and $15480 actor spawn) are reported, not executed. Never install this
 * state in gameplay until those callbacks and eviction are integrated. */
#define BZT_R561_WALL_QUEUE 0xff5da4u
#define BZT_R561_WALL_MAP 0xffa5fau
#define BZT_R561_WALL_COUNT 30u
typedef struct {uint16_t d0,d1,d3,d4;uint8_t d2;uint32_t descriptor;} BZTWallRelease561;
typedef struct {uint32_t address;uint8_t old_tile,new_tile,spawn,x,y;BZTWallRelease561 release;} BZTWallChange561;
/* Register arguments at the eight $15480 calls from $151C2..$15470.
 * D0/D1 and D3/D4 are distinct fixed-point coordinate pairs. Preserve
 * them verbatim; the spawn routine decides the near/far behavior. */
static inline BZTWallRelease561 bzt_r561_wall_release(const ZTCpu*c,unsigned k,unsigned x,unsigned y){
 static const int16_t delta[4][4]={{64,-16,196,-16},{64,272,196,272},{272,64,272,196},{-16,64,-16,196}};
 const int16_t*d=delta[k&3u];uint32_t table=k<4u?0xa628u:0xa64eu;
 return (BZTWallRelease561){(uint16_t)(256u*x+d[0]),(uint16_t)(256u*y+d[1]),(uint16_t)(256u*x+d[2]),(uint16_t)(256u*y+d[3]),c->rom[table+24],table};
}
typedef struct {unsigned count;BZTWallChange561 change[BZT_R561_WALL_COUNT];} BZTWallPlan561;
static inline int bzt_r561_queue_context(const ZTCpu*c){return c&&c->ram&&c->rom&&c->rom_len==3145728u;}
/* Original circular slot, not first free slot. Occupied-slot eviction
 * invokes a separate early-release callback, guarded here before writes. */
static inline int bzt_r561_wall_enqueue(ZTCpu*c,unsigned cell){
 if(!bzt_r561_queue_context(c)||cell>=1024u)return -1;
 if(RD16(c,0xff3c70u))return 0;
 unsigned tile=RD8(c,BZT_R561_WALL_MAP+cell),k=0;
 while(k<8&&tile!=c->rom[0x149f0u+k])k++;
 if(k==8)return 0;
 unsigned index=RD8(c,0xff5da2u);if(index>=30)return -1;
 uint32_t q=BZT_R561_WALL_QUEUE+8u*index;
 if(RD8(c,q+4)!=255u)return -2;
 WR32(c,q,BZT_R561_WALL_MAP+cell);WR8(c,q+4,0);WR8(c,q+5,0);
 WR8(c,q+6,cell%32u);WR8(c,q+7,cell/32u);
 WR8(c,0xff5da2u,(uint8_t)((index+1u)%30u));return 1;
}
/* All 30 records on each call. Compare tile against the three original
 * tables in order; third transition schedules release. Unmatched tiles
 * leave active records with timer reset to zero. */
static inline int bzt_r561_wall_tick(ZTCpu*c,BZTWallPlan561*out){
 if(!bzt_r561_queue_context(c)||!out)return -1;
 BZTWallPlan561 plan={0};
 if(RD16(c,0xff3c70u)){*out=plan;return 0;}
 for(unsigned i=0;i<30;i++){
  uint32_t q=BZT_R561_WALL_QUEUE+8u*i;
  if(RD8(c,q+4)==255u)continue;
  uint32_t a=RD32(c,q);
  if(a<BZT_R561_WALL_MAP||a>=BZT_R561_WALL_MAP+1024u)return -2;
 }
 WR8(c,0xff5da3u,(uint8_t)(RD8(c,0xff5da3u)+1u));
 for(unsigned i=0;i<30;i++){
  uint32_t q=BZT_R561_WALL_QUEUE+8u*i;
  unsigned age=RD8(c,q+4);if(age==255u)continue;
  age=(age+1u)&255u;WR8(c,q+4,(uint8_t)age);if(age<8u)continue;
  WR8(c,q+4,0);
  uint32_t a=RD32(c,q);unsigned tile=RD8(c,a),stage=0,k=0;
  for(;stage<3;stage++){for(k=0;k<8;k++)if(tile==c->rom[0x149f0u+8u*stage+k])break;if(k<8)break;}
  if(stage==3)continue;
  unsigned next=c->rom[0x149f0u+8u*(stage+1u)+k];WR8(c,a,(uint8_t)next);
  if(stage==2)WR8(c,q+4,255);
  BZTWallChange561 change={.address=a,.old_tile=(uint8_t)tile,.new_tile=(uint8_t)next,.spawn=(uint8_t)(stage==2),.x=RD8(c,q+6),.y=RD8(c,q+7)};
  if(change.spawn)change.release=bzt_r561_wall_release(c,k,change.x,change.y);
  plan.change[plan.count++]=change;
 }
 *out=plan;return 0;
}
/* $20910 calls $977A4 first, then publishes a link packet only in linked
 * mode. Apply the original map writeback in a detached transaction. The
 * final actor-release requests still belong to the caller, not this helper.
 * Reject linked mode and invalid map mappings before changing the caller. */
static inline int bzt_r562_wall_tick_publish(ZTCpu*c,BZTWallPlan561*out){
 if(!bzt_r561_queue_context(c)||!out)return -1;
 if(RD16(c,0xff2c5cu))return -2;
 uint8_t ram[65536];memcpy(ram,c->ram,sizeof ram);
 ZTCpu scratch=*c;scratch.ram=ram;BZTWallPlan561 plan;
 int rc=bzt_r561_wall_tick(&scratch,&plan);if(rc)return rc;
 for(unsigned i=0;i<plan.count;i++){
  unsigned cell=plan.change[i].address-BZT_R561_WALL_MAP;
  unsigned packed,metadata;
  if(bzt_july_window_cell(ram,cell,&packed,&metadata))return -2;
  /* Replay the original ordered publication, including aliased packed cells. */
  ram[packed]=plan.change[i].new_tile;
 }
 memcpy(c->ram,ram,sizeof ram);*out=plan;return 0;
}
/* $14AE6 occupied circular slot: the age-zero path checks the first
 * transformed table ($149F8); nonzero age checks the second ($14A00).
 * Matching records jump directly to the final wall tile and request release.
 * Regardless of match, the slot is overwritten by $14FD4. Detached only:
 * actual enemy allocation/update is still required before live integration. */
static inline int bzt_r562_wall_enqueue_publish(ZTCpu*c,unsigned cell,BZTWallPlan561*out){
 if(!bzt_r561_queue_context(c)||!out||cell>=1024u)return -1;
 BZTWallPlan561 plan={0};
 if(RD16(c,0xff3c70u)){*out=plan;return 0;}
 if(RD16(c,0xff2c5cu))return -2;
 unsigned tile=RD8(c,BZT_R561_WALL_MAP+cell),k=0;
 while(k<8&&tile!=c->rom[0x149f0u+k])k++;
 if(k==8){*out=plan;return 0;}
 unsigned index=RD8(c,0xff5da2u);if(index>=30)return -1;
 uint32_t q=BZT_R561_WALL_QUEUE+8u*index;
 unsigned age=RD8(c,q+4);
 if(age!=255u){
  uint32_t a=RD32(c,q);if(a<BZT_R561_WALL_MAP||a>=BZT_R561_WALL_MAP+1024u)return -2;
  unsigned old=RD8(c,a),base=age?0x14a00u:0x149f8u;
  for(k=0;k<8;k++)if(old==c->rom[base+k])break;
  if(k<8){
   unsigned x=RD8(c,q+6),y=RD8(c,q+7),packed,metadata;
   if(x>=32u||y>=32u||bzt_july_window_cell(c->ram,a-BZT_R561_WALL_MAP,&packed,&metadata))return -2;
   uint8_t next=c->rom[0x14a08u+k];
   plan.change[0]=(BZTWallChange561){.address=a,.old_tile=(uint8_t)old,.new_tile=next,.spawn=1,.x=(uint8_t)x,.y=(uint8_t)y,.release=bzt_r561_wall_release(c,k,x,y)};plan.count=1;
   WR8(c,a,next);c->ram[packed]=next;
  }
 }
 /* Do not re-test the new tile after eviction: the original scan already
  * selected this callback before the old record was mutated. */
 WR32(c,q,BZT_R561_WALL_MAP+cell);WR8(c,q+4,0);WR8(c,q+5,0);
 WR8(c,q+6,cell%32u);WR8(c,q+7,cell/32u);
 WR8(c,0xff5da2u,(uint8_t)((index+1u)%30u));*out=plan;return 1;
}
#endif
