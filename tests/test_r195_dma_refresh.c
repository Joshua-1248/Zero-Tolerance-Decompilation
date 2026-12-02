/* R195: blanking throughput for external 68K DMA to internal VDP RAM. */
#include "native_menu_vdp.h"
#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

#define LINE UINT64_C(3420)
static void regw(ZTNativeMenuVDP *v, unsigned r, unsigned val) {
    zt_native_menu_vdp_control(v, (uint16_t)(0x8000u | (r << 8u) | val));
}
static void cmd(ZTNativeMenuVDP *v, unsigned code, unsigned addr) {
    zt_native_menu_vdp_control(v, (uint16_t)(((code & 3u) << 14u) | (addr & 0x3fffu)));
    zt_native_menu_vdp_control(v, (uint16_t)(((code & 0x3cu) << 2u) | (addr >> 14u)));
}
static uint16_t reader(void *user, uint32_t addr) {
    unsigned *n = user;
    assert(addr == (*n * 2u));
    ++*n;
    return 0x0222u;
}
static void setup(ZTNativeMenuVDP *v, unsigned h40, unsigned reg1) {
    zt_native_menu_vdp_reset(v);
    regw(v, 1, reg1);
    regw(v, 12, h40);
    regw(v, 15, 2);
    zt_native_menu_vdp_fifo_enable(v);
}
static uint64_t start(ZTNativeMenuVDP *v, unsigned code, unsigned n,
                      unsigned *reads, uint64_t now) {
    regw(v, 19, n & 255u); regw(v, 20, n >> 8u);
    regw(v, 21, 0); regw(v, 22, 0); regw(v, 23, 0);
    cmd(v, code, 0);
    assert(v->dma_68k_pending);
    return zt_native_menu_vdp_dma_68k_start(v, reader, reads, now);
}
static void run(ZTNativeMenuVDP *v, unsigned h40, unsigned code,
                unsigned reg1, uint64_t now, unsigned rate, unsigned next_rate) {
    unsigned reads = 0;
    unsigned n = rate + next_rate + 1u;
    setup(v, h40, reg1);
    uint64_t end = start(v, code, n, &reads, now);
    assert(end > now + 2u * LINE && end < now + 3u * LINE);
    zt_native_menu_vdp_fifo_advance(v, now + LINE - 1u);
    assert(reads == rate && v->dma_words_68k == rate);
    assert(v->dma_68k_remaining == n - rate);
    zt_native_menu_vdp_fifo_advance(v, now + 2u * LINE - 1u);
    assert(reads == rate + next_rate && v->dma_words_68k == reads);
    assert(v->dma_68k_remaining == 1u);
    assert(v->fifo_cursor == end);
    zt_native_menu_vdp_fifo_advance(v, end - 1u);
    assert(v->dma_68k_active && v->dma_68k_remaining == 1u);
    zt_native_menu_vdp_fifo_advance(v, end);
    assert(!v->dma_68k_active && reads == n && v->dma_words_68k == n);
}
int main(void) {
    ZTNativeMenuVDP *v = calloc(1, sizeof(*v));
    assert(v);
    for (unsigned h40 = 0; h40 <= 1; ++h40) {
        unsigned rate = h40 ? 198u : 161u;
        unsigned active = h40 ? 18u : 16u;
        for (unsigned code = 0x23u; code <= 0x25u; code += 2u) {
            /* Display disabled, V28 VBlank, active->blank, V30 VBlank,
             * and last blank line -> first active line. */
            run(v, h40, code, 0x14u, 0, rate, rate);
            run(v, h40, code, 0x54u, 224u * LINE, rate, rate);
            run(v, h40, code, 0x54u, 223u * LINE, active, rate);
            run(v, h40, code, 0x5cu, 240u * LINE, rate, rate);
            run(v, h40, code, 0x54u, 261u * LINE, rate, active);
        }
        /* VRAM retains two gross slots per word, i.e. 83/102 words. */
        unsigned reads = 0, words = h40 ? 102u : 83u;
        setup(v, h40, 0x14u);
        uint64_t end = start(v, 0x21u, words + 1u, &reads, 0);
        assert(end > LINE && end < 2u * LINE);
        zt_native_menu_vdp_fifo_advance(v, LINE - 1u);
        assert(reads == words && v->dma_words_68k == words);
        zt_native_menu_vdp_fifo_advance(v, end);
        assert(reads == words + 1u && !v->dma_68k_active);
    }
    free(v);
    puts("PASS R195 external DMA blanking refresh bandwidth, H32/H40, CRAM/VSRAM, V28/V30, frame transitions, VRAM unchanged");
    return 0;
}
