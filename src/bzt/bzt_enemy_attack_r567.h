#ifndef ZT_BZT_ENEMY_ATTACK_R567_H
#define ZT_BZT_ENEMY_ATTACK_R567_H
#include "bzt_enemy_motion_r565.h"
#include "bzt_enemy_sprite_r564.h"
#include "bzt_player_damage_r568.h"
/* July $1E80E..$1E91D vs retail $166A0..$167AF: four changed
 * operand words. Reuse the native five-ray LOS routine, projecting the
 * original July tile/property/shape tables into the retail logical slots.
 * Only interior endpoints are supported (all +/-28 offset endpoints must
 * remain within the local 32x32 map). No original ROM instructions run. */
static inline int bzt_r567_los(ZTCpu*c,unsigned tx,unsigned ty,unsigned ex,unsigned ey){
 if(!c||!c->ram||!c->rom||c->rom_len!=3145728u||tx>=8192||ty>=8192||ex<28||ex>=8164||ey<28||ey>=8164)return -2;
 uint8_t ram[65536]={0},tables[0xe33e]={0};ZTCpu n={0};n.ram=ram;n.rom=tables;n.rom_len=sizeof tables;
 memcpy(ram+0x7bc6,c->ram+0xa4ea,256);memcpy(ram+0x7cd6,c->ram+0xa5fa,1024);
 memcpy(tables+0xe23e,c->rom+0xec6c,256);
 n.a[0]=0xff6000;n.d[0]=tx;n.d[1]=ty;n.d[3]=ex;n.d[4]=ey;n.a[6]=0xff8000;n.a[7]=0xfff000;n.step_limit=100000;
 module_dispatch(&n,0x166a0u,0);
 if(n.fault||n.a[7]!=0xfff004u||n.d[3]>1u)return -1;
 return (int)n.d[3]; /* 0 clear, 1 blocked */
}
/* Original $157EE/$16360 attack decision. Result describes callbacks,
 * not their effects. Seed is returned rather than written to live RAM;
 * the scheduler can commit it only when all downstream actions are safe.
 * Probability failure goes to the sound pair, not the silent return.
 * Damage-zero and distance >= $400 take the silent return instead. */
typedef struct {uint32_t seed;uint16_t threshold,roll,distance,damage;uint8_t blocked,random_calls,sounds;int16_t dx,dy;} BZTEnemyAttack567;
static inline int bzt_r567_attack_plan(ZTCpu*c,uint32_t a,BZTEnemyAttack567*out){
 if(!c||!out||!c->ram||!c->rom||c->rom_len!=3145728u||!bzt_r552_pool_valid(c)||bzt_r552_slot(a,BZT_R552_POOL,BZT_R552_STRIDE)<0||bzt_r565_render_actor_kind(c,a)!=2||RD32(c,a+6)!=0xff11e2u||RD8(c,a+0x36)!=RD8(c,0xff1053)||RD16(c,0xffac5c)||RD16(c,0xff2c5c))return -2;
 BZTEnemyAttack567 p={0};p.seed=RD32(c,0xff0006);
 unsigned tx=RD16(c,0xff1206),ty=RD16(c,0xff1208),ex=RD16(c,a+0x24),ey=RD16(c,a+0x26);
 int los=bzt_r567_los(c,tx,ty,ex,ey);if(los<0)return los;
 if(los){p.blocked=1;*out=p;return 0;}
 int crouched=(RD16(c,0xff0e28)&0x8000u)!=0,flag=RD16(c,0xff0edc)!=0;
 p.threshold=(uint16_t)(crouched?(flag?379:512):(flag?768:1024));
 /* Shared retail RNG, isolated seed bridge (same original 42 bytes). */
 uint8_t ram[65536]={0};ZTCpu n={0};n.ram=ram;WR32(&n,0xff0006,p.seed);
 if(bzt_r540_native(&n,0xa5cu))return -1;
 p.seed=n.d[2];p.random_calls=1;p.roll=(uint16_t)((p.seed>>8)&1023u);
 if(p.roll>=p.threshold){p.sounds=2;*out=p;return 0;}
 p.dx=(int16_t)(ex-tx);p.dy=(int16_t)(ey-ty);
 int dist=bzt_r564_distance(p.dx,p.dy);if(dist<0)return -1;p.distance=(uint16_t)dist;
 if(dist>=1024){*out=p;return 0;}
 WR32(&n,0xff0006,p.seed);if(bzt_r540_native(&n,0xa5cu))return -1;
 p.seed=n.d[2];p.random_calls=2;p.damage=(uint16_t)((p.seed>>8)&3u);p.sounds=p.damage?2:0;
 *out=p;return 0;
}
#endif
