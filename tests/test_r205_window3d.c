/* R205 ROM-independent original camera, actor provenance and viewport fit. */
#include "native_window3d_r176.h"
#include "native_menu_vdp.h"
#include "native_present_r158.h"
#include <assert.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static uint8_t rom[2097152],ram[65536],cram[128],actors[10240];
static uint32_t frame[320*224],low[256*80],expected[320*224];
static uint16_t owner[320*224];
static uint8_t palette[320*224];
static void wr(uint8_t *p,unsigned at,unsigned v){p[at]=(uint8_t)(v>>8);p[at+1]=(uint8_t)v;}
/* Exercise actual generated-runtime STEP and WR8 semantics, including a
 * same-color actor store. Synthetic callback replaces the original renderer
 * only for this unit test; the actual retail trace requires a private ROM. */
static unsigned scratch_calls;
int zt_r164_in_gameplay(const ZTR158Game *g){return g && g->head_valid>=2;}
void zt_r158_game_00B9A6(ZTCpu *c){
    scratch_calls++;
    STEP(c,0x4766u,4);WR8(c,0xff3926u,0x33u);
    STEP(c,0xf290u,4);WR8(c,0xff3926u,0x33u);
    STEP(c,0xf28au,4);(void)RD8(c,0xff3927u);
    STEP(c,0x4766u,4);WR8(c,0xff3928u,0x44u);
    STEP(c,0xf6e6u,4);WR8(c,0xff6125u,0x55u);
    STEP(c,0xf6e8u,4);WR8(c,0xff3929u,0x66u);
}
static void test_trace(void){
    ZTR158Game *g=calloc(1,sizeof(*g));assert(g);
    ZTR158Pose pose={0,0,0,0,0};uint8_t raster[10240],plain[10240];
    g->cpu.rom=rom;g->cpu.rom_len=sizeof rom;
    assert(zt_r205_render_view_trace(g,&pose,raster,actors)==0);
    assert(zt_r158_render_view_scratch(g,&pose,plain)==0);
    assert(!memcmp(raster,plain,sizeof raster));
    assert(actors[0] && !actors[1] && !actors[2] && !actors[3] && actors[10239]);
    assert(g->head_ram[0x3926u]==0);
    pose.angle=512;assert(zt_r205_render_view_trace(g,&pose,raster,actors)==-1);
    /* Smooth presentation and enhancement share one trace/render. Turning
     * on tracing invalidates a previously untraced cached pose. DMA must
     * never report that a cached/interpolated raster was used. */
    ZTR166ViewCache cache={0};pose.angle=0;g->head_valid=2;
    unsigned before=scratch_calls;
    assert(zt_r205_present_cached(g,&pose,&cache,frame,320,320,224,0)==0);
    assert(cache.used && !cache.actor_valid && scratch_calls==before+1);
    assert(zt_r205_present_cached(g,&pose,&cache,frame,320,320,224,1)==0);
    assert(cache.used && cache.actor_valid && cache.actor[0] && scratch_calls==before+2);
    assert(zt_r205_present_cached(g,&pose,&cache,frame,320,320,224,1)==0);
    assert(cache.used && scratch_calls==before+2);
    g->vdp.dma_fill_active=1;
    assert(zt_r205_present_cached(g,&pose,&cache,frame,320,320,224,1)==0);
    assert(!cache.used && scratch_calls==before+2);
    g->vdp.dma_fill_active=0;g->head_ram[0x3926]=1;
    assert(zt_r205_present_cached(g,&pose,&cache,frame,320,320,224,1)==0);
    assert(!cache.used && scratch_calls==before+2);
    free(g);
}
static void test_vdp_owner(void){
    ZTNativeMenuVDP *v=calloc(1,sizeof(*v));assert(v);
    zt_native_menu_vdp_reset(v);v->reg[1]=0x40;v->reg[2]=0x30;
    v->reg[4]=7;v->reg[5]=0x54;v->reg[12]=1;v->reg[13]=0x2f;
    wr(v->cram,2,0x000e); /* all layers use identical RGB red */
    memset(v->vram+32,0x11,64);memset(v->vram+321u*32u,0x11,32);
    wr(v->vram,0xe000,1u);wr(v->vram,0xe002,0x5802u);wr(v->cram,2u*33u,0x000e);
    wr(v->vram,0xe004,321u);wr(v->vram,0xe006,1u);
    wr(v->vram,0xc000,1u); /* plane A covers original raster */
    wr(v->vram,0xa800,128u);wr(v->vram,0xa804,0x8001u);
    wr(v->vram,0xa806,152u); /* high priority sprite covers x=24..31 */
    assert(zt_r211_vdp_frame_owner(v,frame,owner,palette,320,32,8)==0);
    assert(zt_native_menu_vdp_frame(v,expected,320,32,8)==0);
    for(unsigned y=0;y<8;y++)for(unsigned x=0;x<32;x++){
        assert(frame[y*320+x]==expected[y*320+x]);
        assert(frame[y*320+x]==0xffff0000u);
        if(x>=8 && x<16)assert(owner[y*320+x]==32u+(7u-y)*4u+(15u-x)/2u);
        else assert(owner[y*320+x]==UINT16_MAX);
        assert(palette[y*320+x]==(x>=8 && x<16?33u:UINT8_MAX));
    }
    uint64_t key=zt_r211_vdp_ownership_key(v);
    wr(v->vram,0xe002,0x1802u); /* RGB identical, palette owner changed */
    assert(key!=zt_r211_vdp_ownership_key(v));
    assert(!zt_r211_vdp_frame_owner(v,frame,owner,palette,320,32,8));
    for(unsigned y=0;y<8;y++)assert(!memcmp(frame+y*320u,expected+y*320u,32u*sizeof(*frame)));
    assert(palette[8]==1u);
    wr(v->vram,0xe002,0x5802u);assert(key==zt_r211_vdp_ownership_key(v));
    v->fifo_now+=100;assert(key==zt_r211_vdp_ownership_key(v));
    puts("PASS R211 RGB-identical palette change invalidates ownership cache");
    v->reg[0]=0x20;wr(v->vram,0xc000,0);assert(zt_r211_vdp_frame_owner(v,frame,owner,palette,320,32,8)==0);
    assert(owner[0]==UINT16_MAX && owner[8]!=UINT16_MAX);
    assert(palette[0]==UINT8_MAX && palette[8]==33u);
    v->reg[1]=0;assert(zt_r211_vdp_frame_owner(v,frame,owner,palette,320,32,8)==0);
    assert(owner[8]==UINT16_MAX && palette[8]==UINT8_MAX);
    v->reg[1]=0x40;v->reg[12]=9;assert(zt_r211_vdp_frame_owner(v,frame,owner,palette,320,32,8)==0);
    assert(owner[8]==UINT16_MAX && palette[8]==UINT8_MAX);free(v);
}
static ZTR162WorldScene scene(void){
    memset(rom,0,sizeof rom);memset(ram,0,sizeof ram);memset(cram,0,sizeof cram);
    ram[0x1025]=0xff;ram[0x1026]=0x7c;ram[0x1027]=0xd6;
    ram[0x7bc7]=1;rom[0xe23f]=1;
    for(unsigned i=0;i<8;i++)ram[0x63c6+i*2+1]=1;
    for(unsigned x=0;x<32;x++)ram[0x7cd6+12*32+x]=1;
    for(unsigned x=0;x<16;x++)for(unsigned y=0;y<32;y++){
        unsigned c=(x+y)%14+1;rom[0x12ef26+512+x*32+y]=(uint8_t)((c<<4)|((c%14)+1));
    }
    for(unsigned i=0;i<16;i++)wr(cram,2*i,((i&7)<<1)|((i&7)<<5));
    return (ZTR162WorldScene){ram,sizeof ram,rom,sizeof rom,cram,sizeof cram,15*256+128,17*256+128,0,-256,0};
}
static void test_overlay(void){
    ZTR162WorldScene s=scene();ZTR162WallColumn columns[129];ZTR176WindowStats st;
    uint32_t small[129*80];
    assert(zt_r162_world_render_columns(&s,small,129*80,129,129,80,columns,129,NULL)==0);
    /* $B9A6 subtracts ASR.W #3 from direction: y=17.625, wall entry y=13. */
    assert(fabs(columns[64].distance-4.625)<1e-9);
    assert(fabs((columns[64].bottom-columns[64].top)-64.0/4.625)<1e-9);
    s.dir_y=-128;assert(zt_r162_world_render_columns(&s,small,129*80,129,129,80,columns,129,NULL)==0);
    assert(fabs(columns[64].distance-4.5625)<1e-9);
    assert(fabs((columns[64].bottom-columns[64].top)-64.0/(4.5625*0.5))<1e-9);
    s.dir_y=-256;
    assert(zt_r162_world_render(&s,low,256*80,256,256,80,NULL)==0);
    memset(frame,0,sizeof frame);memset(owner,0xff,sizeof owner);memset(actors,0,sizeof actors);
    unsigned found=0,ax=0,ay=0,bx=0,by=0;
    for(unsigned y=0;y<80;y++)for(unsigned x=0;x<256;x++){
        unsigned p=(y+53)*320+x+32;frame[p]=low[y*256+x];
        if(low[y*256+x]>>24){owner[p]=(uint16_t)(1u+(x/2u)*80u+y)%10240u;
            if(y>=35 && y<=45 && x>64 && x<192){if(found==0){ax=x;ay=y;found=1;}else if(found==1 && x>ax+4){bx=x;by=y;found=2;}}
        }
    }
    assert(found==2);
    actors[owner[(ay+53)*320+ax+32]]=1;owner[(by+53)*320+bx+32]=UINT16_MAX;
    unsigned x0,y0,w,h;assert(zt_r205_window_rect(913,639,&x0,&y0,&w,&h)==0);
    assert(x0==92 && y0==152);
    uint32_t *out=malloc((size_t)w*h*4);assert(out);
    assert(zt_r205_wall_overlay(&s,frame,owner,actors,913,639,out,(size_t)w*h,w,&st)==0);
    assert(st.replaced_pixels>100 && st.protected_pixels>0);
    unsigned blocked=0,changed=0;
    for(unsigned y=0;y<h;y++)for(unsigned x=0;x<w;x++){
        unsigned sx=(x+x0)*320/913,sy=(y+y0)*224/639;
        assert(sx>=32 && sx<288 && sy>=53 && sy<133);
        uint16_t id=owner[sy*320+sx];uint32_t px=out[(size_t)y*w+x];
        if(id>=10240 || actors[id]){assert(!px);blocked++;}
        if(px && px!=frame[sy*320+sx])changed++;
    }
    assert(blocked && changed>100);
    /* Exact coverage of noninteger fits, including boundaries. */
    for(unsigned fw=320;fw<1000;fw+=17){unsigned fh=fw*7/10+1;
        assert(!zt_r205_window_rect(fw,fh,&x0,&y0,&w,&h));
        assert((x0-1)*320/fw<32 && x0*320/fw>=32);
        assert((x0+w-1)*320/fw<288 && (x0+w)*320/fw>=288);
        assert((y0-1)*224/fh<53 && y0*224/fh>=53);
        assert((y0+h-1)*224/fh<133 && (y0+h)*224/fh>=133);
    }
    printf("R205 %u overlay pixels, %u protected, %u independent color samples\n",st.replaced_pixels,st.protected_pixels,changed);
    free(out);
}
int main(void){test_trace();test_vdp_owner();test_overlay();puts("PASS R205 camera, original actor-write trace, VDP ownership, exact fitted coordinates");return 0;}
