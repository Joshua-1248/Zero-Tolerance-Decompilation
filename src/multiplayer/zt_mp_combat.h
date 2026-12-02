#ifndef ZT_MP_COMBAT_H
#define ZT_MP_COMBAT_H
#include "zt_mp_actor_pool.h"
#include "zt_mp_transition.h"
/* Detached per-level authoritative combat stage. Each member owns a distinct
 * complete 64 KiB native RAM image and optional expanded inventory bank.
 * Call only after the motion stage at a completed native loop boundary.
 * No live hardware, audio playback or full game tick is performed. */
typedef struct { uint8_t *ram; struct zt_native_bank *bank; unsigned alive; } ZtMpCombatMember;
/* R389: native weapon call journal. Source position and listener mask are
 * captured at the successful weapon stage, not from a later camera pose. */
typedef struct {
    unsigned kind, sound_count, sounds[8], hit, peer, slot;
    unsigned sound_preempt[8],sound_hold[8]; /* native gate reset and hold per command */
    uint64_t generation;
    uint16_t dx,dy,magnitude;
    unsigned sprite_kind,sprite_count,sprite_source;
    uint8_t sprite_sat[8][8];
    unsigned inventory_valid,inventory_count;
    uint8_t inventory_sat[5][8]; /* native $108D6 at committed tick */
    unsigned boundary_valid;
    uint8_t boundary_sat[4][8]; /* $ECEE..$ED32 native records */
    unsigned tail_count;
    uint8_t tail_sat[48][8]; /* ordinary native $2404 sprite tail */
} ZtMpWeaponEvent;
typedef int (*ZtMpWeaponStep)(uint8_t *,ZtMpActorLife *,ZtMpCombatMember *,unsigned,uint64_t,const ZtMpCombatMember [ZT_MP_ACTORS],unsigned,uint8_t,uint8_t,const uint8_t *,size_t,ZtMpWeaponEvent *);
typedef struct {unsigned slot,floor,sound; uint64_t generation; uint16_t x,y; uint64_t listeners;} ZtMpSpawnEvent;
typedef struct {
    ZtMpActorBehaviorEffects behavior;
    uint64_t listeners[ZT_MP_NATIVE_SLOTS]; /* same-level/floor audio audience */
    uint64_t injured, defeated;
    uint64_t moved,tile_changed;
    uint32_t tile_address[ZT_MP_ACTORS];
    uint64_t tile_listeners[ZT_MP_ACTORS];
    unsigned tile_sound[ZT_MP_ACTORS];
    /* A pickup can occur on the same tick as a wall mutation. */
    uint32_t pickup_address[ZT_MP_ACTORS];
    unsigned pickup_sound[ZT_MP_ACTORS];
    unsigned door_close_count;
    uint32_t door_close_address[16];
    uint64_t door_close_listeners[16];
    uint64_t floor_changed, floor_listeners[ZT_MP_ACTORS];
    unsigned floor_sound[ZT_MP_ACTORS];
    uint16_t floor_x[ZT_MP_ACTORS],floor_y[ZT_MP_ACTORS];
    ZtMpWeaponEvent weapons[ZT_MP_ACTORS],kicks[ZT_MP_ACTORS];
    unsigned kick_target_sound[ZT_MP_ACTORS];
    uint16_t kick_target_x[ZT_MP_ACTORS],kick_target_y[ZT_MP_ACTORS];
    uint64_t weapon_listeners[ZT_MP_ACTORS],pvp_defeated[ZT_MP_ACTORS];
    uint16_t weapon_x[ZT_MP_ACTORS],weapon_y[ZT_MP_ACTORS];
    unsigned weapon_target_sound[ZT_MP_ACTORS];
    uint16_t weapon_target_x[ZT_MP_ACTORS],weapon_target_y[ZT_MP_ACTORS];
    unsigned footstep_sound[ZT_MP_ACTORS];
    uint16_t footstep_x[ZT_MP_ACTORS],footstep_y[ZT_MP_ACTORS];
    unsigned objective_before_actor; /* after floor progression, before actors */
    unsigned spawn_count; ZtMpSpawnEvent spawn[ZT_MP_NATIVE_SLOTS];
} ZtMpCombatResult;
/* Current-cell native ground pickup receipt, called on transaction scratch.
 * 1 collected, 0 refused/no contact, -1 invalid. */
int zt_mp_cheat_grant(ZtMpCombatMember *,unsigned,unsigned,const uint8_t *,size_t);
int zt_mp_floor_objective_scratch(uint8_t *,uint64_t,ZtMpCombatMember [ZT_MP_ACTORS],const uint8_t *,size_t);
int zt_mp_ground_contact(uint8_t *,ZtMpCombatMember *,unsigned,const uint8_t *,size_t,unsigned *,unsigned *);
/* Every member, world, lifecycle, clock and output commits together. The
 * injury callback runs on scratch only; must not retain pointers or perform
 * external side effects. Returned sound audience is for post-commit playback.
 * Returns 1 committed, 0 deferred, -1 invalid; no changes on non-success. */
