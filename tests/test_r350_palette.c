#define _POSIX_C_SOURCE 200809L
#include "native_automap_zoom_r347.h"
#include <assert.h>
#include <stdio.h>
#include <time.h>
static ZTNativeMenuVDP v;
static uint32_t rng=0x350u;
static unsigned next(void){rng=rng*1664525u+1013904223u;return rng>>16;}
static void old(unsigned t,uint32_t out[64]){
    for(unsigned j=0;j<8;j++)for(unsigned i=0;i<8;i++)out[j*8+i]=r342_texel(&v,t,i,j);
}
static double now(void){struct timespec t;clock_gettime(CLOCK_MONOTONIC,&t);return t.tv_sec+t.tv_nsec*1e-9;}
int main(void){
    uint32_t palette[64],a[64],b[64];unsigned long long cases=0;
    for(unsigned mode=0;mode<64;mode++){
        for(unsigned i=0;i<sizeof v.cram;i++)v.cram[i]=(uint8_t)next();
        for(unsigned i=0;i<sizeof v.vram;i++)v.vram[i]=(uint8_t)(mode==0?0:mode==1?0xff:next());
        v.reg[7]=(uint8_t)(mode|0xc0u);r350_palette(&v,palette);
        for(unsigned bank=0;bank<4;bank++)for(unsigned tile=0;tile<2048;tile++){
            unsigned t=tile|(bank<<13);old(t,a);r350_tile_decode(&v,t,palette,b);
            assert(!memcmp(a,b,sizeof a));cases++;
        }
    }
    printf("PASS %llu tile comparisons (%llu texels), all VRAM tile indices, four palettes, every backdrop index, zero and opaque patterns\n",cases,cases*64);
    for(unsigned n=4;n<=64;n*=4){
        volatile uint32_t check=0;double start=now();
        for(unsigned k=0;k<30000;k++){v.reg[7]=(uint8_t)k;for(unsigned i=0;i<n;i++){old(0xe347u+i,a);check+=a[(k+i)%64];}}
        double t0=now()-start;start=now();
        for(unsigned k=0;k<30000;k++){v.reg[7]=(uint8_t)k;r350_palette(&v,palette);for(unsigned i=0;i<n;i++){r350_tile_decode(&v,0xe347u+i,palette,b);check-=b[(k+i)%64];}}
        double t1=now()-start;assert(check==0);printf("%u distinct tiles per sample: R349 %.6fs R350 %.6fs %.2fx\n",n,t0,t1,t0/t1);
    }
}
