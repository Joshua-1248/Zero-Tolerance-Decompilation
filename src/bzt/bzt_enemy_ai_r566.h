#ifndef ZT_BZT_ENEMY_AI_R566_H
#define ZT_BZT_ENEMY_AI_R566_H
#include "bzt_enemy_motion_r565.h"
#include "bzt_enemy_sprite_r564.h"
#include "bzt_enemy_attack_r567.h"
/* July $A46..$A6F and retail $A5C..$A85 are identical. Use the
 * existing native retail routine rather than another PRNG. Only the seed
 * is imported/exported; the guest stack lives in private scratch RAM. */
static inline int bzt_r566_random(ZTCpu*c,uint32_t*out){
 uint8_t ram[65536]={0};ZTCpu n={0};n.ram=ram;
 WR32(&n,0xff0006,RD32(c,0xff0006));
 if(bzt_r540_native(&n,0xa5cu))return -1;
 *out=n.d[2];WR32(c,0xff0006,n.d[2]);return c->fault?-1:0;
}
/* Original single-player target refresh ($1E1F6/$1E59E), limited to
 * the local player. If the far/lost-target callback is required, the
 * surrounding transaction must roll back rather than silently skip it. */
static inline int bzt_r566_target(ZTCpu*c,uint32_t a){
 if(RD16(c,0xffac5c))return -2;
 if(((RD16(c,0xff0ee0)+RD8(c,a+0x42))&7u)==0){
  WR32(c,a+6,RD8(c,a+0x36)==RD8(c,0xff1053)?0xff11e2u:0u);
 }
 if(RD32(c,a+6)!=0xff11e2u)return -2;
 int dist=bzt_r564_distance((int16_t)(RD16(c,a+0x24)-RD16(c,0xff1206)),(int16_t)(RD16(c,a+0x26)-RD16(c,0xff1208)));
 return dist<0?-1:dist>=0xa00?-2:0;
}
/* $156F4..$15744 -> $15E88/$15DEA/$15E3A; $16202..$1624C
 * -> $15FBE. Preserve both RNG calls even where their result is unused.
 * The original MOVEQ #15/#5 overwrites the calculated delay. */
static inline int bzt_r566_choose_goal(ZTCpu*c,uint32_t a,unsigned second){
 if(RD32(c,a+6)!=0xff11e2u||(RD16(c,a+0x3a)&0x8000u))return -2;
 unsigned role=RD8(c,a+0x50);if(!second&&(role<1||role>3))return -2;
 uint32_t random;if(bzt_r566_random(c,&random))return -1;
 if(second&&!role)return 0;
 WR8(c,a+0x39,second?5:15);WR8(c,a+0x38,0);
 if(bzt_r566_random(c,&random))return -1;
 unsigned x=RD16(c,0xff1206),y=RD16(c,0xff1208),heading=RD16(c,0xff0e12),angle;
 int16_t vx=(int16_t)RD16(c,0xff1210),vy=(int16_t)RD16(c,0xff1212);
 if(second){
  unsigned offset=RD16(c,a+0x54);if(!offset){offset=(random>>8)&511u;WR16(c,a+0x54,offset);}
  angle=(heading+offset)&511u;WR8(c,a+0x50,0);
  x+=RD16(c,0x7a4e + 4u*angle);y+=RD16(c,0x7a50+4u*angle);
  x+=(uint16_t)(vx>=0?vx/2:-((-(int)vx+1)/2));y+=(uint16_t)(vy>=0?vy/2:-((-(int)vy+1)/2));
 }else if(role==1){x+=(uint16_t)vx;y+=(uint16_t)vy;}
 else{angle=(heading+(role==2?0xa8u:0x158u))&511u;x+=RD16(c,0x7a4e + 4u*angle);y+=RD16(c,0x7a50+4u*angle);}
 WR16(c,a+0x3c,x);WR16(c,a+0x3e,y);return c->fault?-1:0;
}
/* Detached normal state 0/1 update. Return 0 only for complete audited
 * movement/decision branches; -2 for damage, attack sounds/contact or
 * far/lost-target paths. No partial state escapes on a guard. The original
 * scheduler's due-counter decrement and snapshots remain caller-owned.
 * Do NOT enable live spawning on the basis of this subset. */
