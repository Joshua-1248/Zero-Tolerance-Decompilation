#ifndef ZT_NATIVE_PLANES_R155_H
#define ZT_NATIVE_PLANES_R155_H
#include <stddef.h>
#include <stdint.h>

/* Native plane compositor for the still-provisional R154 scene.
 * Source-backed details: the retail raster is 128x80, and the original
 * M68000 $D122/$D170/$D632 paths select the 80-byte ROM strip at $D074
 * for untextured fallback spans. This strip contains packed nibble indices.
 * R155's blue ceiling/brown floor distance bands are a DEVELOPING
 * approximation motivated by original gameplay captures, NOT a proven
 * translation of the missing Genesis VDP/floor raster pipeline.
 * No cartridge textures, additional art, or free-form RGB colors are used.
 */
#define ZT_R155_RASTER_WIDTH 128u
#define ZT_R155_RASTER_HEIGHT 80u
#define ZT_R155_FALLBACK_ROM 0xD074u
#define ZT_R155_FALLBACK_BYTES 80u

/* Read an original fallback pixel index, using two-pixel packed nibbles.
 * Does not modify *out on invalid input. */
int zt_r155_original_fallback(const uint8_t *rom,size_t rom_len,
                              unsigned row,unsigned pixel_pair_half,
                              uint8_t *out);

/* Read one original-grid underlay index. The shading algorithm remains the
 * explicitly provisional R155 approximation; this accessor lets the R157
 * indexed raster preserve those exact 128x80 color indices before RGB. */
int zt_r155_plane_index(const uint8_t *rom,size_t rom_len,
                         unsigned x,unsigned y,uint8_t *index);

/* Fill the underlay only; walls and transparent wall texels are composed
 * over this surface by native_scene_dev.c. Plane colors are restricted to
 * the supplied 16 entries (currently the R154 provisional RGB palette).
 * The dither cell is fixed in original 128x80 raster coordinates so pixel
 * patterns are resolution-independent for integer scaling and deterministic.
 */
int zt_r155_render_planes(const uint8_t *rom,size_t rom_len,
                           const uint32_t palette[16],uint32_t *pixels,
                           size_t capacity,unsigned width,unsigned height);
#endif
