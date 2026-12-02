#include "native_dedither_world_r298.h"
#include "native_enhancements_r160.h"
#include <assert.h>
#include <stdio.h>
#include <unistd.h>
static uint32_t src[320*224],map[320*224];
static uint16_t layer[320*224];
int main(void){
    const unsigned w=32,h=24; const uint32_t a=0xff002244,b=0xff446688,mid=0x224466;
    for(unsigned y=0;y<h;y++)for(unsigned x=0;x<w;x++){
        unsigned i=y*w+x;src[i]=0xff112233;layer[i]=1;
        if(x>=2&&x<14&&y>=2&&y<14)src[i]=(x+y)&1?a:b;
        if(x>=18&&y<12)src[i]=x&1?a:b; /* vertical stripes are not checkerboarding */
        if(x>=18&&y>=14){src[i]=(x+y)&1?a:b;layer[i]=(x+y)&1?1:2;} /* alpha/occlusion-like alternation */
    }
    assert(zt_r298_dither_map(src,layer,w,h,map)==144);
    for(unsigned y=0;y<h;y++)for(unsigned x=0;x<w;x++){
        unsigned i=y*w+x;uint32_t expected=x>=2&&x<14&&y>=2&&y<14?mid:src[i];
        assert(zt_r298_dither_sample(src[i],src[i],map[i])==expected);
        assert(zt_r298_dither_sample(0xabcdef,src[i],map[i])==0xabcdef);
    }
    assert(zt_r298_dither_map(src,layer,3,3,map)==0);
    /* R299: a 2x8 strip, diagonal 2x2 patches sharing one pixel,
       a lone 2x2, and a raster-owned 2x8 strip. */
    for(unsigned y=0;y<h;y++)for(unsigned x=0;x<w;x++){
        unsigned i=y*w+x;src[i]=0xff112233;layer[i]=0x200;
        if((x>=2&&x<4&&y>=2&&y<10)||(x>=10&&x<12&&y>=2&&y<4)||
           (x>=11&&x<13&&y>=3&&y<5)||(x>=18&&x<20&&y>=2&&y<4)||
           (x>=24&&x<26&&y>=2&&y<10))src[i]=(x+y)&1?a:b;
        if(x>=24)layer[i]=0x100;
    }
    assert(zt_r298_dither_map(src,layer,w,h,map)==23);
    for(unsigned y=0;y<h;y++)for(unsigned x=0;x<w;x++){
        unsigned i=y*w+x;int expected=(x>=2&&x<4&&y>=2&&y<10)||
            (x>=10&&x<12&&y>=2&&y<4)||(x>=11&&x<13&&y>=3&&y<5);
        assert(map[i]==(expected?(0x1000000u|mid):0));
    }
    layer[3*w+11]=0x201;
    assert(zt_r298_dither_map(src,layer,w,h,map)==16);
    uint8_t art[512],shade[256];for(unsigned i=0;i<256;i++)shade[i]=(uint8_t)i;
    for(unsigned x=0;x<16;x++)for(unsigned y=0;y<32;y++)art[x*32+y]=y&1u?0x21:0x12;
    for(unsigned x=0;x<16;x++)for(unsigned y=0;y<32;y++)assert(zt_r298_packed_checker(art,shade,x,y)==art[x*32+y]);
    art[0]=0x01;art[1]=0x01;assert(!zt_r298_packed_checker(art,shade,0,1));art[0]=0x12;art[1]=0x21;
    shade[0x21]=0x22;assert(!zt_r298_packed_checker(art,shade,0,1));shade[0x21]=0x21;
    assert(zt_r298_packed_checker(art,shade,0,1)==0x21);
    ZTR160Enhancements e;zt_r160_enhancements_defaults(&e);assert(!e.remove_checkerboarding);
    char path[96];snprintf(path,sizeof path,"/tmp/zt_r298_%ld.cfg",(long)getpid());
    e.remove_checkerboarding=1;e.quick_kick=1;e.hd_texture_mask_set=1;e.hd_texture_mask=ZT_HD_WEAPONS;
    assert(!zt_r160_enhancements_save(&e,path));zt_r160_enhancements_defaults(&e);assert(!zt_r160_enhancements_load(&e,path));
    assert(e.remove_checkerboarding&&e.quick_kick&&zt_r288_hd_mask(&e)==ZT_HD_WEAPONS);assert(zt_r288_high3d(&e)&&!zt_r290_geometry(&e));unlink(path);
    puts("PASS exact 50% checker reconstruction, edge/stripe/layer protection, nonnative color preservation, settings persistence");return 0;
}
