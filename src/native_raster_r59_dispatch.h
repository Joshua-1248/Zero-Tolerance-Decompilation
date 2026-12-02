#ifndef ZT_NATIVE_RASTER_R59_DISPATCH_H
#define ZT_NATIVE_RASTER_R59_DISPATCH_H
#include <stdint.h>

/* Source: original retail Motorola 68000 $D6C8..$D71B and the independently
 * recovered 81-entry ROM vertical-copy dispatch table at $4622. Addresses
 * returned here are historical/original PC labels, NOT native callable code.
 * These functions NEVER execute a 68000 callback or touch cartridge/VDP RAM.
 * The caller supplies original register state at the specified entry point.
 */
typedef struct {
    uint32_t d4, a0, a5, a3, sp;
} ZTR59UpperDispatchInput;

typedef struct {
    uint32_t d0, d3, d4, a0, a5, a3, sp;
} ZTR59LowerDispatchInput;

typedef struct {
    uint32_t d4, a0, a5, a3, sp;
    uint32_t table_entry_address; /* $4622 + 4 * (80-height), if drawn */
    uint32_t next_pc;             /* upper $D6DE; lower $D716 or $D71C */
    uint16_t copied_rows;         /* 1..80 only when a callback is needed */
    uint16_t skipped_rows;        /* 80-copied_rows */
} ZTR59RasterDispatchOutput;

/* $D6C8..$D6DD: entry requires the previous $D6BE..$D6C7 check to have
 * established 1 <= D4.W <= 80. Models MOVEM A0/A5 stack save, table index,
 * original A3 target and D4 register effects; stops BEFORE JSR $D6DE.
 * Never guesses a drawing callback's other register effects. */
int zt_r59_prepare_upper_dispatch_native(const ZTR59UpperDispatchInput *in,
                                          ZTR59RasterDispatchOutput *out);

/* $D6E4..$D71B: caller supplies D0/D3 as they actually are at $D6E4,
 * including any legitimate earlier upper-callback effects. On a drawn lower
 * span, stops BEFORE JSR $D716. Otherwise reaches $D71C without a call.
 * Original MOVEM A0/A5 stack save and destination/source offsets are modeled.
 * Caller must NOT assume unknown callback effects on D0/D3/A3. */
int zt_r59_prepare_lower_dispatch_native(const ZTR59LowerDispatchInput *in,
                                          ZTR59RasterDispatchOutput *out);
#endif
