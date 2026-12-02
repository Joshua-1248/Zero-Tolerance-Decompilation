#ifndef ZT_BZT_ENEMY_MOTION_R565_H
#define ZT_BZT_ENEMY_MOTION_R565_H
#include "bzt_impact_render_r554.h"
/* July $15746..$15796 / $16250..$162AE calculate a requested
 * movement vector. This does not make the upstream AI role/state
 * decision or run timers/attacks. Preserve word subtraction and ASR. */
static inline int16_t bzt_r565_goal_axis(uint16_t goal,uint16_t position,int limit){
 int16_t d=(int16_t)(goal-position);int v=d>=0?d/8:-((-(int)d+7)/8);
 return (int16_t)(v>limit?limit:v< -limit?-limit:v);
}
/* July $1D306..$1D467 and retail $145AA..$146FD are equivalent
 * through the displacement return, except the retail map selector has
 * an owner-based 1024-byte stride. Project the July current map into
 * retail slot zero. July's extra optional $97920 callback is guarded.
 * Both ROMs contain the same 256-byte collision classification table
 * at $1D5D0 / $14858. No ROM instructions execute. This is a bounded
 * local-map movement leaf, not a complete AI update. */
typedef struct {int16_t dx,dy;} BZTEnemyMotion565;
static inline int bzt_r565_enemy_move(ZTCpu*c,uint32_t a,int16_t dx,int16_t dy,BZTEnemyMotion565*out){
 if(!c||!c->ram||!c->rom||c->rom_len!=3145728u||!out||!bzt_r552_pool_valid(c)||bzt_r552_slot(a,BZT_R552_POOL,BZT_R552_STRIDE)<0||bzt_r565_render_actor_kind(c,a)!=2||RD8(c,a+0x53)||RD16(c,0xff2c5c))return -1;
 unsigned x=RD16(c,a+0x24),y=RD16(c,a+0x26),px=RD16(c,0xff0dfa),py=RD16(c,0xff0dfc);
 /* Interior cells only: every candidate and neighboring cell is in
  * the local window. Map-boundary recentering is a separate callback. */
 if(x<512||x>=7680||y<512||y>=7680||px<256||px>=7936||py<256||py>=7936||dx< -128||dx>128||dy< -128||dy>128||RD8(c,a+0x36)!=RD8(c,0xff1053))return -2;
 uint8_t ram[65536]={0},data[0x14958]={0};ZTCpu n={0};n.ram=ram;n.rom=data;n.rom_len=sizeof data;
 memcpy(ram+0x7bc6,c->ram+0xa4ea,256);memcpy(ram+0x7cd6,c->ram+0xa5fa,1024);memcpy(data+0x14858,c->rom+0x1d5d0,256);
 WR16(&n,0xff0dec,px);WR16(&n,0xff0dee,py);n.a[0]=ZT_R552_POOL;WR16(&n,n.a[0]+32,x);WR16(&n,n.a[0]+34,y);WR8(&n,n.a[0]+50,0);n.d[0]=(uint16_t)dx;n.d[1]=(uint16_t)dy;
 if(bzt_r540_native(&n,0x145aau))return -1;
 unsigned nx=RD16(&n,ZT_R552_POOL+32),ny=RD16(&n,ZT_R552_POOL+34);
 if(nx>=8192||ny>=8192||(uint16_t)(nx-x)!=(uint16_t)n.d[0]||(uint16_t)(ny-y)!=(uint16_t)n.d[1])return -1;
 WR16(c,a+0x24,nx);WR16(c,a+0x26,ny);*out=(BZTEnemyMotion565){(int16_t)n.d[0],(int16_t)n.d[1]};return c->fault?-1:0;
}
#endif
