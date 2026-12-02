#define _POSIX_C_SOURCE 200809L
#include "native_automap_scale_r348.h"
#include <assert.h>
#include <stdio.h>
#include <time.h>
static uint32_t src[240*240],dst[2048*2048];
static unsigned width;
static void row(void *ctx,unsigned y,const uint32_t *p,unsigned w){(void)ctx;assert(w==width);memcpy(dst+y*w,p,w*sizeof(*p));}
static double now(void){struct timespec t;clock_gettime(CLOCK_MONOTONIC,&t);return t.tv_sec+t.tv_nsec*1e-9;}
static void reference(unsigned side,unsigned w,unsigned h){for(unsigned y=0;y<h;y++)for(unsigned x=0;x<w;x++)dst[y*w+x]=zt_r347_map_pixel(src,side,x,y,w,h);}
int main(void){
    const unsigned dims[]={1,7,79,80,119,120,121,159,160,161,199,200,201,239,240,241,257,319,320,321,511,512,513,640,2048};
    uint32_t rng=12345;unsigned cases=0;uint64_t pixels=0;
    for(unsigned i=0;i<240*240;i++){rng=rng*1664525u+1013904223u;src[i]=0xff000000u|(rng&0xffffffu);}
    for(unsigned side=120;side<=240;side+=40)for(unsigned i=0;i<sizeof dims/sizeof *dims;i++)for(unsigned j=0;j<sizeof dims/sizeof *dims;j++){
        unsigned w=dims[i],h=dims[j];width=w;
        assert(zt_r348_map_rows(src,side,w,h,row,NULL));
        for(unsigned y=0;y<h;y++)for(unsigned x=0;x<w;x++)assert(dst[y*w+x]==zt_r347_map_pixel(src,side,x,y,w,h));
        cases++;pixels+=(uint64_t)w*h;
    }
    assert(!zt_r348_map_rows(src,240,2049,10,row,NULL));assert(!zt_r348_map_rows(src,240,0,10,row,NULL));
    printf("PASS %u scaling cases, %llu exact output pixels\n",cases,(unsigned long long)pixels);
    width=512;double start=now();volatile uint32_t check=0;
    for(unsigned i=0;i<200;i++){reference(240,512,512);check^=dst[i];}
    double old=now()-start;start=now();
    for(unsigned i=0;i<200;i++){assert(zt_r348_map_rows(src,240,512,512,row,NULL));check^=dst[i];}
    double new=now()-start;printf("200 512x512 maps: R347 %.6fs R348 %.6fs speedup %.2fx checksum %u\n",old,new,old/new,(unsigned)check);
}
