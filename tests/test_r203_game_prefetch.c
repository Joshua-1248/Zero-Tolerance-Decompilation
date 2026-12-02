#include "native_game_r158.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
static void cmd(ZTR158Game *g,unsigned code,unsigned a){
    zt_r158_io_write(&g->cpu,0xc00004,((code&3u)<<14u)|(a&0x3fffu),2);
    zt_r158_io_write(&g->cpu,0xc00004,((code&0x3cu)<<2u)|(a>>14u),2);
}
static uint8_t rom[0x100000], ram[65536];
static void regw(ZTR158Game *g,unsigned r,unsigned v){
    zt_r158_io_write(&g->cpu,0xc00004,0x8000|(r<<8)|v,2);
}
static void test_long_copy(void){
    ZTR158Game *g=calloc(1,sizeof *g);ZTNativeMenuVDP *v=calloc(1,sizeof *v);assert(g&&v);
    zt_native_menu_vdp_reset(v);assert(!zt_r158_game_init(g,rom,sizeof rom,ram,v,0xfff000));free(v);
    if(g->audio_ready){zt_audio_shutdown(&g->audio);g->audio_ready=0;}
    g->cpu.imask=5;
    regw(g,1,0x74);regw(g,15,2);regw(g,19,0);regw(g,20,0);
    regw(g,21,0);regw(g,22,0);regw(g,23,0xc0);
    g->vdp.vram[0]=0x42;g->vdp.vram[1]=0x35;
    g->cpu.cycles=ZT_R158_NTSC_FRAME_CYCLES-100;
    cmd(g,0x30,0x2000);assert(g->vdp.dma_copy_active);
    cmd(g,0,0x2000);uint64_t release=g->vdp.read_deadline;
    assert(release>3*ZT_R164_FRAME_MCLK);
    (void)zt_r158_io_read(&g->cpu,0xc00000,2);
    assert(!g->vdp.dma_copy_active && g->vdp.dma_bytes_copy==65536);
    assert(g->vblanks==release/ZT_R164_FRAME_MCLK && g->vblanks>3);
    assert(g->dma_vblank_deferred && g->vdp.vint_occurred && !g->cpu.steps && !g->cpu.fault);
    assert(g->vdp.read_pending && g->vdp.read_address==0x2002);
    pthread_cond_destroy(&g->cond);pthread_mutex_destroy(&g->lock);free(g);
}
int main(void){
    ZTR158Game *g=calloc(1,sizeof *g);assert(g);
    zt_native_menu_vdp_reset(&g->vdp);g->vdp.reg[1]=0x44;
    g->cpu.user=g;g->cpu.ram=g->ram;g->cpu.irq_at=INT64_MAX;g->cpu.step_limit=UINT64_MAX;
    g->frame_interval_cycles=ZT_R158_NTSC_FRAME_CYCLES;
    zt_r177_game_raster_bind(g);zt_native_menu_vdp_fifo_enable(&g->vdp);
    cmd(g,1,0x100);for(unsigned i=0;i<4;i++)zt_r158_io_write(&g->cpu,0xc00000,0x1234+i,2);
    cmd(g,0,0x100);assert(g->cpu.cycles==0 && g->vdp.fifo_count==4);
    assert(zt_r158_io_read(&g->cpu,0xc00004,2)&0x100);
    uint64_t release=g->vdp.read_deadline;
    assert(zt_r158_io_read(&g->cpu,0xc00000,1)==0x12);
    assert((uint64_t)zt_r164_now_mclk(g)>=release && !g->vdp.fifo_count);
    int64_t cycles=g->cpu.cycles;
    assert(zt_r158_io_read(&g->cpu,0xc00003,1)==0x35 && g->cpu.cycles>cycles);
    g->cpu.cycles+=200; (void)zt_r158_io_read(&g->cpu,0xc00004,2);
    assert(g->vdp.read_valid);g->vdp.vram[0x104]=0xff;
    cycles=g->cpu.cycles;
    assert(zt_r158_io_read(&g->cpu,0xc00002,2)==0x1236 && g->cpu.cycles==cycles);
    assert(!g->cpu.fault);
    free(g);test_long_copy();puts("PASS R203 playable DATA reads: full FIFO wait, byte lanes, buffered read without stall, multi-frame DMA Copy wait");
}
