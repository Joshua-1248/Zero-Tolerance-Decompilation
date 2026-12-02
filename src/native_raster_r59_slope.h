#ifndef ZT_NATIVE_RASTER_R59_SLOPE_H
#define ZT_NATIVE_RASTER_R59_SLOPE_H
#include <stdint.h>

/* Manual C reconstruction of original retail M68000 $00D674..$00D699.
 * Caller has completed R59 clipping, VDP synchronization and column math,
 * and D5.W is the nonzero signed column count. This does not draw pixels.
 * The original post-DIVS EXT.L discards the remainder and the upper word.
 */
typedef struct {
    uint16_t top_start; /* Original $FF0E66, previously stored A2[12] */
    uint16_t top_end;   /* Original $FF0E6A, previously stored A3[12] */
    uint32_t d5;       /* Original D5 register, low word is DIVS divisor */
    uint32_t a5;       /* Original source address after column preparation */
} ZTR59SlopeInput;

typedef struct {
    uint32_t d1; /* Signed 16-bit quotient, extended to 32 bits. */
    uint32_t d2; /* Sign-extended top_start shifted left eight. */
    uint32_t a5; /* Original special-case SUBA/ADDA pointer correction. */
    uint8_t division_overflow; /* Original 68000 leaves dividend untouched on overflow. */
} ZTR59SlopeOutput;

/* Returns 0 on success, -1 for null args, -2 for divisor zero (original
 * DIVS exception). On error, *out remains unchanged. Overflow is NOT an
 * error: the original EXT.L still executes after 68000 DIVS sets V. */
int zt_r59_prepare_slope_native(const ZTR59SlopeInput *in,
                                ZTR59SlopeOutput *out);
#endif
