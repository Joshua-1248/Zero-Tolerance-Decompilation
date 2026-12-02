#ifndef ZT_BZT_PLAYER_R539_H
#define ZT_BZT_PLAYER_R539_H
#include "native_m68k_rt_r158.h"
#include "player_controls_r10.h"
#include "player_collision_r11.h"
#include "player_corner_r12.h"
#include "item_inventory_r24.h"
#include "bzt_modern_r549.h"
#include "native_noclip_r245.h"
#include "bzt_impact_context_r554.h"
#include <string.h>
/* July-only layout/steering adapter. The original retail target decoder,
 * vertical physics, axis smoothing, displacement and corner collision code
 * are reused; no independent BZT motion or collision engine. */
static inline int32_t bzt_r539_word(uint32_t raw){raw&=65535u;return raw<32768u?(int32_t)raw:(int32_t)raw-65536;}
/* $E542..$E5E4 differs from retail's proportional turn smoother.  The
 * forward velocity is sampled BEFORE smoothing, just as in the ROM. */
static inline int32_t bzt_r539_turn(int32_t current,int32_t target,int32_t forward,int32_t vertical){
 if(vertical>0)return current;
 int32_t d=forward!=0;
 if(target<0){current=bzt_r539_word((uint32_t)(current+d-3));if(current>=0)current=bzt_r539_word((uint32_t)(current+d-6));if(current< -40)current=-40;}
 else if(target>0){current=bzt_r539_word((uint32_t)(current-d+3));if(current<0)current=bzt_r539_word((uint32_t)(current-d+6));if(current>40)current=40;}
 else if(current<0){current=bzt_r539_word((uint32_t)(current+9));if(current>0)current=0;}
 else if(current>0){current=bzt_r539_word((uint32_t)(current-9));if(current<0)current=0;}
 return current;
}
/* $15002..$1547E: region-zero inactive records only. Active records
 * branch into actual tile/actor animation callbacks; leave that boundary
 * untouched. In other regions the original first comparison returns. */
static inline int bzt_r539_anim_return(ZTCpu*c,uint32_t*next){
 if(*next!=0x15002u)return -1;
 if(!RD16(c,0xff3c70u)){
  for(unsigned i=0;i<30;i++)if(RD8(c,0xff5da8u+8*i)!=255u)return -2;
  WR8(c,0xff5da3u,RD8(c,0xff5da3u)+1u);
 }
 *next=0x16b8u;return c->fault?-1:0;
}
/* The shared retail collision probe uses the cartridge's own shape LUT.
 * July adds a near-neighbor trigger at $E6F0..$E77C and slow-motion
 * branches. Reject those before applying ordinary retail displacement. */
static inline int bzt_r539_lookahead(const ZTMapCollisionR11*m,unsigned x,unsigned y,unsigned heading){
 int tx=(int)(x>>8),ty=(int)(y>>8);unsigned fx=x&255u,fy=y&255u;
 if(heading>448u||heading<=64u){if(fy>32u)return 0;--ty;}
 else if(heading>320u){if(fx>32u)return 0;--tx;}
 else if(heading>192u){if(fy<208u)return 0;++ty;}
 else {if(fx<208u)return 0;++tx;}
 if(tx<0||tx>=32||ty<0||ty>=32)return -1;
 unsigned prop=m->property[m->grid[ty*32+tx]];return prop==0x86u||prop==0x87u;
}
/* Return only if the original $9761A..$976BA window check requires no
 * relocation. Don't pretend a window copy or actor relocation happened. */
static inline int bzt_r539_window_idle(ZTCpu*c){
 for(unsigned axis=0;axis<2;axis++){
  unsigned dim=RD16(c,0xff3c7cu+2*axis),origin=RD16(c,0xff3c72u+2*axis),cell=RD8(c,0xff0dfau+2*axis);
  if(dim>=32u&&((cell<16u&&origin)||(cell>16u&&origin!=dim-32u)))return 0;
 }
 return 1;
}
/* July $11F48 and $128D6. Same five-slot rotation and attribute lookup
 * as R24. Supply the July table at the logical retail address; sound ID
 * $62 is emitted through the original prototype audio dispatcher. */
static inline int bzt_r545_cycle(ZTCpu*c,int(*sound)(void*),void*ctx){
 if(!sound||!c->rom||c->rom_len<0x12904u)return -2;
 ZTItemInventoryR24 inventory={0};unsigned seen=0;
 for(unsigned i=0;i<5;i++){
  unsigned slot=RD8(c,0xff1080u+i),kind=RD16(c,0xff1060u+4*i);
  if(slot>=5||kind>=20||(seen&(1u<<slot)))return -2;
  seen|=1u<<slot;inventory.selected_slots[i]=(uint8_t)slot;inventory.slots[i].kind=(uint16_t)kind;
 }
 uint8_t table[0x11c1c+20]={0};memcpy(table+0x11c1c,c->rom+0x128f0,20);
 if(zt_item_cycle_r24(&inventory,table,sizeof table,NULL))return -1;
 if(sound(ctx))return -1;
 memcpy(c->ram+0x1080,inventory.selected_slots,5);WR8(c,0xff1087u,inventory.active_attribute);
 return c->fault?-1:0;
}
/* Optional noclip uses the original shared displacement calculation. The
 * probe admits all proposed coordinates; the retail cheat clamp is applied
 * before any map access and the corner test is skipped only in this mode. */
