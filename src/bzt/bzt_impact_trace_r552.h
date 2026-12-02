#ifndef ZT_BZT_IMPACT_TRACE_R552_H
#define ZT_BZT_IMPACT_TRACE_R552_H
#include "player_collision_r11.h"
static inline int bzt_r547_floor_div(int v,int d){return v>=0?v/d:-((-v+d-1)/d);}
/* Projectile probe $1C772 treats shapes >=6 as solid, unlike the player
 * collision routine. Reuse the common diagonal geometry for shapes 0..5. */
static inline int bzt_r547_probe(ZTMapCollisionR11*m,int x,int y,uint8_t*hit){
 if(x<0||x>=8192||y<0||y>=8192)return -1;
 unsigned p=m->property[m->grid[(y>>8)*32+(x>>8)]];
 if(m->shape[p]>=6){*hit=1;return 0;}
 return zt_map_probe_r11(m,x,y,hit);
}
/* July $141EC..$14232 traces 32 samples at 1/8 direction increments.
 * Return 1 on hit, 0 on clear ray, -1 for out-of-window/invalid input.
 * The original impact actor uses D3/D4 BEFORE advancing into the hit. */
typedef struct {int x,y,hit_x,hit_y;unsigned step;} BZTImpactTrace552;
static inline int bzt_r552_trace(ZTMapCollisionR11*m,int x,int y,int dx,int dy,BZTImpactTrace552*out){
 if(!m||!m->grid||!m->property||!m->shape||m->grid_length!=1024||!out||x<0||x>=8192||y<0||y>=8192||dx< -32768||dx>32767||dy< -32768||dy>32767)return -1;
 for(int i=1;i<=32;i++){
  int px=x+bzt_r547_floor_div(dx*i,8),py=y+bzt_r547_floor_div(dy*i,8);uint8_t shape;
  if(bzt_r547_probe(m,px,py,&shape))return -1;
  if(shape){*out=(BZTImpactTrace552){x+bzt_r547_floor_div(dx*(i-1),8),y+bzt_r547_floor_div(dy*(i-1),8),px,py,(unsigned)i};return 1;}
 }
 return 0;
}
#endif
