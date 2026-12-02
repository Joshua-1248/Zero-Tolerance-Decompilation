#ifndef ZT_NATIVE_QUICK_KICK_R291_H
#define ZT_NATIVE_QUICK_KICK_R291_H
#include <stdint.h>
#include <stddef.h>
/* Selector 1, original downward directional unarmed attack. Use ROM SAT
 * descriptors directly, without touching the weapon's live VRAM bank. */
static inline unsigned zt_r292_be16(const uint8_t *p){return (unsigned)p[0]*256u+p[1];}
static inline uint32_t zt_r292_boot_at_profile(const uint8_t *rom,size_t len,const uint8_t *cram,unsigned phase,unsigned x,unsigned y,size_t descriptors,size_t bank,unsigned first_tile){
    if(!rom||!cram||descriptors>len||len-descriptors<24u||bank>len||len-bank<672u||phase<2||phase>4)return 0;
    const uint8_t *d=rom+descriptors+(phase-2u)*8u;
    unsigned sy=zt_r292_be16(d)&511u,sz=zt_r292_be16(d+2),attr=zt_r292_be16(d+4),sx=zt_r292_be16(d+6)&511u;
    unsigned tw=((sz>>10)&3u)+1u,th=((sz>>8)&3u)+1u;
    int u=(int)x+128-(int)sx,v=(int)y+128-(int)sy;
    if(u<0||v<0||u>=(int)(tw*8u)||v>=(int)(th*8u))return 0;
    if(attr&0x800u)u=(int)(tw*8u)-1-u;
    if(attr&0x1000u)v=(int)(th*8u)-1-v;
    unsigned tile=(attr&0x7ffu)-first_tile+((unsigned)u/8u)*th+(unsigned)v/8u;
    if(tile>=21)return 0;
    unsigned b=rom[bank+tile*32u+((unsigned)v%8u)*4u+((unsigned)u%8u)/2u];
    unsigned ci=(b>>((u&1)?0:4))&15u;
    if(!ci)return 0;
    unsigned c=zt_r292_be16(cram+((attr>>13)&3u)*32u+ci*2u);
    return 0xff000000u|(((c>>1)&7u)*255u/7u<<16)|(((c>>5)&7u)*255u/7u<<8)|(((c>>9)&7u)*255u/7u);
}
static inline uint32_t zt_r292_boot_at(const uint8_t *rom,size_t len,const uint8_t *cram,unsigned phase,unsigned x,unsigned y){
    return zt_r292_boot_at_profile(rom,len,cram,phase,x,y,0x121b2u,0x16c038u,0x500u);
}
#endif
