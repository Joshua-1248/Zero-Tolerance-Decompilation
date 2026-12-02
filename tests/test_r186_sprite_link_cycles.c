/* R186: Genesis Mode-5 SAT links can cycle. The VDP follows at most
 * 64 entries in H32 / 80 in H40; it does not stop on revisiting an
 * entry. Synthetic fixtures; no game-ROM data or art is distributed.
 * Reference: Kabuto's Mega Drive Hardware Notes, SAT link traversal,
 * and Genesis Plus GX core/vdp_render.c, parse_satb_m5(). */
#include "native_menu_vdp.h"
#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void put16(uint8_t *mem, unsigned address, unsigned value) {
    mem[address & 65535u]=(uint8_t)(value >> 8u);
    mem[(address+1u)&65535u]=(uint8_t)value;
}

static void set_sprite(ZTNativeMenuVDP *v, unsigned index,
                       unsigned y, unsigned x, unsigned next) {
    unsigned address=0x4000u + index*8u;
    put16(v->vram,address,y);
    v->vram[address+2u]=0u; /* 8x8 normally; 8x16 IM2. */
    v->vram[address+3u]=(uint8_t)next;
    put16(v->vram,address+4u,0x8001u); /* Opaque high-priority sprite tile. */
    put16(v->vram,address+6u,x);
}

static void run(unsigned h40, unsigned im2) {
    ZTNativeMenuVDP *v=(ZTNativeMenuVDP *)calloc(1,sizeof(*v));
    uint32_t frame[24];
    uint16_t status;
    unsigned origin=im2?256u:128u;
    assert(v);
    zt_native_menu_vdp_reset(v);
    v->reg[1]=0x44u; /* Mode 5, display enabled. */
    v->reg[5]=0x20u; /* SAT $4000. */
    v->reg[12]=(uint8_t)(h40 | (im2 ? 0x06u : 0u));
    put16(v->cram,2u,0x000eu);
    memset(v->vram+(im2?64u:32u),0x11,im2?64u:32u);

    /* First sprite refers to sprite 1, which references itself forever.
     * Both sprites are on line 0. Hardware revisits index 1 until the
     * per-line count exceeds 16/20, latching SOVR; duplicates overlap,
     * also latching SCOL. A visited[] guard incorrectly avoids both. */
    set_sprite(v,0u,origin,128u,1u);
    set_sprite(v,1u,origin,128u,1u);
    assert(zt_native_menu_vdp_frame(v,frame,24u,24u,1u)==0);
    for (unsigned x=0;x<8u;x++) assert(frame[x]==0xffff0000u);
    for (unsigned x=8u;x<24u;x++) assert(frame[x]==0xff000000u);
    zt_native_menu_vdp_scan_sprites(v,1u);
    status=zt_native_menu_vdp_status_read(v);
    if ((status & 0x0060u)!=0x0060u) {
        fprintf(stderr,"R186 cycle H40=%u IM2=%u status=%04X (expected SCOL + SOVR)\n",
                h40,im2,status);
        abort();
    }
    /* Read-to-clear flags, but repeated frame drawing is pure. */
    assert((zt_native_menu_vdp_status_read(v)&0x0060u)==0u);

    /* Hardware link 0 is a terminal marker; no phantom repeats. */
    v->sprite_next_line=0u;
    set_sprite(v,0u,origin,128u,1u);
    set_sprite(v,1u,origin,152u,0u);
    zt_native_menu_vdp_scan_sprites(v,1u);
    assert((zt_native_menu_vdp_status_read(v)&0x0060u)==0u);

    /* Two-entry loop, 1 -> 2 -> 1: a second cycle topology must
     * likewise repeat and exhaust the hardware's on-line sprite count. */
    v->sprite_next_line=0u;
    set_sprite(v,0u,origin,128u,1u);
    set_sprite(v,1u,origin,144u,2u);
    set_sprite(v,2u,origin,160u,1u);
    zt_native_menu_vdp_scan_sprites(v,1u);
    assert((zt_native_menu_vdp_status_read(v)&0x0060u)==0x0060u);

    /* Out-of-range links terminate normally, not as a wrapped index. */
    v->sprite_next_line=0u;
    set_sprite(v,0u,origin,128u,h40 ? 80u : 64u);
    zt_native_menu_vdp_scan_sprites(v,1u);
    assert((zt_native_menu_vdp_status_read(v)&0x0060u)==0u);

    /* Off-line cycles must still terminate after the finite traversal
     * bound and must not assert a per-line overflow. */
    v->sprite_next_line=0u;
    set_sprite(v,0u,origin+32u,128u,1u);
    set_sprite(v,1u,origin+32u,128u,1u);
    zt_native_menu_vdp_scan_sprites(v,1u);
    assert((zt_native_menu_vdp_status_read(v)&0x0060u)==0u);
    free(v);
}

int main(void) {
    for (unsigned h40=0;h40<2u;h40++)
        for (unsigned im2=0;im2<2u;im2++) run(h40,im2);
    puts("PASS R186 cyclic SAT links, traversal limits, SCOL/SOVR, H32/H40, IM2");
    return 0;
}
