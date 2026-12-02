#ifndef ZT_TILE_EVENTS_R13_H
#define ZT_TILE_EVENTS_R13_H
#include "player_collision_r11.h"
#include <stddef.h>
#include <stdint.h>

/* Source: R13 retail 68000 dispatcher 00A1D2..00A209, event table
 * 00A20A..00A309 (ROM data), jump table 00A30A..00A339 (ROM data),
 * and handlers 00A3DE..00A4C5. Models native game state rather than
 * emulating a CPU; unresolved original event handlers remain explicit. */
extern const uint8_t zt_tile_event_codes_r13[256];
extern const uint32_t zt_tile_event_handlers_r13[12];

typedef struct {
    int32_t x, y;                    /* FF0DEC, FF0DEE: 8.8 signed WORDs */
    int32_t vertical_motion;         /* FF0E1A */
    int32_t scripted_motion;         /* FF0E1C */
    int32_t motion_acceleration;     /* FF0E20 */
    int32_t forward_current;         /* FF0E82 */
    int32_t lateral_current;         /* FF0E86 */
    int32_t residual_x, residual_y;  /* FF0DF0, FF0DF2 */
    int32_t boundary_gate;           /* FF116E: exact role still unknown */
} ZTTileEventStateR13;

typedef struct {
    int32_t cell_index;       /* 32-column flat grid offset */
    uint8_t tile_id;          /* map/grid value */
    uint8_t property;         /* FF7BC6 lookup indexed by tile_id */
    uint8_t event_id;         /* ROM A20A table indexed by property: 0..12 */
    uint32_t handler_pc;      /* original ROM A30A table pointer; 0 if none */
} ZTTileEventSelectionR13;

enum {
    ZT_TILE_INVALID = -1,
    ZT_TILE_NONE = 0,
    ZT_TILE_APPLIED = 1,
    ZT_TILE_NEEDS_UNTRANSLATED_HANDLER = 2
};

/* Selects tile event; uses original byte lookup and signed WORD grid-index
 * math. Returns -1 for invalid host array bounds, 0 if selection made.
 * ROM itself doesn't perform host-array safety checks. */
int zt_tile_event_select_r13(const ZTMapCollisionR11 *map, int32_t x,
                             int32_t y, ZTTileEventSelectionR13 *selected);

/* Only 1,3,5,6,7,8 are translated: low-level state reset, conditional
 * clamp, and tile-border snap. 2,4,9..12 are intentionally NOT guessed. */
int zt_tile_event_apply_r13(ZTTileEventStateR13 *state,
                            const ZTTileEventSelectionR13 *selected);

int zt_tile_event_dispatch_r13(ZTTileEventStateR13 *state,
                               const ZTMapCollisionR11 *map,
                               ZTTileEventSelectionR13 *selected);
#endif
