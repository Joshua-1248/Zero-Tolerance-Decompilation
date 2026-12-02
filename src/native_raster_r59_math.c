#include "native_raster_r59_math.h"

static int32_t signed_word(uint16_t bits) {
    return bits < 0x8000u ? (int32_t)bits : (int32_t)bits - 65536;
}
static uint32_t set_word(uint32_t reg,uint16_t low) {
    return (reg & 0xFFFF0000u) | low;
}
int zt_r59_prepare_column_native(const ZTR59ColumnInput *in,
                                 ZTR59ColumnOutput *out) {
    ZTR59ColumnOutput r={0};
    uint16_t left,mask,column_count;
    uint32_t d1;
    if(!in || !out)return -1;
    left=in->left;
    /* Original D61E MOVE.W FF119A,D6; D63C MOVE.W #80,D6 when nonzero. */
    r.d6=set_word(in->d6,in->mode ? 80u : 0u);
    /* Original LEA FF3926,A0 and LEA FF6126,A4 + two ADDA.W D0. */
    r.a0=0x00FF3926u;
    r.a4=0x00FF6126u + (uint32_t)(signed_word(left)*2);
    /* A5: direct ROM literal D074, or RAM FF6226 / FF6276. */
    r.a5=0x0000D074u;
    if(in->mode) {
        r.a5=0x00FF6226u;
        if(!(left&1u))r.a5+=80u;
    }
    mask=(uint16_t)(left & 3u);
    r.a0+=(uint32_t)mask;
    /* MOVE.W -> ANDI.W -> NEG.W -> ADDQ.W #3 alters D0 low word only. */
    r.d0=set_word(in->d0,(uint16_t)(3u-mask));
    /* ANDI.W #FFFC; EXT.L; LSL.L #4; ADDA.L; LSL.L #2; ADDA.L. */
    d1=(uint32_t)signed_word((uint16_t)(left & 0xFFFCu));
    d1 <<= 4;
    r.a0+=d1;
    d1 <<= 2;
    r.a0+=d1;
    r.d1=d1;
    /* MOVE.W FF0E68,D5; SUB.W FF0E64,D5; ADDQ.W #1,D5. */
    column_count=(uint16_t)((uint16_t)(in->right-left)+1u);
    r.d5=set_word(in->d5,column_count);
    /* Caller enters only after the prefix has enforced nonnegative, 0..127
     * clipping values, so ADDQ cannot overflow and BLE tests signed width. */
    r.short_column=(uint8_t)(signed_word(column_count)<=0);
    *out=r;
    return 0;
}
