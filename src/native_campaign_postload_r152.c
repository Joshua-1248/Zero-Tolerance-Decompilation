#include "native_campaign_postload_r152.h"
#include <stdint.h>

/* Opcode sources:
 * R91/asm/postload_1154_r6_decoded.asm  $1256..$1294
 * R91/asm/priority_reset_133a4_r40_decoded.asm $133A4..$133BE
 * R91/asm/anim_queue_e0c2_r38_decoded.asm $1E0DE..$1E0F8
 * This is native C reconstruction; no emulated CPU at runtime. */
static uint16_t rom16(const uint8_t *rom,size_t at){
    return (uint16_t)((uint16_t)rom[at]<<8u | rom[at+1u]);
}

int zt_native_campaign_postload_1256_1294_r152(const uint8_t *rom,
                              size_t rom_size,const ZTBus *bus,ZTGridR6 *grid){
    uint16_t selector,offset,index;
    uint32_t table,grid_address;
    ZTGridR6 result;
    if(!rom||!grid||!bus||!bus->read16||!bus->write16||!bus->write32)return -1;
    selector=bus->read16(bus->context,0xff0e04u);
    /* $125E LSL.W #2 / $1260 ADDA.W D0,A0 sign-extends the word. */
    offset=(uint16_t)(selector<<2u);
    table=(uint32_t)((UINT32_C(0x8124)+(int32_t)(int16_t)offset)&0xffffffu);
    if(table>=rom_size || rom_size-table<4u)return -2; /* no partial writes */
    index=bus->read16(bus->context,0xff1028u);
    offset=(uint16_t)(index<<10u);
    grid_address=(uint32_t)((UINT32_C(0xff7cd6)+(int32_t)(int16_t)offset)&0xffffffu);
    /* Normal game selection must resolve to one complete 32x32 RAM grid.
     * Reject invalid out-of-range levels rather than write a bogus pointer. */
    if(grid_address<0xff0000u || grid_address>0xfffc00u)return -3;
    result.layout_selector=selector;
    result.initial_x=rom16(rom,table);
    result.initial_y=rom16(rom,table+2u);
    result.level_index=index;
    result.grid_address=grid_address;
    bus->write16(bus->context,0xff0e00u,result.initial_x); /* $1262 */
    bus->write16(bus->context,0xff0e02u,result.initial_y); /* $1266 */
    bus->write16(bus->context,0xff0e22u,0u);              /* $126C */
    bus->write16(bus->context,0xff0de0u,0u);              /* $1270 */
    bus->write16(bus->context,0xff0ddeu,0u);              /* $1274 */
    bus->write16(bus->context,0xff2726u,0u);              /* $1278 */
    bus->write32(bus->context,0xff1024u,grid_address);    /* $128A */
    /* $128E JSR $133A4; original #$097F in DBF yields 2,432 words.
     * A0 starts FF11E8, increments by 2, and ends after FF24E7. */
    for(unsigned i=0u;i<0x980u;i++)
        bus->write16(bus->context,0xff11e8u+2u*i,0u);
    bus->write16(bus->context,0xff24e8u,0u);
    bus->write32(bus->context,0xff24eau,0u);
    bus->write16(bus->context,0xff0ff6u,0u);
    *grid=result;
    return 0;
}

int zt_native_campaign_anim_queue_reset_e0de_r152(const ZTBus *bus){
    if(!bus||!bus->write16)return -1;
    bus->write16(bus->context,0xff090eu,0u);    /* $1E0DE */
    bus->write16(bus->context,0xff0910u,0u);    /* $1E0E2 */
    bus->write16(bus->context,0xff088cu,0xffffu); /* $1E0E6 */
    bus->write16(bus->context,0xff08ccu,0u);    /* $1E0EC */
    bus->write16(bus->context,0xff2716u,0u);    /* $1E0F0 */
    bus->write16(bus->context,0xff2718u,0u);    /* $1E0F4 */
    return 0;
}
