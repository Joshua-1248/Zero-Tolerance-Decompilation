#include "port.h"
#include "native_original_intro_r148.h"
#include "native_original_vblank.h"
#include "native_original_vdp_setup_r143.h"
#include "boot_stage2.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>

static uint16_t vram16(const ZTNativePort *p,unsigned a) {
    return (uint16_t)(((unsigned)p->native.menu_vdp.vram[a&65535u]<<8u)|
                       p->native.menu_vdp.vram[(a+1u)&65535u]);
}
static int stage(ZTNativePort *p,ZTR148IntroText *s) {
    ZTR148IntroResult out;
    uint32_t next=0;
    if(zt_vdp_init_bf2(p->native.rom,p->native.rom_len,&p->bus)!=0 ||
       zt_port_joypad_detect(p)!=0 ||
       zt_native_original_intro_preflight_r148(&p->bus,0u,&out)!=1)
        return -1;
    /* One frame is enough for this test's setup: we test the incremental
     * lettering below, not the previously verified palette-fade duration. */
    if(zt_native_original_intro_text_begin_r148(&p->bus,0x0cb3a8u,s)!=0)return -1;
    (void)next;
    return 0;
}
static int step(ZTNativePort *p,ZTR148IntroText *s) {
    assert(zt_native_vblank_minimal(&p->bus)==0);
    return zt_native_original_intro_text_tick_r148(&p->bus,s);
}
int main(int argc,char **argv) {
    ZTNativePort *p=calloc(1u,sizeof(*p));
    ZTR148IntroText s;
    uint32_t c;
    assert(p);
    if(argc!=2)return 2;
    assert(zt_port_load_rom(p,argv[1])==0);
    assert(stage(p,&s)==0);
    assert(s.source==0x0cb3a8u && vram16(p,0xc004u)==0u);
    zt_port_joypad_set_buttons(p,0u);
    for(int i=0;i<3;i++)assert(step(p,&s)==0);
    assert(s.lines_written==0u);
    assert(step(p,&s)==0 && s.lines_written==1u);
    assert(s.counter==1u && p->bus.read16(p->bus.context,0xff2706u)==1u);
    c=0x0cd30eu+((unsigned)p->native.rom[0x0cb3a8u]-32u)*4u;
    assert(vram16(p,0xc004u)==(uint16_t)((unsigned)p->native.rom[c]<<8u|p->native.rom[c+1u]));
    assert(vram16(p,0xc104u)==(uint16_t)((unsigned)p->native.rom[c+2u]<<8u|p->native.rom[c+3u]));
    assert(p->bus.read32(p->bus.context,0xff2700u)==0x0cb3a8u+37u);
    for(int i=0;i<60;i++)assert(step(p,&s)==0);
    assert(s.lines_written==1u);
    for(int i=0;i<4;i++)assert(step(p,&s)==0);
    assert(s.lines_written==2u);
    assert(vram16(p,0xc204u)==0u || s.counter>=17u);
    /* Genuine rising-edge START must exit; the host gets the original
     * controller through its Genesis $A10003 input adapter. */
    zt_port_joypad_set_buttons(p,0x80u);
    for(int i=0;i<4;i++) {
        int r=step(p,&s);
        if(i!=3)assert(r==0);
        else assert(r==1);
    }
    assert(s.finished==1u);
    assert(step(p,&s)==1);
    assert(p->native.unsupported_reads==0u && p->native.unsupported_writes==0u);
    zt_port_free(p);free(p);
    printf("PASS native original $CB1E4 two-row ROM glyph mapping, 4-VBlank cadence, 16-counter text progression and START edge\n");
    return 0;
}
