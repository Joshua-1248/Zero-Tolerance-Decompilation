#include "native_campaign_setup_r149.h"
#include <stdint.h>

int zt_native_campaign_setup_1184_109e6(const ZTBus *bus) {
    static const uint16_t bank_slots[] = {0x105eu,0x1060u,0x1062u,0x1064u,0x1066u};
    static const uint16_t row_slots[] = {0x1036u,0x103au,0x103eu,0x1042u,0x1046u};
    const uint32_t ram = 0xff0000u;
    if (!bus || !bus->read8 || !bus->read16 || !bus->write8 ||
        !bus->write16 || !bus->write32) return -1;
    /* At $10A56 the cartridge spins until FF0002 becomes clear.
     * Host execution cannot spin forever, so reject atomically if busy. */
    if (bus->read16(bus->context,ram+2u) != 0u) return -2;
    /* $1184-$1191, preceding JSR $109E6. */
    bus->write16(bus->context,ram+0x0de4u,0u);
    bus->write8(bus->context,ram+0x0de5u,
                bus->read8(bus->context,ram+0x28fbu));
    bus->write16(bus->context,ram+0x0de2u,0u);
    /* Exact RAM initialization at $109E6-$10A56. */
    bus->write16(bus->context,ram+0x1034u,0u);
    for (unsigned i=0u;i<5u;i++)bus->write16(bus->context,ram+bank_slots[i],0xffffu);
    bus->write32(bus->context,ram+0x106au,0x00ff61b6u);
    bus->write8(bus->context,ram+0x1050u,0xffu);
    bus->write8(bus->context,ram+0x1051u,0u);
    bus->write16(bus->context,ram+0x1058u,0x0020u);
    bus->write16(bus->context,ram+0x105au,0u);
    bus->write8(bus->context,ram+0x104fu,0u);
    bus->write32(bus->context,ram+0x104au,0x00010203u);
    bus->write8(bus->context,ram+0x104eu,4u);
    for (unsigned i=0u;i<5u;i++)bus->write16(bus->context,ram+row_slots[i],0u);
    /* $10A60 stores the original command. Five calls to $10A7A
     * follow, where (A0)==0 chooses 128 longword zero-writes each. */
    bus->write32(bus->context,0xc00004u,0x56000002u);
    for (unsigned i=0u;i<5u*128u;i++)
        bus->write32(bus->context,0xc00000u,0u);
    return 0;
}

#include "boot_stage2.h"
/* The original $A3C starts at 0x82647359 and ADD.L-sign-extends each of
 * 10,000 consecutive reads of the Genesis HV counter into that seed. */
int zt_native_campaign_setup_1198_1252(const ZTBus *bus,
                                        const uint8_t *rom,size_t rom_size,
                                        ZTHVSampleR150 sample,void *context) {
    static const uint32_t reset_words[] = {
       0xff0e04u,0xff0e1au,0xff0e1eu,0xff0e1cu,0xff0e20u,
       0xff0e24u,0xff0e7eu,0xff0e80u,0xff0e82u,0xff0e84u,
       0xff0df0u,0xff0df2u
    };
    uint32_t seed=UINT32_C(0x82647359),table;
    uint16_t mode;
    if(!bus || !bus->read16 || !bus->write16 || !bus->write32 ||
       !rom || rom_size < 0x1cf4dcu || !sample)return -1;
    mode=bus->read16(bus->context,0xff06dcu);
    /* $124E writes to the cartridge address itself in mode 2. Hardware
     * semantics of this path are unresolved; never silently modify ROM. */
    if(mode==2u)return -2;
    /* Preflight the full external counter stream before the first RAM/VDP
     * write. A failing host adapter must leave game state untouched. */
    for(unsigned i=0u;i<10000u;i++){
        uint16_t hv;
        if(sample(context,i,&hv)!=0)return -3;
        seed+=(uint32_t)(int32_t)(int16_t)hv;
    }
    /* $1198 -> $C6156: event/sound latch at FF2708; not synthesizing audio. */
    bus->write16(bus->context,0xff2708u,
                 bus->read16(bus->context,0xff271cu));
    if(zt_vdp_init_bf2(rom,rom_size,bus)!=0)return -4;
    bus->write16(bus->context,0xc00004u,0x8124u);
    bus->write32(bus->context,0xff0006u,seed);
    bus->write32(bus->context,0xff271eu,
               bus->read16(bus->context,0xff271au)?0x001553e6u:0x00153106u);
    bus->write32(bus->context,0xff0544u,UINT32_C(0xffffffff));
    bus->write32(bus->context,0xff0036u,0x00ff0544u);
    for(unsigned i=0u;i<sizeof(reset_words)/sizeof(reset_words[0]);i++)
        bus->write16(bus->context,reset_words[i],0u);
    bus->write32(bus->context,0xff0ec2u,0x00ff0ec6u);
    bus->write16(bus->context,0xff06d8u,0u);
    bus->write16(bus->context,0xff06dau,0x00c8u);
    /* $1218-$1252: 3-entry ROM table chosen by FF271C. The $1238
     * submode 1 reads a longword from ROM into the random state. */
    {
        uint16_t variant=bus->read16(bus->context,0xff271cu);
        table=variant==0u?0x001cf338u:variant==1u?0x001cf408u:0x001cf4d8u;
    }
    if(mode==1u){
        uint32_t value=((uint32_t)rom[table]<<24u)|
                       ((uint32_t)rom[table+1u]<<16u)|
                       ((uint32_t)rom[table+2u]<<8u)|rom[table+3u];
        bus->write32(bus->context,0xff0006u,value);
        table+=4u;
    }
    bus->write32(bus->context,0xff06deu,table);
    return 0;
}
