/* Retail-ROM gated integration test for the actual $29DA menu graphics path.
 * R144 continues through $C6520 and original profile/tile graphics. NOT a game. */
#include "port.h"
#include "boot_stage2.h"
#include "native_original_startup.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
int main(int argc,char **argv){
    ZTNativePort *port;
    ZTNativeOriginalStartup status;
    if(argc!=2){fputs("requires privately supplied retail ROM\n",stderr);return 2;}
    port=calloc(1u,sizeof(*port));assert(port);
    assert(zt_port_load_rom(port,argv[1])==0);
    assert(zt_port_joypad_detect(port)==0);
    assert(zt_vdp_init_bf2(port->native.rom,port->native.rom_len,&port->bus)==0);
    assert(zt_native_original_title_graphics_with_audio(&port->bus,&port->z80_commands,&status)==-4);
    assert(status.blocked_pc==0u);
    assert(status.completed_calls>=25u);
    assert(port->native.menu_vdp.unsupported_commands==0u);
    assert(port->native.unsupported_reads==0u);
    assert(port->native.unsupported_writes==0u);
    assert(port->native.menu_vdp.transfers>0u);
    assert(status.frames>=28u);
    assert(port->native.menu_vdp.cram[0]!=0u || port->native.menu_vdp.cram[1]!=0u);
    printf("PASS R146 original $29DA graphics, native fade, controller probe and first sampled frame: %u callbacks (loop still incomplete)\n",status.completed_calls);
    zt_port_free(port);free(port);return 0;
}
