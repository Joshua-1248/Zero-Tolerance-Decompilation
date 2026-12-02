#include "native_raster_r59_span.h"
#include <stdint.h>

static int32_t signed_word(uint16_t w) {
    return w<0x8000u ? (int32_t)w : (int32_t)w-65536;
}
static int64_t signed_long(uint32_t d) {
    return (d & UINT32_C(0x80000000)) ? (int64_t)d-INT64_C(4294967296) : (int64_t)d;
}
/* Arithmetic right shift by a constant as floor(signed / 2**n): portable C,
 * including negative values and the original 68000's signed behavior. */
static int32_t asr_pow2(int64_t x, int64_t divisor) {
    if (x<0) return (int32_t)(-((-x+divisor-1)/divisor));
    return (int32_t)(x/divisor);
}
static uint32_t set_word(uint32_t original,uint16_t low) {
    return (original&UINT32_C(0xffff0000)) | (uint32_t)low;
}

int zt_r59_plan_top_span_native(const ZTR59TopSpanInput *in,
                                ZTR59TopSpanOutput *out) {
    ZTR59TopSpanOutput r={0};
    int32_t top, d3;
    uint16_t half_word;
    if(!in||!out)return -1;
    /* $D69E MOVEL D2,D0 / $D6A0 ASRL #8,D0. */
    r.d0=(uint32_t)asr_pow2(signed_long(in->d2),256);
    r.a4=in->a4+2u; /* $D6A2 CMP.W (A4)+,D0 always advances A4. */
    r.d3=in->d3;
    r.d4=in->d4;
    if((uint16_t)r.d0<in->depth_word) {
        r.next_pc=UINT32_C(0xD71C); /* $D6A4 BCS.W */
        *out=r;
        return 0;
    }
    /* $D6A8 MOVE.W D0,D3; $D6AA MULS.W ($FF0E1A),D3;
     * $D6AE ASR.L #6,D3 (32-bit result, including negative rounding). */
    d3=asr_pow2((int64_t)signed_word((uint16_t)r.d0)*
                 signed_word(in->vertical_factor),64);
    r.d3=(uint32_t)d3;
    /* $D6B0..$D6B8: MOVE.W #80,D4; SUB.W D0,D4;
     * ASR.W #1,D4; ADD.W D3,D4.  Every word operation wraps to 16 bits. */
    half_word=(uint16_t)(80u-(uint16_t)r.d0);
    top=asr_pow2(signed_word(half_word),2);
    top=signed_word((uint16_t)((uint16_t)top+(uint16_t)r.d3));
    r.d4=set_word(in->d4,(uint16_t)top);
    if(top<=0) {
        r.next_pc=UINT32_C(0xD6E4); /* BEQ/BMI */
    } else {
        if(top>80) top=80; /* $D6BE..$D6C4, unsigned compare */
        r.d4=set_word(in->d4,(uint16_t)top);
        r.top_height=(uint16_t)top;
        r.table_offset=(uint16_t)(4u*(80u-r.top_height));
        r.next_pc=UINT32_C(0xD6C8); /* next: save A0/A5 and dispatch */
    }
    *out=r;
    return 0;
}
