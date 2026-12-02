#include "native_automap_smooth_r352.h"
#include <assert.h>
#include <stdio.h>
static uint32_t map[256*256],pixels[320*320],baseline[320*320];
static void emit(void *u,unsigned y,const uint32_t *r,unsigned w){(void)u;memcpy(pixels+y*w,r,w*sizeof *r);}
int main(void){
    assert(zt_r347_cells(-5)==32&&ZT_R347_MAP_MAX==256&&ZT_R352_SIDE==256);
    for(unsigned y=0;y<256;y++)for(unsigned x=0;x<256;x++)map[y*256+x]=0xff000000u|(x<<16)|(y<<8)|(x^y);
    ZTR352Markers empty={0};unsigned n=0;
    for(int smooth=0;smooth<=1;smooth++){
        for(unsigned p=0;p<8192;p++)assert(r353_origin(p,32,smooth)==0);
        unsigned dims[]={1,37,79,80,160,240,256,320};
        for(unsigned d=0;d<sizeof dims/sizeof *dims;d++){
            unsigned w=dims[d];assert(r353_rows(map,&empty,(ZTR352Point){0,0},32,w,w,smooth,emit,NULL));memcpy(baseline,pixels,w*w*4);
            for(unsigned y=0;y<w;y++)for(unsigned x=0;x<w;x++)assert(pixels[y*w+x]==zt_r347_map_pixel(map,256,x,y,w,w));
            for(unsigned i=0;i<33;i++){
                ZTR352Point pos={(i*257u)%8192,(8191-i*251u)%8192};assert(r353_rows(map,&empty,pos,32,w,w,smooth,emit,NULL));assert(!memcmp(baseline,pixels,w*w*4));n++;
            }
        }
        ZTR352Markers marker={0};marker.count=1;marker.marker[0].texels[0]=0xffffffffu;
        assert(r353_rows(map,&marker,(ZTR352Point){1024,2048},32,256,256,smooth,emit,NULL));assert(pixels[64*256+32]==0xffffffffu);
        assert(r353_rows(map,&marker,(ZTR352Point){7168,6144},32,256,256,smooth,emit,NULL));assert(pixels[192*256+224]==0xffffffffu&&pixels[64*256+32]==map[64*256+32]);
    }
    printf("PASS %u full-level crop comparisons, 16384 origin checks, both modes, eight scales; marker moves independently\n",n);return 0;
}
