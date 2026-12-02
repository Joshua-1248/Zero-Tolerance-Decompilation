#include "native_menu_vdp.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static uint32_t make_command(uint16_t addr, uint8_t code) {
    return ((uint32_t)(0x0000u | (addr & 0x3FFFu) | ((code & 3u) << 14u)) << 16u)
         | ((addr >> 14u) & 3u) | ((uint32_t)(code & 0x3Cu) << 2u);
}
int main(void) {
    ZTNativeMenuVDP *v = calloc(1u,sizeof(*v));
    uint32_t image[16];
    assert(v);
    zt_native_menu_vdp_reset(v);
    assert(v->reg[15] == 2u);
    /* Write original 68000 register and VRAM control sequences. */
    zt_native_menu_vdp_control(v, 0x8F04u);
    assert(v->reg[15] == 4u);
    zt_native_menu_vdp_write32(v, 0xC00004u, make_command(0x1234u,1u));
    zt_native_menu_vdp_write32(v, 0xC00000u, 0x11223344u);
    assert(v->vram[0x1234u]==0x11u && v->vram[0x1235u]==0x22u);
    assert(v->vram[0x1238u]==0x33u && v->vram[0x1239u]==0x44u);
    assert(v->address==0x123cu);
    /* Real command used by original menu graphics to fill CRAM. */
    zt_native_menu_vdp_control(v,0x8F02u);
    zt_native_menu_vdp_write32(v,0xC00004u,0xC0000000u);
    zt_native_menu_vdp_write32(v,0xC00000u,0x0EEE000Eu);
    assert(v->cram[0]==0x0eu && v->cram[1]==0xeeu);
    assert(v->cram[2]==0x00u && v->cram[3]==0x0eu);
    /* CRAM drives color bits; the oldest retained FIFO entry drives the rest. */
    zt_native_menu_vdp_write32(v,0xC00004u,make_command(0u,8u));
    assert(zt_native_menu_vdp_data_read(v)==0x1FEEu);
    zt_native_menu_vdp_write32(v,0xC00004u,make_command(0x1234u,0u));
    assert(zt_native_menu_vdp_data_read(v)==0x1122u);
    /* Write VSRAM to prove code 5 is not misidentified as VRAM. */
    zt_native_menu_vdp_write32(v,0xC00004u,make_command(0x3Eu,5u));
    zt_native_menu_vdp_data_write(v,0xABCDu);
    assert(v->vsram[0x3eu]==0xABu && v->vsram[0x3fu]==0xCDu);
    /* Odd VRAM writes exchange word byte lanes, not adjacent VDP words. */
    zt_native_menu_vdp_write32(v,0xC00004u,make_command(0x25u,1u));
    zt_native_menu_vdp_data_write(v,0x9ABCu);
    assert(v->vram[0x24u]==0xBCu && v->vram[0x25u]==0x9Au);
    /* A 4bpp Genesis pattern and tile entry should produce actual CRAM RGB,
       with transparency taking the background color from register 7. */
    zt_native_menu_vdp_reset(v);
    v->reg[2]=0x30u; /* Plane A table $C000 */
    v->reg[7]=0u;
    v->vram[0xC000u]=0x00u;
    v->vram[0xC001u]=0x01u; /* tile pattern #1 at VRAM $0020 */
    v->vram[0x20u]=0x10u; /* pixel 0=index 1, pixel 1=transparent */
    v->cram[2u]=0x00u;
    v->cram[3u]=0x0Eu; /* pure RGB red, $000E */
    assert(zt_native_menu_vdp_plane_a(v,image,4u,4u,4u)==0);
    assert(image[0]==0xFFFF0000u && image[1]==0xFF000000u);
    assert(zt_native_menu_vdp_plane_a(v,image,3u,4u,4u)!=0);
    assert(zt_native_menu_vdp_plane_a(NULL,image,4u,4u,4u)!=0);
    zt_native_menu_vdp_reset(v);
    assert(v->transfers==0 && v->unsupported_commands==0);
    free(v);
    puts("PASS R138 native Genesis menu VDP ports/VRAM/CRAM/VSRAM + partial tile layer");
    return 0;
}
