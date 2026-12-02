#ifndef ZT_BZT_IMPACT_RENDER_R554_H
#define ZT_BZT_IMPACT_RENDER_R554_H
#include "bzt_actor_projection_r553.h"
#include "bzt_impact_context_r554.h"
#include "native_shared_direct_sprite_r548.h"
/* July $1DC32..$1DC79: the impact uses the environment sprite bank,
 * four 512-byte images around offset $7E00, and half-width geometry.
 * Dimensions are in the original 128x80 raster coordinates. */
typedef struct {uint32_t source;int16_t x,y;uint16_t width,height,scale;} BZTImpactSprite554;
static inline int bzt_r554_impact_sprite(ZTCpu*c,uint32_t a,BZTActorProjection553 p,BZTImpactSprite554*out){
 if(!c||!c->ram||!out||bzt_r552_slot(a,BZT_R552_POOL,BZT_R552_STRIDE)<0||RD16(c,a+4)!=1||RD32(c,a+0x12)!=0x1dc32u||RD32(c,a+0x16)!=0x1dc20u||RD8(c,a+0x38)>3||p.scale>300)return -1;
 unsigned h=p.scale>>2,w=h>>1;
 int32_t rel=(int16_t)(RD16(c,0xff0e28u)-RD16(c,0xff11b4u)-RD16(c,a+0x28));
 int32_t py=(rel*p.scale)>>6;
 uint32_t source=RD32(c,0xff3d44u)+0x7e00u+(uint32_t)(512*(2-(int)RD8(c,a+0x38)));
 *out=(BZTImpactSprite554){source,(int16_t)(p.center-(int)(w>>1)),(int16_t)(py+40-(int)w),(uint16_t)w,(uint16_t)h,p.scale};
 return 0;
}
/* Same depth order as the original $1BFEA insertion / $1C024 pop.
 * Use the existing retail native heap routines via the layout bridge,
 * including the exact signed comparisons and equal-key behavior. */
typedef struct {uint16_t scale;int16_t center;uint32_t actor;} BZTActorQueueEntry554;
typedef struct {unsigned count;BZTActorQueueEntry554 entry[64];} BZTActorQueue554;
static inline int bzt_r554_heap_leaf(BZTActorQueue554*q,int insert,BZTActorQueueEntry554 entry){
 if(!q||q->count>64||(insert?q->count==64:q->count==0))return -1;
 uint8_t ram[65536]={0};ZTCpu n={0};n.ram=ram;
 WR16(&n,0xff24eeu,q->count);
 for(unsigned i=0;i<q->count;i++){uint32_t a=0xff24f0u+8*i;WR16(&n,a,q->entry[i].scale);WR16(&n,a+2,(uint16_t)q->entry[i].center);WR32(&n,a+4,q->entry[i].actor);}
 n.d[5]=entry.scale;
 if(bzt_r540_native(&n,insert?0x133c0u:0x133fau))return -1;
 unsigned count=RD16(&n,0xff24eeu);
 if(count!=(insert?q->count+1:q->count-1))return -1;
 if(insert){uint32_t a=n.a[2];if(a<0xff24f0u||a>=0xff24f0u+8*count||(a-0xff24f0u)%8)return -1;WR16(&n,a,entry.scale);WR16(&n,a+2,(uint16_t)entry.center);WR32(&n,a+4,entry.actor);}
 for(unsigned i=0;i<count;i++){uint32_t a=0xff24f0u+8*i;q->entry[i]=(BZTActorQueueEntry554){RD16(&n,a),(int16_t)RD16(&n,a+2),RD32(&n,a+4)};}
 q->count=count;return 0;
}
/* Renderer admission is deliberately separate from simulation admission:
 * R565 allows the two recovered wall enemy render callbacks, without
 * declaring their unfinished AI or damage callbacks playable. */
static inline int bzt_r565_render_actor_kind(ZTCpu*c,uint32_t a){
 unsigned status=RD16(c,a+4);uint32_t update=RD32(c,a+0x16),draw=RD32(c,a+0x12),bank=RD32(c,a+0x46);
 if(status==1&&update==0x1dc20u&&draw==0x1dc32u&&RD8(c,a+0x38)<=3)return 1;
 if(status==0xdd&&((update==0x15624u&&draw==0x15962u&&bank==0x164820u)||(update==0x16194u&&draw==0x164d8u&&bank==0x1848e2u)))return 2;
 return 0;
}
static inline int bzt_r554_queue_build(ZTCpu*c,BZTActorQueue554*q){
 if(!q||!bzt_r552_pool_valid(c))return -1;
 q->count=0;
 for(uint32_t a=RD32(c,BZT_R552_HEAD);a;a=RD32(c,a)){
  if(!bzt_r565_render_actor_kind(c,a))return -1;
  BZTActorProjection553 p;int rc=bzt_r553_actor_project(c,a,&p);if(rc<0)return -1;
  if(rc&&bzt_r554_heap_leaf(q,1,(BZTActorQueueEntry554){p.scale,p.center,a}))return -1;
 }
 return 0;
}
#endif
