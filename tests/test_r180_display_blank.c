/* R180 Genesis VDP frame-snapshot display enable and left-column blanking.
 * Reference: Genesis Plus GX render_line() 0x40 backdrop marker.
 * These tests exercise host presentation, not midscanline hardware toggles. */
#include "native_menu_vdp.h"
#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void wr(uint8_t *r, unsigned at, uint16_t v) {
    r[at]=(uint8_t)(v>>8u);r[at+1u]=(uint8_t)v;
}
static void draw(const ZTNativeMenuVDP *v, uint32_t *pixels,
                 size_t pitch, unsigned w, unsigned h) {
    assert(zt_native_menu_vdp_frame(v,pixels,pitch,w,h)==0);
}
int main(void) {
    ZTNativeMenuVDP *v=calloc(1u,sizeof(*v));
    uint32_t p[12u*12u];
    uint8_t old_vram[32u], old_cram[128u];
    assert(v);
    zt_native_menu_vdp_reset(v);
    v->reg[1]=0x40u;
    v->reg[2]=0x30u; /* Plane A $C000 */
    v->reg[4]=7u;    /* Plane B $E000 */
    v->reg[5]=0x54u; /* Sprite table away from the name table. */
    v->reg[13]=0x2fu;
    v->reg[7]=2u; /* backdrop green (and distinct from red plane A) */
    v->reg[17]=v->reg[18]=0u;
    wr(v->cram,2u,0x000eu); /* CRAM 1 red */
    wr(v->cram,4u,0x00e0u); /* CRAM 2 green */
    wr(v->cram,6u,0x0e00u); /* CRAM 3 blue */
    memset(&v->vram[32u],0x11,32u);
    memset(&v->vram[64u],0x33,32u); /* opaque sprite pattern #2 */
    /* High-priority sprite covers x=0..7; border mask must win even here. */
    wr(v->vram,0xa800u,128u);
    v->vram[0xa802u]=0u;
    v->vram[0xa803u]=0u;
    wr(v->vram,0xa804u,0x8002u);
    wr(v->vram,0xa806u,128u);
    wr(v->vram,0xc000u,1u);
    /* Fill the first 16 visible pixels of Scroll A red. */
    wr(v->vram,0xc002u,1u);
    for(unsigned i=0u;i<12u*12u;i++)p[i]=0x12345678u;
    draw(v,p,12u,12u,8u);
    assert(p[0]==0xff0000ffu && p[7]==0xff0000ffu && p[8]==0xffff0000u);
    /* Left-column mask acts after sprites/planes, only columns 0..7. */
    v->reg[0]=0x20u;
    draw(v,p,12u,12u,8u);
    for(unsigned y=0u;y<8u;y++){
        for(unsigned x=0u;x<8u;x++) assert(p[y*12u+x]==0xff00ff00u);
        assert(p[y*12u+8u]==0xffff0000u);
    }
    /* Small clipped output must mask no more than the supplied width.
     * The destination's unused row padding must remain untouched. */
    for(unsigned i=0u;i<12u*12u;i++)p[i]=0x12345678u;
    draw(v,p,12u,5u,3u);
    for(unsigned y=0u;y<3u;y++){
        for(unsigned x=0u;x<5u;x++)assert(p[y*12u+x]==0xff00ff00u);
        for(unsigned x=5u;x<12u;x++)assert(p[y*12u+x]==0x12345678u);
    }
    memcpy(old_vram,&v->vram[32u],sizeof(old_vram));
    memcpy(old_cram,v->cram,sizeof(old_cram));
    /* Display-off blanks the whole active viewport regardless of left mask. */
    v->reg[0]=0u;
    v->reg[1]=0u;
    draw(v,p,12u,12u,8u);
    for(unsigned i=0u;i<12u*8u;i++)assert(p[i]==0xff00ff00u);
    assert(memcmp(old_vram,&v->vram[32u],sizeof(old_vram))==0);
    assert(memcmp(old_cram,v->cram,sizeof(old_cram))==0);
    /* Reenabling display restores the same tile output. */
    v->reg[1]=0x40u;
    draw(v,p,12u,12u,8u);
    assert(p[0]==0xff0000ffu && p[8]==0xffff0000u);
    /* Shadow/highlight output: a blanked line uses normal-intensity
     * backdrop color, never a shadowed or highlighted plane pixel. */
    v->reg[12]=0x08u;
    v->reg[0]=0x20u;
    draw(v,p,12u,12u,8u);
    for(unsigned y=0u;y<8u;y++)for(unsigned x=0u;x<8u;x++)
        assert(p[y*12u+x]==0xff00ff00u);
    v->reg[1]=0u;
    draw(v,p,12u,12u,8u);
    for(unsigned i=0u;i<12u*8u;i++)assert(p[i]==0xff00ff00u);
    /* Color source is register 7 / CRAM, not a hardcoded black pixel. */
    v->reg[7]=1u;
    draw(v,p,12u,12u,8u);
    assert(p[0]==0xffff0000u);

    free(v);
    puts("PASS R180: display-off backdrop, left 8px blanking, SH palette, clip and VRAM preservation");
    return 0;
}
