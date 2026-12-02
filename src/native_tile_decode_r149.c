#include "native_tile_decode_r149.h"
/* A6=$FF8000. A0=$FF7CD6 + index*1024, A5=$FF7BC6,
 * A2=$FF62C6, A1=retail ROM $AA0C.
 * The existing R6 pre-stage iterates D0 from zero to selected level-1. */
int zt_native_tile_decode_a9ce(uint8_t ram[65536],
                               const uint8_t *rom,size_t rom_len,
                               uint16_t prior_level) {
    const size_t base=0x7cd6u + (size_t)prior_level*1024u;
    if (!ram || !rom || prior_level>=16u ||
        base>65536u-1024u || rom_len<0xaa0cu+256u)
        return -1;
    for(size_t i=0u;i<1024u;i++) {
        const uint8_t raw=ram[base+i];
        const uint8_t prop=ram[0x7bc6u+raw];
        const uint8_t lookup=rom[0xaa0cu+prop];
        /* cmpi.b #$FF,D0; BEQ $AA04: source cell stays unchanged. */
        if(lookup!=0xffu)ram[base+i]=ram[0x62c6u+lookup];
    }
    return 0;
}
