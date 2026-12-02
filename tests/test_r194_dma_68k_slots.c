/* R194: 68000-source DMA transfers in VDP access slots, not atomically. */
#include "native_menu_vdp.h"
#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

typedef struct {
    uint32_t addresses[32];
    unsigned count;
    uint16_t values[8];
    uint16_t common;
    ZTNativeMenuVDP *reenter;
} Reader;
static uint16_t reader(void *user, uint32_t address) {
    Reader *r = user;
    if (r->count < 32u) r->addresses[r->count] = address;
    unsigned n = r->count++;
    if (r->reenter) {
        /* A DMA source callback reading a memory-mapped bus register may
         * reenter VDP timing; it must not process this DMA recursively. */
        unsigned completed = r->reenter->dma_words_68k;
        zt_native_menu_vdp_fifo_advance(r->reenter,
                                         r->reenter->dma_68k_end);
        assert(r->reenter->dma_words_68k == completed);
    }
    return n < 8u ? r->values[n] : r->common;
}
static void regw(ZTNativeMenuVDP *v, unsigned r, unsigned value) {
    zt_native_menu_vdp_control(v, (uint16_t)(0x8000u | (r << 8u) | value));
}
static void cmd(ZTNativeMenuVDP *v, unsigned code, unsigned addr) {
    zt_native_menu_vdp_control(v, (uint16_t)(((code & 3u) << 14u) | (addr & 0x3FFFu)));
    zt_native_menu_vdp_control(v, (uint16_t)(((code & 0x3Cu) << 2u) | (addr >> 14u)));
}
static void setup(ZTNativeMenuVDP *v, int h40) {
    zt_native_menu_vdp_reset(v);
    regw(v, 1u, 0x54u); /* Mode-5, display on, DMA enabled */
    regw(v, 12u, h40 ? 1u : 0u);
    regw(v, 15u, 2u);
    zt_native_menu_vdp_fifo_enable(v);
}
static uint64_t start(ZTNativeMenuVDP *v, unsigned code,
                      unsigned dst, unsigned length,
                      unsigned srclow, unsigned source_hi, Reader *r,
                      uint64_t now) {
    regw(v, 19u, length & 0xFFu);
    regw(v, 20u, (length >> 8u) & 0xFFu);
    regw(v, 21u, srclow & 0xFFu);
    regw(v, 22u, (srclow >> 8u) & 0xFFu);
    regw(v, 23u, source_hi);
    cmd(v, code, dst);
    assert(v->dma_68k_pending);
    uint64_t finish = zt_native_menu_vdp_dma_68k_start(v, reader, r, now);
    assert(v->dma_68k_active && !v->dma_68k_pending);
    assert(finish == v->dma_68k_end && finish > now);
    return finish;
}
int main(void) {
    ZTNativeMenuVDP *v = calloc(1, sizeof(*v));
    assert(v);
    Reader r = {0};
    r.values[0] = 0x1234u; r.values[1] = 0x5678u;
    r.values[2] = 0x9ABCu;
    /* VRAM word DMA requires two access slots, source read then commit.
     * Crossing the $FFFFFE boundary retains the 128KiB source bank. */
    setup(v, 0);
    regw(v, 5u, 0x20u); /* SAT $4000 */
    uint64_t finish = start(v, 0x21u, 0x4000u, 3u, 0xFFFEu, 0x7Fu, &r, 0u);
    assert(finish == 1450u);
    assert(v->fifo_cursor == finish);
    assert(!v->dma_words_68k && !r.count && !v->sat_cache_live);
    zt_native_menu_vdp_fifo_advance(v, 229u);
    assert(!r.count && !v->vram[0x4000u]);
    zt_native_menu_vdp_fifo_advance(v, 230u);
    assert(r.count == 1u && !v->dma_words_68k && !v->vram[0x4000u]);
    assert(r.addresses[0] == 0xFFFFFCu);
    r.values[0] = 0xFFFFu; /* source changes after read, no re-read */
    zt_native_menu_vdp_fifo_advance(v, 509u);
    assert(!v->vram[0x4000u]);
    zt_native_menu_vdp_fifo_advance(v, 510u);
    assert(v->vram[0x4000u] == 0x12u && v->vram[0x4001u] == 0x34u);
    assert(v->sat_cache_live && v->sat_cache[0][0] == 0x12u);
    assert(v->dma_words_68k == 1u && v->dma_68k_remaining == 2u);
    assert(v->reg[19] == 2u && v->reg[21] == 0xFFu && v->reg[22] == 0xFFu);
    zt_native_menu_vdp_fifo_advance(v, 969u);
    assert(v->dma_words_68k == 1u && r.count == 2u);
    assert(r.addresses[1] == 0xFFFFFEu);
    zt_native_menu_vdp_fifo_advance(v, 970u);
    assert(v->vram[0x4002u] == 0x56u && v->vram[0x4003u] == 0x78u);
    zt_native_menu_vdp_fifo_advance(v, finish);
    assert(r.addresses[2] == 0xFE0000u);
    assert(v->vram[0x4004u] == 0x9Au && v->vram[0x4005u] == 0xBCu);
    assert(!v->dma_68k_active && !v->dma_68k_reader);
    assert(v->dma_words_68k == 3u && v->address == 0x4006u);
    assert(!v->reg[19] && !v->reg[20]);

    /* CRAM and VSRAM take one access slot per 16-bit destination word,
     * including H40 where the first active slot occurs at 352 MCLK. */
    r = (Reader){0}; r.values[0] = 0x0EAEu; r.values[1] = 0x0888u;
    setup(v, 1);
    finish = start(v, 0x23u, 0x0020u, 2u, 0u, 0x00u, &r, 0u);
    assert(finish == 820u);
    zt_native_menu_vdp_fifo_advance(v, 351u);
    assert(!v->cram[0x20u] && !r.count);
    zt_native_menu_vdp_fifo_advance(v, 352u);
    assert(v->cram[0x20u] == 0x0Eu && v->cram[0x21u] == 0xAEu);
    assert(v->dma_68k_remaining == 1u && r.count == 1u);
    zt_native_menu_vdp_fifo_advance(v, 820u);
    assert(v->cram[0x22u] == 0x08u && v->cram[0x23u] == 0x88u);
    assert(v->dma_words_68k == 2u && !v->dma_68k_active);
    setup(v, 0);
    r = (Reader){0}; r.values[0] = 0x01A2u;
    finish = start(v, 0x25u, 0u, 1u, 0u, 0x00u, &r, 0u);
    assert(finish == 230u);
    zt_native_menu_vdp_fifo_advance(v, finish);
    assert(v->vsram[0] == 1u && v->vsram[1] == 0xA2u);

    /* CPU words accepted BEFORE DMA commit first; CPU words accepted
     * afterward are reserved beyond the DMA's final slot. */
    setup(v, 0);
    cmd(v, 0x1u, 0x5000u);
    assert(!zt_native_menu_vdp_fifo_write(v, 0xBEEFu, 0u));
    r = (Reader){0}; r.values[0] = 0xA1A2u;
    finish = start(v, 0x21u, 0x5002u, 1u, 0u, 0x00u, &r, 0u);
    assert(finish == 970u);
    cmd(v, 0x1u, 0x5004u);
    zt_native_menu_vdp_fifo_write(v, 0x5A5Bu, 0u);
    assert(v->fifo_ready[(v->fifo_head + v->fifo_count - 1u) & 3u] > finish);
    zt_native_menu_vdp_fifo_advance(v, 510u);
    assert(v->vram[0x5000u] == 0xBEu && !v->vram[0x5002u]);
    zt_native_menu_vdp_fifo_advance(v, finish);
    assert(v->vram[0x5002u] == 0xA1u && v->vram[0x5003u] == 0xA2u);
    assert(!v->vram[0x5004u]);
    zt_native_menu_vdp_fifo_advance(v, v->fifo_cursor);
    assert(v->vram[0x5004u] == 0x5Au);

    /* H40 permits nine VRAM destination words per active scanline,
     * versus eight in H32. The tenth H40 word finishes on line 1. */
    setup(v, 1);
    r = (Reader){0}; r.common = 0x3D3Eu;
    finish = start(v, 0x21u, 0x5800u, 10u, 0u, 0u, &r, 0u);
    assert(finish == 3420u + 820u);
    zt_native_menu_vdp_fifo_advance(v, 3380u);
    assert(v->dma_words_68k == 9u && v->dma_68k_remaining == 1u);
    zt_native_menu_vdp_fifo_advance(v, finish);
    assert(v->dma_words_68k == 10u && !v->dma_68k_active);

    /* Reentrant source-bus callbacks must never advance the DMA that is
     * currently performing the source read, even at the last reserved slot. */
    setup(v, 0);
    r = (Reader){0}; r.values[0] = 0xB4B5u; r.reenter = v;
    finish = start(v, 0x21u, 0x5800u, 1u, 0u, 0u, &r, 0u);
    zt_native_menu_vdp_fifo_advance(v, finish);
    assert(v->vram[0x5800u] == 0xB4u && v->vram[0x5801u] == 0xB5u);
    assert(!v->dma_68k_reading && !v->dma_68k_active && r.count == 1u);

    /* H32: 16 destination words/active line when writing CRAM. */
    setup(v, 0);
    r = (Reader){0}; r.common = 0x0333u;
    finish = start(v, 0x23u, 0u, 17u, 0u, 0u, &r, 0u);
    assert(finish == 3420u + 230u);
    zt_native_menu_vdp_fifo_advance(v, 3370u);
    assert(v->dma_words_68k == 16u && v->dma_68k_remaining == 1u);
    zt_native_menu_vdp_fifo_advance(v, finish);
    assert(v->dma_words_68k == 17u && !v->dma_68k_active);

    /* Length register zero represents 65536 transfers. No clock or
     * counter overflow, even when the transfer spans multiple frames. */
    setup(v, 0);
    r = (Reader){0}; r.common = 0x0000u;
    finish = start(v, 0x23u, 0u, 0u, 0u, 0u, &r, 0u);
    assert(v->dma_68k_remaining == 65536u && finish > 3420u * 262u);
    zt_native_menu_vdp_fifo_advance(v, finish);
    assert(v->dma_words_68k == 65536u && r.count == 65536u);
    assert(!v->dma_68k_active && !v->reg[19] && !v->reg[20]);
    free(v);
    puts("PASS R194 68K-source DMA: timed VRAM/CRAM/VSRAM, CPU FIFO order, bus bank wrapping, SAT, H32/H40, long transfer");
    return 0;
}