static inline int bzt_r566_enemy_update(ZTCpu*c,uint32_t a,uint32_t*boundary){
 if(!boundary||!c||!c->ram||!c->rom||c->rom_len!=3145728u||!bzt_r552_pool_valid(c)||bzt_r552_slot(a,BZT_R552_POOL,BZT_R552_STRIDE)<0||bzt_r565_render_actor_kind(c,a)!=2||RD16(c,0xff2c5c)||RD16(c,0xffac5c)||RD8(c,a+0x53))return -2;
 unsigned second=RD32(c,a+0x16)==0x16194u,state=RD8(c,a+0x38),timer=RD8(c,a+0x39);
 *boundary=RD32(c,a+0x16);
 if(state>1||(RD16(c,a+0x3a)&0x8000u)||RD8(c,a+0x36)!=RD8(c,0xff1053))return -2;
 uint8_t ram[65536];memcpy(ram,c->ram,sizeof ram);ZTCpu n=*c;n.ram=ram;WR8(&n,a+0x23,0);
 int rc=0;BZTEnemyMotion565 motion={0};
 if(!second||!state){
  int limit=second?25:18;int16_t dx=bzt_r565_goal_axis(RD16(&n,a+0x3c),RD16(&n,a+0x24),limit),dy=bzt_r565_goal_axis(RD16(&n,a+0x3e),RD16(&n,a+0x26),limit);
  WR16(&n,a+0x2e,dx);WR16(&n,a+0x30,dy);*boundary=0x1d306;
  if((rc=bzt_r565_enemy_move(&n,a,dx,dy,&motion)))return rc;
 }
 if(!state){
  timer=(timer-1u)&255u;WR8(&n,a+0x39,timer);
  if(!timer){state=1;timer=10;WR8(&n,a+0x38,state);WR8(&n,a+0x39,timer);}
  else if(!second){*boundary=0x1e1f6;rc=bzt_r566_target(&n,a);goto finish;}
  else{
   /* July calls collision a second time with the first returned delta.
    * The subsequent two comparisons both read the X goal, not Y. */
   if((rc=bzt_r565_enemy_move(&n,a,motion.dx,motion.dy,&motion)))return rc;
   if((uint16_t)(motion.dx+motion.dy)!=0){
    int d=(int16_t)(RD16(&n,a+0x3c)-RD16(&n,a+0x24));d=d>=0?d/8:-((-d+7)/8);
    if(d>25||d< -25){*boundary=0x1e1f6;rc=bzt_r566_target(&n,a);goto finish;}
   }
   *boundary=0x16202;rc=bzt_r566_choose_goal(&n,a,1);goto finish;
  }
 }
 timer=(timer-1u)&255u;WR8(&n,a+0x39,timer);
 if(!timer){
  if(second){WR8(&n,a+0x39,5);WR8(&n,a+0x38,0);WR8(&n,a+0x50,255);*boundary=0x1e1f6;rc=bzt_r566_target(&n,a);}
  else{*boundary=0x156f4;rc=bzt_r566_choose_goal(&n,a,0);}
 }else if(timer==5){
  *boundary=second?0x16360u:0x157eeu;
  BZTEnemyAttack567 attack;rc=bzt_r567_attack_plan(&n,a,&attack);if(rc)return rc;
  if(attack.blocked){
   /* Original BNE selects a new goal for type one, or jumps directly
    * to $16324 (skipping the timer assignment) for type two. */
   if(second){WR8(&n,a+0x38,0);WR8(&n,a+0x50,255);*boundary=0x1e1f6;rc=bzt_r566_target(&n,a);}
   else{*boundary=0x156f4;rc=bzt_r566_choose_goal(&n,a,0);}
  }else{
   if(attack.sounds||attack.damage)return -2; /* deferred callbacks not yet supported */
   WR32(&n,0xff0006,attack.seed);
  }
 }else if(timer==4||timer==3){*boundary=second?0x1634cu:0x157dcu;return -2;}
finish:
 if(rc||n.fault)return rc?rc:-1;
 memcpy(c->ram,ram,sizeof ram);*boundary=0;return 0;
}
#endif
