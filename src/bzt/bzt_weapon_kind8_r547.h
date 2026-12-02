#ifndef ZT_BZT_KIND8_R547_H
#define ZT_BZT_KIND8_R547_H
/* Included after the common weapon sprite/debit helpers. July $1395A..$139CE. */
static inline int bzt_r547_kind8(ZTCpu*c,uint32_t*next){
 unsigned p=RD16(c,0xff1090u);if(p<1||p>4)return -2;
 unsigned y=0xd9u+RD16(c,0xff108eu)+RD16(c,0xff0e52u)+(int8_t)RD8(c,0x13f30u+p);
 unsigned x=0x114u+RD16(c,0xff0e50u)+RD16(c,0xff0e52u);
 int rc=bzt_r546_sprite(c,y,0xb00u,0xa4efu,x);if(rc)return rc;
 if(p==1){rc=bzt_r546_sprite(c,y-9u,0xa00u,0xa4fbu,x-1u);if(rc)return rc;}
 WR16(c,0xff1090u,p==4?0:p+1);*next=0xf88eu;return 0;
}
#include "bzt_impact_trace_r552.h"
#include "bzt_special_trigger_r553.h"
#include "bzt_actor_pool_r552.h"
#include "bzt_impact_context_r554.h"
/* Plan the supported ordinary $14620 shot without writes. The original
 * $1426E and $1464E both call $14A10; refuse special-tile mutations at
 * either position until $14AE6 is reconstructed. Actor targeting admits only validated ordinary impact records: July
 * $1E93A..$1E95C chooses status mask $40, $80 or $08, all disjoint
 * from impact status $0001. Unknown actors remain guarded. */
typedef struct { BZTImpactTrace552 impact; int allocate; } BZTShot555;
static inline int bzt_r555_shot_plan(ZTCpu*c,uint32_t*next,BZTShot555*plan){
 if(!plan)return -1;
 *plan=(BZTShot555){0};
 if(!bzt_r554_impact_context(c)||RD16(c,0xff1052u)||RD16(c,0xff2c5cu)){*next=0x1e91eu;return -2;}
 if(!bzt_r552_pool_valid(c)||RD32(c,0xff104eu)!=0xffa5fau||c->rom_len<0x14a10u)return -2;
 int x=(int16_t)RD16(c,0xff0dfau),y=(int16_t)RD16(c,0xff0dfcu),dx=(int16_t)RD16(c,0xff0e0eu),dy=(int16_t)RD16(c,0xff0e10u);
 if(x<0||x>=8192||y<0||y>=8192)return -2;
 ZTMapCollisionR11 map={c->ram+0xa5fa,1024,c->ram+0xa4ea,c->rom+0xec6c};
 BZTSpecialTrigger553 trigger;
 if(bzt_r553_special_scan(c,x,y,&trigger)!=0){*next=0x14a10u;return -2;}
 uint32_t cell=RD32(c,0xff0e20u);if(cell<0xff0000u||cell>0xffffffu)return -2;
 unsigned prop=map.property[RD8(c,cell)];
 if(!RD8(c,0xa3e8u+prop)){
  int hit=bzt_r552_trace(&map,x,y,dx,dy,&plan->impact);
  if(hit<0){*next=0x141ecu;return -2;}
  if(hit){
   if(bzt_r553_special_scan(c,plan->impact.x,plan->impact.y,&trigger)!=0){*next=0x14ae6u;return -2;}
   if(RD16(c,BZT_R552_COUNT)>=64u){*next=0x141ecu;return -2;}
   plan->allocate=1;
  }
 }
 for(int i=1;i<=9;i++){
  int px=x+bzt_r547_floor_div(dx,4)*i,py=y+bzt_r547_floor_div(dy,4)*i;uint8_t shape;
  if(bzt_r547_probe(&map,px,py,&shape)){*next=0xa0c6u;return -2;}
  if(shape){unsigned p=map.property[map.grid[(py>>8)*32+(px>>8)]];if(p==121||p==123||p==127){*next=0xa0c6u;return -2;}break;}
 }
 return 0;
}
/* Compatibility name used by historical fixtures: plan, not commit. */
static inline int bzt_r547_kind8_clear(ZTCpu*c,uint32_t*next){
 BZTShot555 plan;return bzt_r555_shot_plan(c,next,&plan);
}
#endif
