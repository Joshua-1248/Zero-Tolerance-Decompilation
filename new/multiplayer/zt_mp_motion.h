#ifndef ZT_MP_MOTION_H
#define ZT_MP_MOTION_H
#include "zt_mp_native_observe.h"
#include "../../original_c/player_update_r12.h"
/* Partial same-level simulation: one shared read-only geometry and independent
 * actor movement state. No player-player collisions, tile events or combat. */
typedef struct { unsigned level; uint8_t grid[1024],property[256],shape[256]; ZTDirectionR10 directions[512]; } ZtMpMotionWorld;
typedef struct { unsigned level; ZTPlayerUpdateStateR11 motion; } ZtMpMotionActor;
int zt_mp_motion_world(const uint8_t *ram,const uint8_t *rom,size_t len,ZtMpMotionWorld *out);
int zt_mp_motion_actor(const uint8_t *ram,ZtMpMotionActor *out);
/* One original movement update, not one VBlank. Only movement pad bits
 * U/D/L/R/A are allowed. Invalid updates leave actor unchanged. */
int zt_mp_motion_command(const ZtMpMotionWorld *,ZtMpMotionActor *,const ZtMpCommand *);
int zt_mp_motion_step(const ZtMpMotionWorld *,ZtMpMotionActor *,uint8_t pad);
#endif
