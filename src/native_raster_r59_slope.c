#include "native_raster_r59_slope.h"
#include <stdint.h>

static int32_t sx16(uint16_t x) {
    return x < 0x8000u ? (int32_t)x : (int32_t)x-65536;
}

int zt_r59_prepare_slope_native(const ZTR59SlopeInput *in,
                                ZTR59SlopeOutput *out) {
    ZTR59SlopeOutput r={0};
    int32_t divisor, numerator, quotient;
    uint32_t a5;
    if (!in || !out) return -1;
    divisor=sx16((uint16_t)in->d5);
    if (!divisor) return -2; /* 68000 DIVS.W would raise exception. */

    /* $D674 MOVE.W -> EXT.L -> LSL.L #8; $D67C identical for D2.
     * The signed 16-bit endpoint difference times 256 always fits int32.
     * This avoids signed left-shift undefined behavior in native C. */
    r.d2=(uint32_t)(sx16(in->top_start)*256);
    numerator=(sx16(in->top_end)-sx16(in->top_start))*256;
    quotient=numerator/divisor; /* 68000 signed divide rounds toward zero. */
    if (quotient < -32768 || quotient > 32767) {
        /* DIVS overflow does not replace the dividend. EXT.L that follows
         * sign-extends its lower 16 bits, irrespective of V. */
        r.division_overflow=1;
        r.d1=(uint32_t)sx16((uint16_t)(uint32_t)numerator);
    } else {
        r.d1=(uint32_t)quotient;
    }

    /* $D68A SUBA.W #160,A5; CMPA.L #$FF6226,A5; if not equal,
     * $D696 ADDA.W #160,A5. Address math wraps modulo 32 bits. */
    a5=in->a5-160u;
    if (a5 != UINT32_C(0x00FF6226)) a5+=160u;
    r.a5=a5;
    *out=r;
    return 0;
}
