#ifndef ZT_NATIVE_RASTER_R59_COPY_H
#define ZT_NATIVE_RASTER_R59_COPY_H
#include <stddef.h>
#include <stdint.h>

/* Original $4766..$48A6 vertical byte-raster body: the source-backed 81-entry
 * dispatch at $4622 picks which of 80 unrolled MOVE.B (A5)+,(A0) / ADDQ #4,A0
 * pairs to begin at. Each selected pair copies exactly one row. This native
 * equivalent operates ONLY on caller-provided byte buffers, never ROM/VDP.
 * It preserves forward, per-byte copy ordering even if source and target alias.
 * Return 0 on success, -1 for null/short buffers, -2 for rows >80; invalid
 * requests leave buffers completely unchanged. A 0-row call models the $48A6
 * RTS alone and is always a no-op, including when buffers are null. */
int zt_r59_vertical_copy_native(uint8_t *dest, size_t dest_len,
                                 const uint8_t *source, size_t source_len,
                                 unsigned rows);
#endif
