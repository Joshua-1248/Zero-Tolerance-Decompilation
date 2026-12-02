/* R168 ROM-free Genesis mode-5 shadow/highlight VDP regression.
 * Kabuto, Genesis Plus GX, Sega Genesis Software Manual, chapter on priority.
 * Tests priority on transparent name-table pixels and sprite operators 3E/3F.
 */
#include "native_menu_vdp.h"
#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static void wr(uint8_t *v,unsigned at,uint16_t n){v[at]=(uint8_t)(n>>8u);v[at+1]=(uint8_t)n;}
static uint32_t frame0(const ZTNativeMenuVDP*v){uint32_t out[32u*16u]; assert(zt_native_menu_vdp_frame(v,out,32,32,16)==0);return out[0];}
static void sprite(ZTNativeMenuVDP*v,uint16_t attr){
    wr(v->vram,0xA800u,128u);
    v->vram[0xA802u]=v->vram[0xA803u]=0;
    wr(v->vram,0xA804u,attr);
    wr(v->vram,0xA806u,128u);
}
static void fill_tile(ZTNativeMenuVDP*v,unsigned t,unsigned c){
    for(unsigned i=0;i<32u;i++)v->vram[t*32u+i]=(uint8_t)(c*0x11u);
}
int main(void){
    ZTNativeMenuVDP*v=calloc(1,sizeof(*v));assert(v);
    zt_native_menu_vdp_reset(v);
    v->reg[1]=0x40u; /* hardware display enabled */
    v->reg[2]=0x30u;v->reg[4]=7u;
    v->reg[5]=0x54u;v->reg[13]=0x2fu;v->reg[12]=0x09u;
    v->reg[16]=1u;
    /* CRAM: index1 medium red, index2 full green, index3 full blue,
     * index 0E full green. Entries 3E/3F are not used as ordinary colors. */
    wr(v->cram,2u,0x0008u);wr(v->cram,4u,0x00e0u);
    wr(v->cram,6u,0x0e00u);wr(v->cram,0x0eu*2u,0x00e0u);
    wr(v->cram,0x3eu*2u,0x0e00u);
    fill_tile(v,1,1u);fill_tile(v,2,2u);fill_tile(v,3,3u);
    fill_tile(v,4,14u);fill_tile(v,5,14u);fill_tile(v,6,15u);
    for(unsigned i=0;i<64u*32u;i++){
        wr(v->vram,0xc000u+i*2u,1u);
        wr(v->vram,0xe000u+i*2u,2u);
    }
    /* Shadow intensity of red4 = 4/14, normal = 8/14, bright = 11/14. */
    assert(frame0(v)==0xff480000u);
    wr(v->vram,0xc000u,0x8001u); /* high A: normal */
    assert(frame0(v)==0xff910000u);
    wr(v->vram,0xc000u,1u);
    wr(v->vram,0xe000u,0x8002u); /* high B overrides low A */
    assert(frame0(v)==0xff00ff00u);
    wr(v->vram,0xe000u,2u);
    wr(v->vram,0xc000u,0x8000u); /* high transparent A still normalizes B */
    assert(frame0(v)==0xff00ff00u);
    wr(v->vram,0xc000u,1u);
    sprite(v,3u); /* low sprite blue shadowed */
    assert(frame0(v)==0xff00007fu);
    sprite(v,0x8003u); /* high sprite blue normal */
    assert(frame0(v)==0xff0000ffu);
    sprite(v,0x0004u); /* sprite color 0E has hardware normal-intensity exception */
    assert(frame0(v)==0xff00ff00u);
    sprite(v,0x6005u); /* sprite palette3 code E = highlight operator */
    assert(frame0(v)==0xff910000u); /* shadow red -> normal red */
    wr(v->vram,0xc000u,0x8001u); /* high A red, low sprite hidden */
    assert(frame0(v)==0xff910000u);
    sprite(v,0xe005u); /* high sprite operator visible over high A */
    assert(frame0(v)==0xffc87f7fu); /* normal red -> highlight red */
    sprite(v,0xe006u); /* palette3 code F = shadow operator */
    assert(frame0(v)==0xff480000u);
    v->reg[12]=0x01u; /* SH off: palette3 code F is a normal colored sprite */
    assert(frame0(v)==0xff000000u); /* CRAM 3F stays zero */
    sprite(v,0xe005u);
    assert(frame0(v)==0xff0000ffu); /* palette 3E programmed blue */
    /* High-priority *transparent Window* also normalizes the visible B. */
    v->reg[12]=0x09u;
    sprite(v,0x6005u);wr(v->vram,0xA806u,0u); /* disable sprite */
    wr(v->vram,0xc000u,1u);
    v->reg[3]=0x2cu;v->reg[17]=0x80u;
    wr(v->vram,0xb000u,0x8000u);
    assert(frame0(v)==0xff00ff00u);
    free(v);
    puts("PASS R168: priority/transparent tiles, shadow-normal-highlight output, palette 3E/3F operators, sprite exception, SH-off compatibility");
    return 0;
}
