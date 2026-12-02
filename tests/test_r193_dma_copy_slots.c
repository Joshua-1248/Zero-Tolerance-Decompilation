/* R193: Mode-5 VRAM Copy uses two access slots per byte; data is read live. */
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
    regw(v, 15u, 1u);
    zt_native_menu_vdp_fifo_enable(v);
}
static void start(ZTNativeMenuVDP *v, unsigned code, unsigned dst,
                  unsigned src, unsigned len, uint64_t now) {
    regw(v, 19u, len & 255u);
    regw(v, 20u, (len >> 8u) & 255u);
    regw(v, 21u, src & 255u);
    regw(v, 22u, (src >> 8u) & 255u);
    regw(v, 23u, 0xC0u);
    cmd(v, code, dst);
    assert(v->dma_copy_pending && !v->dma_copy_active);
    zt_native_menu_vdp_dma_copy_start(v, now);
    assert(!v->dma_copy_pending && v->dma_copy_active);
}
int main(void) {
    ZTNativeMenuVDP *v = calloc(1, sizeof(*v)); assert(v);
    setup(v, 0);
    v->vram[0x100] = 0x4A; v->vram[0x101] = 0x5B; v->vram[0x102] = 0x6C;
    start(v, 0x30u, 0x2000u, 0x100u, 3u, 0u);
    assert(!v->vram[0x2000] && !v->dma_bytes_copy);
    assert(v->dma_copy_ready == 230u && v->fifo_cursor == 1450u);
    assert((zt_native_menu_vdp_status_read(v) & 0x0202u) == 0x0202u);
    zt_native_menu_vdp_fifo_advance(v, 509u);
    assert(!v->dma_bytes_copy);
    zt_native_menu_vdp_fifo_advance(v, 510u);
    assert(v->dma_bytes_copy == 1u && v->vram[0x2000] == 0x4Au);
    assert(v->reg[21] == 0x01u && v->reg[22] == 0x01u);
    assert(v->reg[19] == 2u && v->dma_copy_active);
    zt_native_menu_vdp_fifo_advance(v, 969u);
    assert(v->dma_bytes_copy == 1u && !v->vram[0x2001]);
    zt_native_menu_vdp_fifo_advance(v, 970u);
    assert(v->dma_bytes_copy == 2u && v->vram[0x2001] == 0x5Bu);
    assert(v->reg[19] == 1u);
    zt_native_menu_vdp_fifo_advance(v, 1450u);
    assert(v->dma_bytes_copy == 3u && v->vram[0x2002] == 0x6Cu);
    assert(v->reg[19] == 0u && v->reg[20] == 0u);
    assert(v->reg[21] == 0x03u && v->reg[22] == 0x01u);
    assert(v->address == 0x2003u && !v->dma_copy_active);
    assert(!(zt_native_menu_vdp_status_read(v) & 2u));

    /* Every transfer re-reads the VRAM source, so overlap propagates
     * like a forward byte-by-byte hardware copy, not memmove. */
    setup(v, 0);
    v->vram[0x100u] = 0x7Au; v->vram[0x101u] = 0x55u;
    v->vram[0x102u] = 0x66u; v->vram[0x103u] = 0x77u;
    start(v, 0x3Fu, 0x101u, 0x100u, 4u, 0u); /* alias of copy */
    zt_native_menu_vdp_fifo_advance(v, 1770u);
    assert(v->vram[0x101u] == 0x7Au && v->vram[0x102u] == 0x7Au);
    assert(v->vram[0x103u] == 0x7Au && v->vram[0x104u] == 0x7Au);

    /* Copy must not overtake accepted FIFO writes; later writes wait for
     * the copy's reserved read+write slots. */
    setup(v, 0);
    regw(v, 15u, 2u);
    cmd(v, 0x01u, 0x3000u);
    zt_native_menu_vdp_fifo_write(v, 0x1234u, 0u);
    v->vram[0x100u] = 0xA7;
    start(v, 0x30u, 0x3100u, 0x100u, 1u, 0u);
    assert(v->dma_copy_ready == 810u);
    cmd(v, 0x01u, 0x3200u);
    zt_native_menu_vdp_fifo_write(v, 0x5566u, 0u);
    assert(v->fifo_ready[1] == 1450u);
    zt_native_menu_vdp_fifo_advance(v, 510u);
    assert(v->vram[0x3000u] == 0x12u && v->vram[0x3001u] == 0x34u);
    assert(!v->vram[0x3100u] && !v->vram[0x3200u]);
    zt_native_menu_vdp_fifo_advance(v, 970u);
    assert(v->vram[0x3100u] == 0xA7u && !v->vram[0x3200u]);
    zt_native_menu_vdp_fifo_advance(v, 1450u);
    assert(v->vram[0x3200u] == 0x55u && v->vram[0x3201u] == 0x66u);

    /* Active H32 sustains eight copy bytes per scanline (16 accesses). */
    setup(v, 0);
    for (unsigned i=0;i<9;i++) v->vram[0x100u+i] = (uint8_t)(i+1u);
    start(v, 0x30u, 0x4100u, 0x100u, 9u, 0u);
    zt_native_menu_vdp_fifo_advance(v, 3370u);
    assert(v->dma_bytes_copy == 8u && v->dma_copy_active);
    assert(!v->vram[0x4108u]);
    zt_native_menu_vdp_fifo_advance(v, 3930u); /* line 1 slot 510 */
    assert(v->dma_bytes_copy == 9u && !v->dma_copy_active);
    assert(v->vram[0x4108u] == 9u);

    /* H40 offers nine copy bytes per active line. */
    setup(v, 1);
    for (unsigned i=0;i<10;i++) v->vram[0x100u+i] = (uint8_t)(i+1u);
    start(v, 0x30u, 0x5100u, 0x100u, 10u, 0u);
    zt_native_menu_vdp_fifo_advance(v, 3380u);
    assert(v->dma_bytes_copy == 9u && !v->vram[0x5109u]);
    zt_native_menu_vdp_fifo_advance(v, 4240u); /* next line slot 820 */
    assert(v->dma_bytes_copy == 10u && v->vram[0x5109u] == 10u);

    /* Source and destination addresses wrap. An increment of zero keeps
     * writing the same byte while the source always advances. */
    setup(v, 0);
    regw(v, 15u, 0u);
    v->vram[0xFFFFu]=0x9Au; v->vram[0]=0xBCu;
    start(v, 0x30u, 0x6000u, 0xFFFFu, 2u, 0u);
    zt_native_menu_vdp_fifo_advance(v, 970u);
    assert(v->vram[0x6000u] == 0xBCu);
    assert(v->reg[21] == 1u && v->reg[22] == 0u);

    /* Timed Copy updates SAT cached Y bytes only on its drain slot. */
    setup(v, 0);
    regw(v, 5u, 0x20u); /* SAT starts at $4000 */
    v->vram[0x100u] = 0x8Eu;
    start(v, 0x30u, 0x4000u, 0x100u, 1u, 0u);
    assert(!v->sat_cache_live);
    zt_native_menu_vdp_fifo_advance(v, 509u);
    assert(!v->sat_cache_live);
    zt_native_menu_vdp_fifo_advance(v, 510u);
    assert(v->sat_cache_live && v->sat_cache[0][0] == 0x8Eu);

    /* Source must be read on the first access slot and latched for the
     * second. A later VRAM change must not alter the already-read byte. */
    setup(v, 0);
    v->vram[0x120u] = 0x11u;
    start(v, 0x30u, 0x5200u, 0x120u, 1u, 0u);
    v->vram[0x120u] = 0x9Bu; /* after command, before read slot */
    zt_native_menu_vdp_fifo_advance(v, 230u);
    assert(v->dma_copy_phase == 1u && !v->vram[0x5200u]);
    v->vram[0x120u] = 0xE6u; /* after read slot, before write slot */
    zt_native_menu_vdp_fifo_advance(v, 509u);
    assert(!v->vram[0x5200u] && v->dma_copy_active);
    zt_native_menu_vdp_fifo_advance(v, 510u);
    assert(v->vram[0x5200u] == 0x9Bu && !v->dma_copy_active);

    /* CPU's fifth DATA-port write stalls for the first free FIFO entry,
     * even if a previously accepted DMA Copy has reserved the slots. */
    setup(v, 0);
    v->vram[0x120u] = 0x6Cu;
    start(v, 0x30u, 0x5400u, 0x120u, 8u, 0u);
    cmd(v, 1u, 0x6000u);
    for (unsigned i=0u;i<4u;i++)
        assert(zt_native_menu_vdp_fifo_write(v, (uint16_t)(0x1010u+i), 0u) == 0u);
    assert(v->fifo_count == 4u);
    uint64_t oldest = v->fifo_ready[v->fifo_head];
    uint64_t accepted = zt_native_menu_vdp_fifo_write(v, 0x77AAu, 0u);
    assert(accepted == oldest);
    assert(accepted > 3420u && v->fifo_stalls == 1u);
    zt_native_menu_vdp_fifo_advance(v, v->fifo_cursor);
    assert(v->dma_bytes_copy == 8u && v->fifo_count == 0u);

    /* Copy scheduled late in VBlank crosses the 262-line NTSC boundary.
     * Its CPU-visible state must not reset with the field counter. */
    setup(v, 0);
    v->vram[0x130u] = 0xE7u;
    uint64_t frame = UINT64_C(262) * UINT64_C(3420);
    start(v, 0x30u, 0x5500u, 0x130u, 1u, frame - 5u);
    assert(v->dma_copy_ready >= frame);
    zt_native_menu_vdp_fifo_advance(v, v->dma_copy_ready - 1u);
    assert(!v->vram[0x5500u] && v->dma_copy_active);
    zt_native_menu_vdp_fifo_advance(v, v->dma_copy_ready);
    assert(v->dma_copy_phase == 1u && !v->vram[0x5500u]);
    zt_native_menu_vdp_fifo_advance(v, v->dma_copy_ready);
    assert(v->vram[0x5500u] == 0xE7u && !v->dma_copy_active);

    /* Untimed legacy fixtures still perform immediate sequential copies.
     * Their original DMA behavior is not rewritten by the timed path. */
    zt_native_menu_vdp_reset(v);
    regw(v, 1u, 0x54u);
    v->vram[0x180u] = 0xF3u;
    regw(v, 19u, 1u); regw(v, 20u, 0u);
    regw(v, 21u, 0x80u); regw(v, 22u, 1u); regw(v, 23u, 0xC0u);
    cmd(v, 0x30u, 0x5600u);
    assert(v->vram[0x5600u] == 0xF3u && !v->dma_copy_active);

    /* The original DMA length register's zero value means 65536 bytes.
     * Reserving that many slots must not overflow clocks or counters. */
    setup(v, 0);
    v->vram[0x180u] = 0xCCu;
    start(v, 0x30u, 0x7000u, 0x180u, 0u, 0u);
    assert(v->dma_copy_remaining == 65536u);
    zt_native_menu_vdp_fifo_advance(v, v->fifo_cursor);
    assert(v->dma_bytes_copy == 65536u && !v->dma_copy_active);
    assert(v->reg[19] == 0u && v->reg[20] == 0u);

    free(v);
    puts("PASS R193: scheduled H32/H40 VRAM Copy, DMA busy, CPU FIFO, overlap, wrap, frame boundary, SAT and 65536-byte length");
    return 0;
}
