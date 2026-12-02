#ifndef ZT_MP_NATIVE_OBSERVE_H
#define ZT_MP_NATIVE_OBSERVE_H
#include "zt_multiplayer.h"
struct ZTR158Game;
/* Read-only ownership projection from ONE completed native loop head.
 * These are observations, NOT a sufficient save/restore image. Native pointers,
 * stacks, IRQs, transient weapon state and inventory bank remain engine-owned. */
typedef struct {
    uint16_t x,y,heading,health,phase,variant,turn_velocity;
    uint16_t kind[5],amount[5],special[5];
    uint8_t selected[5],active_attribute;
} ZtMpNativePlayer;
typedef struct {
    unsigned level;
    uint8_t cell[1024],property[1024],shape[1024],passable[1024];
} ZtMpNativeWorld;
typedef struct {
    uint64_t tick,vblank;
    ZtMpNativePlayer player;
    ZtMpNativeWorld world;
} ZtMpNativeObservation;
/* Sole host owner, parked worker only. Failure leaves output untouched. */
int zt_mp_native_observe(const struct ZTR158Game *,ZtMpNativeObservation *);
/* Conservative walking pilot: cardinal routes, no diagonal partial walls,
 * door manipulation, targeting or teleporting. Outputs original pad bits. */
typedef struct { unsigned level,goal,waypoint,valid; } ZtMpNativePilot;
/* 1 = driving; 2 = reached goal cell center; 0 = no safe route/invalid. */
int zt_mp_native_walk(ZtMpNativePilot *,const ZtMpNativeObservation *,const uint8_t *rom,size_t len,unsigned goal,ZtMpCommand *);
#endif
