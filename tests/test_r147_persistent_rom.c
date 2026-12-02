/* ROM-backed multi-frame character-selection adapter. This is not the
 * authentic separate power-on title or complete gameplay scheduler. */
#include "port.h"
#include "native_original_startup.h"
#include "boot_stage2.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
int main(int argc,char **argv){
    ZTNativePort*p=calloc(1u,sizeof(*p));ZTNativeOriginalStartup st;
    unsigned first;
    assert(p);
    if(argc!=2)return 2;
    assert(zt_port_load_rom(p,argv[1])==0);
    assert(zt_port_joypad_detect(p)==0);
    assert(zt_vdp_init_bf2(p->native.rom,p->native.rom_len,&p->bus)==0);
    assert(zt_native_original_title_graphics_with_audio(&p->bus,&p->z80_commands,&st)==-4);
    assert(st.blocked_pc==0u);
    first=st.frames;
    zt_port_joypad_set_buttons(p,1u);
    assert(zt_native_original_menu_step_with_audio(&p->bus,&p->z80_commands,&st)==1);
    assert(p->native.ram[0x1031u]==1u && st.frames>=first+33u);
    assert(st.deferred_audio.dispatched==1u);
    first=st.frames;
    assert(zt_native_original_menu_step_with_audio(&p->bus,&p->z80_commands,&st)==1);
    assert(p->native.ram[0x1031u]==1u && st.frames==first+1u);
    zt_port_joypad_set_buttons(p,0u);
    assert(zt_native_original_menu_step_with_audio(&p->bus,&p->z80_commands,&st)==1);
    zt_port_joypad_set_buttons(p,2u);
    assert(zt_native_original_menu_step_with_audio(&p->bus,&p->z80_commands,&st)==1);
    assert(p->native.ram[0x1031u]==0u && st.frames>=first+35u);
    assert(st.deferred_audio.dispatched==2u);
    zt_port_joypad_set_buttons(p,0u);
    assert(zt_native_original_menu_step_with_audio(&p->bus,&p->z80_commands,&st)==1);
    /* Original $1F866 fade-out is now connected to confirmation.  Entry
     * into playable gameplay remains unimplemented; do not fake success. */
    p->native.ram[0x28ecu]=1u;
    zt_port_joypad_set_buttons(p,0x80u);
    first=st.frames;
    assert(zt_native_original_menu_step_with_audio(&p->bus,&p->z80_commands,&st)==0);
    assert(st.blocked_pc==0u && st.frames>first);
    for(unsigned k=0;k<128u;k++)assert(p->native.menu_vdp.cram[k]==0u);
    printf("PASS R148 retail character selection: Up/Down, edge gating, Start, original $1F866 CRAM fade-out (gameplay still missing)\n");
    zt_port_free(p);free(p);return 0;
}
