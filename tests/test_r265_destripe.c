#include "native_destripe_r265.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
static const uint32_t A=0xff604020u,B=0xffa08060u,M=0xff806040u;
static void bands(unsigned w,unsigned pitch){
    unsigned stride=w+9u,h=8u;
    uint32_t *p=malloc((size_t)stride*h*4u);assert(p);
    for(unsigned y=0;y<h;y++)for(unsigned x=0;x<stride;x++)p[y*stride+x]=x<w?((x/pitch)&1u?B:A):0x12345678u;
    unsigned n=zt_r265_destripe_rows(p,stride,w,h);assert(n>0);
    for(unsigned y=0;y<h;y++){
        for(unsigned x=2*pitch;x+2*pitch<w;x++)assert(p[y*stride+x]==M);
        for(unsigned x=w;x<stride;x++)assert(p[y*stride+x]==0x12345678u);
    }free(p);
}
static void edge(void){
    uint32_t p[256*6];for(unsigned y=0;y<6;y++)for(unsigned x=0;x<256;x++)p[y*256+x]=x<128?A:B;
    assert(!zt_r265_destripe_rows(p,256,256,6));
    for(unsigned y=0;y<6;y++)for(unsigned x=0;x<256;x++)assert(p[y*256+x]==(x<128?A:B));
    p[3*256+64]=B;assert(!zt_r265_destripe_rows(p,256,256,6)); /* lone dot */
    p[4*256+64]=B;assert(zt_r265_destripe_rows(p,256,256,6)==2);assert(p[3*256+64]==M&&p[4*256+64]==M);
    assert(!zt_r265_destripe_rows(p,255,256,6));
    assert(!zt_r265_destripe_rows(p,4097,4097,6));
    assert(!zt_r265_destripe_rows(NULL,256,256,6));
}
int main(void){bands(256,1);bands(256,2);bands(1024,4);bands(1024,8);bands(1536,3);bands(4096,16);edge();puts("PASS R265 native and window-scale periodic stripes, irregular repeated extrema, isolated edge/dot, stride and bounds");return 0;}
