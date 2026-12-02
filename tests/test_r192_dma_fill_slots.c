/* R192: individual DMA Fill transfers take separate access slots. */
#include "native_menu_vdp.h"
#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

static void regw(ZTNativeMenuVDP *v, unsigned r, unsigned d) {
    zt_native_menu_vdp_control(v, (uint16_t)(0x8000u | (r << 8u) | d));
}
static void cmd(ZTNativeMenuVDP *v, unsigned code, unsigned addr) {
    zt_native_menu_vdp_control(v, (uint16_t)(((code & 3u) << 14u) | (addr & 0x3FFFu)));
    zt_native_menu_vdp_control(v, (uint16_t)(((code & 0x3Cu) << 2u) | ((addr >> 14u) & 3u)));
}
static void setup(ZTNativeMenuVDP *v, int h40) {
    zt_native_menu_vdp_reset(v);
    regw(v, 1u, 0x54u);
    regw(v, 12u, h40 ? 1u : 0u);
    regw(v, 15u, 2u);
    zt_native_menu_vdp_fifo_enable(v);
}
static void fill(ZTNativeMenuVDP *v, unsigned code, unsigned addr,
                 unsigned n, unsigned source) {
    regw(v, 19u, n & 255u);
    regw(v, 20u, (n >> 8u) & 255u);
    regw(v, 21u, source & 255u);
    regw(v, 22u, (source >> 8u) & 255u);
    regw(v, 23u, 0x80u);
    cmd(v, code, addr);
    assert(v->dma_fill_pending);
}
static unsigned be16(const uint8_t *b, unsigned a) {
    return ((unsigned)b[a] << 8u) | b[a+1u];
}
int main(void) {
    ZTNativeMenuVDP *v = calloc(1, sizeof(*v)); assert(v);
    setup(v, 0);
    fill(v, 0x21u, 0x2000u, 3u, 0x1234u);
    assert(zt_native_menu_vdp_fifo_write(v, 0xAABBu, 0u) == 0u);
    assert(v->fifo_ready[0] == 510u);
    assert(v->fifo_cursor == 1130u); /* seed, three successive bytes */
    zt_native_menu_vdp_fifo_advance(v, 509u);
    assert(!v->vram[0x2000u] && !v->dma_bytes_fill);
    zt_native_menu_vdp_fifo_advance(v, 510u);
    assert(v->fifo_count == 0u && v->dma_fill_active);
    assert(be16(v->vram, 0x2000u) == 0xBBAAu);
    assert(!v->vram[0x2003u] && v->dma_bytes_fill == 0u);
    assert((zt_native_menu_vdp_status_read(v) & 0x0202u) == 0x0202u);
    zt_native_menu_vdp_fifo_advance(v, 809u);
    assert(v->dma_bytes_fill == 0u);
    zt_native_menu_vdp_fifo_advance(v, 810u);
    assert(v->dma_bytes_fill == 1u && v->vram[0x2003u] == 0xAAu);
    assert(v->reg[21] == 0x35u && v->reg[22] == 0x12u);
    assert(v->reg[19] == 2u && (zt_native_menu_vdp_status_read(v) & 2u));
    zt_native_menu_vdp_fifo_advance(v, 970u);
    assert(v->dma_bytes_fill == 2u && v->vram[0x2005u] == 0xAAu);
    assert(v->vram[0x2007u] == 0u);
    zt_native_menu_vdp_fifo_advance(v, 1130u);
    assert(v->dma_bytes_fill == 3u && v->vram[0x2007u] == 0xAAu);
    assert(!v->dma_fill_active && !v->fifo_fill_inflight);
    assert(!(zt_native_menu_vdp_status_read(v) & 2u));
    assert(v->reg[21] == 0x37u && v->reg[22] == 0x12u);
    assert(v->reg[19] == 0u && v->reg[20] == 0u);

    /* Later CPU writes must not use DMA-reserved slots or overtake Fill. */
    setup(v, 0);
    fill(v, 0x21u, 0x3000u, 2u, 0u);
    zt_native_menu_vdp_fifo_write(v, 0x5566u, 0u);
    cmd(v, 1u, 0x3100u);
    zt_native_menu_vdp_fifo_write(v, 0x1234u, 0u);
    assert(v->fifo_ready[0] == 510u && v->fifo_ready[1] == 1450u);
    zt_native_menu_vdp_fifo_advance(v, 969u);
    assert(v->dma_bytes_fill == 1u && v->vram[0x3100u] == 0u);
    zt_native_menu_vdp_fifo_advance(v, 1449u);
    assert(v->dma_bytes_fill == 2u && v->vram[0x3100u] == 0u);
    zt_native_menu_vdp_fifo_advance(v, 1450u);
    assert(be16(v->vram, 0x3100u) == 0x1234u);

    /* H40 has 18 active access slots; 18-byte DMA spans line boundary
     * because the seed consumes two slots before the 18 bytes. */
    setup(v, 1);
    fill(v, 0x21u, 0x6000u, 18u, 0u);
    zt_native_menu_vdp_fifo_write(v, 0xFEEDu, 0u);
    zt_native_menu_vdp_fifo_advance(v, 820u);
    assert(!v->dma_bytes_fill && v->dma_fill_active);
    zt_native_menu_vdp_fifo_advance(v, 3380u);
    assert(v->dma_bytes_fill == 16u && v->dma_fill_active);
    zt_native_menu_vdp_fifo_advance(v, 3772u);
    assert(v->dma_bytes_fill == 17u && v->dma_fill_active);
    zt_native_menu_vdp_fifo_advance(v, 4240u);
    assert(v->dma_bytes_fill == 18u && !v->dma_fill_active);
    assert(v->vram[0x6025u] == 0xFEu);

    /* CRAM and VSRAM use one slot per seed and per transfer. */
    setup(v, 0);
    fill(v, 0x23u, 0x20u, 2u, 0u);
    zt_native_menu_vdp_fifo_write(v, 0x0ABCu, 0u);
    zt_native_menu_vdp_fifo_advance(v, 230u);
    assert(be16(v->cram, 0x20u) == 0x0ABCu && !v->cram[0x22u]);
    zt_native_menu_vdp_fifo_advance(v, 510u);
    assert(v->dma_bytes_fill == 1u);
    zt_native_menu_vdp_fifo_advance(v, 810u);
    assert(v->dma_bytes_fill == 2u && !v->dma_fill_active);
    setup(v, 0);
    fill(v, 0x25u, 0x40u, 2u, 0u);
    zt_native_menu_vdp_fifo_write(v, 0x00A1u, 0u);
    zt_native_menu_vdp_fifo_advance(v, 230u);
    assert(be16(v->vsram, 0x40u) == 0x00A1u && !v->vsram[0x42u]);
    zt_native_menu_vdp_fifo_advance(v, 810u);
    assert(v->dma_bytes_fill == 2u && !v->dma_fill_active);

    /* SAT Y-cache updates on the fill byte's slot, not on seed enqueue. */
    setup(v, 0);
    regw(v, 5u, 0x20u); /* SAT at $4000 */
    fill(v, 0x21u, 0x4000u, 1u, 0u);
    zt_native_menu_vdp_fifo_write(v, 0x7788u, 0u);
    assert(!v->sat_cache_live);
    zt_native_menu_vdp_fifo_advance(v, 510u);
    assert(v->sat_cache_live && v->sat_cache[0][0] == 0x88u);
    assert(v->sat_cache[0][3] == 0u);
    zt_native_menu_vdp_fifo_advance(v, 810u);
    assert(v->sat_cache[0][3] == 0x77u);
    free(v);
    puts("PASS R192: individual H32/H40 DMA Fill slots, CPU FIFO ordering, busy/count, CRAM/VSRAM and SAT");
    return 0;
}
