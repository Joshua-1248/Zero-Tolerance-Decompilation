/* R188: ROM-independent Genesis VDP DMA mode/address/FIFO-data tests.
 * Reference: Genesis Plus GX core/vdp_ctrl.c, vdp_68k_ctrl_w,
 * vdp_68k_data_w_m5, vdp_bus_w, vdp_dma_fill, vdp_dma_copy.
 * This tests logical transfer order; FIFO bus-slot timing remains absent. */
#include "native_menu_vdp.h"
#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void regw(ZTNativeMenuVDP *v, unsigned r, unsigned d) {
    zt_native_menu_vdp_control(v, (uint16_t)(0x8000u | (r << 8u) | d));
}
static void cmd(ZTNativeMenuVDP *v, unsigned code, unsigned address) {
    uint32_t c = ((code & 3u) << 30u) | ((address & 0x3FFFu) << 16u) |
                 ((code & 0x3Cu) << 2u) | ((address >> 14u) & 3u);
    zt_native_menu_vdp_control(v, (uint16_t)(c >> 16u));
    zt_native_menu_vdp_control(v, (uint16_t)c);
    assert(!v->pending);
}
static void dma(ZTNativeMenuVDP *v, unsigned mode, unsigned count,
                unsigned src, unsigned inc) {
    regw(v, 1u, 0x10u); regw(v, 15u, inc);
    regw(v, 19u, count & 255u); regw(v, 20u, count >> 8u);
    regw(v, 21u, src & 255u); regw(v, 22u, (src >> 8u) & 255u);
    regw(v, 23u, ((mode & 3u) << 6u) | ((src >> 16u) & 63u));
}
static uint16_t word(const uint8_t *p, unsigned addr) {
    return (uint16_t)(((unsigned)p[addr] << 8u) | p[addr+1u]);
}
static void test_copy_aliases(ZTNativeMenuVDP *v) {
    /* Mode-5 VRAM Copy needs CD4 set; CD0-CD3 don't affect transfer. */
    const unsigned codes[] = {0x30u, 0x31u, 0x33u, 0x3Fu};
    for (size_t k=0; k<sizeof(codes)/sizeof(codes[0]); ++k) {
        zt_native_menu_vdp_reset(v);
        for(unsigned i=0; i<6u; ++i) v->vram[0x300u+i]=(uint8_t)(0x41u+i);
        dma(v,3u,6u,0x300u,1u);
        cmd(v,codes[k],0x500u);
        for(unsigned i=0; i<6u; ++i) assert(v->vram[0x500u+i]==0x41u+i);
        assert(v->dma_bytes_copy==6u && v->address==0x506u);
        assert(v->reg[19]==0u && v->reg[20]==0u);
    }
}
static void test_fill_seed_advances(ZTNativeMenuVDP *v) {
    zt_native_menu_vdp_reset(v);
    dma(v,2u,3u,0x0000u,2u);
    cmd(v,0x21u,0x100u);
    assert(v->dma_fill_pending);
    zt_native_menu_vdp_data_write(v,0xABCDu);
    assert(v->vram[0x100u]==0xCDu && v->vram[0x101u]==0xABu);
    assert(v->vram[0x103u]==0xABu && v->vram[0x105u]==0xABu && v->vram[0x107u]==0xABu);
    assert(v->vram[0x109u]==0u && v->address==0x108u);
    assert(v->dma_bytes_fill==3u && !v->dma_fill_pending);
    zt_native_menu_vdp_reset(v);
    dma(v,2u,3u,0x0000u,2u);
    cmd(v,0x21u,0xfffcu);
    zt_native_menu_vdp_data_write(v,0x1234u);
    assert(v->vram[0xfffcu]==0x34u && v->vram[0xfffdu]==0x12u);
    assert(v->vram[0xffffu]==0x12u && v->vram[1u]==0x12u && v->vram[3u]==0x12u);
    assert(v->address==4u);
}
static void seed_ring(ZTNativeMenuVDP *v) {
    /* Fill to CRAM/VSRAM uses the next FIFO data slot, which is distinct
     * from the just-written seed word, even without timing emulation. */
    cmd(v,0x01u,0x2000u);
    zt_native_menu_vdp_data_write(v,0x0123u);
    zt_native_menu_vdp_data_write(v,0x0456u);
    zt_native_menu_vdp_data_write(v,0x0789u);
    zt_native_menu_vdp_data_write(v,0x0ABCu);
    assert(v->fifo_index==0u && v->fifo_data[1]==0x0456u);
}
static void test_fill_cram(ZTNativeMenuVDP *v) {
    zt_native_menu_vdp_reset(v);
    seed_ring(v);
    dma(v,2u,3u,0x0123u,2u);
    cmd(v,0x23u,0x78u);
    assert(v->dma_fill_pending);
    zt_native_menu_vdp_data_write(v,0x0EEEu);
    assert(word(v->cram,0x78u)==0x0EEEu);
    assert(word(v->cram,0x7Au)==0x0456u);
    assert(word(v->cram,0x7Cu)==0x0456u);
    assert(word(v->cram,0x7Eu)==0x0456u);
    assert(v->address==0x80u && v->reg[21]==0x26u);
}
static void test_fill_vsram(ZTNativeMenuVDP *v) {
    zt_native_menu_vdp_reset(v);
    seed_ring(v);
    dma(v,2u,3u,0x0000u,2u);
    cmd(v,0x25u,0x4Cu);
    assert(v->dma_fill_pending);
    zt_native_menu_vdp_data_write(v,0x0321u);
    assert(word(v->vsram,0x4Cu)==0x0321u);
    assert(word(v->vsram,0x4Eu)==0x0456u);
    assert(v->address==0x54u);
    for(unsigned i=0; i<0x4Cu; ++i) assert(v->vsram[i]==0u);
}
static void test_invalid_fill(ZTNativeMenuVDP *v) {
    zt_native_menu_vdp_reset(v);
    dma(v,2u,2u,0x0000u,2u);
    cmd(v,0x20u,0x400u);
    assert(v->dma_fill_pending);
    zt_native_menu_vdp_data_write(v,0x1234u);
    assert(v->address==0x406u);
    for(unsigned i=0; i<sizeof(v->vram); i++) assert(v->vram[i]==0u);
}
int main(void) {
    ZTNativeMenuVDP *v=malloc(sizeof(*v)); assert(v);
    test_copy_aliases(v);
    test_fill_seed_advances(v);
    test_fill_cram(v);
    test_fill_vsram(v);
    test_invalid_fill(v);
    free(v);
    puts("PASS R188: copy CD4 aliases, fill seed/increment/wrap, CRAM/VSRAM FIFO sources, invalid commands");
    return 0;
}
