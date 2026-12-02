/* Synthetic original STEP-level wall observations. No retail ROM supplied. */
#include "native_window3d_r176.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static uint8_t rom[2097152],raster[10240],actor[10240],cram[128];
static ZTR206WallTrace trace;
static uint32_t raw[320*224];static uint16_t owner[320*224];
static unsigned trace_mode;
static uint8_t palette[320*224];
static void word(uint8_t *r,unsigned a,unsigned v){r[a]=(uint8_t)(v>>8);r[a+1]=(uint8_t)v;}
static unsigned offset(unsigned x,unsigned y){return 80u*(x&~3u)+(x&3u)+4u*y;}
int zt_r164_in_gameplay(const ZTR158Game *g){return g&&g->head_valid>=2;}
static void emit_column(ZTCpu *c,unsigned x,unsigned height,unsigned mode){
    c->a[4]=0xff6126u+2u*x;c->d[2]=height*256u;c->d[1]=256u;c->d[6]=512u;
    c->a[1]=0x12ef26u+512u+32u*4u;c->a[2]=0x12ef26u+1024u+32u*4u;
    WR32(c,0xff0e70u,0xff63c6u);WR16(c,0xff0e5cu,0x0080u);
    WR32(c,0xff0eaau,0x4392u);WR32(c,0xff0ea6u,0x4292u);
    STEP(c,mode,8);
    for(unsigned y=24;y<56;y++){
        c->a[0]=0xff3926u+offset(x,y);
        STEP(c,0x48b8u,18);WR8(c,c->a[0],0x33u);
    }
    c->a[0]=0xff3926u+offset(x,23);
    STEP(c,0x4766u,8);WR8(c,c->a[0],0x33u); /* same-color floor, not art */
}
void zt_r158_game_00B9A6(ZTCpu *c){
    STEP(c,0xccb6u,20);
    emit_column(c,63,32,0xce46u);emit_column(c,64,32,0xcf84u);
    emit_column(c,65,32,0xd210u);
    if(trace_mode){c->a[4]=0xff6126u+2u*65u+2u;STEP(c,0xd6a8u,4);}
    STEP(c,0xf290u,4);WR8(c,0xff3926u+offset(64,40),0x33u);
}
static uint32_t color(unsigned i){unsigned w=(unsigned)cram[i*2u]*256u+cram[i*2u+1u];return 0xff000000u|(((w>>1)&7u)*255u/7u)<<16|(((w>>5)&7u)*255u/7u)<<8|(((w>>9)&7u)*255u/7u);}
int main(void){
    ZTR158Game *g=calloc(1,sizeof(*g));assert(g);ZTR158Pose pose={0};
    g->cpu.rom=rom;g->cpu.rom_len=sizeof rom;
    for(unsigned i=0;i<8;i++)word(g->head_ram,0x63c6u+2u*i,1u+(i&1u));
    for(unsigned i=0;i<256;i++)rom[0x4292u+i]=(uint8_t)i;
    for(unsigned x=0;x<16;x++)for(unsigned y=0;y<32;y++){
        unsigned n=(x+y)%6u+1u;
        rom[0x12ef26u+512u+32u*x+y]=(uint8_t)((n<<4)|((n%6u)+1u));
        rom[0x12ef26u+1024u+32u*x+y]=(uint8_t)((((n+1u)%6u+1u)<<4)|n);
    }
    for(unsigned i=0;i<64;i++)word(cram,i*2u,((i&7u)<<1)|(((i>>3)&7u)<<5));
    trace_mode=1;assert(!zt_r206_render_view_trace(g,&pose,raster,actor,&trace));
    assert(trace.segments==1 && trace.accepted==3);
    assert(trace.column[63].valid && trace.column[64].valid && !trace.column[65].valid);
    assert(trace.column[64].tex[0]==1 && trace.column[64].tex[1]==2);
    assert(trace.column[64].height256==8192 && trace.column[64].height_step==256 && trace.column[64].u256==1152);
    assert(trace.column[64].shade[0x45]==0x45);
    assert(trace.wall[offset(64,39)] && !trace.wall[offset(64,23)] && !trace.wall[offset(65,40)]);
    assert(actor[offset(64,40)] && g->head_ram[0x3926u+offset(64,40)]==0);
    trace_mode=0;assert(!zt_r206_render_view_trace(g,&pose,raster,actor,&trace));assert(trace.column[65].valid);
    memset(owner,0xff,sizeof owner);
    for(unsigned x=126;x<132;x++)for(unsigned y=23;y<56;y++){
        unsigned src=(53+y)*320+32+x;owner[src]=(uint16_t)offset(x/2u,y);raw[src]=color(3);
    }
    owner[(53+39)*320+32+128]=UINT16_MAX; /* same-color VDP foreground */
    unsigned x0,y0,w,h;assert(!zt_r205_window_rect(913,639,&x0,&y0,&w,&h));
    uint32_t *out=malloc((size_t)w*h*4);assert(out);ZTR176WindowStats st;
    assert(!zt_r206_wall_overlay(&trace,raster,rom,sizeof rom,cram,raw,owner,actor,913,639,out,(size_t)w*h,w,&st));
    assert(st.replaced_pixels>100 && st.protected_pixels>0);
    unsigned changed=0;for(unsigned y=0;y<h;y++)for(unsigned x=0;x<w;x++){
        unsigned ox=(x+x0)*320/913-32,oy=(y+y0)*224/639-53;
        unsigned src=(oy+53)*320+ox+32,off=offset(ox/2u,oy);uint32_t v=out[(size_t)y*w+x];
        if(!trace.wall[off]||actor[off]||owner[src]!=off)assert(!v);
        if(v&&v!=raw[src])changed++;
    }
    assert(changed>100);
    /* Unknown/ambiguous palette banks may not overwrite the original. */
    for(unsigned bank=16;bank<64;bank+=16)word(cram,(bank+3u)*2u,6u);
    assert(!zt_r206_wall_overlay(&trace,raster,rom,sizeof rom,cram,raw,owner,actor,913,639,out,(size_t)w*h,w,&st));
    for(unsigned y=0;y<h;y++)for(unsigned x=0;x<w;x++){
        unsigned sx=(x+x0)*320/913,sy=(y+y0)*224/639;
        uint32_t v=out[(size_t)y*w+x];if(v)assert(v==raw[sy*320+sx]);
    }
    /* R211: actual palette index disambiguates identical old RGB. */
    memset(palette,0xff,sizeof palette);
    for(unsigned i=0;i<320u*224u;i++)if(owner[i]<10240u)palette[i]=19;
    assert(!zt_r211_wall_overlay_at(&trace,raster,rom,sizeof rom,cram,raw,owner,actor,palette,913,639,32,53,out,(size_t)w*h,w,&st));
    unsigned exact_changed=0;
    for(unsigned y=0;y<h;y++)for(unsigned x=0;x<w;x++){
        unsigned sx=(x+x0)*320/913,sy=(y+y0)*224/639,src=sy*320+sx;
        uint32_t v=out[(size_t)y*w+x];
        if(owner[src]==UINT16_MAX)assert(!v);
        if(v&&v!=raw[src])exact_changed++;
    }
    assert(exact_changed>100);
    printf("PASS R211 exact palette resolves ambiguous walls (%u changed)\n",exact_changed);
    free(out);free(g);
    printf("PASS R206 original segment/column trace, texture pointer pair, floor/actor/VDP protection, independent host samples (%u changed)\n",changed);return 0;
}
