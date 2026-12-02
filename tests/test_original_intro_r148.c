#include "port.h"
#include "native_original_intro_r148.h"
#include "boot_stage2.h"
#include "native_original_vdp_setup_r143.h"
#include "native_original_vblank.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
static unsigned ticks;
static int tick(void *opaque,const ZTBus *bus){(void)opaque;ticks++;return zt_native_vblank_minimal(bus);}
int main(int argc,char **argv){
    ZTNativePort *p;
    ZTR148IntroResult intro;
    uint32_t next;
    int n;
    if(argc<2||argc>3)return 2;
    p=calloc(1,sizeof(*p));assert(p);
    assert(zt_port_load_rom(p,argv[1])==0);
    assert(zt_vdp_init_bf2(p->native.rom,p->native.rom_len,&p->bus)==0);
    assert(zt_port_joypad_detect(p)==0);
    n=zt_native_original_intro_preflight_r148(&p->bus,0u,&intro);
    assert(n==1 && intro.dispatch_pc==0xcaaf0u && intro.blocked_pc==0xcaaf0u);
    n=zt_native_original_intro_first_page_r148(&p->bus,tick,p,&next);
    assert(n==1&&next==0xcb1e4u);
    assert(ticks>0u&&ticks<200u);
    if(argc==3){assert(zt_native_menu_vdp_save_ppm(&p->native.menu_vdp,argv[2],320u,224u)==0);}
    printf("PASS original retail intro: page 0 dispatch=%06X stage-next=%06X frame_ticks=%u VRAM transfers=%u nonzero CRAM=%u\n",intro.dispatch_pc,next,ticks,p->native.menu_vdp.transfers,
           (unsigned)(p->native.menu_vdp.cram[0]!=0||p->native.menu_vdp.cram[1]!=0));
    zt_port_free(p);free(p);return 0;
}
