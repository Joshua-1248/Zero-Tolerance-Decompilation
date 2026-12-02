#ifndef ZT_MP_LIFECYCLE_H
#define ZT_MP_LIFECYCLE_H
#include "zt_mp_weapon.h"
/* New local Deathmatch policy, not a retail respawn routine. Capture the
 * initial, already initialized participant loadouts once, before match ticks.
 * The host owns this object; no device output occurs during a transaction.
 * Co-op retains defeated participants (no automatic respawn). */
typedef struct ZtMpLifecycle ZtMpLifecycle;
ZtMpLifecycle *zt_mp_lifecycle_create(const ZtMpSession *,unsigned delay_ticks);
void zt_mp_lifecycle_free(ZtMpLifecycle *);
int zt_mp_lifecycle_spawn_stage(ZtMpLifecycle *,ZtMpSpawnStage);
/* Atomically advances all occupied worlds, scores and respawns. On failure
 * none of the world/member/session/lifecycle state commits, including fault
 * flag and journals. Callbacks must satisfy the scratch-only hit contract.
 * If all safe spawn cells are occupied, a dead participant retries next tick.
 * Successful respawns are available on the following input tick. */
/* Mutates scratch only; caller must discard scratch on failure. */
int zt_mp_world_phase_scratch(uint8_t *);
int zt_mp_objective_reminder_scratch(uint8_t *,uint64_t,ZtMpCombatMember [ZT_MP_ACTORS]);
int zt_mp_objective_complete_scratch(uint8_t *,uint64_t,ZtMpCombatMember [ZT_MP_ACTORS],unsigned before);
int zt_mp_equipment_toggle(ZtMpCombatMember *,const uint8_t *,size_t,unsigned flags);
int zt_mp_equipment_tick(ZtMpCombatMember *,const uint8_t *,size_t,unsigned phase,unsigned flags);
int zt_mp_lifecycle_tick(ZtMpLifecycle *,ZtMpSession *,const ZtMpCommand [ZT_MP_ACTORS],uint64_t *respawned);
int zt_mp_lifecycle_bot_needs_choice(const ZtMpLifecycle *,unsigned);
int zt_mp_lifecycle_choose(ZtMpLifecycle *,unsigned,const ZtMpCombatMember *);
uint64_t zt_mp_lifecycle_due(const ZtMpLifecycle *,unsigned participant);
#endif
