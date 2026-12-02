#ifndef ZT_BZT_ACTOR_PROJECTION_R553_H
#define ZT_BZT_ACTOR_PROJECTION_R553_H
#include "bzt_actor_pool_r552.h"
#include "native_shared_leaves_r520.h"
/* $1BECE..$1BF3C: produce one actor's depth and projected centre. The
 * original shared distance leaf ($DFE4) is used without reimplementing it.
 * This helper does not insert into the sorted actor queue or draw anything.
 * 1 projected, 0 rejected by original range/owner/divide checks, -1 invalid.
 * Call only with the renderer's camera coordinates (after its offset). */
typedef struct {uint16_t scale;int16_t center;} BZTActorProjection553;
static inline int bzt_r553_actor_project(ZTCpu*c,uint32_t a,BZTActorProjection553*out){
 if(!c||!c->ram||!out||bzt_r552_slot(a,BZT_R552_POOL,BZT_R552_STRIDE)<0||!RD16(c,a+4))return -1;
 if(RD8(c,a+0x36)!=RD8(c,0xff1053u))return 0;
 int16_t dx=(int16_t)(RD16(c,a+0x24)-RD16(c,0xff0dfau));
 int16_t dy=(int16_t)(RD16(c,a+0x26)-RD16(c,0xff0dfcu));
 int16_t vx=(int16_t)RD16(c,0xff0e0eu),vy=(int16_t)RD16(c,0xff0e10u);
 ZTCpu n={0};n.d[0]=(uint16_t)dx;n.d[1]=(uint16_t)dy;n.step_limit=64;
 zt_shared_00D7C0(&n,0xdfe4u);
 if(n.fault)return -1;
 if((uint16_t)n.d[0]>0xc00u)return 0;
 /* Long-word addition/subtraction wrap, then original signed ASR and
  * word-divisor DIVS. Avoid signed C overflow in the products' sum. */
 uint32_t dot=(uint32_t)((int32_t)dx*vx)+(uint32_t)((int32_t)dy*vy);
 uint32_t cross=(uint32_t)((int32_t)dy*vx)-(uint32_t)((int32_t)dx*vy);
 uint32_t depth=SHIFT_ASR(&n,dot,6,4);
 if((int32_t)depth<2)return 0;
 DIVS(&n,&cross,depth,0x1bf1eu);if(n.fault)return -1;if(n.v)return 0;
 uint32_t scale=65536u;DIVS(&n,&scale,depth,0x1bf2cu);if(n.fault)return -1;if(n.v)return 0;
 unsigned sc=scale&65535u;if(sc>300u)sc=300;
 *out=(BZTActorProjection553){(uint16_t)sc,(int16_t)((uint16_t)cross+64u)};return 1;
}
#endif
