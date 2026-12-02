/* Fidelity guard: host VDP output must remain byte-for-byte R166-compatible
 * when Window is disabled and vertical scroll is full-screen.
 * Golden FNV64 values were generated from the unmodified R166 c7296be
 * src/native_menu_vdp.c, not from the R167 implementation. */
#include "native_menu_vdp.h"
#include <assert.h>
#include <inttypes.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
static uint32_t rnd(uint32_t *s){
    uint32_t x=*s;
    x^=x<<13u;x^=x>>17u;x^=x<<5u;*s=x;
    return x;
}
static uint64_t checksum(const uint32_t *b,size_t n){
    uint64_t h=UINT64_C(14695981039346656037);
    for(size_t i=0;i<n;i++)for(unsigned k=0;k<4;k++){
        h^=(b[i]>>(k*8u))&255u;
        h*=UINT64_C(1099511628211);
    }
    return h;
}
int main(void){
    ZTNativeMenuVDP *v=calloc(1,sizeof(*v));
    uint32_t *buf=calloc(320u*224u,sizeof(*buf));
    static const uint64_t r166_hashes[8]={
        UINT64_C(0xf0b131049fab02e5), UINT64_C(0x26cd2309b1f5f4a4),
        UINT64_C(0xc057f91b82fb609a), UINT64_C(0x179a5af631b7abb9),
        UINT64_C(0x1355a99a3e45ed66), UINT64_C(0xfa02d8a5c81aec83),
        UINT64_C(0xc1ac1351c567a56e), UINT64_C(0x28de3d1c52c945cd)
    };
#ifdef ZT_R167_GENERATE_GOLDEN
    (void)r166_hashes;
#endif
    assert(v && buf);
    for(unsigned scenario=0;scenario<8;scenario++){
        uint32_t s=0x12345678u+scenario*0x01010101u;
        unsigned w=(scenario&1u)?256u:320u;
        for(unsigned i=0;i<sizeof(v->vram);i++)v->vram[i]=(uint8_t)rnd(&s);
        for(unsigned i=0;i<sizeof(v->cram);i++)v->cram[i]=(uint8_t)rnd(&s);
        for(unsigned i=0;i<sizeof(v->vsram);i++)v->vsram[i]=(uint8_t)rnd(&s);
        v->reg[2]=(uint8_t)(0x20u+8u*(scenario%4u));
        v->reg[1]=0x40u; /* R166 ignored DE; original valid scenes are enabled */
        v->reg[4]=(uint8_t)(scenario&7u);
        v->reg[5]=(uint8_t)(scenario*3u+0x48u);
        v->reg[13]=(uint8_t)(0x20u+scenario);
        v->reg[16]=(uint8_t)((scenario&2u)?0x11u:0x00u);
        v->reg[12]=(uint8_t)((scenario&1u)?0u:1u);
        v->reg[11]=(uint8_t)((scenario%3u)==0u?0u:(scenario%3u)==1u?2u:3u);
        v->reg[17]=v->reg[18]=0u;
        assert(zt_native_menu_vdp_frame(v,buf,w,w,224u)==0);
        uint64_t actual=checksum(buf,w*224u);
#ifdef ZT_R167_GENERATE_GOLDEN
        printf("0x%016" PRIx64 "ULL,\n",actual);
#else
        if(actual!=r166_hashes[scenario]){
            fprintf(stderr,"R167 default-mode mismatch scenario %u: actual=%016" PRIx64 " expected=%016" PRIx64 "\n",scenario,actual,r166_hashes[scenario]);
            return 1;
        }
#endif
    }
    free(v);free(buf);
    puts("PASS R167: eight deterministic VDP frames match untouched R166 when new modes are off");
    return 0;
}
