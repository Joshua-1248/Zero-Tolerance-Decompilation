#ifndef ZT_NATIVE_RASTER_R59_SPAN_H
#define ZT_NATIVE_RASTER_R59_SPAN_H
#include <stdint.h>

/* Original retail M68000 $D69A..$D6C7, up to (but NOT through) the
 * drawing-callback save/dispatch at $D6C8.  The original MOVEM pushes D0/D5
 * on the 68000 stack; this function computes only drawing-math/register
 * effects, not RAM, stack or hardware effects.
 *
 * The word at (A4)+ is supplied by the caller.  The original uses an
 * *unsigned* comparison to reject depths, even though the later projection
 * arithmetic is signed.  There is no synthesized drawing callback.
 */
typedef struct {
    uint32_t d2, d3, d4, a4;
    uint16_t depth_word; /* original unsigned word read from (A4)+ */
    uint16_t vertical_factor; /* original word at $FF0E1A */
} ZTR59TopSpanInput;

typedef struct {
    uint32_t d0, d3, d4, a4;
    uint16_t top_height;  /* 1..80 iff next_pc == $D6C8 */
    uint16_t table_offset; /* (80-top_height)*4 iff drawing */
    uint32_t next_pc; /* $D71C depth-cull, $D6E4 top-skip, $D6C8 draw */
} ZTR59TopSpanOutput;

/* 0 success, -1 invalid pointers; no mutation of output on error.
 * No claim of complete renderer or full original frame scheduling. */
int zt_r59_plan_top_span_native(const ZTR59TopSpanInput *in,
                                 ZTR59TopSpanOutput *out);
#endif
