/* R182: Mode-5 horizontal scroll lookup including undocumented mode 01.
 * The game's normal and shadow/highlight renderers must decode the same
 * reg[11] line selection: masks {0,7,0xf8,0xff}. No ROM required. */
#include "native_menu_vdp.h"
#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void put16(uint8_t *ram, unsigned at, unsigned val) {
    ram[at & 65535u] = (uint8_t)(val >> 8u);
    ram[(at + 1u) & 65535u] = (uint8_t)val;
}
static void init(ZTNativeMenuVDP *v, int h40, int shadow) {
    zt_native_menu_vdp_reset(v);
    v->reg[1] = 0x44u; /* Mode 5, visible */
    v->reg[2] = 0x30u; /* plane A $C000 */
    v->reg[4] = 0x07u; /* plane B $E000, transparent */
    v->reg[13] = 0x3fu; /* Hscroll at $FC00 */
    v->reg[12] = (uint8_t)((h40 ? 1u : 0u) | (shadow ? 8u : 0u));
    v->reg[16] = 0u; /* 32x32 cells */
    /* Distinct colored solid tiles. */
    for (unsigned t = 1; t <= 4; t++)
        memset(v->vram + t * 32u, (int)(t * 0x11u), 32u);
    put16(v->cram, 2u, 0x000eu); /* red */
    put16(v->cram, 4u, 0x00e0u); /* green */
    put16(v->cram, 6u, 0x0e00u); /* blue */
    put16(v->cram, 8u, 0x0eeeu); /* white */
    for (unsigned row = 0; row < 32u; row++)
        for (unsigned col = 0; col < 32u; col++)
            put16(v->vram, 0xc000u + (row * 32u + col) * 2u,
                  1u + (col % 4u));
    /* Use negative scroll values so x=0 sees columns 0, 1, 2, or 3. */
    put16(v->vram, 0xfc00u + 1u * 4u, 0xfff8u); /* line 1: green */
    put16(v->vram, 0xfc00u + 2u * 4u, 0xfff0u); /* line 2: blue */
    put16(v->vram, 0xfc00u + 8u * 4u, 0xfff0u); /* line 8: blue */
    put16(v->vram, 0xfc00u + 9u * 4u, 0xffe8u); /* line 9: white */
}
static uint32_t pixel(const uint32_t *f, unsigned y) { return f[y * 8u]; }
static uint32_t rgb(unsigned color, int shadow) {
    static const uint32_t normal[] = {0xffff0000u,0xff00ff00u,
                                       0xff0000ffu,0xffffffffu};
    static const uint32_t dim[] = {0xff7f0000u,0xff007f00u,
                                    0xff00007fu,0xff7f7f7fu};
    return shadow ? dim[color] : normal[color];
}
int main(void) {
    ZTNativeMenuVDP *v = calloc(1, sizeof(*v));
    assert(v);
    for (int h40 = 0; h40 < 2; h40++) {
        for (int shadow = 0; shadow < 2; shadow++) {
            uint32_t frame[8u * 18u];
            init(v, h40, shadow);
            v->reg[11] = 0u; /* whole screen uses line 0 */
            assert(zt_native_menu_vdp_frame(v, frame, 8u, 8u, 18u) == 0);
            assert(pixel(frame, 1u) == rgb(0u, shadow));
            assert(pixel(frame, 9u) == rgb(0u, shadow));

            v->reg[11] = 1u; /* repeat first 8 entries */
            assert(zt_native_menu_vdp_frame(v, frame, 8u, 8u, 18u) == 0);
            assert(pixel(frame, 0u) == rgb(0u, shadow));
            assert(pixel(frame, 1u) == rgb(1u, shadow));
            assert(pixel(frame, 2u) == rgb(2u, shadow));
            assert(pixel(frame, 8u) == rgb(0u, shadow));
            assert(pixel(frame, 9u) == rgb(1u, shadow));
            assert(pixel(frame, 17u) == rgb(1u, shadow));

            v->reg[11] = 2u; /* cell rows: 8 identical scroll values */
            assert(zt_native_menu_vdp_frame(v, frame, 8u, 8u, 18u) == 0);
            assert(pixel(frame, 1u) == rgb(0u, shadow));
            assert(pixel(frame, 8u) == rgb(2u, shadow));
            assert(pixel(frame, 9u) == rgb(2u, shadow));
            assert(pixel(frame, 17u) == rgb(0u, shadow));

            v->reg[11] = 3u; /* full line scrolling */
            assert(zt_native_menu_vdp_frame(v, frame, 8u, 8u, 18u) == 0);
            assert(pixel(frame, 1u) == rgb(1u, shadow));
            assert(pixel(frame, 8u) == rgb(2u, shadow));
            assert(pixel(frame, 9u) == rgb(3u, shadow));

            /* Scroll B has its own table word, while A becomes transparent.
             * Check that the shared line decoder applies to both planes. */
            memset(v->vram + 0xc000u, 0, 32u * 32u * 2u);
            for (unsigned row = 0; row < 32u; row++)
                for (unsigned col = 0; col < 32u; col++)
                    put16(v->vram, 0xe000u + (row * 32u + col) * 2u,
                          1u + (col % 4u));
            put16(v->vram, 0xfc00u + 1u * 4u + 2u, 0xfff8u);
            put16(v->vram, 0xfc00u + 9u * 4u + 2u, 0xffe8u);
            v->reg[11] = 1u;
            assert(zt_native_menu_vdp_frame(v, frame, 8u, 8u, 18u) == 0);
            assert(pixel(frame, 1u) == rgb(1u, shadow));
            assert(pixel(frame, 9u) == rgb(1u, shadow));
        }
    }
    free(v);
    puts("PASS R182 all four horizontal-scroll modes, H32/H40, normal/shadow");
    return 0;
}
