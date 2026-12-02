/* Original wall code, actual native gameplay observer, no scratch renderer. */
#include "native_window3d_r176.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
extern void f_00CCB6(ZTCpu *c);
static uint8_t rom[2097152];
static void prepare(ZTR158Game *g,int enabled){
    ZTCpu *c=&g->cpu;
    c->ram=g->ram;c->rom=rom;c->rom_len=sizeof rom;
    c->a[6]=0xff8000;c->a[7]=0xffef00;c->a[2]=0xff2000;c->a[3]=0xff2020;
    c->step_limit=20000000;c->irq_at=INT64_MAX;
    g->head_valid=2;g->capture_render=1;g->r229_window3d=enabled;
    g->vdp.reg[1]=0x40;g->vdp.reg[12]=1;g->vdp.reg[16]=1;g->vdp.reg[4]=7;
    g->vdp.reg[2]=0x30;g->vdp.reg[5]=0x6e;g->vdp.reg[13]=0x3e;
    for(unsigned j=0;j<10;j++)for(unsigned i=0;i<32;i++){
        unsigned a=57344+2*((5+j)*64+4+i),t=1+i*10+j;
        g->vdp.vram[a]=t>>8;g->vdp.vram[a+1]=t;
    }
    for(unsigned i=0;i<64;i++){g->vdp.cram[2*i]=(i&7)*2;g->vdp.cram[2*i+1]=((i&7)*2)|((i&7)*32);}
    WR16(c,0xff200cu,96);WR16(c,0xff200eu,63);
    WR16(c,0xff202cu,102);WR16(c,0xff202eu,65);
    WR32(c,0xff0e70u,0xff63c6u);WR16(c,0xff0e5cu,0);WR16(c,0xff0e5eu,255);
    WR32(c,0xff0eaau,0x4392u);WR32(c,0xff0ea6u,0x4292u);
    for(unsigned i=0;i<8;i++)WR16(c,0xff63c6u+2u*i,i+1u);
    zt_r177_game_raster_bind(g);
}
static void run(ZTR158Game *g){
    ZTCpu *c=&g->cpu;zt_r208_render_begin(c);
    PUSH32(c,0x16d4u);f_00CCB6(c);assert(!c->fault);
    zt_r208_render_end(c);
    assert(g->render_snapshot[g->render_slot].valid);
    memcpy(g->vdp.vram+0x20,g->ram+0x3926,10240);
}
/* Exercise the actual long-DMA wait while the observer is armed. It must
 * never interpret a bus wait as a stream of one-cycle instructions. */
