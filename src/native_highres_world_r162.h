#ifndef ZT_NATIVE_HIGHRES_WORLD_R162_H
#define ZT_NATIVE_HIGHRES_WORLD_R162_H
/* R162 experimental host-only world geometry renderer.
 *
 * This renderer casts an independent ray at every output column through the
 * live game's loaded 32x32 grid. Unlike scaling the 128x80 Genesis raster,
 * it computes independent hit coordinates and texels at the requested size.
 * This is a VALIDATION renderer, not yet approved for the live enhancement:
 * original actor/weapon sprite compositing, wall shading, and face ordering
 * are still being compared to the $B9A6 native renderer. Never modify RAM.
 *
 * RGB pixels with zero alpha signify background (original sky/floor/VDP is
 * supposed to show through); alpha FF signifies a drawn wall pixel.
 */
#include <stddef.h>
#include <stdint.h>

typedef struct {
    const uint8_t *ram;
    size_t ram_len;
    const uint8_t *rom;
    size_t rom_len;
    const uint8_t *cram;
    size_t cram_len;
    uint16_t x, y;            /* original $FF0DEC/$FF0DEE positions */
    int16_t dir_x, dir_y;     /* original $FF0E00/$FF0E02 camera basis */
    int16_t vertical;         /* original $FF0E1A pitch/shake term */
} ZTR162WorldScene;

typedef struct {
    unsigned rays;
    unsigned wall_hits;
    unsigned diagonal_hits;
    unsigned transparent_texels;
    unsigned drawn_pixels;
} ZTR162WorldStats;

/* Host-only, original-scene-derived geometry information for an independent
 * ray at every output column.  A hit can be outside the vertical viewport;
 * [first, last) is the visible, clipped wall span (possibly empty).
 * Distance is along the forward camera axis in map-cell units, suitable for
 * a sprite-depth test once the original actor projection is reconstructed.
 * Transparency is per pixel: a hit is not itself proof of occlusion.
 * This metadata does not claim that R162's DDA has original-renderer parity.
 */
typedef struct {
    double distance;
    double u;
    double top, bottom;
    unsigned first, last;
    uint8_t tile, face, shape, hit;
} ZTR162WallColumn;

/* Extended independent-ray output with one hit/depth/clip record per column.
 * When columns is non-NULL, column_count must be >= width. On validation
 * failure neither the color buffer nor columns is modified.  The original
 * zt_r162_world_render API is preserved for R162 callers. */
int zt_r162_world_render_columns(const ZTR162WorldScene *scene,
                                 uint32_t *out, size_t out_pixels,
                                 unsigned stride, unsigned width, unsigned height,
                                 ZTR162WallColumn *columns, size_t column_count,
                                 ZTR162WorldStats *stats);

/* width/height: world viewport pixels, not the complete 320x224 Genesis HUD.
 * Stride is measured in uint32_t pixels. Output must be large enough for
 * stride * height and within 16..4096 in each dimension. On invalid input,
 * no output is written. On success, each pixel is always initialized.
 */
int zt_r162_world_render(const ZTR162WorldScene *scene,
                         uint32_t *out, size_t out_pixels,
                         unsigned stride, unsigned width, unsigned height,
                         ZTR162WorldStats *stats);
#endif
