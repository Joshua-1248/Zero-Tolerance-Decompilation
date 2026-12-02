#include "port.h"
#include "native_original_joypad_r146.h"
#include "boot_stage2.h"
#include "native_original_startup.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
int main(int argc,char **argv){
    ZTNativePort *p=calloc(1u,sizeof(*p));
    ZTNativeOriginalStartup st;
    assert(p);
    if(argc!=2){fputs("Supply private verified original ROM\n",stderr);return 2;}
    assert(zt_port_load_rom(p,argv[1])==0);
    assert(zt_port_joypad_detect(p)==0);
    for(unsigned buttons=0u;buttons<256u;buttons++){
        unsigned prev=buttons==0?0:buttons-1u;
        p->native.ram[0x002Eu]=(uint8_t)prev;
        zt_port_joypad_set_buttons(p,(uint8_t)buttons);
        assert(zt_native_original_joypad_804(&p->bus)==0);
        assert(p->native.ram[0x002Eu]==buttons);
        assert(p->native.ram[0x0032u]==prev);
        assert(p->native.ram[0x002Fu]==0u);
    }
    assert(p->native.unsupported_reads==0u && p->native.unsupported_writes==0u);
    zt_port_joypad_set_buttons(p,0u);
    assert(zt_vdp_init_bf2(p->native.rom,p->native.rom_len,&p->bus)==0);
    assert(zt_native_original_title_graphics_with_audio(&p->bus,&p->z80_commands,&st)==-4);
    assert(st.blocked_pc==0u && st.completed_calls>=25u);
    assert(p->native.menu_vdp.transfers>0u);
    /* A genuine new press follows the original $C615A sound dispatch, then
     * completes the $C683C animation and $C6A50 background cleanup.
     * Original hardware sound is deferred; the live controller loop is not yet hosted. */
    zt_port_free(p);
    assert(zt_port_load_rom(p,argv[1])==0);
    assert(zt_port_joypad_detect(p)==0);
    zt_port_joypad_set_buttons(p,1u); /* original pad UP */
    assert(zt_vdp_init_bf2(p->native.rom,p->native.rom_len,&p->bus)==0);
    assert(zt_native_original_title_graphics_with_audio(&p->bus,&p->z80_commands,&st)==-4);
    assert(st.blocked_pc==0u);
    assert(st.deferred_audio.dispatched==1u);
    assert(st.frames>=62u);
    assert(p->native.ram[0x1030u]==0u && p->native.ram[0x1031u]==1u);
    assert(p->native.ram[0x002Eu]==1u && p->native.ram[0x0032u]==0u);
    printf("PASS R146 full original controller probe, 256 RAM samples and 25+ menu callbacks; genuine UP press passes $C615A, 32 scroll frames and $C6A50 cleanup (not interactive title).\n");
    zt_port_free(p);free(p);return 0;
}
