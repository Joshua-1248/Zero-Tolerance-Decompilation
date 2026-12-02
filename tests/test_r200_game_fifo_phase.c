/* R200: playable FIFO, DMA and HV ports share one synthetic raster origin. */
#include "native_game_r158.h"
#include "native_vdp_beam_r172.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
static uint8_t rom[0x100000], ram[65536];
static const unsigned h32[]={230,510,810,970,1130,1450,1610,1770,2090,2250,2410,2730,2890,3050,3350,3370};
static const unsigned h40[]={352,820,948,1076,1332,1460,1588,1844,1972,2100,2356,2484,2612,2868,2996,3124,3364,3380};
/* Independent test oracle in beam-relative coordinates, no scheduler calls. */
static uint64_t next(uint64_t now,unsigned mode,unsigned visible,unsigned display,unsigned refresh){
    uint64_t pos=(now%ZT_R172_FRAME_MCLK+224*3420u+(mode?796u:764u))%ZT_R172_FRAME_MCLK;
    unsigned line=(unsigned)(pos/3420u),h=(unsigned)(pos%3420u);
    uint64_t base=now;
    for(;;){
        if(display && line<visible){
            const unsigned *table=mode?h40:h32;
            for(unsigned i=0;i<(mode?18u:16u);i++) if(table[i]>h)return base+table[i]-h;
        }else{
            unsigned n=mode?204u:166u,lost=refresh?(mode?6u:5u):0u;
            for(unsigned i=0;i<n;i++){
                if(lost && (2*i*lost+n)/(2*n)!=(2*(i+1)*lost+n)/(2*n))continue;
                unsigned slot=(i+1)*3420u/(n+1);
                if(slot>h)return base+slot-h;
            }
        }
        base+=3420u-h;h=0;line=(line+1)%262;
    }
}
static void regw(ZTR158Game *g,unsigned r,unsigned val){zt_r158_io_write(&g->cpu,0xc00004u,0x8000u|(r<<8)|val,2);}
static void cmd(ZTR158Game *g,unsigned code,unsigned address){
    zt_r158_io_write(&g->cpu,0xc00004u,((code&3)<<14)|(address&0x3fff),2);
    zt_r158_io_write(&g->cpu,0xc00004u,((code&0x3c)<<2)|(address>>14),2);
}
static void sweep(unsigned mode,unsigned visible,unsigned display){
    ZTR158Game *g=calloc(1,sizeof *g); ZTNativeMenuVDP *v=calloc(1,sizeof *v);assert(g&&v);
    zt_native_menu_vdp_reset(v);assert(!zt_r158_game_init(g,rom,sizeof rom,ram,v,0xfff000));free(v);
    g->cpu.imask=7;
    regw(g,1,0x14|(display?0x40:0)|(visible==240?8:0));regw(g,12,mode);regw(g,15,2);
    /* Cover every line and both sides of H/V transitions with independent
     * cycle-to-clock conversion. FIFO writes use the original CPU bus. */
    const uint64_t frame=ZT_R158_NTSC_FRAME_CYCLES;
    for(unsigned i=0;i<262;i++){
        for(unsigned k=0;k<3;k++){
            g->cpu.cycles=(int64_t)((i*3420u+k*1100u)*frame/ZT_R172_FRAME_MCLK);
            uint64_t now=(uint64_t)zt_r164_now_mclk(g);
            const uint64_t pos=(now+224u*3420u+(mode?796u:764u))%ZT_R172_FRAME_MCLK;
            const uint16_t status=(uint16_t)zt_r158_io_read(&g->cpu,0xc00004u,2);
            assert(!!(status&8u)==(pos/3420u>=visible));
            uint64_t a=next(now,mode,visible,display,0),b=next(a,mode,visible,display,0);
            cmd(g,1,0x2000);zt_r158_io_write(&g->cpu,0xc00000u,0x1234,2);
            assert(g->vdp.fifo_count==1 && g->vdp.fifo_ready[g->vdp.fifo_head]==b);
            zt_native_menu_vdp_fifo_advance(&g->vdp,b);
        }
    }
    /* DMA uses exactly the same shifted schedule including refresh loss. */
    g->cpu.cycles=frame-20;
    uint64_t now=(uint64_t)zt_r164_now_mclk(g),end=now;
    for(unsigned i=0;i<32;i++)end=next(end,mode,visible,display,1);
    regw(g,19,32);regw(g,20,0);regw(g,21,0);regw(g,22,0x80);regw(g,23,0x7f);
    cmd(g,0x23,0);
    assert(g->vdp.dma_68k_end==end && g->vdp.dma_words_68k==32 && !g->vdp.dma_68k_active && !g->cpu.fault);
    /* Cross a real scheduled boundary, then reserve a word at the next
     * absolute frame clock. The origin must not be added twice. */
    if(g->cpu.cycles<(int64_t)frame+100)g->cpu.cycles=(int64_t)frame+100;
    g->cpu.raster_hook(&g->cpu);
    assert(g->vblanks>=1u);
    now=(uint64_t)zt_r164_now_mclk(g);
    uint64_t b=next(next(now,mode,visible,display,0),mode,visible,display,0);
    cmd(g,1,0x2000);zt_r158_io_write(&g->cpu,0xc00000u,0x5678,2);
    assert(g->vdp.fifo_count==1 && g->vdp.fifo_ready[g->vdp.fifo_head]==b);
    zt_native_menu_vdp_fifo_advance(&g->vdp,b);
    assert(g->vdp.vram[0x2000]==0x56 && g->vdp.vram[0x2001]==0x78);
    zt_audio_shutdown(&g->audio);if(g->z80_trace)fclose(g->z80_trace);
    pthread_cond_destroy(&g->cond);pthread_mutex_destroy(&g->lock);free(g);
}
int main(void){for(unsigned m=0;m<2;m++){sweep(m,224,1);sweep(m,240,1);sweep(m,224,0);}puts("PASS R200 playable FIFO/DMA phase: H32/H40, 224/240, display off, all raster lines");}
