#ifndef ZT_NATIVE_RASTER_STAGE_R157_H
#define ZT_NATIVE_RASTER_STAGE_R157_H
#include <stddef.h>
#include <stdint.h>
/* The original $FF3926 raster is 128x80 single-byte samples in a four-way
 * column interleave, as reconstructed in RE R59. The R157 *development*
 * scene now uses the same layout in a separate, presentation-only buffer.
 * This is not a claim that its currently provisional walls and planes are
 * rasterized by the original $C9A8..$D73E routine. */
#define ZT_R157_WIDTH 128u
#define ZT_R157_HEIGHT 80u
#define ZT_R157_BYTES (ZT_R157_WIDTH * ZT_R157_HEIGHT)

/* x,y in the recovered native raster dimensions. This is a total mapping
 * from coordinates to the original column-interleaved sample address. */
size_t zt_r157_raster_offset(unsigned x,unsigned y);
/* Invalid coordinates/data do not alter the stage or output sample. */
int zt_r157_stage_set(uint8_t *stage,size_t length,
                      unsigned x,unsigned y,uint8_t index);
int zt_r157_stage_get(const uint8_t *stage,size_t length,
                      unsigned x,unsigned y,uint8_t *index);
/* Present the 128x80 native indexed image to any host dimensions using
 * nearest-neighbor sample scaling. Never alters source indices or palette;
 * permits alpha bits in the supplied 32-bit RGB colors. */
int zt_r157_stage_present(const uint8_t *stage,size_t length,
                          const uint32_t palette[16],
                          uint32_t *rgb,size_t capacity,
                          unsigned width,unsigned height);
#endif