static void regw(ZTR158Game *g,unsigned reg,unsigned val){zt_r158_io_write(&g->cpu,0xc00004,0x8000|(reg<<8)|val,2);}
static void dma_case(ZTR158Game *g,int enabled){
    static uint8_t ram[65536];ZTNativeMenuVDP *v=calloc(1,sizeof *v);assert(v);
    zt_native_menu_vdp_reset(v);assert(!zt_r158_game_init(g,rom,sizeof rom,ram,v,0xfff000));free(v);
    g->head_valid=2;g->capture_render=1;g->r229_window3d=enabled;
    g->cpu.imask=7;regw(g,1,0x54);regw(g,12,2);regw(g,15,2);
    g->cpu.cycles=ZT_R158_NTSC_FRAME_CYCLES-32;
    zt_r208_render_begin(&g->cpu);
    regw(g,19,0);regw(g,20,0);regw(g,21,0);regw(g,22,0x80);regw(g,23,0x7f);
    zt_r158_io_write(&g->cpu,0xc00004,0x4000,2);zt_r158_io_write(&g->cpu,0xc00004,0x0080,2);
    assert(!g->cpu.fault&&g->vblanks>=2&&g->vdp.dma_words_68k==65536&&!g->cpu.steps);
    zt_r208_render_end(&g->cpu);
}
static void dma_parity(void){
    ZTR158Game *a=calloc(1,sizeof *a),*b=calloc(1,sizeof *b);assert(a&&b);
    dma_case(a,0);dma_case(b,1);
    assert(a->cpu.cycles==b->cpu.cycles&&a->cpu.raster_at==b->cpu.raster_at&&a->cpu.irq_at==b->cpu.irq_at);
    assert(a->vblanks==b->vblanks&&a->r213_bus_wait_cycles==b->r213_bus_wait_cycles);
    assert(a->dma_vblank_deferred==b->dma_vblank_deferred&&a->audio_frame_mclk==b->audio_frame_mclk);
    assert(!memcmp(a->vdp.vram,b->vdp.vram,sizeof a->vdp.vram));
    printf("PASS R229 observer preserves 65536-word DMA, %llu VBlanks, %llu bus-wait cycles\n",(unsigned long long)a->vblanks,(unsigned long long)a->r213_bus_wait_cycles);
    zt_r229_trace_destroy(b);
    if(a->audio_ready)zt_audio_shutdown(&a->audio);
    if(b->audio_ready)zt_audio_shutdown(&b->audio);
    pthread_cond_destroy(&a->cond);pthread_mutex_destroy(&a->lock);pthread_cond_destroy(&b->cond);pthread_mutex_destroy(&b->lock);free(a);free(b);
}
int main(void){
    ZTR158Game *a=calloc(1,sizeof *a),*b=calloc(1,sizeof *b);
    ZTR166ViewCache *cache=calloc(1,sizeof *cache);assert(a&&b&&cache);
    for(unsigned i=1;i<=8;i++)for(unsigned j=0;j<512;j++){
        unsigned c=(i+j%32)%7+1,d=(i+j/32)%7+1;rom[0x12ef26u+i*512u+j]=(c<<4)|d;
    }
    prepare(a,0);prepare(b,1);run(a);run(b);
    assert(a->cpu.steps==b->cpu.steps&&a->cpu.cycles==b->cpu.cycles&&a->cpu.raster_at==b->cpu.raster_at);
    assert(a->cpu.raster_hook==b->cpu.raster_hook&&!b->cpu.footprint&&!b->r229_live_active);
    assert(!memcmp(a->ram,b->ram,sizeof a->ram)&&!memcmp(&a->vdp,&b->vdp,sizeof a->vdp));
    assert(!zt_r229_live_cache(a,cache));assert(zt_r229_live_cache(b,cache));
    assert(cache->walls.accepted==3&&cache->walls.segments==1);
    assert(!memcmp(cache->raster,b->ram+0x3926,10240));
    for(unsigned x=63;x<=65;x++)assert(cache->walls.column[x].valid);
    /* Composite the actual traced raster, not synthetic ownership. */
    uint32_t *raw=calloc(320*224,4);uint16_t *owner=calloc(320*224,2);
    uint8_t *palette=calloc(320*224,1),*under=calloc(320*224,1);
    uint32_t *out=calloc(1024*320,4);assert(raw&&owner&&palette&&under&&out);
    assert(!zt_r225_present_owned(b,&cache->pose,cache,raw,320,320,224,1,owner,palette,under)&&cache->used);
    ZTR176WindowStats st;assert(!zt_r225_wall_overlay_at(&cache->walls,cache->raster,rom,sizeof rom,b->vdp.cram,raw,owner,cache->actor,palette,under,1280,896,32,40,out,1024*320,1024,&st));
    assert(st.replaced_pixels>1000);
    unsigned changed=0;for(unsigned y=0;y<320;y++)for(unsigned x=0;x<1024;x++){
        uint32_t px=out[y*1024+x];if(px&&px!=raw[(40+y/4)*320+32+x/4])changed++;
    }
    assert(changed>100);
    b->vdp.dma_copy_active=1;b->vblanks+=12;b->vdp.vram[0x20]^=1;
    assert(zt_r229_live_cache(b,cache));assert(!zt_r225_present_owned(b,&cache->pose,cache,raw,320,320,224,1,owner,palette,under)&&cache->used);
    assert(b->vdp.dma_copy_active);
    b->vdp.dma_copy_active=0;b->vblanks=20;
    unsigned prior=b->render_slot,next=(prior+1u)%3u;
    b->render_snapshot[prior].vblank=19;
    b->render_snapshot[next]=b->render_snapshot[prior];
    b->render_snapshot[next].serial++;b->render_snapshot[next].vblank=20;
    b->render_snapshot[next].raster[0]^=0x11;
    b->render_slot=next;
    memcpy(b->vdp.vram+0x20,b->render_snapshot[prior].raster,10240);
    assert(zt_r208_displayed_snapshot(b)==&b->render_snapshot[prior]);
    assert(zt_r220_source_snapshot(b)==&b->render_snapshot[next]);
    assert(zt_r229_live_cache(b,cache)&&cache->head_tick==b->render_snapshot[prior].serial);
    b->render_snapshot[prior].vblank=16;b->render_snapshot[prior].pose[0]=20;
    b->render_snapshot[next].pose[0]=60;
    b->vblanks=22;ZTR158Pose smooth;
    assert(!zt_r220_smooth_pose(b,0,&smooth)&&smooth.x==40);
    b->render_snapshot[next].visible=1;b->render_snapshot[next].visible_vblank=22;
    assert(!zt_r220_smooth_pose(b,0,&smooth)&&smooth.x==40);
    b->vblanks=23;assert(!zt_r220_smooth_pose(b,0,&smooth)&&smooth.x==50);
    puts("PASS R230 independent smooth camera advances monotonically when DMA marks the scene visible");
    b->vblanks+=7;assert(!zt_r229_live_cache(b,cache));
    puts("PASS R230 newest independent source despite older exact VDP raster; bounded live-trace fallback");
    b->cadence_generation++;assert(!zt_r229_live_cache(b,cache));
    printf("PASS R229 actual original wall renderer -> live trace -> high-res compositor: %u sampled / %u changed, %llu unchanged CPU steps, %lld cycles\n",st.replaced_pixels,changed,(unsigned long long)b->cpu.steps,(long long)b->cpu.cycles);
    zt_r229_trace_destroy(b);free(a);free(b);free(cache);free(raw);free(owner);free(palette);free(under);free(out);dma_parity();return 0;
}
