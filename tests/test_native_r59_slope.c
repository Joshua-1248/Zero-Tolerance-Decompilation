/* ROM-independent properties for manually translated $D674..$D699.
 * These are NOT an original-ROM differential or gameplay-execution trace. */
#include "native_raster_r59_slope.h"
#include "native_raster_r59_math.h"
#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

static int32_t signed_word(uint16_t w) {
    return w<0x8000u?(int32_t)w:(int32_t)w-65536;
}
static uint32_t rng=0xD674D69Au;
static uint32_t rand32(void) {rng=rng*1664525u+1013904223u;return rng;}
static unsigned checked;

static void test_case(uint16_t a,uint16_t b,uint16_t width,uint32_t ptr) {
    ZTR59SlopeInput in={a,b,width,ptr};
    ZTR59SlopeOutput out={0};
    const int32_t divisor=signed_word(width);
    const int32_t numerator=(signed_word(b)-signed_word(a))*256;
    int32_t q;
    assert(divisor!=0);
    assert(zt_r59_prepare_slope_native(&in,&out)==0);
    q=numerator/divisor;
    assert(out.d2==(uint32_t)(signed_word(a)*256));
    assert(out.division_overflow==(uint8_t)(q < -32768 || q > 32767));
    assert(out.d1 == (uint32_t)((q < -32768 || q > 32767)
              ? signed_word((uint16_t)(uint32_t)numerator) : q));
    assert(out.a5==(ptr == UINT32_C(0x00FF62C6)
                     ? UINT32_C(0x00FF6226) : ptr));
    ++checked;
}

int main(void) {
    ZTR59SlopeInput in={0};
    ZTR59SlopeOutput out={UINT32_C(0xDEADBEEF),UINT32_C(0xBADF00D),
                          UINT32_C(0xCAFEBABE),1};
    ZTR59SlopeOutput before=out;
    ZTR59ColumnInput ci={0};
    ZTR59ColumnOutput co={0};
    assert(zt_r59_prepare_slope_native(NULL,&out)==-1);
    assert(memcmp(&out,&before,sizeof(out))==0);
    assert(zt_r59_prepare_slope_native(&in,NULL)==-1);
    assert(zt_r59_prepare_slope_native(&in,&out)==-2);
    assert(memcmp(&out,&before,sizeof(out))==0);
    test_case(0,0,1u,0u);
    test_case(0,0,1u,UINT32_C(0x00FF62C6));
    test_case(0,127,1u,UINT32_C(0x00FF6226));
    test_case(32767u,32768u,1u,UINT32_C(0xFFFFFFFF));
    test_case(32768u,32767u,1u,0u);
    test_case(65535u,0u,128u,UINT32_C(0x00FF6276));
    test_case(0,65535u,0xFFFFu,UINT32_C(0x00FF6226));
    /* All 128 clipped widths, plus signed/negative endpoints and overflow. */
    for (unsigned width=1;width<=128u;width++) {
        for (unsigned t=0;t<512u;t++) {
            uint16_t a=(uint16_t)rand32(),b=(uint16_t)rand32();
            uint32_t p=(t%7u==0) ? UINT32_C(0x00FF62C6) : rand32();
            test_case(a,b,(uint16_t)width,p);
        }
    }
    /* Existing R59 column-math output flows unchanged into the next stage. */
    for (unsigned left=0;left<128u;left++) {
        ci.left=(uint16_t)left;
        ci.right=127u;
        ci.mode=(uint16_t)(left&1u);
        ci.d0=rand32();ci.d1=rand32();ci.d5=rand32();ci.d6=rand32();
        assert(zt_r59_prepare_column_native(&ci,&co)==0);
        assert(co.short_column==0);
        in.top_start=(uint16_t)rand32();in.top_end=(uint16_t)rand32();
        in.d5=co.d5;in.a5=co.a5;
        assert(zt_r59_prepare_slope_native(&in,&out)==0);
        assert(out.a5==co.a5);
        assert(out.d2==(uint32_t)(signed_word(in.top_start)*256));
        ++checked;
    }
    printf("PASS R59 native D674-D699 slope: %u standalone/integrated properties (not ROM differential)\n",checked);
    return 0;
}
