#ifndef ZT_NATIVE_HIGHRES_LAYERS_R163_H
#define ZT_NATIVE_HIGHRES_LAYERS_R163_H
/* R163 host-only depth/occlusion layer for the experimental R162 renderer.
 * Never modifies Genesis RAM, VDP, the original raycaster, or game ticks.
 * Pixels are 0xAARRGGBB. Alpha=0 is transparent, alpha!=0 is opaque.
 * This implements the OCCLUSION mechanism needed for sprites; the original
 * actor's source-pixel decoder and perspective bounding boxes are NOT yet
 * connected. Do not enable the game option until those are verified. */
#include "native_highres_world_r162.h"
#include <stddef.h>
#include <stdint.h>

typedef struct {
    unsigned considered;
    unsigned drawn;
    unsigned hidden_by_depth;
    unsigned transparent;
    unsigned clipped;
} ZTR163SpriteStats;

/* Initializes a depth value for every pixel in the variable-resolution world.
 * Transparent wall texels/background have INFINITY depth. Opaque wall texels
 * take the original-scene-derived ray's perpendicular hit depth. Bounds and
 * buffer sizes are validated before any output writes. */
int zt_r163_depth_from_walls(const uint32_t *wall_rgba, size_t wall_pixels,
                              unsigned wall_stride, unsigned width, unsigned height,
                              const ZTR162WallColumn *columns, size_t column_count,
                              double *depth, size_t depth_pixels,
                              unsigned depth_stride);

/* Applies one already-projected actor/weapon sprite to the world using
 * per-pixel depth tests. Original actor decoding/perspective determination is
 * separate future work. Order-independent for different depths: nearer
 * opaque pixels overwrite farther pixels, and transparent texels never mask
 * anything behind them. dst_x/y can be negative (partially clipped sprite).
 * Equal-depth pixels are left unchanged (first wins). */
int zt_r163_sprite_composite(uint32_t *world, size_t world_pixels,
                              unsigned world_stride, unsigned width, unsigned height,
                              double *depth, size_t depth_pixels, unsigned depth_stride,
                              const uint32_t *sprite, size_t sprite_pixels,
                              unsigned sprite_stride, unsigned sprite_width,
                              unsigned sprite_height, int dst_x, int dst_y,
                              double sprite_depth, ZTR163SpriteStats *stats);
#endif
