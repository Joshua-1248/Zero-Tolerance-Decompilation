#ifndef ZT_NATIVE_TILE_DECODE_R149_H
#define ZT_NATIVE_TILE_DECODE_R149_H
#include <stdint.h>
#include <stddef.h>
/* Original 68000 $00A9CE..$00AA0B, per-level 1,024-byte remap.
 * Runs as the $001154 pre-stage callback on earlier authored levels.
 * Native ROM/RAM operation only. Atomic on input validation. */
int zt_native_tile_decode_a9ce(uint8_t ram[65536],
                               const uint8_t *rom,size_t rom_len,
                               uint16_t prior_level);
#endif
