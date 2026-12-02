#ifndef ZT_NATIVE_RASTER_PRESENT_H
#define ZT_NATIVE_RASTER_PRESENT_H
#include <stddef.h>
#include <stdint.h>
#include "native_raster_r59_scan.h"

#define ZT_R59_DEBUG_WIDTH 128u
#define ZT_R59_DEBUG_HEIGHT 80u
#define ZT_R59_DEBUG_PIXELS (ZT_R59_DEBUG_WIDTH * ZT_R59_DEBUG_HEIGHT)

/* Read the actual recovered interleaved framebuffer (RAM $FF3926 onward)
 * into row-major 8-bit samples for inspection. This is NOT the game's VDP
 * palette, HUD, final composite, or evidence that a 3D frame was produced.
 * Returns -1 on insufficient lengths or null pointers, leaving output intact.
 */
int zt_r59_unpack_debug(const uint8_t *ram, size_t ram_length,
                        uint8_t *indices, size_t indices_length);
#endif
