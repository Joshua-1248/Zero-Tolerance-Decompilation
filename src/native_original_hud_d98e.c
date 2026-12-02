#include "native_original_hud_d98e.h"
#include <stdint.h>

#define BAR_TABLE 0x16E618u
#define VDP_CTRL 0xC00004u
#define VDP_DATA 0xC00000u
#define STAT_ADDR 0xFF0DE4u

static uint32_t rotate_right4(uint32_t x) {
    return (x >> 4u) | (x << 28u);
}
static uint32_t vram_write_command(uint16_t address) {
    return ((uint32_t)(0x4000u | (address & 0x3FFFu)) << 16u) |
           (uint32_t)(address >> 14u);
}
int zt_native_original_hud_d98e(const ZTBus *bus) {
    int16_t value;
    unsigned pct, first, second;
    uint32_t mask, rot;
    uint16_t name, vram;
    if(!bus || !bus->read16 || !bus->read32 || !bus->write16 || !bus->write32)
        return -1;
    /* $D992 waits for FF0002 to become zero. We cannot complete a CPU
       busy-wait asynchronously without a real native scheduler, so fail
       visibly instead of spinning forever or clearing the flag. */
    if (bus->read16(bus->context,0xFF0002u)!=0u) return -2;
    bus->write32(bus->context,VDP_CTRL,0x04CA0003u);
    name=(uint16_t)(bus->read16(bus->context,VDP_DATA)&0x07FFu);
    vram=(uint16_t)(name << 5u);
    bus->write32(bus->context,VDP_CTRL,vram_write_command(vram));
    value=(int16_t)bus->read16(bus->context,STAT_ADDR);
    if(value<0) {
        value=0;
        bus->write16(bus->context,STAT_ADDR,0);
    }else if(value>100){
        value=100;
        bus->write16(bus->context,STAT_ADDR,100);
    }
    /* $D9EA MULU #100; SUBQ.L #1 with BPL/CLR, then DIVU #100. */
    pct=(unsigned)value;
    if(pct>0u)--pct;
    if(pct>80u)mask=0x77777777u;
    else if(pct>60u)mask=0x76767676u;
    else if(pct>40u)mask=0x66666666u;
    else if(pct>20u)mask=0x65656565u;
    else mask=0x55555555u;
    rot=rotate_right4(mask);
    first=pct/10u;
    second=pct%10u;
    for(unsigned pass=0u;pass<2u;++pass){
        uint32_t table=BAR_TABLE+(pass==0u?first:second)*32u;
        for(unsigned i=0u;i<8u;++i){
            uint32_t tile=bus->read32(bus->context,table+i*4u);
            bus->write32(bus->context,VDP_DATA,tile|((i&1u)?rot:mask));
        }
    }
    return 0;
}
