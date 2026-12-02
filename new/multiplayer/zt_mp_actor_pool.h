#ifndef ZT_MP_ACTOR_POOL_H
#define ZT_MP_ACTOR_POOL_H
#include "zt_mp_shared_items.h"
#include "zt_mp_damage.h"
/* Serial, detached authoritative level RAM. Original $13466 allocator and
 * $13526 unlink. No actor type initializer, scheduler, sound or link send.
 * Caller must own the RAM and lifecycle and run at a completed loop head.
 * Initialize lifecycle with zt_mp_pool_refresh before the first operation.
 * Pool mutation and generation update commit together. */
int zt_mp_pool_refresh(const uint8_t *ram,ZtMpActorLife *life);
/* Original frame-head periodic objective gate; scratch-only. */
int zt_mp_objective_periodic_scratch(uint8_t *,const ZtMpActorLife *);
/* 1 allocated, 0 full, -1 inconsistent/invalid; output unchanged on failure. */
int zt_mp_pool_allocate(uint8_t *ram,ZtMpActorLife *life,unsigned *slot,uint64_t *generation);
/* 1 removed, -1 invalid/stale. Only caller-authorized native removal. */
int zt_mp_pool_remove(uint8_t *ram,ZtMpActorLife *life,unsigned level,unsigned slot,uint64_t generation);
/* Native link opcodes 6 (ordinary), 7 (marked ordinary), 26 (fire), eight bytes including opcode.
 * ID zero means recipient's local player; nonzero searches native actor list
 * in order, skipping flag $20. This is a scoped receiver, not a wire protocol. */
enum { ZT_MP_HIT_ORDINARY=0, ZT_MP_HIT_FIRE=1, ZT_MP_HIT_MARKED=2 };
typedef struct { unsigned mode,id; uint16_t dx,dy,magnitude; } ZtMpHitPacket;
/* Original $16B02 sender flag priority, using already-computed hit words. */
int zt_mp_hit_from_sender(unsigned id,unsigned fire_flag,unsigned marked_flag,uint16_t dx,uint16_t dy,uint16_t magnitude,ZtMpHitPacket *out);
int zt_mp_hit_decode(const uint8_t *bytes,size_t len,ZtMpHitPacket *out);
int zt_mp_hit_encode(const ZtMpHitPacket *packet,uint8_t *bytes,size_t len);
typedef struct { unsigned level,slot; uint64_t generation; uint32_t callback; } ZtMpHitTarget;
/* 1 matching NPC, 0 no matching actor, -1 invalid. No callback execution. */
int zt_mp_hit_resolve(const ZtMpActorLife *,unsigned level,const ZtMpHitPacket *,ZtMpHitTarget *out);
int zt_mp_hit_target_current(const ZtMpActorLife *,const ZtMpHitPacket *,const ZtMpHitTarget *);
/* Deliver already-authorized ID-zero hit to an explicitly selected recipient.
 * Level supplied by caller must be the event's level, not a global camera level.
 * Friendly-fire policy, hit detection, deduplication and score attribution are
 * caller responsibilities; no network transport is implemented. */
/* Callback receives ZT_MP_HIT_* mode, not the binary injury fire flag. */
typedef int (*ZtMpNativeLinkHit)(void *,uint8_t *,const uint8_t *,size_t,unsigned mode,uint16_t,uint16_t,uint16_t);
int zt_mp_hit_player(uint8_t *recipient,struct zt_native_bank *,unsigned level,const ZtMpHitPacket *,const uint8_t *rom,size_t len,ZtMpNativeLinkHit,void *user);
/* Apply a verified record-local native hit callback to the current target.
 * Returns 1 dispatched (including original no-op), 0 unsupported callback,
 * -1 stale/invalid or inconsistent state. No damage/death scoring or external
 * effects. Both RAM and lifecycle record update together, single owner only.
 * Event must already be authorized by the actual weapon simulation. */
int zt_mp_hit_npc_local(uint8_t *ram,ZtMpActorLife *,const ZtMpHitPacket *,const ZtMpHitTarget *);
/* Atomic world-scoped extension of the local hit path. Effects are journaled
 * for later host playback; no device calls or link transport. Unsupported
 * parent pointers or external callbacks defer without changing any output. */
