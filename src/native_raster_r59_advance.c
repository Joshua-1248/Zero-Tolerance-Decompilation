#include "native_raster_r59_advance.h"
#include <stdint.h>

static int32_t signed_word(uint16_t w) {
    return w<0x8000u ? (int32_t)w : (int32_t)w-65536;
}
static uint32_t with_word(uint32_t d,uint16_t w) {
    return (d&UINT32_C(0xffff0000)) | (uint32_t)w;
}
int zt_r59_advance_column_native(const ZTR59AdvanceInput *in,
                                  ZTR59AdvanceOutput *out) {
    ZTR59AdvanceOutput r={0};
    uint16_t count;
    if(!in||!out)return -1;
    /* $D71C ADDA.W D6,A5; $D71E ADDA.W #320,A0. */
    r.a5=in->a5+(uint32_t)signed_word((uint16_t)in->d6);
    r.a0=in->a0+320u;
    /* $D722 restores full D0/D5 from original stack; caller supplies them. */
    r.d2=in->d2+in->d1; /* $D726 ADD.L D1,D2, modulo 2^32 */
    r.a0-=319u; /* $D728 SUBA.W #319,A0 */
    count=(uint16_t)(in->d0-1u); /* $D72C SUBQ.W #1,D0 */
    if(signed_word(count)<0) {
        count=3u; /* $D730 MOVE.W #3,D0 */
        r.a0+=316u; /* $D734 ADDA.W #316,A0 */
    }
    r.d0=with_word(in->d0,count);
    count=(uint16_t)(in->d5-1u); /* $D738 SUBQ.W #1,D5 */
    r.d5=with_word(in->d5,count);
    r.next_pc=count ? UINT32_C(0xD68A) : UINT32_C(0xD73E);
    *out=r;
    return 0;
}
