#include "native_raster_r59_dispatch.h"
#include <stdint.h>

static int32_t signed_word(uint16_t w) {
    return w < 0x8000u ? (int32_t)w : (int32_t)w - 65536;
}
static uint32_t set_word(uint32_t d, uint16_t w) {
    return (d & UINT32_C(0xffff0000)) | (uint32_t)w;
}
/* Original 68000 ASR.W #1, including negative-odd rounding toward -infinity. */
static int32_t half_signed_word(uint16_t w) {
    int32_t x = signed_word(w);
    return x < 0 ? -(((-x) + 1) / 2) : x / 2;
}
static void table_slot(ZTR59RasterDispatchOutput *r, uint16_t rows) {
    uint16_t skip = (uint16_t)(80u - rows);
    uint16_t offset = (uint16_t)(skip * 4u);
    r->copied_rows = rows;
    r->skipped_rows = skip;
    r->table_entry_address = UINT32_C(0x4622) + (uint32_t)offset;
    /* R91 r84_raster_vertical_table.csv validates ALL 81 entries:
     * entry 0..80 maps to 0x4766+4*entry, ending with RTS $48A6.
     * Store this original instruction address as an IDENTIFIER only. */
    r->a3 = UINT32_C(0x4766) + (uint32_t)offset;
    r->d4 = set_word(r->d4, offset);
}
int zt_r59_prepare_upper_dispatch_native(const ZTR59UpperDispatchInput *in,
                                          ZTR59RasterDispatchOutput *out) {
    ZTR59RasterDispatchOutput r = {0};
    uint16_t h;
    if (!in || !out) return -1;
    h = (uint16_t)in->d4;
    if (h == 0u || h > 80u) return -2;
    r.d4 = in->d4;
    r.a0 = in->a0;
    r.a5 = in->a5;
    r.a3 = in->a3;
    r.sp = in->sp - 8u; /* $D6C8 MOVEM.L A0/A5,-(SP) */
    table_slot(&r, h); /* $D6CC NEG; $D6CE ADD #80; $D6D2 LSL #2 */
    r.next_pc = UINT32_C(0xD6DE); /* before original JSR (A3) */
    *out = r;
    return 0;
}
int zt_r59_prepare_lower_dispatch_native(const ZTR59LowerDispatchInput *in,
                                          ZTR59RasterDispatchOutput *out) {
    ZTR59RasterDispatchOutput r = {0};
    int32_t height;
    uint16_t midpoint;
    if (!in || !out) return -1;
    r.d4 = in->d4;
    r.a0 = in->a0;
    r.a5 = in->a5;
    r.a3 = in->a3;
    r.sp = in->sp;
    /* $D6E4 MOV.W #80,D4; $D6E8 SUB.W D0; $D6EA ASR.W #1;
     * $D6EC SUB.W D3. All four use the original wrapping WORD semantics. */
    midpoint = (uint16_t)(80u - (uint16_t)in->d0);
    height = half_signed_word(midpoint);
    height = signed_word((uint16_t)((uint16_t)height - (uint16_t)in->d3));
    r.d4 = set_word(r.d4, (uint16_t)height);
    if (height <= 0) {
        r.next_pc = UINT32_C(0xD71C); /* $D6EE BEQ / $D6F0 BMI */
    } else {
        uint16_t rows = height > 80 ? 80u : (uint16_t)height;
        r.sp -= 8u; /* $D6F2 MOVEM.L A0/A5,-(SP) */
        table_slot(&r, rows); /* $D700..$D712 */
        /* $D706 ADDA.W D4,A5; $D70A ADDA.W D4,A0 after LSL #2. */
        r.a5 += (uint32_t)r.skipped_rows;
        r.a0 += (uint32_t)r.skipped_rows * 4u;
        r.next_pc = UINT32_C(0xD716); /* BEFORE JSR (A3) */
    }
    *out = r;
    return 0;
}
