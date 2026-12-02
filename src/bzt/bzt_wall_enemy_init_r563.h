#ifndef ZT_BZT_WALL_ENEMY_INIT_R563_H
#define ZT_BZT_WALL_ENEMY_INIT_R563_H
#include "bzt_wall_spawn_r563.h"
/* First due update only, not a full enemy AI. July $15624/$16194
 * recognize $CD as the newly released state. $1567A..$156F2 counts
 * roles of other first-kind records; $161EC..$16200 sets the second
 * kind's initial control fields. Later phases remain unimplemented.
 * Original traversal includes every active record, including other floors.
 * The actor scheduler owns the due-counter decrement. */
static inline int bzt_r563_wall_enemy_initial_update(ZTCpu*c,uint32_t a){
 if(!bzt_r552_pool_valid(c)||bzt_r552_slot(a,BZT_R552_POOL,BZT_R552_STRIDE)<0||RD16(c,a+4)!=0xddu||RD8(c,a+0x38)!=0xcdu)return -1;
 uint32_t update=RD32(c,a+0x16),render=RD32(c,a+0x12);
 if(!((update==0x15624u&&render==0x15962u)||(update==0x16194u&&render==0x164d8u)))return -1;
 WR8(c,a+0x23,0);WR8(c,a+0x38,0);
 if(update==0x16194u){WR8(c,a+0x51,6);WR8(c,a+0x50,255);WR16(c,a+0x54,0);return c->fault?-1:0;}
 unsigned n[3]={0};
 for(uint32_t b=RD32(c,BZT_R552_HEAD);b;b=RD32(c,b))if(b!=a&&RD32(c,b+0x16)==update){unsigned role=RD8(c,b+0x50);if(role>=1&&role<=3)n[role-1]++;}
 WR8(c,a+0x50,n[1]>=n[0]?1:n[2]>=n[1]?2:3);return c->fault?-1:0;
}
#endif
