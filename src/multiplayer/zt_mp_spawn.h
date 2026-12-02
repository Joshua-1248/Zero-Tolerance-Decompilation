#ifndef ZT_MP_SPAWN_H
#define ZT_MP_SPAWN_H
#include "zt_mp_combat.h"
/* Scratch-only post-scheduler retail soldier activation. Real participants,
 * not spectators or render calls, own activation. */
int zt_mp_spawn_soldiers(ZtMpCombatWorld *,uint64_t,const ZtMpCombatMember [ZT_MP_ACTORS],const uint8_t *,size_t);
int zt_mp_spawn_enemies(ZtMpCombatWorld *,uint64_t,const ZtMpCombatMember [36],const uint8_t *,size_t);
#endif
