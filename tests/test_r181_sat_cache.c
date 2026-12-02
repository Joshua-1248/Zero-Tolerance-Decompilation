/* R181: Genesis Mode-5 SAT write-through Y/size/link cache.
 * Original VDP data and DMA transfers populate cache; X/pattern remain live.
 * Synthetic direct-VRAM fixture initialization is deliberately supported. */
#include "native_menu_vdp.h"
#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void be16(uint8_t *b, unsigned a, unsigned v) {
    b[a & 65535u]=(uint8_t)(v>>8u);
    b[(a+1u)&65535u]=(uint8_t)v;
}
static void sprite(ZTNativeMenuVDP *v, unsigned i, unsigned y,
                   unsigned x, unsigned link) {
    unsigned a=0xe000u+i*8u;
    be16(v->vram,a,128u+y);
    v->vram[a+2u]=0u;
    v->vram[a+3u]=(uint8_t)link;
    be16(v->vram,a+4u,1u);
    be16(v->vram,a+6u,128u+x);
}
static void vram_cmd(ZTNativeMenuVDP *v, unsigned addr, unsigned code) {
    zt_native_menu_vdp_control(v,(uint16_t)(((code&3u)<<14u)|(addr&0x3fffu)));
    zt_native_menu_vdp_control(v,(uint16_t)(((addr>>14u)&3u)|((code&0x3cu)<<2u)));
}
static void vram_write(ZTNativeMenuVDP *v, unsigned a, unsigned data) {
    vram_cmd(v,a,1u);
    zt_native_menu_vdp_data_write(v,(uint16_t)data);
}
static int collision(ZTNativeMenuVDP *v) {
    zt_native_menu_vdp_vblank(v); /* finish and restart scan progression */
    (void)zt_native_menu_vdp_status_read(v); /* clear prior collisions */
    zt_native_menu_vdp_scan_sprites(v,21u);
    return (zt_native_menu_vdp_status_read(v)&0x20u)!=0;
}
static uint16_t bus_word(void *ctx, uint32_t address) {
    (void)address;
    return *(const uint16_t *)ctx;
}
int main(void) {
    ZTNativeMenuVDP *v=calloc(1,sizeof(*v));
    assert(v);
    zt_native_menu_vdp_reset(v);
    v->reg[1]=0x44u;
    v->reg[5]=0x70u; /* SAT $E000 */
    memset(v->vram+32u,0x11,32u); /* opaque sprite pattern */
    sprite(v,0u,20u,12u,1u);
    sprite(v,1u,20u,14u,0u);
    assert(!v->sat_cache_live);
    assert(collision(v));

    /* A real 68000 VDP-port write activates the internal SAT cache. */
    vram_write(v,0xe000u,148u);
    assert(v->sat_cache_live);
    assert(v->sat_cache[0][0]==0u && v->sat_cache[0][1]==148u);
    assert(v->sat_cache[0][3]==1u);
    assert(v->sat_cache[1][1]==148u);
    assert(collision(v));

    /* Directly mutating VRAM cannot change cached Y or link. The original
     * hardware reads these from its internal SAT cache, not live VRAM. */
    be16(v->vram,0xe008u,228u); /* raw sprite #1 Y = 100 */
    v->vram[0xe003u]=0u;        /* remove sprite #0 link in live VRAM */
    assert(collision(v));
    assert(v->sat_cache[1][1]==148u && v->sat_cache[0][3]==1u);

    /* X position and pattern attributes are still fetched from live VRAM. */
    be16(v->vram,0xe00eu,250u); /* sprite #1 X = 122 */
    assert(!collision(v));
    be16(v->vram,0xe00eu,142u); /* sprite #1 X = 14 */
    assert(collision(v));

    /* A CPU write to the size/link word must update the internal cache. */
    vram_write(v,0xe002u,0u);
    assert(v->sat_cache[0][3]==0u);
    assert(!collision(v));
    vram_write(v,0xe002u,1u);
    assert(collision(v));

    /* 68000-source DMA goes through the same write-through cache. */
    v->reg[1]|=0x10u; /* DMA enable */
    v->reg[19]=1u; v->reg[20]=0u;
    v->reg[21]=v->reg[22]=v->reg[23]=0u;
    vram_cmd(v,0xe008u,0x21u); /* VRAM write plus DMA */
    assert(v->dma_68k_pending);
    uint16_t far_y=228u;
    assert(zt_native_menu_vdp_dma_68k(v,bus_word,&far_y)==0);
    assert(v->sat_cache[1][1]==228u);
    assert(!collision(v));

    /* DMA VRAM copy also updates cached sprite fields byte-for-byte. */
    v->vram[0x0100u]=148u;
    v->reg[15]=1u;
    v->reg[19]=1u;v->reg[20]=0u;
    v->reg[21]=0u;v->reg[22]=1u;v->reg[23]=0xc0u;
    vram_cmd(v,0xe009u,0x30u);
    assert(v->sat_cache[1][1]==148u);
    assert(collision(v));

    /* Fill also writes the SAT through the cache, including the seed byte. */
    v->reg[15]=2u;
    v->reg[19]=1u;v->reg[20]=0u;v->reg[23]=0x80u;
    vram_cmd(v,0xe009u,0x21u);
    assert(v->dma_fill_pending);
    zt_native_menu_vdp_data_write(v,0x0094u);
    assert(v->vram[0xe009u]==0x94u && v->sat_cache[1][1]==0x94u);

    free(v);
    puts("PASS R181: SAT internal Y/size/link cache, live X/attr, CPU writes, 68K DMA, copy, fill");
    return 0;
}