typedef struct { uint64_t spawned,alerted; unsigned sound; } ZtMpHitEffects;
int zt_mp_hit_npc_world(uint8_t *ram,ZtMpActorLife *,const ZtMpHitPacket *,const ZtMpHitTarget *,ZtMpHitEffects *);
/* Detached original list countdown/removal pass. The native player proxy
 * preamble is excluded. Only due no-op callbacks may currently commit;
 * any nontrivial due callback defers the complete pass. A per-level clock
 * rejects duplicate/out-of-order calls (ticks may skip when unoccupied). */
typedef struct { uint64_t last_tick; unsigned level,initialized; } ZtMpActorClock;
typedef struct { uint64_t due,removed; } ZtMpActorGateEffects;
int zt_mp_actor_gate_pass(uint8_t *ram,ZtMpActorLife *,ZtMpActorClock *,uint64_t tick,ZtMpActorGateEffects *);
/* R379: experimental participant projection. Array index is stable actor ID;
 * only enabled, living, same-map and same-floor participants are eligible.
 * No attack permission is implied by nearest-distance selection. */
typedef struct { unsigned active,alive,level,floor; uint16_t x,y; } ZtMpActorPeer;
int zt_mp_actor_nearest(const ZtMpActorPeer peers[ZT_MP_ACTORS],unsigned level,unsigned floor,uint16_t x,uint16_t y,unsigned *out);
int zt_mp_actor_link_target(const uint8_t *,const uint8_t *,size_t,const ZtMpActorPeer [ZT_MP_ACTORS],unsigned,unsigned,uint16_t,uint16_t,unsigned *);
/* $166A0: 1 clear, 0 obstructed, -1 invalid. Read-only map query.
 * Coordinates are unsigned 8.8; actor offsets must remain within map. */
int zt_mp_actor_sight(const uint8_t *ram,const uint8_t *rom,size_t len,unsigned floor,unsigned target_x,unsigned target_y,unsigned actor_x,unsigned actor_y);
/* R386: journal native action calls, not applied injuries or played audio.
 * Per-peer native words $E1A/$EB2 replace the camera player's attack modifiers.
 * Events are in original actor traversal order; source generation identifies
 * the actor even if the fallback removes it in the same tick. */
typedef struct { uint16_t modifier,status; } ZtMpActorAttackPeer;
enum { ZT_MP_ATTACK_MELEE=1, ZT_MP_ATTACK_RANGED=2, ZT_MP_ATTACK_WINDUP=3, ZT_MP_ATTACK_DEATH=4, ZT_MP_ATTACK_CORPSE_SOUND=5, ZT_MP_ATTACK_ALERT=6, ZT_MP_ATTACK_PICKUP=7, ZT_MP_ATTACK_NATIVE_HIT=8, ZT_MP_ATTACK_NATIVE_FIRE=9, ZT_MP_ATTACK_NATIVE_SOUND=10, ZT_MP_ATTACK_NATIVE_EFFECT=11 };
typedef struct {
    unsigned kind,slot,peer,floor,sound,hit;
    uint64_t generation;
    uint16_t x,y,dx,dy,magnitude;
    /* R387: nonzero only for an NPC-directed event, peer is then sentinel. */
    uint64_t target_generation;
    unsigned target_slot,target_sound; /* PICKUP: target_slot is item kind (0 = legacy kind 10), not an NPC slot. */ uint16_t target_x,target_y;
    unsigned objective_redraw,objective_complete,objective_remaining; unsigned player_pain; /* nested native callback sound, before sound */
    unsigned sound_preempt,sound_hold; /* native channel-15 reset and post-call hold */
} ZtMpActorAttackEvent;
typedef struct { ZtMpActorGateEffects gate; uint64_t debris,reactions,recovered,pursuit,windup,rescanned,fallback,obstructed; unsigned peer[ZT_MP_NATIVE_SLOTS]; uint64_t deaths,corpses,patrol,alerted; unsigned transition_timer_writes; uint16_t transition_timer; unsigned attack_count; ZtMpActorAttackEvent attack[ZT_MP_NATIVE_SLOTS]; } ZtMpActorBehaviorEffects;
/* Native list stage plus bounded $158CC moving/settling/fading effects and
 * $1A92A hit reactions including living recovery (stationary peer projection) and bounded pursuit/quiet attack preparation/periodic retargeting and scoped offline fallback. Unsupported branches defer atomically.
 * The reaction collision proxy is the nearest eligible participant; this
 * is a new multiplayer policy, not retail single-player target selection. */
