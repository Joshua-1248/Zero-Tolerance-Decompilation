/* R191: timed DMA Fill seed waits for its FIFO access slot, and must
 * follow earlier queued writes. These are synthetic VDP bus tests. */
#include "native_menu_vdp.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>

static void regw(ZTNativeMenuVDP *v, unsigned r, unsigned d) {
    zt_native_menu_vdp_control(v, (uint16_t)(0x8000u | (r << 8u) | d));
}
static void cmd(ZTNativeMenuVDP *v, unsigned code, unsigned addr) {
    zt_native_menu_vdp_control(v, (uint16_t)(((code & 3u) << 14u) | (addr & 0x3FFFu)));
    zt_native_menu_vdp_control(v, (uint16_t)(((code & 0x3Cu) << 2u) | ((addr >> 14u) & 3u)));
}
static void setup(ZTNativeMenuVDP *v) {
    zt_native_menu_vdp_reset(v);
    regw(v, 1u, 0x54u); /* DMA and active display */
    regw(v, 15u, 2u);
    zt_native_menu_vdp_fifo_enable(v);
}
static void fill(ZTNativeMenuVDP *v, unsigned code, unsigned addr,
                 unsigned length, unsigned src) {
    regw(v, 19u, length & 255u); regw(v, 20u, (length >> 8u) & 255u);
    regw(v, 21u, src & 255u); regw(v, 22u, (src >> 8u) & 255u);
    regw(v, 23u, 0x80u); /* DMA Fill */
    cmd(v, code, addr);
    assert(v->dma_fill_pending);
}
static unsigned be16(const uint8_t *bytes, unsigned off) {
    return ((unsigned)bytes[off] << 8u) | bytes[off+1u];
}
int main(void) {
    ZTNativeMenuVDP *v = calloc(1, sizeof(*v)); assert(v);
    /* An earlier FIFO write to the same address must complete before Fill.
     * R190 fails this assertion: it applies Fill immediately at seed time. */
    setup(v);
    cmd(v, 1u, 0x3000u);
    assert(zt_native_menu_vdp_fifo_write(v, 0x1122u, 0u) == 0u);
    fill(v, 0x21u, 0x3000u, 2u, 0x1234u);
    assert(zt_native_menu_vdp_fifo_write(v, 0xAABBu, 0u) == 0u);
    assert(v->address == 0x3006u);
    assert(v->fifo_count == 2u && v->fifo_ready[v->fifo_head] == 510u);
    assert(v->vram[0x3000u] == 0u && v->dma_bytes_fill == 0u);
    assert(!v->dma_fill_pending && v->fifo_fill_inflight == 1u);
    assert(zt_native_menu_vdp_status_read(v) & 2u);
    zt_native_menu_vdp_fifo_advance(v, 510u);
    assert(be16(v->vram, 0x3000u) == 0x1122u && v->dma_bytes_fill == 0u);
    zt_native_menu_vdp_fifo_advance(v, 969u);
    assert(be16(v->vram, 0x3000u) == 0x1122u);
    zt_native_menu_vdp_fifo_advance(v, 970u);
    assert(v->vram[0x3000u] == 0xBBu && v->vram[0x3001u] == 0xAAu);
    assert(v->vram[0x3003u] == 0u && v->vram[0x3005u] == 0u);
    assert(v->dma_bytes_fill == 0u && v->fifo_fill_inflight);
    zt_native_menu_vdp_fifo_advance(v, 1130u);
    assert(v->vram[0x3003u] == 0xAAu && v->vram[0x3005u] == 0u);
    assert(v->dma_bytes_fill == 1u && v->fifo_fill_inflight);
    zt_native_menu_vdp_fifo_advance(v, 1450u);
    assert(v->vram[0x3005u] == 0xAAu);
    assert(v->dma_bytes_fill == 2u && !v->fifo_fill_inflight);
    assert(!(zt_native_menu_vdp_status_read(v) & 2u));
    assert(v->reg[21] == 0x36u && v->reg[22] == 0x12u);

    /* The seed address, autoincrement and length are accepted before the
     * drain; subsequent register writes cannot redirect the transaction. */
    setup(v);
    fill(v, 0x21u, 0x3100u, 3u, 0u);
    zt_native_menu_vdp_fifo_write(v, 0x1234u, 0u);
    assert(v->address == 0x3108u);
    regw(v, 15u, 8u);
    cmd(v, 1u, 0x3700u);
    zt_native_menu_vdp_fifo_advance(v, 509u);
    assert(v->vram[0x3100u] == 0u);
    zt_native_menu_vdp_fifo_advance(v, 510u);
    assert(v->vram[0x3100u] == 0x34u && v->vram[0x3101u] == 0x12u);
    assert(v->vram[0x3103u] == 0u && v->vram[0x3105u] == 0u);
    zt_native_menu_vdp_fifo_advance(v, 1130u);
    assert(v->vram[0x3103u] == 0x12u && v->vram[0x3105u] == 0x12u && v->vram[0x3107u] == 0x12u);
    assert(v->vram[0x3109u] == 0u && v->vram[0x3700u] == 0u);

    /* The CRAM/VSRAM fill data word comes from the next ring slot, NOT
     * from the newly accepted seed word. The latch is snapshotted. */
    setup(v);
    cmd(v, 1u, 0x2000u);
    zt_native_menu_vdp_fifo_write(v, 0x0101u, 0u);
    zt_native_menu_vdp_fifo_write(v, 0x0456u, 0u);
    zt_native_menu_vdp_fifo_write(v, 0x0707u, 0u);
    zt_native_menu_vdp_fifo_write(v, 0x0A0Au, 0u);
    /* Drain queue before next fixture so the ring contents remain but
     * no earlier transfer consumes an active-access slot. */
    zt_native_menu_vdp_fifo_advance(v, 4000u);
    assert(v->fifo_index == 0u && v->fifo_data[1] == 0x0456u);
    fill(v, 0x23u, 0x78u, 2u, 0x0010u);
    assert(zt_native_menu_vdp_fifo_write(v, 0x0EEEu, 4000u) == 4000u);
    uint64_t at = v->fifo_ready[v->fifo_head];
    assert(at > 4000u);
    assert(v->cram[0x78u] == 0u && v->dma_bytes_fill == 0u);
    zt_native_menu_vdp_fifo_advance(v, at-1u);
    assert(v->cram[0x78u] == 0u);
    zt_native_menu_vdp_fifo_advance(v, at);
    assert(be16(v->cram, 0x78u) == 0x0EEEu);
    assert(be16(v->cram, 0x7Au) == 0u && be16(v->cram, 0x7Cu) == 0u);
    zt_native_menu_vdp_fifo_advance(v, 8000u);
    assert(be16(v->cram, 0x7Au) == 0x0456u && be16(v->cram, 0x7Cu) == 0x0456u);
    assert(v->dma_bytes_fill == 2u);

    setup(v);
    fill(v, 0x25u, 0x4Cu, 2u, 0x0000u);
    assert(zt_native_menu_vdp_fifo_write(v, 0x0321u, 0u) == 0u);
    assert(v->vsram[0x4Cu] == 0u && v->dma_bytes_fill == 0u);
    zt_native_menu_vdp_fifo_advance(v, 229u);
    assert(v->vsram[0x4Cu] == 0u);
    zt_native_menu_vdp_fifo_advance(v, 230u);
    assert(be16(v->vsram, 0x4Cu) == 0x0321u);
    assert(be16(v->vsram, 0x4Eu) == 0u);
    zt_native_menu_vdp_fifo_advance(v, 810u);
    assert(v->dma_bytes_fill == 2u);

    /* Invalid Fill destination still progresses address and DMA registers,
     * without spuriously writing into any of the video RAM arrays. */
    setup(v);
    fill(v, 0x20u, 0x400u, 2u, 0u);
    zt_native_menu_vdp_fifo_write(v, 0xFFFFu, 0u);
    assert(v->address == 0x406u && v->dma_bytes_fill == 0u);
    zt_native_menu_vdp_fifo_advance(v, 510u);
    assert(v->dma_bytes_fill == 0u && v->vram[0x400u] == 0u);
    zt_native_menu_vdp_fifo_advance(v, 970u);
    assert(v->dma_bytes_fill == 2u && v->vram[0x400u] == 0u);

    free(v);
    puts("PASS R191: deferred DMA Fill seed FIFO order, latch, captured destination, CRAM/VSRAM and busy");
    return 0;
}
