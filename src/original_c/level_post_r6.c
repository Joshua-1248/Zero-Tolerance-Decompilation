#include "level_post_r6.h"
#include <stdint.h>

#define ZT_RAM 0xFF0000u
#define ZT_VDP_CTRL 0xC00004u
#define ZT_VDP_DATA 0xC00000u
#define ZT_TABLE_BASE 0x00008124u

static uint16_t rom_word(const uint8_t *rom, size_t at) {
    return (uint16_t)(((uint16_t)rom[at] << 8) | rom[at+1]);
}

int zt_pre_stage_1154(const ZTBus *bus,
                      void (*process_level)(void *context, uint16_t index),
                      void *callback_context, uint32_t *call_count) {
    uint16_t d0=0;
    unsigned attempts;
    uint32_t count=0;
    if (!bus || !bus->read16 || !bus->write32 || !process_level || !call_count)
        return -1;
    for (attempts=0; attempts<65536u; attempts++) {
        /* 0x1156: CMP.W ($9028,A6),D0; 0x115A: BEQ.S 0x116A */
        if (d0==bus->read16(bus->context,ZT_RAM+0x1028u)) break;
        /* 0x115C: push D0; 0x115E: JSR 0xA9CE; 0x1164: restore D0 */
        process_level(callback_context,d0);
        count++;
        /* 0x1166: ADDQ.W #1,D0 (wraps in 16 bits) */
        d0=(uint16_t)(d0+1u);
    }
    if (attempts==65536u) return -2;
    bus->write32(bus->context,ZT_VDP_CTRL,0xC0000000u);
    /* 0x1174 / 0x1176 / 0x1180: MOVEQ 31; MOVE.L zero; DBF */
    for (unsigned i=0;i<32u;i++) bus->write32(bus->context,ZT_VDP_DATA,0u);
    *call_count=count;
    return 0;
}

int zt_environment_table_1218(const ZTBus *bus, uint16_t world,
                              uint16_t mode, ZTTableR6 *out) {
    uint32_t table, cursor;
    if (!bus || !out || !bus->write32) return -1;
    /* 0x1218..0x1237: world 0, 1, other -> three table bases. */
    table=world==0u ? 0x1CF338u : world==1u ? 0x1CF408u : 0x1CF4D8u;
    cursor=table;
    if (mode==1u) {
        /* MOVE.L (A0)+,($8006,A6); the original reads from ROM bus. */
        if (!bus->read32) return -1;
        bus->write32(bus->context,ZT_RAM+0x0006u,
                     bus->read32(bus->context,cursor));
        cursor+=4u;
    } else if (mode==2u) {
        /* MOVE.L ($8006,A6),(A0)+; do not assume writable ROM. */
        if (!bus->read32) return -1;
        bus->write32(bus->context,cursor,
                     bus->read32(bus->context,ZT_RAM+0x0006u));
        cursor+=4u;
    }
    bus->write32(bus->context,ZT_RAM+0x06DEu,cursor);
    *out=(ZTTableR6){table,cursor,(uint8_t)(mode==1u),(uint8_t)(mode==2u)};
    return 0;
}

int zt_layout_grid_1256(const uint8_t *rom, size_t rom_size,
                        const ZTBus *bus, ZTGridR6 *out) {
    uint16_t selector,index,word_offset;
    int32_t table_disp,grid_disp;
    uint32_t table_addr,grid_addr;
    if (!rom || !bus || !out || !bus->read16 || !bus->write16 || !bus->write32)
        return -1;
    /* 0x125A/0x125E: LSL.W #2,D0; 0x1260: ADDA.W D0,A0 */
    selector=bus->read16(bus->context,ZT_RAM+0x0E04u);
    word_offset=(uint16_t)((uint32_t)selector << 2u);
    table_disp=word_offset < 0x8000u ? word_offset : (int32_t)word_offset-65536;
    table_addr=(uint32_t)((ZT_TABLE_BASE+table_disp)&0x00FFFFFFu);
    if (table_addr>=rom_size || rom_size-table_addr<4u) return -2;
    out->layout_selector=selector;
    out->initial_x=rom_word(rom,table_addr);
    out->initial_y=rom_word(rom,table_addr+2u);
    bus->write16(bus->context,ZT_RAM+0x0E00u,out->initial_x);
    bus->write16(bus->context,ZT_RAM+0x0E02u,out->initial_y);
    /* 0x1280..0x128A: LSL.W #8 then #2 then ADDA.W D0,A0. */
    index=bus->read16(bus->context,ZT_RAM+0x1028u);
    word_offset=(uint16_t)((uint32_t)index << 10u);
    grid_disp=word_offset < 0x8000u ? word_offset : (int32_t)word_offset-65536;
    grid_addr=(uint32_t)((0xFF7CD6u+grid_disp)&0x00FFFFFFu);
    bus->write32(bus->context,ZT_RAM+0x1024u,grid_addr);
    out->level_index=index;
    out->grid_address=grid_addr;
    return 0;
}

int zt_spawn_cell_12b6(const ZTBus *bus, ZTSpawnR6 *out) {
    uint32_t grid;
    uint16_t d0;
    unsigned i;
    uint8_t found=0;
    if (!bus || !out || !bus->read8 || !bus->read32 || !bus->write16)
        return -1;
    grid=bus->read32(bus->context,ZT_RAM+0x1024u)&0x00FFFFFFu;
    /* 0x12C4..0x12DA: scan 1024 tile IDs; match translated property 0x77. */
    for (i=0;i<1024u;i++) {
        uint8_t tile=bus->read8(bus->context,(grid+i)&0x00FFFFFFu);
        uint8_t prop=bus->read8(bus->context,ZT_RAM+0x7BC6u+tile);
        if (prop==0x77u) {found=1;break;}
    }
    d0=(uint16_t)(found?i:0x0288u);
    out->tile_index=d0;
    out->found=found;
    /* 0x12DC..0x12F7; modulo-32 X, floor(index/32) Y,
       both in 8.8 fixed-point cell centres. */
    out->world_x=(uint16_t)((((uint16_t)(d0&31u))<<8u)+0x0080u);
    out->world_y=(uint16_t)((((uint16_t)(d0>>5u))<<8u)+0x0080u);
    bus->write16(bus->context,ZT_RAM+0x0DECu,out->world_x);
    bus->write16(bus->context,ZT_RAM+0x0DEEu,out->world_y);
    return 0;
}
