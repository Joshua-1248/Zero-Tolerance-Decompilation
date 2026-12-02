/* R183: Mode-5 disabled-display scanlines must be consumed by the shared
 * VDP sprite status model, exactly as in the CPU-timed playable adapter. */
#include "native_menu_vdp.h"
#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void wr16(uint8_t *p, unsigned addr, unsigned value) {
    p[addr & 65535u] = (uint8_t)(value >> 8u);
    p[(addr+1u)&65535u] = (uint8_t)value;
}
static void sprite(ZTNativeMenuVDP *v, unsigned id,
                   unsigned y, unsigned x, unsigned next) {
    unsigned a=0xe000u+id*8u;
    wr16(v->vram,a,128u+y);
    v->vram[a+2u]=0u;
    v->vram[a+3u]=(uint8_t)next;
    wr16(v->vram,a+4u,1u);
    wr16(v->vram,a+6u,128u+x);
}
static void reset(ZTNativeMenuVDP *v, unsigned h40, unsigned tall) {
    zt_native_menu_vdp_reset(v);
    v->reg[5]=0x70u;
    v->reg[12]=(uint8_t)h40;
    v->reg[1]=(uint8_t)(0x04u|(tall?8u:0u));
    memset(v->vram+32,0x11,32);  /* sprite pattern #1, opaque */
}
static void expect_no_sprite_events(ZTNativeMenuVDP *v) {
    assert((zt_native_menu_vdp_status_read(v)&0x60u)==0u);
}
int main(void) {
    ZTNativeMenuVDP *v=calloc(1,sizeof(*v));
    assert(v);
    /* Verify no retroactive collision during the same frame. */
    reset(v,0u,0u);
    sprite(v,0u,20u,10u,1u);
    sprite(v,1u,20u,12u,0u);
    zt_native_menu_vdp_scan_sprites(v,24u);  /* 0..23 blanked */
    assert(v->sprite_next_line==24u);
    expect_no_sprite_events(v);
    v->reg[1]|=0x40u;
    zt_native_menu_vdp_scan_sprites(v,23u);  /* scan cursor cannot rewind */
    zt_native_menu_vdp_scan_sprites(v,24u);
    expect_no_sprite_events(v);
    zt_native_menu_vdp_scan_sprites(v,25u);  /* line 24 is still visible */
    assert(v->sprite_next_line==25u);
    assert((zt_native_menu_vdp_status_read(v)&0x20u)!=0u);
    expect_no_sprite_events(v);
    zt_native_menu_vdp_scan_sprites(v,25u); /* same line cannot be re-evaluated */
    expect_no_sprite_events(v);

    /* A previously latched collision must survive later display blanking. */
    reset(v,0u,0u);
    sprite(v,0u,20u,10u,1u);
    sprite(v,1u,20u,12u,0u);
    v->reg[1]|=0x40u;
    zt_native_menu_vdp_scan_sprites(v,21u);
    v->reg[1]&=(uint8_t)~0x40u;
    zt_native_menu_vdp_scan_sprites(v,80u);
    assert(v->sprite_next_line==80u);
    assert((zt_native_menu_vdp_status_read(v)&0x20u)!=0u);
    expect_no_sprite_events(v);

    /* When display comes back, earlier blanked overflow cannot reappear.
     * Run in H32 and H40, including 240-line active display and VBlank. */
    for(unsigned h40=0;h40<=1;h40++) {
        reset(v,h40,1u);
        unsigned count=h40?21u:17u;
        for(unsigned i=0;i<count;i++)
            sprite(v,i,40u,10u+8u*i,(i+1u<count)?i+1u:0u);
        zt_native_menu_vdp_scan_sprites(v,52u);
        assert(v->sprite_next_line==52u);
        expect_no_sprite_events(v);
        v->reg[1]|=0x40u;
        zt_native_menu_vdp_scan_sprites(v,53u);
        expect_no_sprite_events(v);
        zt_native_menu_vdp_vblank(v);
        assert(v->sprite_next_line==0u);
        assert(!(zt_native_menu_vdp_status_read(v)&0x40u));
        zt_native_menu_vdp_scan_sprites(v,41u);
        assert(zt_native_menu_vdp_status_read(v)&0x40u);
    }
    free(v);
    puts("PASS R183 shared blank-line consumption, no retroactive sprite events, sticky flags, H32/H40, 240-line VBlank");
    return 0;
}
