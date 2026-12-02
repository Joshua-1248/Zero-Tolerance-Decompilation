/* R169: ROM-independent logical Genesis Mode-5 DMA and VDP addressing tests.
 * Reference: Charles MacDonald VDP v1.5f section 11, Genesis Plus GX.
 * Not a test of cycle-accurate DMA or FIFO slot scheduling. */
#include "native_menu_vdp.h"
#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void regw(ZTNativeMenuVDP *v, unsigned r, unsigned d) {
    zt_native_menu_vdp_control(v, (uint16_t)(0x8000u | (r << 8u) | d));
}
static void cmd(ZTNativeMenuVDP *v, unsigned command, unsigned address) {
    uint32_t c = ((command & 3u) << 30u) | ((address & 0x3FFFu) << 16u) |
                 ((command & 0x3Cu) << 2u) | ((address >> 14u) & 3u);
    zt_native_menu_vdp_control(v, (uint16_t)(c >> 16u));
    assert(v->pending == 1u);
    zt_native_menu_vdp_control(v, (uint16_t)c);
    assert(v->pending == 0u);
}
static void dma_setup(ZTNativeMenuVDP *v, unsigned mode,
                      unsigned len, unsigned src, unsigned inc) {
    regw(v, 1u, 0x10u);
    regw(v, 15u, inc);
    regw(v, 19u, len & 255u);
    regw(v, 20u, (len >> 8u) & 255u);
    regw(v, 21u, src & 255u);
    regw(v, 22u, (src >> 8u) & 255u);
    regw(v, 23u, ((mode & 3u) << 6u) | ((src >> 16u) & 63u));
}
static uint16_t fake_bus(void *context, uint32_t a) {
    uint32_t *log = context;
    log[(*log)++ + 1u] = a;
    return (uint16_t)((a ^ (a >> 8u)) & 0xffffu);
}
static void empty(ZTNativeMenuVDP *v) {
    zt_native_menu_vdp_reset(v);
    assert(v->reg[15] == 2u);
}
static void test_fill(ZTNativeMenuVDP *v) {
    empty(v);
    dma_setup(v, 2u, 3u, 0x3400u, 2u);
    cmd(v, 0x21u, 0x0100u);
    assert(v->dma_fill_pending && v->dma_bytes_fill == 0u);
    zt_native_menu_vdp_data_write(v, 0xABCDu);
    assert(!v->dma_fill_pending && v->dma_bytes_fill == 3u);
    assert(v->vram[0x100] == 0xCDu);
    assert(v->vram[0x101] == 0xABu);
    assert(v->vram[0x103] == 0xABu);
    assert(v->vram[0x105] == 0xABu);
    /* R188: the seed DATA write increments once before N fill cycles. */
    assert(v->vram[0x107] == 0xABu);
    assert(v->vram[0x102] == 0u && v->vram[0x104] == 0u);
    assert(v->address == 0x0108u);
    assert(v->reg[19] == 0u && v->reg[20] == 0u);
    assert(v->reg[21] == 3u && v->reg[22] == 0x34u);

    empty(v);
    dma_setup(v, 2u, 3u, 0x0000u, 2u);
    cmd(v, 0x21u, 0xFFFCu);
    zt_native_menu_vdp_data_write(v, 0x1234u);
    assert(v->vram[0xFFFC] == 0x34u && v->vram[0xFFFD] == 0x12u);
    assert(v->vram[0xFFFF] == 0x12u && v->vram[0x0001] == 0x12u);
    assert(v->vram[0x0003] == 0x12u);
    assert(v->address == 4u);
    /* Length=0 is a full 65536-byte fill, not an empty operation. */
    empty(v);
    dma_setup(v, 2u, 0u, 0xFFFFu, 1u);
    cmd(v, 0x21u, 0u);
    zt_native_menu_vdp_data_write(v, 0x2A7Bu);
    assert(v->dma_bytes_fill == 65536u && v->address == 1u);
    assert(v->vram[0] == 0x2Au && v->vram[1] == 0x2Au);
}
static void test_copy(ZTNativeMenuVDP *v) {
    empty(v);
    for (unsigned i=0; i<5u; ++i) v->vram[0x120u+i]=(uint8_t)(0x40u+i);
    dma_setup(v, 3u, 5u, 0x0120u, 1u);
    cmd(v, 0x30u, 0x0330u);
    assert(v->dma_bytes_copy==5u && v->address==0x335u);
    for (unsigned i=0; i<5u; ++i) assert(v->vram[0x330u+i] == 0x40u+i);
    assert(v->reg[21] == 0x25u && v->reg[22]==1u);
    empty(v);
    v->vram[0x100] = 0x5au;
    dma_setup(v,3u,4u,0x100u,1u);
    cmd(v,0x30u,0x101u); /* overlapping copy reads newly written bytes */
    for (unsigned i=0;i<5u;i++) assert(v->vram[0x100+i]==0x5au);
    empty(v);
    v->vram[0xfffeu]=0x11u;v->vram[0xffffu]=0x22u;
    v->vram[0]=0x33u;v->vram[1]=0x44u;
    dma_setup(v,3u,4u,0xfffeu,2u);
    cmd(v,0x30u,0xfffcu);
    assert(v->vram[0xfffc]==0x11u && v->vram[0xfffe]==0x22u);
    assert(v->vram[0]==0x33u && v->vram[2]==0x44u);
    assert(v->address==4u);
}
static void test_68k(ZTNativeMenuVDP *v) {
    uint32_t accesses[16]={0};
    empty(v);
    dma_setup(v,0u,4u,0xE1FFFCu>>1u,2u);
    /* Source upper bits are in reg23, not 21/22; set up manually. */
    regw(v,21u,0xFEu);regw(v,22u,0xFFu);regw(v,23u,0x70u);
    cmd(v,0x21u,0x0220u);
    assert(v->dma_68k_pending);
    assert(zt_native_menu_vdp_dma_68k(v,NULL,accesses)==-1);
    assert(v->dma_68k_pending); /* missing callback does not consume request */
    assert(zt_native_menu_vdp_dma_68k(v,fake_bus,accesses)==0);
    assert(accesses[0]==4u);
    assert(accesses[1]==0xE1FFFCu && accesses[2]==0xE1FFFEu);
    assert(accesses[3]==0xE00000u && accesses[4]==0xE00002u);
    assert(v->dma_words_68k==4u && v->address==0x228u);
    for (unsigned i=0;i<4u;i++) {
        uint32_t a=accesses[i+1u];
        uint16_t word=(uint16_t)((a^(a>>8u))&0xffffu);
        assert(v->vram[0x220u+i*2u]==(uint8_t)(word>>8u));
        assert(v->vram[0x221u+i*2u]==(uint8_t)word);
    }
    assert(zt_native_menu_vdp_dma_68k(v,fake_bus,accesses)==0 && accesses[0]==4u);
    /* 68K DMA to CRAM, including 7-bit CRAM address wrap. */
    empty(v);
    memset(accesses,0,sizeof accesses);
    dma_setup(v,0u,2u,0u,2u);
    cmd(v,0x23u,0x007eu);
    assert(zt_native_menu_vdp_dma_68k(v,fake_bus,accesses)==0);
    assert(v->cram[0x7e]==0u && v->cram[0x7f]==0u);
    assert(v->cram[0]==0u && v->cram[1]==2u);
}
static void test_registers(ZTNativeMenuVDP *v) {
    empty(v);
    regw(v,15u,1u);
    cmd(v,3u,0x81u); /* odd CRAM address selects even word */
    zt_native_menu_vdp_data_write(v,0x1234u);
    assert(v->cram[0]==0x12u && v->cram[1]==0x34u);
    empty(v);
    regw(v,15u,2u);
    cmd(v,5u,0x50u); /* beyond 40 accessible VSRAM words */
    zt_native_menu_vdp_data_write(v,0xCAFEu);
    for (unsigned i=0;i<sizeof(v->vsram);i++) assert(v->vsram[i]==0);
    assert(v->address==0x52u);
    cmd(v,5u,0x80u); /* mirror at 0x80 */
    zt_native_menu_vdp_data_write(v,0xCAFEu);
    assert(v->vsram[0]==0xCAu && v->vsram[1]==0xFEu);
    empty(v);
    regw(v,1u,0u); regw(v,23u,0x80u);
    cmd(v,0x21u,0x0200u); /* DMA disabled: ordinary data write */
    assert(!v->dma_fill_pending);
    zt_native_menu_vdp_data_write(v,0x1122u);
    assert(v->vram[0x200]==0x11u && v->vram[0x201]==0x22u);
}
int main(void) {
    ZTNativeMenuVDP *v=malloc(sizeof(*v));
    assert(v);
    test_fill(v); test_copy(v); test_68k(v); test_registers(v);
    free(v);
    puts("PASS R169: VDP DMA fill/copy/68000 transfers, odd CRAM/VSRAM addressing, disabled-mode compatibility");
    return 0;
}
