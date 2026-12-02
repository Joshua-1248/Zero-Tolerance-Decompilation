#ifndef ZT_NATIVE_RASTER_R65_H
#define ZT_NATIVE_RASTER_R65_H
#include <stddef.h>
#include <stdint.h>

/* Faithful manual C translation of the 44 MOVE.B (A5)+,(A0) / ADDQ.W #4,A0
 * pairs at retail ROM 0x004766..0x004815. Only this bounded scatter block,
 * not the whole first-person wall renderer or Genesis VDP scanout. */
enum { ZT_R65_SCATTER_BYTES=44, ZT_R65_SCATTER_STRIDE=4,
       ZT_R65_SCATTER_DEST_SPAN=173, ZT_R65_SCATTER_DEST_ADVANCE=176 };
/* Copies in increasing original 68000 order; source/destination may overlap.
 * Failure must not change memory. Returns number of input bytes consumed. */
int zt_r65_scatter_44(uint8_t *destination,size_t destination_bytes,
                      const uint8_t *source,size_t source_bytes);
#endif
