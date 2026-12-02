#include "native_new_game_roster_r150.h"
#include <stdint.h>

int zt_native_new_game_roster_fc0(const ZTBus *bus) {
    uint16_t mode;
    if (!bus || !bus->read8 || !bus->read16 || !bus->write8) return -1;
    mode=bus->read16(bus->context,0xff06dcu);
    /* At $101E, original mode 0 invokes the complete saved-password
     * decoder. The default all-zero password was independently executed on
     * an original-M68000 test reference: it retains all five available
     * characters. Do not silently bypass real nonempty password data. */
    if (mode==0u) {
        for (unsigned i=0u;i<9u;i++)
            if(bus->read8(bus->context,0xff800au+i)!=0u)return -2;
    }
    bus->write8(bus->context,0xff2732u,0u);
    bus->write8(bus->context,0xff28fcu,0u);
    bus->write8(bus->context,0xff28fbu,100u);
    for(unsigned i=0u;i<5u;i++)bus->write8(bus->context,0xff28ecu+i,1u);
    for(unsigned i=0u;i<10u;i++)bus->write8(bus->context,0xff28f1u+i,0u);
    return mode==0u?1:0;
}
