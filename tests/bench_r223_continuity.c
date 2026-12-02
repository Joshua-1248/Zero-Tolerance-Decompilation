#define _POSIX_C_SOURCE 200809L
#include "native_menu_vdp.h"
#include "native_window3d_r176.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
extern int old_zt_r211_wall_overlay_at(const ZTR206WallTrace *,const uint8_t *,const uint8_t *,size_t,const uint8_t *,const uint32_t *,const uint16_t *,const uint8_t *,const uint8_t *,unsigned,unsigned,unsigned,unsigned,uint32_t *,size_t,unsigned,ZTR176WindowStats *);
extern int old_zt_r212_wall_edges(const ZTR206WallTrace *,const uint8_t *,const uint8_t *,size_t,const uint8_t *,const uint32_t *,const uint16_t *,const uint8_t *,const uint8_t *,unsigned,unsigned,unsigned,unsigned,uint32_t *,size_t,unsigned,unsigned *);
extern int old_zt_r212_actor_overlay_at(const ZTR206WallTrace *,const uint8_t *,const uint8_t *,size_t,const uint8_t *,const uint32_t *,const uint16_t *,const uint8_t *,const uint8_t *,unsigned,unsigned,unsigned,unsigned,uint32_t *,size_t,unsigned,unsigned *);
static uint32_t rgb[320*224],pix[2048*1024],old_pix[2048*1024];
static uint16_t owner[320*224];static uint8_t palette[320*224],rom[2097152],raster[10240],protect[10240],cram[128];
static ZTR206WallTrace trace;
static double now(void){struct timespec t;clock_gettime(CLOCK_MONOTONIC,&t);return t.tv_sec+t.tv_nsec/1e9;}
static unsigned off(unsigned col,unsigned y){return 80u*(col&~3u)+(col&3u)+4u*y;}
static uint32_t color(unsigned i){return 0xff000000u|((i&7u)*255u/7u)<<16;}
static void bench_overlay(void){memset(owner,0xff,sizeof owner);memset(palette,0xff,sizeof palette);for(unsigned i=0;i<64;i++)cram[2u*i+1u]=(uint8_t)((i&7u)<<1u);for(unsigned i=0;i<512u;i++)rom[0x12ef26u+i]=(uint8_t)(0x11u*(1+(i%6u)));for(unsigned col=0;col<128;col++){ZTR206WallColumn *c=&trace.column[col];c->valid=1;c->segment=1;c->height256=64u*256u;c->height_step=0;c->u256=(uint16_t)(col*96u);c->u_step=96;for(unsigned i=0;i<256;i++)c->shade[i]=(uint8_t)i;for(unsigned y=0;y<80;y++){unsigned o=off(col,y);trace.wall[o]=(uint8_t)(y>=8&&y<72);raster[o]=0x22;for(unsigned lane=0;lane<2;lane++){unsigned at=(40+y)*320+32+2*col+lane;owner[at]=(uint16_t)o;palette[at]=2;rgb[at]=color(2);}}}unsigned x,y,w,h;assert(!zt_r208_window_rect(2048,1434,32,40,&x,&y,&w,&h));ZTR176WindowStats a,b;unsigned e1,e2,m1,m2;trace.actor_count=trace.actor_stores=1;trace.actors[0]=(ZTR207Actor){0x30000,60,20,8,12,100,0};for(unsigned i=0;i<256;i++)rom[0x31000+i]=(uint8_t)i;memset(rom+0x30000,0x33,512);for(unsigned c=60;c<68;c++)for(unsigned r=20;r<32;r++){unsigned o=off(c,r);trace.sample[o]=(ZTR207ActorSample){0x31000,1,32,0x22,0x44,1};protect[o]=1;}
#define ARGS &trace,raster,rom,sizeof rom,cram,rgb,owner,protect,palette,2048,1434,32,40
#define OUT(p) p,sizeof(p)/sizeof((p)[0]),w
 double t=now();for(unsigned k=0;k<20;k++){assert(!old_zt_r211_wall_overlay_at(ARGS,OUT(old_pix),&a));assert(!old_zt_r212_wall_edges(ARGS,OUT(old_pix),&e1));assert(!old_zt_r212_actor_overlay_at(ARGS,OUT(old_pix),&m1));}double old=now()-t;t=now();for(unsigned k=0;k<20;k++){assert(!zt_r211_wall_overlay_at(ARGS,OUT(pix),&b));assert(!zt_r212_wall_edges(ARGS,OUT(pix),&e2));assert(!zt_r212_actor_overlay_at(ARGS,OUT(pix),&m2));}double new=now()-t;assert(!memcmp(pix,old_pix,(size_t)w*h*4u));assert(!memcmp(&a,&b,sizeof a)&&e1==e2&&m1==m2);printf("PASS R223 %ux%u overlay pixel parity, %u replaced; %.3f vs %.3f ms/frame (%.2fx)\n",w,h,b.replaced_pixels,old*50,new*50,old/new);}
int main(void){bench_overlay();return 0;}
