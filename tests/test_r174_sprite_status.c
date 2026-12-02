#include "native_menu_vdp.h"
#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void word(uint8_t *b, unsigned at, unsigned value) {
    b[at & 65535u] = (uint8_t)(value >> 8);
    b[(at + 1u) & 65535u] = (uint8_t)value;
}
static void sprite(ZTNativeMenuVDP *v,unsigned id,unsigned y,unsigned x,
                   unsigned link,unsigned tile) {
    unsigned at = 0xe000u + id * 8u;
    word(v->vram,at,128u+y);
    v->vram[at+2u]=0;
    v->vram[at+3u]=(uint8_t)link;
    word(v->vram,at+4u,tile);
    word(v->vram,at+6u,128u+x);
}
static void base(ZTNativeMenuVDP *v) {
    zt_native_menu_vdp_reset(v);
    v->reg[5]=0x70u; /* sprite table at $E000 */
    v->reg[1]=0x44u; /* Mode 5, active display */
    memset(v->vram+32,0x11,32); /* tile 1, every pixel opaque */
}
int main(void) {
    ZTNativeMenuVDP *v=calloc(1,sizeof(*v));
    assert(v);
    assert(zt_native_menu_vdp_status_read(v)==0x3600u);
    zt_native_menu_vdp_vblank(v);
    assert(zt_native_menu_vdp_status_read(v)&0x80u);
    assert(zt_native_menu_vdp_status_read(v)&0x80u);
    zt_native_menu_vdp_vint_ack(v);
    assert(!(zt_native_menu_vdp_status_read(v)&0x80u));

    /* Overlapping *opaque* sprite pixels flag a collision, regardless of
     * background/priority; each status read clears the sticky flag. */
    base(v);
    sprite(v,0,20,10,1,1);
    sprite(v,1,20,14,0,1);
    v->reg[1] &= (uint8_t)~0x40u;
    zt_native_menu_vdp_scan_sprites(v,21);
    assert(v->sprite_next_line==21);
    assert(!(zt_native_menu_vdp_status_read(v)&0x20u));
    v->reg[1] |= 0x40u;
    zt_native_menu_vdp_scan_sprites(v,20);
    assert(!(zt_native_menu_vdp_status_read(v)&0x20u));
    zt_native_menu_vdp_scan_sprites(v,21);
    assert(!(zt_native_menu_vdp_status_read(v)&0x20u));
    zt_native_menu_vdp_scan_sprites(v,22);
    assert(zt_native_menu_vdp_status_read(v)&0x20u);
    assert(!(zt_native_menu_vdp_status_read(v)&0x20u));
    zt_native_menu_vdp_scan_sprites(v,22);
    assert(!(zt_native_menu_vdp_status_read(v)&0x20u));
    zt_native_menu_vdp_scan_sprites(v,23);
    assert(zt_native_menu_vdp_status_read(v)&0x20u);
    /* Sprite priority does not disable collision detection. */
    base(v);
    sprite(v,0,20,10,1,0x8001u);
    sprite(v,1,20,14,0,1);
    zt_native_menu_vdp_scan_sprites(v,21);
    assert(zt_native_menu_vdp_status_read(v)&0x20u);
    /* Transparent pixels are not collisions, even when boxes overlap. */
    base(v);
    sprite(v,0,20,10,1,1);
    sprite(v,1,20,10,0,2); /* tile 2 is transparent */
    zt_native_menu_vdp_scan_sprites(v,28);
    assert(!(zt_native_menu_vdp_status_read(v)&0x20u));

    /* 32-cell overflow: 17th on-line sprite, not the 16th. */
    base(v);
    for (unsigned i=0;i<16;i++) sprite(v,i,30,2,i==15?0:i+1,1);
    zt_native_menu_vdp_scan_sprites(v,31);
    assert(!(zt_native_menu_vdp_status_read(v)&0x40u));
    base(v);
    for (unsigned i=0;i<17;i++) sprite(v,i,30,2,i==16?0:i+1,1);
    zt_native_menu_vdp_scan_sprites(v,31);
    assert(zt_native_menu_vdp_status_read(v)&0x40u);
    assert(!(zt_native_menu_vdp_status_read(v)&0x40u));
    /* 40-cell overflow: 21st on-line sprite, not the 20th. */
    base(v); v->reg[12]=1;
    for (unsigned i=0;i<20;i++) sprite(v,i,30,2,i==19?0:i+1,1);
    zt_native_menu_vdp_scan_sprites(v,31);
    assert(!(zt_native_menu_vdp_status_read(v)&0x40u));
    base(v); v->reg[12]=1;
    for (unsigned i=0;i<21;i++) sprite(v,i,30,2,i==20?0:i+1,1);
    zt_native_menu_vdp_scan_sprites(v,31);
    assert(zt_native_menu_vdp_status_read(v)&0x40u);

    /* VBlank finalizes scanline status and begins next frame; status reads
     * do not retroactively rescan a previously handled line. */
    base(v);
    sprite(v,0,20,10,1,1); sprite(v,1,20,10,0,1);
    zt_native_menu_vdp_vblank(v);
    assert((zt_native_menu_vdp_status_read(v)&0xA0u)==0xA0u);
    assert(zt_native_menu_vdp_status_read(v)==0x3680u);
    zt_native_menu_vdp_vint_ack(v);
    assert(zt_native_menu_vdp_status_read(v)==0x3600u);
    free(v);
    puts("PASS R174 sprite collision, overflow, status clearing and VINT ack");
    return 0;
}
