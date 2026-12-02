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
    memset(rom+0x12ef26u,0x22,512);
    column(60,32,24,256,0,3);column(61,56,24,256,0,3);
    ZTR206WallColumn *c=&trace.column[60];
    c->background_flags=3; c->background_base=0x6226;
    memset(c->background,0x35,sizeof c->background);
    ZTR176WindowStats st;unsigned x=60u*4u,y=24u*2u;
    assert(!zt_r211_wall_overlay_at(ARGS,&st));
    /* Left sample is above finer wall top; right sample remains wall. */
    assert(out[y*512u+x]==color(3));
    assert(out[y*512u+x+3u]==color(2));
    assert(out[(55u*2u+1u)*512u+x]==color(3));
    /* Distinct packed nibble lanes at a contracted edge. */
    c->background[24]=0x35;
    assert(!zt_r211_wall_overlay_at(ARGS,&st));
    /* With a shorter projected wall, both packed lanes can be
     * uncovered; their background nibble values must remain distinct. */
    c->height_step=0; c->height256=24u*256u;
    trace.column[61].segment=4;
    assert(!zt_r211_wall_overlay_at(ARGS,&st));
    assert(out[y*512u+x]==color(3)&&out[y*512u+x+2u]==color(5));
    c->background_flags=1;
    assert(!zt_r211_wall_overlay_at(ARGS,&st));assert(!out[y*512u+x]);
    c->background_flags=4;
    assert(!zt_r211_wall_overlay_at(ARGS,&st));assert(!out[y*512u+x]);
    c->background_flags=3;
    c->background[24]=0x05;
    assert(!zt_r211_wall_overlay_at(ARGS,&st));assert(!out[y*512u+x]);assert(out[y*512u+x+2u]==color(5));
    c->background[24]=0x35;
    protect[off(60,24)]=1;
    assert(!zt_r211_wall_overlay_at(ARGS,&st));assert(!out[y*512u+x]);
    protect[off(60,24)]=0;trace.sample[off(60,24)].id=1;
    assert(!zt_r211_wall_overlay_at(ARGS,&st));assert(!out[y*512u+x]);
    trace.sample[off(60,24)].id=0;
    owner[(40u+24u)*320u+32u+120u]=UINT16_MAX;
    assert(!zt_r211_wall_overlay_at(ARGS,&st));assert(!out[y*512u+x]);
    owner[(40u+24u)*320u+32u+120u]=(uint16_t)off(60,24);
    palette[(40u+24u)*320u+32u+120u]=1;
    assert(!zt_r211_wall_overlay_at(ARGS,&st));assert(!out[y*512u+x]);
    puts("PASS R224 wall contraction with captured background, both nibble lanes and strict foreground/provenance guards");
    return 0;
}