int zt_mp_actor_behavior_pass(uint8_t *ram,ZtMpActorLife *,ZtMpActorClock *,uint64_t tick,const uint8_t *rom,size_t len,const ZtMpActorPeer peers[ZT_MP_ACTORS],ZtMpActorBehaviorEffects *);
/* Native velocity words (signed two's-complement), indexed by participant.
 * Legacy behavior_pass uses a stationary projection. No live RAM swapping. */
typedef struct { uint16_t dx,dy; } ZtMpActorPeerVelocity;
int zt_mp_hit_npc_world_live(uint8_t *,ZtMpActorLife *,const ZtMpHitPacket *,const ZtMpHitTarget *,ZtMpHitEffects *,const ZtMpActorPeer *,const ZtMpActorPeerVelocity *);
int zt_mp_actor_behavior_pass_motion(uint8_t *ram,ZtMpActorLife *,ZtMpActorClock *,uint64_t tick,const uint8_t *rom,size_t len,const ZtMpActorPeer peers[ZT_MP_ACTORS],const ZtMpActorPeerVelocity vel[ZT_MP_ACTORS],ZtMpActorBehaviorEffects *);
/* Opt-in detached action journal. Legacy APIs still defer action ticks.
 * Consumer must commit damage/audio in a later coordinated transaction;
 * this API alone is not a live scheduler. NPC-directed action ticks defer.
 * vel may be NULL for stationary projections. */
int zt_mp_actor_behavior_pass_attacks(uint8_t *ram,ZtMpActorLife *,ZtMpActorClock *,uint64_t tick,const uint8_t *rom,size_t len,const ZtMpActorPeer peers[ZT_MP_ACTORS],const ZtMpActorPeerVelocity vel[ZT_MP_ACTORS],const ZtMpActorAttackPeer attack[ZT_MP_ACTORS],ZtMpActorBehaviorEffects *);
/* Opt-in ordered combat pass: route each event on the enclosing transaction's
 * private participant state. NPC record-local callbacks execute immediately.
 * Route must not touch live devices or external state. Return 1 to accept (or refuse a pickup),
 * 2 to accept a pickup, 0 to defer, -1 for invalid; enclosing caller must discard its scratch on
 * any non-success. Ordinary legacy entry points retain their old scope. */
typedef int (*ZtMpActorRoute)(void *,const ZtMpActorAttackEvent *);
int zt_mp_actor_behavior_pass_combat(uint8_t *,ZtMpActorLife *,ZtMpActorClock *,uint64_t,const uint8_t *,size_t,const ZtMpActorPeer [ZT_MP_ACTORS],const ZtMpActorPeerVelocity [ZT_MP_ACTORS],const ZtMpActorAttackPeer [ZT_MP_ACTORS],ZtMpActorRoute,void *,ZtMpActorBehaviorEffects *);
int zt_mp_actor_behavior_pass_live(uint8_t *,ZtMpActorLife *,ZtMpActorClock *,uint64_t,const uint8_t *,size_t,const ZtMpActorPeer [ZT_MP_ACTORS],const ZtMpActorPeerVelocity [ZT_MP_ACTORS],const ZtMpActorAttackPeer [ZT_MP_ACTORS],ZtMpActorRoute,void *,ZtMpActorBehaviorEffects *);
/* R399 optional native effect bridge. Only the shared world spans commit. */
int zt_mp_native_effects_available(void);
int zt_mp_native_npc_hit(uint8_t *,ZtMpActorLife *,const ZtMpHitPacket *,const ZtMpHitTarget *,const uint8_t *,size_t,ZtMpHitEffects *);
int zt_mp_native_world_commit(uint8_t *,const uint8_t *,ZtMpActorLife *);
#endif
