#ifndef ZT_TILE_EVENTS_R14_H
#define ZT_TILE_EVENTS_R14_H
#include "tile_events_r13.h"

/* Semantic native C for retail event IDs 2,4,9..12. The original assembly
 * is separately preserved in the R14 assembly listings. External world effects
 * have explicit hooks, not fake implementations of the original hardware. */
#define ZT_EVENT_RECORD_CAPACITY_R14 16u
#define ZT_EVENT_RECORD_WORD_BYTES_R14 14u
#define ZT_EVENT_QUEUE_START_R14 0x00FF0EC6u
#define ZT_EVENT_QUEUE_END_R14   0x00FF0FA6u

typedef struct {
    uint32_t cell_bus_address; /* original (A0) map-cell address */
    uint16_t event_type;       /* originally 0x0020 */
    uint16_t previous_tile;    /* zero-extended byte before replacement */
    uint16_t x_tile_origin, y_tile_origin; /* 8.8, low byte cleared */
    uint8_t zero, player_slot;
} ZTMapMutationRecordR14;

typedef void (*ZTR14Changed)(void *, uint32_t, uint8_t, uint8_t);
typedef void (*ZTR14Sound)(void *, uint16_t);
typedef void (*ZTR14Transmit)(void *, const uint8_t *, size_t);

typedef struct {
    /* map is the same map used by R13 selection; grid is mutable here. */
    const ZTMapCollisionR11 *map;
    uint8_t *mutable_grid;
    uint32_t grid_bus_address; /* original 24-bit Genesis work RAM address */
    uint8_t *fallback_tile;    /* FFCCD6 for cells outside FF7CD6..FFBCD5 */
    uint8_t event11_replacement; /* RAM FF62F3 */
    uint8_t event12_replacement; /* RAM FF62F4 */
    uint8_t player_slot;         /* RAM FF1029 */
    uint16_t link_enabled;       /* RAM FF2912 */
    uint16_t map_changed;        /* RAM FF0EB8, set to 1 on mutation */
    ZTMapMutationRecordR14 records[ZT_EVENT_RECORD_CAPACITY_R14];
    size_t record_count;         /* pointer FF0EC2 = FF0EC6 + 14*count */
    ZTR14Changed on_change;     /* original JSR 01C9A0: redraw/update */
    ZTR14Sound on_sound;         /* original JSR 00D760: code 0x67 */
    ZTR14Transmit on_transmit;   /* original JSR 01C03A: 9-byte payload */
    void *hook_context;
    unsigned missing_external_hooks; /* signal deferred calls to host */
} ZTTileEventWorldR14;

/* Original D7C0 approximate WORD distance, with 68000 wrap/ASR semantics.
 * Used by both center-seeking events at A33A/A38C. */
int32_t zt_approx_distance_r14(int32_t dx, int32_t dy);

/* Select the event's original entry and apply its native C semantics.
 * Event 0 returns NONE; valid IDs 1..12 return APPLIED or NONE for a
 * full mutation queue; INVALID means no state is modified. External
 * call bodies are still outside this decompilation and use callbacks. */
int zt_tile_event_apply_r14(ZTTileEventStateR13 *state,
                            const ZTTileEventSelectionR13 *selected,
                            ZTTileEventWorldR14 *world);
int zt_tile_event_dispatch_r14(ZTTileEventStateR13 *state,
                               ZTTileEventWorldR14 *world,
                               ZTTileEventSelectionR13 *selected);
#endif