int zt_mp_combat_tick(uint8_t *world,ZtMpActorLife *,ZtMpActorClock *,uint64_t tick,uint64_t members,ZtMpCombatMember [ZT_MP_ACTORS],const uint8_t *rom,size_t len,ZtMpNativeHit,void *user,ZtMpCombatResult *);
/* Adapter for the coordinator's tick slot, after participant motion has
 * been performed by the host. No movement/input/render is supplied by this
 * adapter. Nonzero commands are rejected instead of silently ignored. */
/* Host-only navigation memory. Copied with the world transaction, never
 * published into original game RAM. Cell values are encoded +1 (zero unset). */
typedef struct {
    uint16_t anchor_x,anchor_y,waypoint,goal,avoid,lift_exit,stair_exit,lift_shaft;
    uint8_t floor,active,forward,attempts,cooldown,lift_stop;
    uint16_t patrol_goal;
    uint8_t visited[128]; /* current-floor exploration, one bit per cell */
} ZtMpBotNav;
/* Native $D796 radio requests are private to the listening participant.
 * This is committed with the radio panel, before the combat journal. */
typedef struct { unsigned count,sound[2],active,valid; } ZtMpRadioVoice;
typedef struct {
    uint8_t *ram; ZtMpActorLife life; ZtMpActorClock clock; ZtMpCombatResult result;
    ZtMpTransitionPreview pending_transition; /* host-only, consumer not enabled */
    unsigned deathmatch; /* host presentation policy; not guest RAM */
    ZtMpBotNav bot_nav[ZT_MP_ACTORS];
    uint16_t radio_tiles[ZT_MP_ACTORS][36]; /* committed original VDP words */
    unsigned radio_valid[ZT_MP_ACTORS];
    ZtMpRadioVoice radio_voice[ZT_MP_ACTORS];
} ZtMpCombatWorld;
typedef struct { const uint8_t *rom; size_t len; ZtMpNativeHit hit; void *user; } ZtMpCombatDriver;
typedef int (*ZtMpSpawnStage)(ZtMpCombatWorld *,uint64_t,const ZtMpCombatMember [ZT_MP_ACTORS],const uint8_t *,size_t);
/* Link the experimentally exported original D800/D7DC entries. Uses scratch
 * CPU and discards VDP/device accesses; not a live device callback. */
int zt_mp_combat_native_hit(void *,uint8_t *,const uint8_t *,size_t,unsigned,uint16_t,uint16_t,uint16_t);
/* Opt-in armed transaction. Existing unarmed entry points are unchanged. */
int zt_mp_gameplay_armed_tick(uint8_t *,ZtMpActorLife *,ZtMpActorClock *,uint64_t,uint64_t,ZtMpCombatMember [ZT_MP_ACTORS],const ZtMpCommand [ZT_MP_ACTORS],const uint8_t *,size_t,ZtMpNativeHit,void *,ZtMpWeaponStep,unsigned,ZtMpCombatResult *);
int zt_mp_gameplay_armed_tick_staged(uint8_t *,ZtMpActorLife *,ZtMpActorClock *,uint64_t,uint64_t,ZtMpCombatMember [ZT_MP_ACTORS],const ZtMpCommand [ZT_MP_ACTORS],const uint8_t *,size_t,ZtMpNativeHit,void *,ZtMpWeaponStep,unsigned,ZtMpCombatResult *,ZtMpSpawnStage);
int zt_mp_combat_coordinator_tick(void *,void *,uint64_t,void *const *,const ZtMpCommand *,uint64_t);
/* Once-only per-view delivery of the committed D740 sound commands, in native
 * order (nested target callback first). Sink must atomically accept the whole
 * batch, or none; host owns playback and the cursor. Empty batches advance
 * the cursor. A viewer can listen from a Spycam subject without redirecting
 * damage. */
typedef struct { unsigned sound,slot; uint64_t generation; uint16_t x,y; unsigned preempt,hold; } ZtMpCombatSound;
typedef struct { unsigned level,initialized; uint64_t tick; } ZtMpCombatAudioCursor;
typedef int (*ZtMpCombatSoundBatch)(void *,const ZtMpCombatSound *,size_t);
int zt_mp_combat_audio(const ZtMpCombatWorld *,unsigned subject,ZtMpCombatAudioCursor *,ZtMpCombatSoundBatch,void *);
int zt_mp_combat_audio_preferences(const ZtMpCombatWorld *,unsigned,ZtMpCombatAudioCursor *,ZtMpCombatSoundBatch,void *,uint64_t);
#endif
