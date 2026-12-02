/* R148 — original retail $CAB78..$CABF6 second briefing integration.
 * ROM-backed checks, not a substitute for 68000 instruction-level parity. */
#include "port.h"
#include "native_original_intro_r148.h"
#include "native_original_palette_r145.h"
#include "native_original_vdp_setup_r143.h"
#include "native_original_vblank.h"
#include "boot_stage2.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>

static unsigned frame_count;
static int frame(void *ctx,const ZTBus *b){(void)ctx;frame_count++;return zt_native_vblank_minimal(b);}
static uint16_t vram16(const ZTNativePort*p,unsigned a){
    return (uint16_t)(((uint16_t)p->native.menu_vdp.vram[a&65535u]<<8u)|
                     p->native.menu_vdp.vram[(a+1u)&65535u]);
}
static uint32_t rom32(const ZTNativePort*p,unsigned a){
    const uint8_t*r=p->native.rom;
    return ((uint32_t)r[a]<<24u)|((uint32_t)r[a+1u]<<16u)|
           ((uint32_t)r[a+2u]<<8u)|(uint32_t)r[a+3u];
}
int main(int argc,char**argv){
    ZTNativePort*p;
    ZTR148IntroResult entry;
    ZTR148IntroText text;
    uint32_t next=0u,source=0u;
    unsigned fade_frames=0,fade_steps=0;
    int status;
    if(argc<2||argc>3)return 2;
    p=calloc(1,sizeof(*p));assert(p);
    assert(zt_port_load_rom(p,argv[1])==0);
    assert(zt_vdp_init_bf2(p->native.rom,p->native.rom_len,&p->bus)==0);
    assert(zt_port_joypad_detect(p)==0);
    assert(zt_native_original_intro_preflight_r148(&p->bus,0u,&entry)==1);
    assert(zt_native_original_intro_first_page_r148(&p->bus,frame,NULL,&next)==1);
    assert(next==0x0cb1e4u);
    /* Actual $CAB78 fade-out, not a host reset of CRAM. */
    assert(zt_native_original_palette_1f866(&p->bus,0xff0776u,4u,
               frame,NULL,&fade_frames,&fade_steps)==0);
    assert(fade_frames>0u && fade_steps>0u);
    for(unsigned i=0;i<128u;i++)assert(p->native.menu_vdp.cram[i]==0u);
    assert(zt_native_original_intro_second_page_r148(&p->bus,
                   frame,NULL,&source)==1);
    assert(source==0x0cb824u);
    for(unsigned x=0;x<40u;x++){
        uint16_t expect=(uint16_t)((p->native.rom[0x0dd63au+x*2u]<<8u)|
                                    p->native.rom[0x0dd63bu+x*2u]);
        assert(vram16(p,0xe000u+x*2u)==(uint16_t)(expect+1u));
    }
    assert(vram16(p,0x0020u)==(uint16_t)(rom32(p,0x0d5dfau)>>16u));
    assert(vram16(p,0x0022u)==(uint16_t)rom32(p,0x0d5dfau));
    if(argc==3)assert(zt_native_menu_vdp_save_ppm(&p->native.menu_vdp,argv[2],320u,224u)==0);
    assert(zt_native_original_intro_text_begin_r148(&p->bus,source,&text)==0);
    zt_port_joypad_set_buttons(p,0u);
    for(unsigned i=0;i<4u;i++)assert((status=zt_native_vblank_minimal(&p->bus))==0 &&
                   zt_native_original_intro_text_tick_r148(&p->bus,&text)==0);
    assert(text.lines_written==1u);
    assert(p->bus.read32(p->bus.context,0xff2700u)==source+37u);
    /* Original $CB2B0 compares the address of the $CD30D terminal line.
     * Jump to that marker in this isolated test so it doesn't take minutes. */
    assert(zt_native_original_intro_text_begin_r148(&p->bus,0xcd30du,&text)==0);
    for(unsigned i=0;i<3u;i++){
        assert(zt_native_vblank_minimal(&p->bus)==0);
        assert(zt_native_original_intro_text_tick_r148(&p->bus,&text)==0);
    }
    assert(zt_native_vblank_minimal(&p->bus)==0);
    assert(zt_native_original_intro_text_tick_r148(&p->bus,&text)==2);
    assert(text.finished==2u);
    assert(p->native.unsupported_reads==0u && p->native.unsupported_writes==0u);
    printf("PASS R148 original second briefing: ROM artwork, tilemap, 2 palettes, fade, ROM text, natural termination; frames=%u\n",frame_count);
    zt_port_free(p);free(p);
    return 0;
}
