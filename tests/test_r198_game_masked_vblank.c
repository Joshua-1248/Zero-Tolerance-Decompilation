/* R198: VDP frame time must not depend on the 68000 SR interrupt mask. */
#include "native_game_r158.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
static uint8_t rom[0x100000],ram[65536];
static void regw(ZTR158Game *g,unsigned reg,unsigned val){
    zt_r158_io_write(&g->cpu,0xc00004u,0x8000u|(reg<<8)|val,2u);
}
static ZTR158Game *setup(unsigned enabled){
    ZTR158Game *g=calloc(1,sizeof *g); assert(g);
    ZTNativeMenuVDP *v=calloc(1,sizeof *v); assert(v);
    zt_native_menu_vdp_reset(v);
    assert(!zt_r158_game_init(g,rom,sizeof rom,ram,v,0xfff000u));free(v);
    regw(g,1,0x44u|(enabled?0x20u:0u));regw(g,12,2u);
    return g;
}
static void dispose(ZTR158Game *g){
    if(g->audio_ready)zt_audio_shutdown(&g->audio);
    if(g->z80_trace)fclose(g->z80_trace);
    pthread_cond_destroy(&g->cond);pthread_mutex_destroy(&g->lock);free(g);
}
static void advance(ZTR158Game *g,int64_t target){
    ZTCpu *c=&g->cpu;
    while(c->cycles<target){
        int64_t delta=target-c->cycles;
        if(delta>128)delta=128;
        STEP(c,0x1234u,delta);
    }
}
static void masked(unsigned in_irq){
    ZTR158Game *g=setup(1u); ZTCpu *c=&g->cpu;
    c->imask=in_irq?6u:7u;c->in_irq=in_irq;
    int64_t frame=ZT_R158_NTSC_FRAME_CYCLES;
    advance(g,frame);advance(g,2*frame);advance(g,3*frame);
    assert(g->vblanks==3 && g->vdp.odd_field && g->vdp.vint_occurred);
    assert(g->dma_vblank_deferred && !g->vdp.dma_68k_active);
    assert(g->audio_frame_mclk==3*ZT_R164_FRAME_MCLK);
    assert(g->z80.int_until==g->audio_frame_mclk/15+228);
    assert(!c->fault && c->a[7]==0xfff000u);
    c->in_irq=0;c->imask=5;c->step_limit=0;
    zt_cpu_poll_irq(c);
    assert(c->fault && c->a[7]==0xffeffau && !g->vdp.vint_occurred);
    assert(g->vblanks==3 && !g->dma_vblank_deferred);
    dispose(g);
}
static void disabled_then_enabled(void){
    ZTR158Game *g=setup(0);ZTCpu *c=&g->cpu;
    c->imask=5;
    advance(g,ZT_R158_NTSC_FRAME_CYCLES);
    assert(g->vblanks==1 && g->vdp.vint_occurred && !c->fault);
    assert(c->a[7]==0xfff000u);
    assert(zt_r158_io_read(c,0xc00004u,2u)&0x80u);
    regw(g,1,0x64u);
    c->step_limit=0;
    zt_cpu_poll_irq(c);
    assert(c->fault && c->a[7]==0xffeffau && !g->vdp.vint_occurred);
    assert(g->vblanks==1 && !g->dma_vblank_deferred);
    dispose(g);
}
int main(void){masked(0);masked(1);disabled_then_enabled();puts("PASS R198 ordinary masked VBlank, active ISR and late VINT enable");return 0;}
