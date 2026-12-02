#ifndef ZT_BZT_PLAYER_DAMAGE_R568_H
#define ZT_BZT_PLAYER_DAMAGE_R568_H
#include "native_shared_leaves_r520.h"
#include "native_cheats_r165.h"
/* July $E024..$E152, $E194..$E1E0 and the $11B0C vest debit.
 * Detached transaction: describe all RAM changes and deferred display/message
 * work. No VDP, Z80 or live enemy state is touched by the planner.
 * D0 on entry is the distance, NOT the random nonzero damage gate in D2.
 * This shares the original retail distance routine and identical reaction table.
 * The retail host policy for Infinite Health restores pre-hit HP; Invincibility
 * skips the ordinary damage branch without restoring health. */
typedef struct {
 uint16_t health,previous_health,flash,vertical_impulse,vertical_timer,ground_reaction;
 uint16_t vest_index,vest_kind,vest_charge,inventory_dirty;
 int16_t residual_x,residual_y;
 uint16_t adjusted_distance,damage,reaction_index;
 uint32_t message,display_callback;
 unsigned processed,vest_depleted,flash_only;
} BZTPlayerDamage568;
static inline int bzt_r568_distance(int16_t x,int16_t y){
 ZTCpu n={0};n.d[0]=(uint16_t)x;n.d[1]=(uint16_t)y;n.step_limit=64;zt_shared_00D7C0(&n,0xdfe4u);return n.fault?-1:(int)(uint16_t)n.d[0];
}
static inline int bzt_r568_asr1(int v){return v>=0?v/2:-((-v+1)/2);}
static inline int bzt_r568_damage_plan(ZTCpu*c,unsigned distance,int16_t dx,int16_t dy,
 const ZTR165Cheats*cheats,int no_knockback,BZTPlayerDamage568*out){
 if(!c||!c->ram||!c->rom||c->rom_len!=3145728u||!out||distance>=1024||dx< -1023||dx>1023||dy< -1023||dy>1023)return -2;
 BZTPlayerDamage568 p={0};
 p.health=RD16(c,0xff0df2);p.previous_health=RD16(c,0xff0df4);p.flash=RD16(c,0xff10a8);
 p.vertical_impulse=RD16(c,0xff0e2a);p.vertical_timer=RD16(c,0xff0e32);p.ground_reaction=RD16(c,0xff0e2e);
 p.residual_x=(int16_t)RD16(c,0xff0dfe);p.residual_y=(int16_t)RD16(c,0xff0e00);
 p.vest_index=RD16(c,0xff109a);p.vest_kind=RD16(c,0xff107c);p.vest_charge=RD16(c,0xff107e);p.inventory_dirty=RD16(c,0xff2a72);
 if(RD8(c,0xff0915)){p.flash=15;p.flash_only=1;*out=p;return 0;}
 if(RD16(c,0xff0df0)||(cheats&&cheats->invincibility)){*out=p;return 0;}
 if(p.health>100||RD16(c,0xff105a)>4||(p.vest_index!=0xffffu&&p.vest_index!=7u)||
    (p.vest_index==7u&&(p.vest_kind!=3u||!p.vest_charge)))return -2;
 int height=(int16_t)RD16(c,0xff0e28);unsigned d=distance;
 if(height>0)d-=d/4;else if(height<0)d+=d/2;
 p.adjusted_distance=(uint16_t)d;
 if(d>=1024){*out=p;return 0;}
 unsigned index=d/64,character=RD16(c,0xff105a);
 if(p.vest_index==0xffffu){
  unsigned damage=16-index;if(character==3)damage-=damage/4;if(character==4)damage/=2;
  p.damage=(uint16_t)damage;p.previous_health=p.health;
  if(!(cheats&&cheats->infinite_health))p.health=(uint16_t)(p.health-damage);
  index=16-damage;
  unsigned flash=15-((index*4u&60u)>>3);if(flash>p.flash)p.flash=(uint16_t)flash;
 }
 p.reaction_index=(uint16_t)(index&15u);unsigned table=0xe154+4u*p.reaction_index;
 unsigned reaction=RD16(c,table);int16_t force=(int16_t)RD16(c,table+2);
 /* July clears $FF0E2E unconditionally at $E0D0, unlike retail. */
 p.ground_reaction=0;
 int norm=bzt_r568_distance(dx,dy);if(norm<0||norm>=32767)return -1;
 int x=(int)dx*force/(norm+1),y=(int)dy*force/(norm+1);
 for(unsigned i=0;;i++){
  int len=bzt_r568_distance((int16_t)x,(int16_t)y);if(len<0||i>16)return -1;if(len<=256)break;
  x=bzt_r568_asr1(x);y=bzt_r568_asr1(y);
 }
 unsigned divisor=p.health>>3;if(divisor){x/=(int)divisor;y/=(int)divisor;}
 p.residual_x=no_knockback?0:(int16_t)x;p.residual_y=no_knockback?0:(int16_t)y;
 if(reaction>=7){p.vertical_impulse=0xfff0u;p.vertical_timer=20;}
 if(p.previous_health>50&&p.health<=50)p.message=0x21082u;
 else if(p.previous_health<=50&&p.previous_health>15&&p.health<=15)p.message=0x210aau;
 if(p.vest_index==0xffffu){p.display_callback=0xe1e2u;}
 else{
  p.display_callback=0x11b0cu;
  /* Original BLS at $11B38 removes the vest at <= one charge. No
   * Infinite Item Usage policy is assumed for armor (retail timed items only). */
  if(p.vest_charge<=0x100){p.vest_charge=0;p.vest_kind=0;p.vest_index=0xffffu;p.inventory_dirty=1;p.vest_depleted=1;}
  else p.vest_charge-=0x100;
 }
 p.processed=1;*out=p;return c->fault?-1:0;
}
/* Commit only the detached RAM portion after caller has accepted all
 * deferred callbacks. Never use this to silently bypass VDP/message work. */
static inline void bzt_r568_damage_ram(ZTCpu*c,const BZTPlayerDamage568*p){
 if(p->flash_only){WR16(c,0xff10a8,p->flash);return;}
 if(!p->processed)return;
 WR16(c,0xff0df2,p->health);WR16(c,0xff0df4,p->previous_health);WR16(c,0xff10a8,p->flash);
 WR16(c,0xff0e2a,p->vertical_impulse);WR16(c,0xff0e32,p->vertical_timer);WR16(c,0xff0e2e,p->ground_reaction);
 WR16(c,0xff0dfe,(uint16_t)p->residual_x);WR16(c,0xff0e00,(uint16_t)p->residual_y);
 WR16(c,0xff109a,p->vest_index);WR16(c,0xff107c,p->vest_kind);WR16(c,0xff107e,p->vest_charge);WR16(c,0xff2a72,p->inventory_dirty);
}
/* $157DC/$1634C and the end of each attack evaluation use the same
 * pair. $DF64 gates by the source actor's floor, not player pain. */
static inline unsigned bzt_r568_attack_sounds(unsigned actor_floor,unsigned player_floor,uint16_t linked,uint16_t ids[2]){
 if(!ids||linked||actor_floor!=player_floor)return 0;
 ids[0]=0x5f;ids[1]=0x83;return 2;
}
#endif
