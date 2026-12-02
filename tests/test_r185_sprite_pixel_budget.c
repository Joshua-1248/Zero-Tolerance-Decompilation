/* R185: Genesis Mode-5 sprite X=0 consumes the per-scanline pixel budget.
 * Reference: Genesis Plus GX core/vdp_render.c render_obj_m5, render_obj_m5_im2.
 * All fixtures are synthetic: no retail ROM or player art is distributed. */
#include "native_menu_vdp.h"
#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void put16(uint8_t *ram, unsigned at, unsigned v) {
    ram[at & 65535u] = (uint8_t)(v >> 8u);
    ram[(at + 1u) & 65535u] = (uint8_t)v;
}

static void init(ZTNativeMenuVDP *v, unsigned h40, unsigned im2, unsigned shadow) {
    zt_native_menu_vdp_reset(v);
    v->reg[1] = 0x44u; /* Mode 5, display on. */
    v->reg[5] = 0x20u; /* SAT at $4000, separate from tile patterns. */
    v->reg[12] = (uint8_t)(h40 | (im2 ? 0x06u : 0u) |
                             (shadow ? 0x08u : 0u));
    v->reg[16] = 0u;
    put16(v->cram, 2u, 0x000eu); /* Opaque red sprite pixel. */
    memset(v->vram + (im2 ? 64u : 32u), 0x11, 4u * (im2 ? 64u : 32u));
}

static void sprite(ZTNativeMenuVDP *v, unsigned index,
                   unsigned width_tiles, unsigned x, unsigned final) {
    unsigned at = 0x4000u + index * 8u;
    unsigned im2 = (v->reg[12] & 0x06u) == 0x06u;
    put16(v->vram, at, im2 ? 256u : 128u);
    v->vram[at + 2u] = (uint8_t)((width_tiles - 1u) << 2u);
    v->vram[at + 3u] = (uint8_t)(final ? 0u : index + 1u);
    put16(v->vram, at + 4u, 0x8001u); /* High-priority solid tile. */
    put16(v->vram, at + 6u, x);
}

static void check(unsigned h40, unsigned im2, unsigned shadow) {
    ZTNativeMenuVDP *v = (ZTNativeMenuVDP *)calloc(1, sizeof(*v));
    uint32_t frame[40];
    unsigned max_pixels = h40 ? 320u : 256u;
    unsigned invisible = max_pixels / 32u;
    assert(v);
    init(v, h40, im2, shadow);
    /* H32: eight 32px X=0 sprites; H40: ten 32px X=0 sprites.
     * These reach the pixel limit even though none is drawn. The next
     * sprite must be invisible, not allowed to bypass the consumed slots. */
    for (unsigned i=0u; i<invisible; ++i) sprite(v,i,4u,0u,0u);
    sprite(v,invisible,1u,128u,1u);
    assert(zt_native_menu_vdp_frame(v,frame,40u,40u,1u)==0);
    for (unsigned x=0u; x<40u; ++x) assert(frame[x]==0xff000000u);

    /* Change the last X=0 sprite to 8px instead of 32px. This leaves
     * precisely 24 sprite-pixel slots. The final visible 32px sprite
     * should draw only its first three 8px tiles. */
    init(v,h40,im2,shadow);
    for (unsigned i=0u; i<invisible; ++i)
        sprite(v,i,i+1u==invisible?1u:4u,0u,0u);
    sprite(v,invisible,4u,128u,1u);
    assert(zt_native_menu_vdp_frame(v,frame,40u,40u,1u)==0);
    for (unsigned x=0u; x<40u; ++x) {
        uint32_t expected = (x<24u) ? 0xffff0000u : 0xff000000u;
        if (frame[x]!=expected) {
            fprintf(stderr,"R185 budget H40=%u IM2=%u SH=%u x=%u: %08x != %08x\n",
                    h40,im2,shadow,x,frame[x],expected);
            abort();
        }
    }
    free(v);
}

int main(void) {
    for (unsigned h40=0; h40<2; ++h40)
        for (unsigned im2=0; im2<2; ++im2)
            for (unsigned shadow=0; shadow<2; ++shadow)
                check(h40,im2,shadow);
    puts("PASS R185 X=0 sprite pixel budget and partial final sprite, H32/H40, IM2, shadow");
    return 0;
}
