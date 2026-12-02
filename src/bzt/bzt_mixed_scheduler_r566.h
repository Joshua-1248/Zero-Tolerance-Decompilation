#ifndef ZT_BZT_MIXED_SCHEDULER_R566_H
#define ZT_BZT_MIXED_SCHEDULER_R566_H
#include "bzt_actor_scheduler_r553.h"
#include "bzt_enemy_ai_r566.h"
#include "bzt_wall_enemy_init_r563.h"
/* Adapter for $1BE0C: preserve the original saved-next order while
 * dispatching the two BZT-specific callbacks alongside the existing
 * retail impact callback. All-impact pools still run the shared retail
 * scheduler unmodified. Nonlocal removal and attack callbacks remain
 * guarded; the mixed tick is transactional. */
static inline int bzt_r566_mixed_scheduler(ZTCpu*c,uint32_t*boundary){
 if(!c||!boundary||!bzt_r552_pool_valid(c)||RD16(c,0xff2c5c))return -2;
 *boundary=0x1be0c;unsigned enemies=0;
 for(uint32_t a=RD32(c,BZT_R552_HEAD);a;a=RD32(c,a)){int kind=bzt_r565_render_actor_kind(c,a);if(!kind)return -2;enemies+=kind==2;}
 if(!enemies){int rc=bzt_r553_impact_scheduler(c);if(!rc)*boundary=0;return rc;}
 uint8_t ram[65536];memcpy(ram,c->ram,sizeof ram);ZTCpu n=*c;n.ram=ram;
 WR16(&n,0xff0dfa,RD16(&n,0xff0dfa)&8191u);WR16(&n,0xff0dfc,RD16(&n,0xff0dfc)&8191u);
 WR16(&n,0xff1206,RD16(&n,0xff0dfa));WR16(&n,0xff1208,RD16(&n,0xff0dfc));WR16(&n,0xff120a,RD16(&n,0xff0e28));WR32(&n,0xff1210,RD32(&n,0xff0e0e));WR8(&n,0xff1218,RD8(&n,0xff1053));WR32(&n,0xff11ec,0xe024);
 for(uint32_t a=RD32(&n,BZT_R552_HEAD);a;){
  uint32_t next=RD32(&n,a);int kind=bzt_r565_render_actor_kind(&n,a);
  WR16(&n,a+0x2a,RD16(&n,a+0x24));WR16(&n,a+0x2c,RD16(&n,a+0x26));
  if(RD16(&n,a+0x24)>=8192||RD16(&n,a+0x26)>=8192||RD8(&n,a+0x36)>15){*boundary=0x1c17e;return -2;}
  unsigned due=(RD8(&n,a+0x23)-1u)&255u;WR8(&n,a+0x23,due);
  if(due&128u){int rc;
   if(kind==1){*boundary=0x1dc20;rc=bzt_r552_impact_update(&n,a);if(rc<0)return rc;}
   else if(RD8(&n,a+0x38)==0xcd){*boundary=RD32(&n,a+0x16);rc=bzt_r563_wall_enemy_initial_update(&n,a);if(rc)return rc;}
   else if((rc=bzt_r566_enemy_update(&n,a,boundary)))return rc;
  }
  a=next;
 }
 if(n.fault||!bzt_r552_pool_valid(&n))return -1;
 memcpy(c->ram,ram,sizeof ram);*boundary=0;return 0;
}
#endif
