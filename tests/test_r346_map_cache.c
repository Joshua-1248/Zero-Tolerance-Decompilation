#include "native_automap_zoom_r342.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
static ZTNativeMenuVDP v;
static void reset(unsigned retail){
    memset(&v,0,sizeof v);v.reg[1]=0x40;v.reg[2]=retail?0x38:0x30;
    v.reg[4]=retail?6:7;v.reg[12]=1;v.reg[16]=1;
    for(unsigned y=0;y<10;y++)for(unsigned x=0;x<10;x++){
        unsigned a=0xc89a+y*128+x*2;v.vram[a]=0xe3;v.vram[a+1]=0x47;
    }
}
static void transition(unsigned retail,int zoom,unsigned reason){
    ZTR345MapClock c={0};reset(retail);
    assert(zt_r346_zoom_plan(&c,1,&v,24,3,zoom)==ZT_R346_MAP_SAMPLE);
    zt_r345_zoom_commit(&c,24,3,zoom,1);
    assert(zt_r346_zoom_plan(&c,1,&v,25,3,zoom)==ZT_R346_MAP_REUSE);
    int active=1;
    switch(reason){
        case 0:v.dma_68k_active=1;break;
        case 1:v.dma_fill_active=1;break;
        case 2:v.dma_copy_active=1;break;
        case 3:v.reg[12]|=2;break;
        case 4:v.reg[12]|=4;break;
        case 5:v.reg[12]|=8;break;
        case 6:v.reg[1]=0;break;
        case 7:v.vram[0xc89a]=0;break;
        case 8:active=0;break;
        default:assert(0);
    }
    assert(zt_r346_zoom_plan(&c,active,&v,25,3,zoom)==ZT_R346_MAP_HIDDEN);
    assert(!c.valid);
    assert(!zt_r346_zoom_same_frame(ZT_R346_MAP_HIDDEN,1));
    assert(zt_r346_zoom_same_frame(ZT_R346_MAP_HIDDEN,0));
    reset(retail);
    assert(zt_r346_zoom_plan(&c,1,&v,25,3,zoom)==ZT_R346_MAP_SAMPLE);
    assert(!zt_r346_zoom_same_frame(ZT_R346_MAP_SAMPLE,0));
    zt_r345_zoom_commit(&c,25,3,zoom,0);
    assert(zt_r346_zoom_plan(&c,1,&v,25,3,zoom)==ZT_R346_MAP_SAMPLE);
    zt_r345_zoom_commit(&c,25,3,zoom,1);
    assert(zt_r346_zoom_plan(&c,1,&v,25,3,zoom)==ZT_R346_MAP_REUSE);
    assert(zt_r346_zoom_same_frame(ZT_R346_MAP_REUSE,1));
    assert(!zt_r346_zoom_same_frame(ZT_R346_MAP_REUSE,0));
    assert(zt_r346_zoom_plan(&c,1,&v,25,4,zoom)==ZT_R346_MAP_SAMPLE);
    assert(zt_r346_zoom_plan(&c,1,&v,25,3,-zoom)==ZT_R346_MAP_SAMPLE);
    assert(zt_r346_zoom_plan(&c,1,&v,26,3,zoom)==ZT_R346_MAP_SAMPLE);
    assert(zt_r346_zoom_plan(&c,1,&v,0,3,zoom)==ZT_R346_MAP_SAMPLE);
    assert(zt_r346_zoom_plan(&c,1,&v,25,3,0)==ZT_R346_MAP_HIDDEN);
}
static void cadence(unsigned hz,int zoom){
    ZTR345MapClock c={0};unsigned samples=0;reset(1);
    for(unsigned i=0;i<hz;i++){
        uint64_t vb=(uint64_t)i*60u/hz;
        ZTR346MapPlan plan=zt_r346_zoom_plan(&c,1,&v,vb,3,zoom);
        if(plan==ZT_R346_MAP_SAMPLE){zt_r345_zoom_commit(&c,vb,3,zoom,1);samples++;}
        else assert(plan==ZT_R346_MAP_REUSE);
    }
    assert(samples==30);
}
int main(void){
    for(unsigned retail=0;retail<2;retail++)for(int zoom=-1;zoom<=1;zoom+=2)
        for(unsigned reason=0;reason<9;reason++)transition(retail,zoom,reason);
    for(int zoom=-1;zoom<=1;zoom+=2){cadence(60,zoom);cadence(120,zoom);cadence(144,zoom);cadence(240,zoom);}
    puts("PASS 30 samples per 60 VBlanks at 60/120/144/240 Hz (both zooms)");
    puts("PASS 36 same-slot cache transitions: DMA, unsupported modes, layout loss, inactive controls/menu; revalidation, failed sample, floor/zoom/rewind, repaint gating");
    return 0;
}
