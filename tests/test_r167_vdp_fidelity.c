/* R167 ROM-independent VDP mode-5 fidelity regression.
 * Sega Technical Overview 1.00, pp. 49-60: Window-plane geometry, name-table
 * pitch, compositing priorities, and VSRAM 2-cell column scrolling. */
#include "native_menu_vdp.h"
#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static void wr(uint8_t *b,unsigned a,uint16_t n){b[a]=(uint8_t)(n>>8u);b[a+1]=(uint8_t)n;}
static uint32_t pixel(const uint32_t *b,unsigned x,unsigned y){return b[y*64u+x];}
static void frame(const ZTNativeMenuVDP *v,uint32_t *b){assert(zt_native_menu_vdp_frame(v,b,64,64,32)==0);}
int main(void){
    ZTNativeMenuVDP *v=calloc(1,sizeof(*v));
    uint32_t out[64*32];
    assert(v);
    zt_native_menu_vdp_reset(v);
    v->reg[1]=0x40u; /* hardware display enabled */
    v->reg[2]=0x30u; /* A $C000 */
    v->reg[4]=7u; /* B $E000 */
    v->reg[3]=0x2cu; /* Window $B000 */
    v->reg[5]=0x54u; /* sprite table $A800 (empty) */
    v->reg[13]=0x2fu; /* H scroll $BC00 */
    v->reg[12]=1u; /* H40, window table 64-wide */
    v->reg[16]=1u; /* scrolling A/B tables 64-wide */
    for(unsigned t=1;t<=4;t++){
        for(unsigned i=0;i<32;i++) v->vram[t*32+i]=(uint8_t)(t*0x11u);
        wr(v->cram,t*2u,(uint16_t)((t&1u?0x000eu:0u) |
            (t&2u?0x00e0u:0u) | (t&4u?0x0e00u:0u)));
    }
    for(unsigned i=0;i<64u*32u;i++){
        wr(v->vram,0xC000u+i*2u,1u);
        wr(v->vram,0xE000u+i*2u,2u);
        wr(v->vram,0xB000u+i*2u,3u);
    }
    frame(v,out);
    assert(pixel(out,0,0)==0xffff0000u); /* A over B; default window off */
    assert(pixel(out,40,20)==0xffff0000u);
    v->reg[17]=2u; /* left 32px */
    frame(v,out);
    assert(pixel(out,0,0)==0xffffff00u);  /* Window over A */
    assert(pixel(out,31,16)==0xffffff00u);
    assert(pixel(out,32,16)==0xffff0000u);
    v->reg[17]=0u;v->reg[18]=2u; /* top 16px */
    frame(v,out);
    assert(pixel(out,40,15)==0xffffff00u);
    assert(pixel(out,40,16)==0xffff0000u);
    v->reg[17]=2u;v->reg[18]=2u; /* union of horizontal and vertical windows */
    frame(v,out);
    assert(pixel(out,0,24)==0xffffff00u);
    assert(pixel(out,48,0)==0xffffff00u);
    assert(pixel(out,48,24)==0xffff0000u);
    v->reg[17]=0x82u;v->reg[18]=0x82u; /* right of 32 OR below 16 */
    frame(v,out);
    assert(pixel(out,0,0)==0xffff0000u);
    assert(pixel(out,31,15)==0xffff0000u);
    assert(pixel(out,32,0)==0xffffff00u);
    assert(pixel(out,0,16)==0xffffff00u);
    /* Window name table uses 64 cells per row in H40 and 32 in H32. */
    v->reg[17]=0x80u;v->reg[18]=0u; /* all window */
    wr(v->vram,0xB000u+64u*2u,4u);
    frame(v,out);
    assert(pixel(out,0,8)==0xff0000ffu); /* blue, tile 4 */
    v->reg[12]=0u;v->reg[3]=0x2cu; /* H32 base $B000 */
    wr(v->vram,0xB000u+32u*2u,2u);
    frame(v,out);
    assert(pixel(out,0,8)==0xff00ff00u); /* H32 row1 uses cell32 */
    v->reg[3]=0x2eu; /* H32 honors WD11: base moves to $B800 */
    wr(v->vram,0xB800u+32u*2u,1u);
    frame(v,out);
    assert(pixel(out,0,8)==0xffff0000u);
    v->reg[12]=1u; /* H40 ignores WD11: base remains $B000 */
    frame(v,out);
    assert(pixel(out,0,8)==0xff0000ffu);
    /* Transparent window pixel does not reveal hidden Scroll A, only B. */
    v->vram[3u*32u]=0u;
    frame(v,out);
    assert(pixel(out,0,0)==0xff00ff00u); /* B green */
    v->vram[3u*32u]=0x33u;
    wr(v->vram,0xB000u,0x8003u); /* high-priority window */
    frame(v,out);
    assert(pixel(out,0,0)==0xffffff00u);
    /* A low-priority sprite must stay behind a high-priority Window tile. */
    wr(v->vram,0xA800u,128u); /* SAT sprite y=0 */
    v->vram[0xA802u]=0u;v->vram[0xA803u]=0u;
    wr(v->vram,0xA804u,2u);wr(v->vram,0xA806u,128u);
    frame(v,out);
    assert(pixel(out,0,0)==0xffffff00u);
    wr(v->vram,0xA804u,0x8002u); /* high-priority sprite in front */
    frame(v,out);
    assert(pixel(out,0,0)==0xff00ff00u);
    wr(v->vram,0xA806u,0u); /* mask sprites for remaining tests */
    /* Full-screen V-scroll off vs independent 2-cell/16px columns. */
    v->reg[17]=v->reg[18]=0u;
    for(unsigned x=0;x<64u;x++){
        wr(v->vram,0xC000u+(x/8u)*2u,1u);
        wr(v->vram,0xC000u+(64u+x/8u)*2u,4u);
    }
    wr(v->vsram,0u,0u);wr(v->vsram,4u,8u);
    v->reg[11]=0u;
    frame(v,out);
    assert(pixel(out,0,0)==0xffff0000u && pixel(out,16,0)==0xffff0000u);
    v->reg[11]=4u;
    frame(v,out);
    assert(pixel(out,0,0)==0xffff0000u);
    assert(pixel(out,15,0)==0xffff0000u);
    assert(pixel(out,16,0)==0xff0000ffu);
    assert(pixel(out,31,0)==0xff0000ffu);
    assert(pixel(out,32,0)==0xffff0000u);
    /* B has its own interleaved VSRAM word (offsets 2,6,10,...). */
    for(unsigned i=0;i<64u*32u;i++){
        wr(v->vram,0xC000u+i*2u,0u); /* A fully transparent */
        wr(v->vram,0xE000u+i*2u,2u);
    }
    for(unsigned x=0;x<64u;x++)wr(v->vram,0xE000u+(64u+x/8u)*2u,3u);
    wr(v->vsram,4u,0u);wr(v->vsram,2u,0u);wr(v->vsram,6u,8u);
    frame(v,out);
    assert(pixel(out,0,0)==0xff00ff00u);
    assert(pixel(out,16,0)==0xffffff00u);
    free(v);
    puts("PASS R167: original Genesis Window A replacement/priority, H40/H32 pitch, 2-cell VSRAM A/B");
    return 0;
}
