/* Synthetic source-backed subpixel coverage. No retail assets. */
#include "native_window3d_r176.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
static ZTR206WallTrace trace;
static uint8_t rom[2097152],raster[10240],protect[10240],cram[128],palette[320*224];
static uint16_t owner[320*224];
static uint32_t raw[320*224],out[512*160];
static unsigned off(unsigned col,unsigned row){return 80u*(col&~3u)+(col&3u)+4u*row;}
static uint32_t color(unsigned i){return 0xff000000u|((i&7u)*255u/7u)<<16|(((i>>4)&3u)*255u/7u)<<8;}
static void cell(unsigned col,unsigned y,unsigned byte){
    unsigned o=off(col,y);raster[o]=(uint8_t)byte;
    for(unsigned lane=0;lane<2;lane++){
        unsigned src=(40u+y)*320u+32u+2u*col+lane,ci=lane?byte&15u:byte>>4;
        owner[src]=(uint16_t)o;palette[src]=(uint8_t)ci;raw[src]=color(ci);
    }
}
static void clear(void){
    memset(&trace,0,sizeof trace);memset(raster,0,sizeof raster);memset(protect,0,sizeof protect);
    memset(owner,0xff,sizeof owner);memset(palette,0xff,sizeof palette);memset(out,0,sizeof out);
}
#define ARGS &trace,raster,rom,sizeof rom,cram,raw,owner,protect,palette,640,448,32,40,out,512u*160u,512
int main(void){
    for(unsigned i=0;i<64;i++)cram[2u*i+1u]=(uint8_t)(((i&7u)<<1u)|(((i>>4)&3u)<<5u));
    clear();unsigned col=60;
    ZTR206WallColumn *c=&trace.column[col];c->valid=1;c->height256=32u*256u;c->height_step=8*256;c->u256=256;
    for(unsigned i=0;i<256;i++)c->shade[i]=(uint8_t)i;
    memset(rom+0x12ef26u,0x22,512);
    for(unsigned y=0;y<80;y++){unsigned wall=y>=24&&y<56;cell(col,y,wall?0x22:0x44);trace.wall[off(col,y)]=(uint8_t)wall;}
    ZTR176WindowStats st;unsigned n;
    assert(!zt_r211_wall_overlay_at(ARGS,&st));
    assert(out[46u*512u+4u*col+3u]==0); /* native floor, old mask rejects */
    assert(!zt_r212_wall_edges(ARGS,&n)&&n>0);
    assert(out[46u*512u+4u*col+3u]==color(2));
    assert(!out[46u*512u+4u*col]); /* other side of sloped edge */
    unsigned expansion=n;
    memset(out,0,sizeof out);protect[off(col,23)]=1;
    assert(!zt_r212_wall_edges(ARGS,&n));assert(!out[46u*512u+4u*col+3u]);
    protect[off(col,23)]=0;owner[(40u+23u)*320u+32u+2u*col+1u]=UINT16_MAX;
    assert(!zt_r212_wall_edges(ARGS,&n));assert(!out[46u*512u+4u*col+3u]);
    /* Real zero nibble: only verified backdrop can be covered, not a
     * foreground pixel. Neighbor supplies wall palette (backdrop uses 33). */
    cell(col,23,0);unsigned src=(40u+23u)*320u+32u+2u*col+1u;
    owner[src]=(uint16_t)(ZT_R221_BACKGROUND_OWNER|off(col,23));palette[src]=33;raw[src]=color(33);
    memset(out,0,sizeof out);assert(!zt_r212_wall_edges(ARGS,&n));
    assert(out[46u*512u+4u*col+3u]==color(2));
    owner[src]=UINT16_MAX;memset(out,0,sizeof out);assert(!zt_r212_wall_edges(ARGS,&n));
    assert(!out[46u*512u+4u*col+3u]);
    /* R222: native transparent texel inside a depth-approved wall store.
     * It is not a geometry edge, so R221 incorrectly left it unchanged. */
    cell(col,30,0x20);src=(40u+30u)*320u+32u+2u*col+1u;
    owner[src]=(uint16_t)(ZT_R221_BACKGROUND_OWNER|off(col,30));palette[src]=33;raw[src]=color(33);
    memset(out,0,sizeof out);assert(!zt_r212_wall_edges(ARGS,&n));
    assert(out[60u*512u+4u*col+3u]==color(2));
    owner[src]=UINT16_MAX;memset(out,0,sizeof out);assert(!zt_r212_wall_edges(ARGS,&n));
    assert(!out[60u*512u+4u*col+3u]);
    owner[src]=(uint16_t)(ZT_R221_BACKGROUND_OWNER|off(col,30));
    protect[off(col,30)]=1;memset(out,0,sizeof out);assert(!zt_r212_wall_edges(ARGS,&n));
    assert(!out[60u*512u+4u*col+3u]);protect[off(col,30)]=0;
    unsigned mixed=(40u+31u)*320u+32u+2u*col+1u;
    palette[mixed]=18;raw[mixed]=color(18);
    palette[src]=(uint8_t)(0x80u|33u); /* actual B bank 2, visible backdrop 33 */
    memset(out,0,sizeof out);assert(!zt_r212_wall_edges(ARGS,&n));
    assert(out[60u*512u+4u*col+3u]==color(34));
    /* Test noninteger viewport coordinates, including row partitions. */
    {unsigned x0,y0,w,h;assert(!zt_r208_window_rect(639,447,32,40,&x0,&y0,&w,&h));
     memset(out,0,sizeof out);assert(!zt_r212_wall_edges(&trace,raster,rom,sizeof rom,cram,raw,owner,protect,palette,639,447,32,40,out,512u*160u,w,&n));
     unsigned found=0;for(unsigned yy=0;yy<h;yy++)for(unsigned xx=0;xx<w;xx++){
         unsigned nx=(xx+x0)*320u/639u-32u,ny=(yy+y0)*224u/447u-40u;
         if(nx==2u*col+1u&&ny==30u){assert(out[yy*w+xx]==color(34));found++;}}
     assert(found>0);}
    puts("PASS R222 transparent wall interior coverage; reject foreground/actor; actual B palette independent of neighbor");
    puts("PASS R221 subpixel wall edge extends over proven transparent backdrop, foreground remains protected");
    printf("PASS R212 sloping wall extends into verified adjacent background (%u samples); actor/VDP masks retained\n",expansion);
    clear();col=50;unsigned y=12,o=off(col,y);
    trace.actor_count=trace.actor_stores=1;
    trace.actors[0]=(ZTR207Actor){0x30000,50,12,16,8,100,0};
    trace.sample[o]=(ZTR207ActorSample){0x31000,1,0,0x33,0x44,1};
    cell(col,y,0x33);protect[o]=1;
    for(unsigned i=0;i<256;i++)rom[0x31000+i]=(uint8_t)i;
    rom[0x30000]=0x33;rom[0x30001]=0;rom[0x30003]=0x33;
    assert(!zt_r211_actor_overlay_at(ARGS,&n));assert(!out[2u*y*512u+4u*col]);
    assert(!zt_r212_actor_overlay_at(ARGS,&n)&&n>0);
    assert(out[2u*y*512u+4u*col]==color(4));
    assert(out[(2u*y+1u)*512u+4u*col]==color(3));
    memset(out,0,sizeof out);trace.sample[o].under_valid=0;
    assert(!zt_r212_actor_overlay_at(ARGS,&n));assert(!out[2u*y*512u+4u*col]);
    trace.sample[o].under_valid=1;trace.sample[o].under=0;
    assert(!zt_r212_actor_overlay_at(ARGS,&n));assert(!out[2u*y*512u+4u*col]);
    trace.sample[o].under=0x44;protect[o]=3;
    assert(!zt_r212_actor_overlay_at(ARGS,&n));assert(!out[2u*y*512u+4u*col]);
    puts("PASS R212 transparent subpixel restores captured opaque background only; unknown/overlap/stale data protected");
    /* R222: resample a transparent actor lane, using opaque sibling as
     * actual B tile palette. The synthetic texture exposes its second source row. */
    clear();col=50;y=12;o=off(col,y);
    trace.actor_count=trace.actor_stores=1;
    trace.actors[0]=(ZTR207Actor){0x30000,50,12,16,8,100,0};
    trace.sample[o]=(ZTR207ActorSample){0x31000,1,0,0x30,0x44,1};
    cell(col,y,0x30);protect[o]=1;
    src=(40u+y)*320u+32u+2u*col+1u;
    owner[src]=(uint16_t)(ZT_R221_BACKGROUND_OWNER|o);palette[src]=33;raw[src]=color(33);
    rom[0x30000]=0x30;rom[0x30001]=0x33;
    assert(!zt_r212_actor_overlay_at(ARGS,&n));
    assert(out[2u*y*512u+4u*col+2u]==color(3));
    owner[src]=UINT16_MAX;memset(out,0,sizeof out);assert(!zt_r212_actor_overlay_at(ARGS,&n));
    assert(!out[2u*y*512u+4u*col+2u]);
    owner[src]=(uint16_t)(ZT_R221_BACKGROUND_OWNER|o);owner[src-1u]=UINT16_MAX;
    palette[src]=(uint8_t)(0xc0u|33u);
    memset(out,0,sizeof out);assert(!zt_r212_actor_overlay_at(ARGS,&n));assert(out[2u*y*512u+4u*col+2u]==color(51));
    puts("PASS R222 transparent actor lane; reject foreground, actual B bank even with protected sibling");
    return 0;
}
