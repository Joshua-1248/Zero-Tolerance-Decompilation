#include "native_menu_vdp.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static void word(uint8_t*b,unsigned addr,uint16_t val){
    b[addr]=(uint8_t)(val>>8);b[addr+1]=(uint8_t)val;
}
int main(void){
    ZTNativeMenuVDP *v=calloc(1u,sizeof(*v));
    uint32_t buf[16*16];
    assert(v);
    zt_native_menu_vdp_reset(v);
    v->reg[1]=0x40u; /* hardware display enabled */
    v->reg[2]=0x30u; /* $C000 plane A */
    v->reg[4]=7u; /* $E000 plane B */
    v->reg[5]=0x5cu; /* $B800 sprite table */
    v->reg[13]=0x2fu; /* $BC00 horizontal scroll */
    v->reg[16]=0u;
    word(v->cram,2u,0x000Eu); /* red */
    word(v->cram,4u,0x00E0u); /* green */
    word(v->cram,6u,0x0E00u); /* blue */
    for(unsigned i=0u;i<32u;i++){
        v->vram[0x20u+i]=0x11u;
        v->vram[0x40u+i]=0x22u;
        v->vram[0x60u+i]=0x33u;
    }
    word(v->vram,0xE000u,1u);
    word(v->vram,0xC000u,2u);
    /* One linked sprite at screen origin, pattern 3. */
    word(v->vram,0xB800u,128u);
    v->vram[0xB802u]=0u;v->vram[0xB803u]=0u;
    word(v->vram,0xB804u,3u);word(v->vram,0xB806u,128u);
    assert(zt_native_menu_vdp_frame(v,buf,16u,16u,16u)==0);
    assert(buf[0]==0xFF0000FFu); /* low-priority sprite over low A/B */
    word(v->vram,0xC000u,0x8002u); /* high priority A */
    assert(zt_native_menu_vdp_frame(v,buf,16u,16u,16u)==0);
    assert(buf[0]==0xFF00FF00u);
    word(v->vram,0xB804u,0x8003u); /* high priority sprite */
    assert(zt_native_menu_vdp_frame(v,buf,16u,16u,16u)==0);
    assert(buf[0]==0xFF0000FFu);
    v->vram[0x60u]=0x03u;
    assert(zt_native_menu_vdp_frame(v,buf,16u,16u,16u)==0);
    assert(buf[0]==0xFF00FF00u); /* transparent sprite -> A */
    assert(zt_native_menu_vdp_frame(v,buf,8u,16u,16u)==-1);
    assert(zt_native_menu_vdp_frame(v,NULL,16u,16u,16u)==-1);
    free(v);
    puts("PASS R145 ROM-native VDP A/B/sprites/palette, priority and transparent layers");
    return 0;
}
