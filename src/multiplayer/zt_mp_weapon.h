#ifndef ZT_MP_WEAPON_H
#define ZT_MP_WEAPON_H
#include "zt_mp_combat.h"
/* Native weapon processing: shared map/RNG/actor effects commit with the
 * enclosing world transaction. Co-op uses the original actor list; DM still
 * projects its target roster and restores the real pool before allocation.
 * Native hit delivery and device/HUD output retain their host adapters. */
int zt_mp_weapon_supported(unsigned kind);
void zt_mp_weapon_cheat_scope(unsigned flags);
int zt_mp_quick_kick_step(const uint8_t *,const ZtMpActorLife *,const ZtMpCombatMember *,unsigned,uint64_t,const ZtMpCombatMember [ZT_MP_ACTORS],unsigned,unsigned,const uint8_t *,size_t,ZtMpWeaponEvent *);
int zt_mp_weapon_step(uint8_t *world,ZtMpActorLife *,ZtMpCombatMember *,unsigned shooter,uint64_t members,const ZtMpCombatMember roster[ZT_MP_ACTORS],unsigned deathmatch,uint8_t pad,uint8_t previous,const uint8_t *rom,size_t len,ZtMpWeaponEvent *);
/* Independent bot input for the same native hitscan scope. */
int zt_mp_bot_command(const uint8_t *world,const ZtMpActorLife *,const ZtMpCombatMember roster[ZT_MP_ACTORS],unsigned bot,uint64_t members,unsigned deathmatch,const uint8_t *rom,size_t len,ZtMpCommand *);
/* Stateful host command: only successful commands publish navigation memory. */
int zt_mp_bot_command_nav(const uint8_t *,const ZtMpActorLife *,const ZtMpCombatMember [ZT_MP_ACTORS],unsigned,uint64_t,unsigned,unsigned,const uint8_t *,size_t,ZtMpBotNav *,ZtMpCommand *);
typedef struct { ZtMpCombatDriver base; unsigned humans,deathmatch; ZtMpSpawnStage spawn_stage; } ZtMpArmedDriver;
int zt_mp_armed_coordinator_tick(void *,void *,uint64_t,void *const *,const ZtMpCommand *,uint64_t);
/* Calls coordinator, then awards committed PvP defeats. No respawn policy. */
int zt_mp_armed_session_tick(ZtMpSession *,const ZtMpCommand *);
#endif
