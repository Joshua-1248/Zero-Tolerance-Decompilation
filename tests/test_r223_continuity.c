/* R223: synthetic original column anchors, no retail assets. */
#include "native_window3d_r176.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
static ZTR206WallTrace trace;
static uint8_t rom[2097152],raster[10240],protect[10240],cram[128],palette[320*224];
static uint16_t owner[320*224];
static uint32_t raw[320*224],out[512*162];
static unsigned off(unsigned c,unsigned y){return 80u*(c&~3u)+(c&3u)+4u*y;}
static uint32_t color(unsigned i){return 0xff000000u|((i&7u)*255u/7u)<<16;}
static void column(unsigned col,unsigned height,int step,unsigned u,int du,unsigned seg){
    ZTR206WallColumn *c=&trace.column[col];c->valid=1;c->segment=seg;c->height256=height*256u;c->height_step=step*256;c->u256=(uint16_t)u;c->u_step=(int16_t)du;
    for(unsigned i=0;i<256;i++)c->shade[i]=(uint8_t)i;
    for(unsigned y=0;y<80;y++){
        unsigned o=off(col,y),wall=(y>=40-height/2&&y<40+height/2),ci=wall?2:6;
        trace.wall[o]=(uint8_t)wall;raster[o]=(uint8_t)(ci*17u);
        for(unsigned lane=0;lane<2;lane++){
            unsigned src=(40u+y)*320u+32u+col*2u+lane;
            owner[src]=(uint16_t)o;palette[src]=(uint8_t)ci;raw[src]=color(ci);
        }
    }
}
#define ARGS &trace,raster,rom,sizeof rom,cram,raw,owner,protect,palette,640,448,32,40,out,512u*160u,512
int main(void){
    memset(owner,0xff,sizeof owner);memset(palette,0xff,sizeof palette);
    for(unsigned i=0;i<64;i++)cram[i*2u+1u]=(uint8_t)((i&7u)*2u);
    /* Adjacent anchors on one original segment. Captured pair positions
     * differ from nominal one-pair slope by one additional pair, within
     * the carry tolerance. This leaves a gap between ordered native lane
     * centers for R236 to refine; a one-pair interval has no skipped texel. */
    for(unsigned pair=0;pair<16;pair++)for(unsigned y=0;y<32;y++){
        unsigned a=(2u*pair)%6u+1u,b=(2u*pair+1u)%6u+1u;
        rom[0x12ef26u+pair*32u+y]=(uint8_t)((a<<4)|b);
    }
    column(60,32,0,128,256,1);column(61,32,0,640,256,1);
    ZTR176WindowStats st;unsigned n;
    assert(!zt_r211_wall_overlay_at(ARGS,&st));
    assert(out[80u*512u+60u*4u+3u]==color(3));
    assert(out[80u*512u+61u*4u]==color(4)); /* disconnected returns color 5 */
    trace.column[61].segment=2;
    assert(!zt_r211_wall_overlay_at(ARGS,&st));assert(out[80u*512u+61u*4u]==color(5));
    trace.column[61].segment=1;trace.column[60].valid=0;
    assert(!zt_r211_wall_overlay_at(ARGS,&st));assert(out[80u*512u+61u*4u]==color(5));
    trace.column[60].valid=1;trace.column[61].tex[7]=1;
    assert(!zt_r211_wall_overlay_at(ARGS,&st));assert(out[80u*512u+61u*4u]==color(5));
    trace.column[61].tex[7]=0;trace.column[60].u256=0x3f00u;
    assert(!zt_r211_wall_overlay_at(ARGS,&st));assert(out[80u*512u+61u*4u]==color(5));
    puts("PASS R223 continuous same-segment texture anchors; reject segment, occluder, material and wrap discontinuities");
    /* Steep wall grows over more than one native row. Only proven B pixels
     * are eligible; foreground/actor protection still wins. */
    memset(&trace,0,sizeof trace);memset(owner,0xff,sizeof owner);memset(palette,0xff,sizeof palette);
    memset(rom+0x12ef26u,0x22,512);memset(out,0,sizeof out);
    column(60,32,24,256,0,3);column(61,56,24,256,0,3);
    assert(!zt_r212_wall_edges(ARGS,&n)&&n>0);
    /* R239: both native lane centers use the observed height. At q=.375
     * height=38, top=21, bottom=59 (was height=41 under the previous
     * center-only linear interpolation). Check exact new footprint. */
    unsigned x=60u*4u+3u,y=21u*2u;
    assert(!out[20u*2u*512u+x]);
    assert(out[y*512u+x]==color(2)); /* R222 cannot extend four rows */
    assert(!out[y*512u+60u*4u]);
    assert(out[(58u*2u)*512u+x]==color(2));
    assert(!out[(59u*2u)*512u+x]);
    protect[off(60,21)]=1;memset(out,0,sizeof out);
    assert(!zt_r212_wall_edges(ARGS,&n));assert(!out[y*512u+x]);
    protect[off(60,21)]=0;owner[(40u+21u)*320u+32u+121u]=UINT16_MAX;
    memset(out,0,sizeof out);assert(!zt_r212_wall_edges(ARGS,&n));assert(!out[y*512u+x]);
    puts("PASS R223 steep wall expands multiple native rows while preserving actor and foreground ownership");
    /* Noninteger fits: source index is row 23, but the sample center is
     * already inside projected row 24. Preserve the previous edge coverage. */
    memset(&trace,0,sizeof trace);memset(owner,0xff,sizeof owner);memset(palette,0xff,sizeof palette);
    memset(protect,0,sizeof protect);column(60,32,0,256,0,4);
    unsigned x0,y0,w,h;assert(!zt_r208_window_rect(639,449,32,40,&x0,&y0,&w,&h));
    memset(out,0,sizeof out);assert((size_t)w*h<=sizeof out/sizeof out[0]);
    assert(!zt_r212_wall_edges(&trace,raster,rom,sizeof rom,cram,raw,owner,protect,palette,639,449,32,40,out,sizeof out/sizeof out[0],w,&n));
    unsigned found=0;
    for(unsigned xx=0;xx<w;xx++)if((xx+x0)*320u/639u-32u==120u){
        assert(out[(128u-y0)*w+xx]==color(2));found++;
    }
    assert(found>0);
    puts("PASS R223 noninteger fit retains row-boundary coverage");
    return 0;
}
