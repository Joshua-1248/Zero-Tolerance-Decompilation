/* Synthetic X11 widget smoke ONLY. Does not load a cartridge or establish
 * playable gameplay; original movement is separately exercised by the
 * retail-ROM-dependent tests/test_port_motion.c. */
#include "port.h"
#include <assert.h>
#include <stdlib.h>
#include <stdio.h>
static unsigned ticks, saw_forward;
int zt_port_step_player_slice(ZTNativePort *p, uint8_t buttons, uint8_t previous) {
    (void)previous;
    if(buttons & 0x01u) ++saw_forward;
    ticks++;
    p->native.ram[0x0decu]=0x10u;
    p->native.ram[0x0dedu]=(uint8_t)(0x50u+ticks%80u);
    p->native.ram[0x0deeu]=0x10u;
    p->native.ram[0x0defu]=0x50u;
    return 0;
}
int main(void) {
    ZTNativePort *p=calloc(1,sizeof(*p));
    int ret;
    assert(p);
    p->native.rom=(uint8_t *)malloc(1u); /* non-NULL GUI fixture */
    assert(p->native.rom);
    p->level.bytes_copied=22800u;
    for (unsigned i=0;i<1024u;++i)p->map[i]=(uint8_t)(i%31u);
    for (unsigned i=0;i<256u;++i)p->properties[i]=(uint8_t)(i%121u);
    ret=zt_port_play(p);
    fprintf(stderr,"R136 synthetic GUI smoke: ret=%d ticks=%u forward=%u\n",ret,ticks,saw_forward);
    assert(ret==0 && ticks>=3u && saw_forward>=1u);
    free(p->native.rom);free(p);
    return 0;
}
