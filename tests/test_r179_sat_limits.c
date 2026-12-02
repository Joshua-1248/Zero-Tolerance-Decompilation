/* R179 Genesis Mode-5 SAT mode limits and H40 1 KiB alignment.
 * Uses only the native VDP model; a retail-ROM differential remains separate. */
#include "native_menu_vdp.h"
#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void put16(uint8_t *ram, unsigned addr, unsigned val) {
    ram[addr & 65535u] = (uint8_t)(val >> 8u);
    ram[(addr + 1u) & 65535u] = (uint8_t)val;
}
static void sprite(ZTNativeMenuVDP *v, unsigned base, unsigned index,
                   unsigned y, unsigned x, unsigned link) {
    unsigned at = (base + index * 8u) & 65535u;
    put16(v->vram, at, 128u + y);
    v->vram[(at + 2u) & 65535u] = 0u; /* 8x8 */
    v->vram[(at + 3u) & 65535u] = (uint8_t)link;
    put16(v->vram, (at + 4u) & 65535u, 1u); /* opaque tile #1 */
    put16(v->vram, (at + 6u) & 65535u, 128u + x);
}
static void init(ZTNativeMenuVDP *v, unsigned mode) {
    zt_native_menu_vdp_reset(v);
    v->reg[1] = 0x44u;
    v->reg[5] = 0x70u; /* $E000 */
    v->reg[12] = (uint8_t)mode;
    memset(v->vram + 32, 0x11, 32); /* opaque sprite tile */
}
static int collision(ZTNativeMenuVDP *v) {
    zt_native_menu_vdp_scan_sprites(v, 21u);
    return !!(zt_native_menu_vdp_status_read(v) & 0x20u);
}
int main(void) {
    ZTNativeMenuVDP *v = calloc(1, sizeof(*v));
    assert(v);
    /* The last H32 entry 63 remains readable. Offscreen entries still
     * count in the linked list, so exactly 64 entries can be followed. */
    init(v, 0u);
    for (unsigned i = 0; i < 64u; ++i)
        sprite(v, 0xe000u, i, i == 0u || i == 63u ? 20u : 100u,
               12u, i == 63u ? 0u : i + 1u);
    assert(collision(v));

    /* Following link 64 in H32 is invalid, even if VRAM happens to hold
     * a valid-looking record there. Prior R178 would report collision. */
    init(v, 0u);
    for (unsigned i = 0; i < 65u; ++i)
        sprite(v, 0xe000u, i, i == 0u || i == 64u ? 20u : 100u,
               12u, i == 64u ? 0u : i + 1u);
    assert(!collision(v));

    /* H40 has the larger 80-entry SAT and can reach valid entry 79. */
    init(v, 1u);
    for (unsigned i = 0; i < 80u; ++i)
        sprite(v, 0xe000u, i, i == 0u || i == 79u ? 20u : 100u,
               12u, i == 79u ? 0u : i + 1u);
    assert(collision(v));

    /* H40 ignores bit 0 of VDP register 5 (1 KiB SAT alignment). */
    init(v, 1u);
    sprite(v, 0xe000u, 0u, 20u, 12u, 1u);
    sprite(v, 0xe000u, 1u, 20u, 12u, 0u);
    v->reg[5] = 0x71u;
    assert(collision(v));

    /* In H32 bit 0 remains significant, choosing the next 0x200 block. */
    init(v, 0u);
    sprite(v, 0xe000u, 0u, 20u, 12u, 1u);
    sprite(v, 0xe000u, 1u, 20u, 12u, 0u);
    v->reg[5] = 0x71u;
    assert(!collision(v));

    free(v);
    puts("PASS R179 H32/H40 SAT chain limits and base-address alignment");
    return 0;
}
