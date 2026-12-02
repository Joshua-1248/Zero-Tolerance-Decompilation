/* ROM-independent Genesis NTSC H/V beam progression. */
#include "native_vdp_beam_r172.h"
#include <assert.h>
#include <stdio.h>

static void test_horizontal(void) {
    unsigned i;
    /* H32 is 171 two-pixel counter steps, each exactly 20 master clocks. */
    for (i=0; i<3420u; ++i) {
        unsigned step=i/20u;
        unsigned expected=step<15u?0x85u+step:step<38u?0xe9u+step-15u:step-38u;
        assert(zt_r172_h32(i)==expected);
    }
    assert(zt_r172_h32(279u)==0x92u);
    assert(zt_r172_h32(280u)==0x93u);
    assert(zt_r172_h32(299u)==0x93u);
    assert(zt_r172_h32(300u)==0xe9u);
    assert(zt_r172_h32(759u)==0xffu);
    assert(zt_r172_h32(760u)==0x00u);
    assert(zt_r172_h32(3419u)==0x84u);
    assert(zt_r172_h40(0u)==0xa5u);
    assert(zt_r172_h40(223u)==0xb2u);
    assert(zt_r172_h40(224u)==0xb3u);
    assert(zt_r172_h40(271u)==0xb5u);
    assert(zt_r172_h40(272u)==0xb6u);
    assert(zt_r172_h40(280u)==0xe4u);
    assert(zt_r172_h40(788u)==0u);
    assert(zt_r172_h40(3419u)==0xa4u);
    for(i=0;i<3420u;++i) {
        unsigned h=zt_r172_h40(i);
        assert(h<=0xb6u || h>=0xe4u);
    }
}
static void test_frame(void) {
    const uint32_t budget=128005u;
    ZTR172Beam b=zt_r172_beam(0,budget,0,0);
    assert(b.h==0 && b.v==0xe0u && b.raster==224u);
    assert(b.vblank && b.hblank);
    b=zt_r172_beam(0,budget,0,1u);
    assert(b.h==0 && b.v==0xe0u && b.vblank && b.hblank);
    b=zt_r172_beam(0,budget,8u,1u); /* NTSC 240-line mode */
    assert(b.v==0xe0u && !b.vblank);
    b=zt_r172_beam(0,budget,0,0);
    assert(b.h==0u);
    /* Verify the Vcounter NTSC gap and frame wrap across all 262 lines. */
    {
        unsigned seen0=0, seen234=0, seen229=0, seen255=0;
        uint32_t cyc;
        for(cyc=0;cyc<budget;cyc+=3u) {
            b=zt_r172_beam(cyc,budget,0,0);
            assert(b.v == (uint8_t)(b.raster>234u?b.raster-6u:b.raster));
            assert(b.vblank==(b.raster>=224u));
            if(b.raster==0u)seen0=1;
            if(b.raster==234u)seen234=1;
            if(b.raster==235u && b.v==229u)seen229=1;
            if(b.raster==261u && b.v==255u)seen255=1;
        }
        assert(seen0&&seen234&&seen229&&seen255);
    }
    b=zt_r172_beam(budget,budget,0,0);
    assert(b.v==0xe0u && b.h==0u);
    b=zt_r172_beam(10ll*budget,budget,0,0);
    assert(b.v==0xe0u && b.h==0u);
    b=zt_r172_beam(-300,budget,0,0);
    assert(b.v==0xe0u && b.h==0u);
}
int main(void) {
    test_horizontal(); test_frame();
    puts("PASS R172 NTSC H/V counter, H32/H40 jump and blank timing");
    return 0;
}