static inline int bzt_r558_clear_probe(void *ctx,int32_t x,int32_t y,uint8_t *shape){(void)ctx;(void)x;(void)y;*shape=0;return 0;}
static inline int bzt_r558_player_prefix(ZTCpu*c,uint32_t*next,int(*sound)(void*),void*ctx,BZTModernInput *modern,int no_clip){
 if(!c||!c->ram||!c->rom||c->rom_len<0xed6cu||!next||*next!=0x16b8u)return -1;
 /* Start-edge / map-mode branch is not reconstructed. */
 unsigned b=RD8(c,0xff002eu),old=RD8(c,0xff0032u);
 if(((b&128u)&&!(old&128u))||RD16(c,0xff06d6u))return -2;
 *next=0xe30cu;
 /* $196F6 only selects update callback $1CBEE. Known impact records
  * cannot match; keep other actor types guarded. */
 if(RD16(c,0xff283au)&&!bzt_r554_impact_context(c))return -2;
 *next=0xe312u;
 ZTPlayerMotionR10 m={0};m.buttons=(uint8_t)b;m.previous_buttons=(uint8_t)old;
 m.phase_counter=RD16(c,0xff0df0u);m.character_variant=RD16(c,0xff105au);
 if(!m.phase_counter){
  /* Extended pad mode latches and C-edge weapon handling need original
   * callbacks. The normal three-button directional path is enabled. */
  if(RD8(c,0xff002fu)||RD8(c,0xff0033u)||RD16(c,0xff5ec4u)||RD16(c,0xff5ec6u)||((b&0x60u)==0x60u&&(old&0x60u)!=0x60u))return -2;
  int next_edge=(b&0x20u)&&!(old&0x20u);
  int previous=modern&&modern->motion.enabled&&modern->previous_pending&&!(b&0x20u);
  if(previous){
   uint8_t order[5];unsigned seen=0;
   for(unsigned i=0;i<5;i++){unsigned n=RD8(c,0xff1080u+i);if(n>=5||(seen&(1u<<n))||RD16(c,0xff1060u+4*i)>=20u)return -2;seen|=1u<<n;order[i]=(uint8_t)n;}
   for(unsigned i=0;i<5;i++)WR8(c,0xff1080u+i,order[(i+3)%5]);
   int rc=bzt_r545_cycle(c,sound,ctx);if(rc){memcpy(c->ram+0x1080,order,5);return rc;}
  }else if(next_edge){int rc=bzt_r545_cycle(c,sound,ctx);if(rc)return rc;}
  if(modern)modern->previous_pending=0;
 }
#define BZT_GET539(field,off) m.field=bzt_r539_word(RD16(c,0xff0000u+(off)))
 BZT_GET539(vertical_motion,0xe28);BZT_GET539(scripted_motion,0xe2a);BZT_GET539(motion_acceleration,0xe2e);BZT_GET539(scripted_timer,0xe32);
 BZT_GET539(turn_target,0xeaa);BZT_GET539(turn_current,0xea8);BZT_GET539(forward_target,0xeae);BZT_GET539(forward_current,0xeac);BZT_GET539(lateral_target,0xeb2);BZT_GET539(lateral_current,0xeb0);
#undef BZT_GET539
 m.heading=RD16(c,0xff0e12u);m.direction_x=RD16(c,0xff0e0eu);m.direction_y=RD16(c,0xff0e10u);
 if(m.heading>=512u||m.character_variant>=5u)return -2;
 if(zt_player_targets_r10(&m,NULL,NULL))return -1;
 /* $E418/$E426 set +/-60 under modifier; $E49A/$E4A6 set
  * +/-40 turn targets. All other basic targets are shared with retail. */
 if(!m.phase_counter){if(b&0x40u){m.lateral_target=m.lateral_target<0?-60:m.lateral_target>0?60:0;}
 else m.turn_target=m.turn_target<0?-40:m.turn_target>0?40:0;}
 int direct=bzt_modern_targets(modern,&m);
 if(modern&&modern->motion.enabled&&!m.phase_counter&&modern->turn_pending){
  m.heading=(uint16_t)((m.heading+256u)&511u);
  m.direction_x=RD16(c,0x7a4eu+4u*m.heading);m.direction_y=RD16(c,0x7a50u+4u*m.heading);
  modern->turn_pending=0;
 }
 /* R315: optional shared ground-axis preconditioning, even in Original
  * mode. Skip scripted, airborne, jumping and crouching motion. */
 if(modern&&modern->responsive&&!m.phase_counter&&!m.vertical_motion&&!m.scripted_motion&&!m.motion_acceleration){
  m.forward_current=zt_r315_axis_value(m.forward_current,m.forward_target,-35,45);
  m.lateral_current=zt_r315_axis_value(m.lateral_current,m.lateral_target,-60,60);
 }
 int32_t turn=m.turn_current,target=m.turn_target,forward=m.forward_current;
 /* The original vertical and two movement-axis smoothers are shared.
  * Suppress retail's DIFFERENT turn smoother in this call. */
 m.turn_current=0;m.turn_target=0;
 if(zt_player_smooth_r10(&m,NULL))return -1;
 m.turn_current=direct&&m.vertical_motion<=0?target:bzt_r539_turn(turn,target,forward,m.vertical_motion);m.turn_target=target;
 if(m.turn_current){m.heading=(uint16_t)((m.heading+(uint32_t)m.turn_current)&511u);m.direction_x=RD16(c,0x7a4eu+4u*m.heading);m.direction_y=RD16(c,0x7a50u+4u*m.heading);}
#define BZT_SET539(field,off) WR16(c,0xff0000u+(off),(uint16_t)m.field)
 BZT_SET539(vertical_motion,0xe28);BZT_SET539(scripted_motion,0xe2a);BZT_SET539(motion_acceleration,0xe2e);BZT_SET539(scripted_timer,0xe32);
 BZT_SET539(turn_target,0xeaa);BZT_SET539(turn_current,0xea8);BZT_SET539(forward_target,0xeae);BZT_SET539(forward_current,0xeac);BZT_SET539(lateral_target,0xeb2);BZT_SET539(lateral_current,0xeb0);
 BZT_SET539(heading,0xe12);BZT_SET539(direction_x,0xe0e);BZT_SET539(direction_y,0xe10);
#undef BZT_SET539
 *next=0xe65au;
 if(c->fault)return -1;
 ZTPlayerDisplacementR11 d={0};d.x=RD16(c,0xff0dfau);d.y=RD16(c,0xff0dfcu);
 d.residual_x=bzt_r539_word(RD16(c,0xff0dfeu));d.residual_y=bzt_r539_word(RD16(c,0xff0e00u));
 d.forward_current=m.forward_current;d.lateral_current=m.lateral_current;d.direction_x=bzt_r539_word(m.direction_x);d.direction_y=bzt_r539_word(m.direction_y);
 if(d.x>=8192||d.y>=8192||RD32(c,0xff104eu)!=0xffa5fau)return -2;
 ZTMapCollisionR11 map={c->ram+0xa5fa,1024,c->ram+0xa4ea,c->rom+0xec6c};
 if(d.forward_current||d.lateral_current||d.residual_x||d.residual_y){
  if(RD8(c,0xff2a50u)||bzt_r539_lookahead(&map,(unsigned)d.x,(unsigned)d.y,m.heading))return -2;
 }
 /* Preserve scripted-motion and the special-event guard. Retail only
  * enables its cheat while the player is in normal motion. */
 int free_move=no_clip&&!m.phase_counter;
 ZTMoveOutcomeR11 outcome=zt_player_displacement_r11(&d,free_move?bzt_r558_clear_probe:zt_map_probe_r11,&map);
 if(outcome==ZT_R11_INVALID)return -2;
 if(outcome==ZT_R11_CONTINUE){
  if(free_move){d.x=zt_r245_bound_coordinate(d.x);d.y=zt_r245_bound_coordinate(d.y);}
  else if(zt_player_corner_adjust_r12(&d,&map))return -2;
 }
 WR16(c,0xff0dfau,(uint16_t)d.x);WR16(c,0xff0dfcu,(uint16_t)d.y);WR16(c,0xff0dfeu,(uint16_t)d.residual_x);WR16(c,0xff0e00u,(uint16_t)d.residual_y);
 *next=0x9761au;
 if(!bzt_r539_window_idle(c))return -2;
 *next=0x16f6u;return c->fault?-1:0;
}
static inline int bzt_r549_player_prefix(ZTCpu*c,uint32_t*next,int(*sound)(void*),void*ctx,BZTModernInput *modern){return bzt_r558_player_prefix(c,next,sound,ctx,modern,0);}
static inline int bzt_r545_player_prefix(ZTCpu*c,uint32_t*next,int(*sound)(void*),void*ctx){return bzt_r549_player_prefix(c,next,sound,ctx,NULL);}
/* Historical isolated fixture: no sound adapter, so the cycle stays guarded. */
static inline int bzt_r539_player_prefix(ZTCpu*c,uint32_t*next){return bzt_r545_player_prefix(c,next,NULL,NULL);}
#endif
