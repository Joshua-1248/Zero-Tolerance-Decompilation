#ifndef ZT_PLAYER_COLLISION_R11_H
#define ZT_PLAYER_COLLISION_R11_H
#include <stddef.h>
#include <stdint.h>

/* Native C decompilation of retail 0x00DD10..0x00DE3D and helper
 * 0x00E1B2..0x00E23D. Numbers represent signed 16-bit Genesis WORDs
 * held as int32_t to avoid implementation-defined signed conversions. */
typedef struct {
    int32_t x;                   /* FF0DEC: position X (8.8 fixed point) */
    int32_t y;                   /* FF0DEE: position Y (8.8 fixed point) */
    int32_t residual_x;          /* FF0DF0: residual X movement */
    int32_t residual_y;          /* FF0DF2: residual Y movement */
    int32_t forward_current;     /* FF0E82 */
    int32_t lateral_current;     /* FF0E86 */
    int32_t direction_x;         /* FF0E00 */
    int32_t direction_y;         /* FF0E02 */
} ZTPlayerDisplacementR11;

typedef struct {
    const uint8_t *grid;         /* A1 -> 32x32 grid, 1024 bytes */
    size_t grid_length;          /* restrict native accesses to known region */
    const uint8_t *property;     /* A5 -> 256-byte tile-code -> property map */
    const uint8_t *shape;        /* ROM E23E -> 256-byte property -> collision type */
} ZTMapCollisionR11;

typedef enum {
    ZT_R11_SKIPPED = 0,          /* branches to 0x00E1AE */
    ZT_R11_CONTINUE = 1,         /* proceeds at 0x00DE3E */
    ZT_R11_INVALID = -1
} ZTMoveOutcomeR11;

/* Callback returns 0 for a valid probe and writes the ROM collision type
 * (0 = passable, 1 = solid, 2..5 = diagonal partial wall). It must NOT
 * return a boolean blocked flag because the caller differentiates type 1. */
typedef int (*ZTCollisionProbeR11)(void *ctx, int32_t x, int32_t y, uint8_t *shape);

/* E238: one property-to-shape lookup; E216: four parallel lookups. */
uint8_t zt_collision_shape_r11(const uint8_t shape_table[256], uint8_t property_code);
void zt_collision_four_shapes_r11(const uint8_t shape_table[256],
                                  const uint8_t properties[4],
                                  uint8_t shapes[4]);

/* Semantics of E1B2/E216/E238 (E23E table itself is ROM DATA). Input
 * coordinates are signed 16-bit 8.8 fixed-point values. Out-of-range
 * map indexing returns -1 instead of reading unrelated host memory. */
int zt_map_probe_r11(void *context, int32_t x, int32_t y, uint8_t *shape);

/* Semantics of 0xDD10..0xDE3D. Handles velocity decay, intended tile
 * movement, diagonal response, and X/Y wall-slide fallback. Does not
 * implement subsequent 0xDE3E..0xE1B1 world-material side effects. */
ZTMoveOutcomeR11 zt_player_displacement_r11(ZTPlayerDisplacementR11 *s,
                                            ZTCollisionProbeR11 probe,
                                            void *probe_context);

#endif
