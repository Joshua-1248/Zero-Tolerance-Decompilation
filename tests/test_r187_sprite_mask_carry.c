/* R187: Mode-5 sprite X=0 masking carries into the first sprite fetch on
 * the next line when the previous line filled every sprite tile slot and
 * ended on X!=0. Synthetic SAT/VRAM fixtures only, no retail ROM data.
 * References: Kabuto hardware notes (Sprite phase 3 masking) and
 * Genesis Plus GX vdp_render.c (render_obj_m5 spr_ovr persistence). */
#include "native_menu_vdp.h"
#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void put16(uint8_t *p, unsigned a, unsigned v) {
    p[a & 65535u]=(uint8_t)(v >> 8u);
    p[(a + 1u) & 65535u]=(uint8_t)v;
}

static void set_sprite(ZTNativeMenuVDP *v, unsigned i, unsigned y,
                       unsigned x, unsigned tile_width, int last) {
    unsigned at=0x4000u+i*8u;
    put16(v->vram,at,y);
    v->vram[at+2u]=(uint8_t)((tile_width - 1u) << 2u);
    v->vram[at+3u]=(uint8_t)(last ? 0u : i+1u);
    put16(v->vram,at+4u,0x8001u);
    put16(v->vram,at+6u,x);
}

static void check(unsigned h40, unsigned im2, unsigned shadow,
                  unsigned carry) {
    ZTNativeMenuVDP *v=(ZTNativeMenuVDP *)calloc(1,sizeof(*v));
    uint32_t frame[16u*9u];
    unsigned n=h40?10u:8u;
    unsigned origin=im2?256u:128u;
    unsigned next=origin+(im2?16u:8u);
    assert(v);
    zt_native_menu_vdp_reset(v);
    v->reg[1]=0x44u; /* Mode 5; display enabled. */
    v->reg[5]=0x20u; /* SAT $4000. */
    v->reg[12]=(uint8_t)(h40|(im2?0x06u:0u)|(shadow?0x08u:0u));
    put16(v->cram,2u,0x000eu); /* Red palette-0 sprite pixel. */
    memset(v->vram+(im2?64u:32u),0x11,im2?64u:32u);

    /* Lines 0..7 fill every H32/H40 sprite tile fetch slot when carry=1.
     * If carry=0, leave three tile slots unused by shortening last sprite. */
    for (unsigned i=0u;i<n;i++)
        set_sprite(v,i,origin,128u+32u*i,
                   (!carry && i+1u==n)?1u:4u,0);
    /* First sprite of line 8 is X=0; later two overlap at visible X=128. */
    set_sprite(v,n,next,0u,1u,0);
    set_sprite(v,n+1u,next,128u,1u,0);
    set_sprite(v,n+2u,next,128u,1u,1);

    assert(zt_native_menu_vdp_frame(v,frame,16u,16u,9u)==0);
    for (unsigned x=0u;x<16u;x++) {
        uint32_t expected=(x<8u && !carry)?0xffff0000u:0xff000000u;
        if (frame[8u*16u+x]!=expected) {
            fprintf(stderr,"R187 frame H40=%u IM2=%u SH=%u carry=%u x=%u got=%08x wanted=%08x\n",
                    h40,im2,shadow,carry,x,frame[8u*16u+x],expected);
            abort();
        }
    }
    /* CPU-time scan in two chunks must preserve the same internal latch. */
    zt_native_menu_vdp_scan_sprites(v,8u);
    assert((zt_native_menu_vdp_status_read(v)&0x60u)==0u);
    zt_native_menu_vdp_scan_sprites(v,9u);
    if (((zt_native_menu_vdp_status_read(v)&0x20u)!=0u)==(carry!=0u)) {
        fprintf(stderr,"R187 collision H40=%u IM2=%u SH=%u carry=%u\n",
                h40,im2,shadow,carry);
        abort();
    }
    free(v);
}

int main(void) {
    for(unsigned h40=0u;h40<2u;h40++)
        for(unsigned im2=0u;im2<2u;im2++)
            for(unsigned sh=0u;sh<2u;sh++)
                for(unsigned carry=0u;carry<2u;carry++)
                    check(h40,im2,sh,carry);
    puts("PASS R187 sprite X=0 masking carry, H32/H40, IM2, shadow, CPU scan");
    return 0;
}
