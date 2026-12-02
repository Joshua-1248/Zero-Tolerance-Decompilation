#ifndef ZT_MP_TILE_EVENTS_H
#define ZT_MP_TILE_EVENTS_H
#include "zt_mp_motion.h"
#include "../../original_c/tile_events_r14.h"
/* Experimental scoped tile-event state, not a complete level context.
 * One owner per level. Captured queue records remain owned by the level;
 * consuming them is an explicit host operation, never an implicit reset. */
typedef struct {
    ZtMpMotionWorld geometry;
    uint32_t grid_bus_address;
    uint8_t replacement[2],fallback;
    uint16_t map_changed;
    size_t record_count;
    ZTMapMutationRecordR14 records[ZT_EVENT_RECORD_CAPACITY_R14];
} ZtMpTileWorld;
typedef struct {
    ZtMpMotionActor actor;
    int32_t boundary_gate;
} ZtMpTileActor;
typedef struct {
    ZTTileEventSelectionR13 selection;
    unsigned changed, sound;
    uint32_t address;
    uint8_t before, after;
} ZtMpTileResult;
int zt_mp_tile_world(const uint8_t *ram,const uint8_t *rom,size_t len,ZtMpTileWorld *out);
int zt_mp_tile_actor(const uint8_t *ram,ZtMpTileActor *out);
/* Apply only the original post-motion tile dispatcher. On INVALID, neither
 * actor, world nor result is changed. External effects are returned to host;
 * no rendering, audio, link transport or whole-game tick is performed. */
int zt_mp_tile_event(ZtMpTileWorld *,ZtMpTileActor *,unsigned participant,ZtMpTileResult *);
/* Copy and remove a prefix of the original bounded mutation queue, only after
 * caller has capacity. Does not clear geometry or its dirty flag. */
int zt_mp_tile_take(ZtMpTileWorld *,ZTMapMutationRecordR14 *out,size_t n);
#endif
