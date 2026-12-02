#ifndef ZT_BZT_WALL_SPAWN_R563_H
#define ZT_BZT_WALL_SPAWN_R563_H
#include "bzt_wall_queue_r561.h"
#include "bzt_actor_pool_r552.h"
#include "native_shared_leaves_r520.h"
/* Detached $15480 reconstruction. $DFE4 computes distance to first spawn.
 * Distant map write, sound, optional indirect initializer and $293DE are
 * deliberately not executed. Enemy update/draw are still unsupported. */
typedef struct {uint16_t distance;uint32_t distant_address;uint8_t distant_tile;uint32_t actor[2];uint16_t sound[2];uint32_t finalize;} BZTWallSpawn563;
static inline int bzt_r563_wall_spawn_plan(ZTCpu*c,const BZTWallRelease561*r,BZTWallSpawn563*out){
 if(!bzt_r561_queue_context(c)||!r||!out||(r->descriptor!=0xa628u&&r->descriptor!=0xa64eu)||r->d2!=c->rom[r->descriptor+24])return -1;
 ZTCpu n={0};n.d[0]=(uint16_t)(r->d0-RD16(c,0xff0dfau));n.d[1]=(uint16_t)(r->d1-RD16(c,0xff0dfcu));n.step_limit=64;
 zt_shared_00D7C0(&n,0xdfe4u);if(n.fault)return -1;
 BZTWallSpawn563 p={0};p.distance=(uint16_t)n.d[0];
 /* Original far branch restores D0/D1, computes a signed word index.
  * Record address only, since it may lie outside the local map. */
 if(p.distance>=0x800u){uint16_t index=(uint16_t)((uint32_t)r->d1*32u+r->d0);p.distant_address=(uint32_t)((0xffa5fau+(int16_t)index)&0xffffffu);p.distant_tile=r->d2;*out=p;return 0;}
 p.sound[0]=p.sound[1]=RD16(c,r->descriptor+36);p.finalize=0x293deu;*out=p;return 1;
}
/* $154BA..$15540 and $1556E..$155FC. Reuse shared allocator; preserve
 * defaults and recycled bytes. Detached transaction, not live gameplay. */
static inline int bzt_r563_wall_spawn_pair(ZTCpu*c,const BZTWallRelease561*r,BZTWallSpawn563*out){
 if(!out)return -1;
 BZTWallSpawn563 p;int branch=bzt_r563_wall_spawn_plan(c,r,&p);
 if(branch<=0){if(!branch)*out=p;return branch;}
 if(!bzt_r552_pool_valid(c)||RD16(c,0xff2c5cu)||RD16(c,0xffac5cu)||RD16(c,BZT_R552_COUNT)>62u)return -2;
 uint8_t ram[65536];memcpy(ram,c->ram,sizeof ram);ZTCpu n=*c;n.ram=ram;
 WR32(&n,0xffaa44u,r->descriptor);
 for(unsigned i=0;i<2;i++){
  uint32_t a,d=r->descriptor;if(bzt_r552_actor_allocate(&n,&a)!=1)return -2;
  p.actor[i]=a;WR8(&n,a+0x23,0);
  WR32(&n,a+0x16,RD32(&n,d));WR32(&n,a+0x12,RD32(&n,d+4));WR32(&n,a+0x0a,RD32(&n,d+8));WR32(&n,a+0x1a,RD32(&n,d+12));
  WR16(&n,a+4,RD16(&n,a+4)|RD16(&n,d+16));WR16(&n,a+0x3a,RD16(&n,d+18));
  WR16(&n,a+0x24,i?r->d3:r->d0);WR16(&n,a+0x26,i?r->d4:r->d1);WR16(&n,a+0x28,RD16(&n,d+26));
  WR8(&n,a+0x36,RD8(&n,0xff1053u));WR8(&n,a+0x38,0xcd);WR8(&n,a+0x39,20);WR8(&n,a+0x45,0);
  WR16(&n,a+0x3c,RD16(&n,0xff0dfau)+(i?-128:128));WR16(&n,a+0x3e,RD16(&n,0xff0dfcu)+(i?128:-128));
  WR32(&n,a+0x46,RD32(&n,d+20));WR8(&n,a+0x4a,RD8(&n,d+24));WR8(&n,a+0x4b,RD8(&n,d+25));WR32(&n,a+6,0xff11e2u);
 }
 if(n.fault||!bzt_r552_pool_valid(&n))return -2;
 memcpy(c->ram,ram,sizeof ram);*out=p;return 1;
}
#endif
