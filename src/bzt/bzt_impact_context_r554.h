#ifndef ZT_BZT_IMPACT_CONTEXT_R554_H
#define ZT_BZT_IMPACT_CONTEXT_R554_H
#include "bzt_actor_pool_r552.h"
/* Original $196F6 checks update callback $1CBEE, whereas impact
 * actors have $1DC20. The original $F6B0 marker scan requires status
 * bit $10, absent from ordinary impact status $0001. Thus these
 * records cannot invoke either of those gameplay paths. Reject all
 * unclassified actors and malformed lists rather than skipping them. */
static inline int bzt_r554_impact_context(ZTCpu*c){
 if(!bzt_r552_pool_valid(c))return 0;
 for(uint32_t a=RD32(c,BZT_R552_HEAD);a;a=RD32(c,a))
  if(RD16(c,a+4)!=1||RD32(c,a+0x16)!=0x1dc20u||RD32(c,a+0x12)!=0x1dc32u||RD8(c,a+0x38)>3)return 0;
 return 1;
}
#endif
