#include "native_level_status_r153.h"
#include "native_original_counter_1e00e.h"

/* Original R91 instruction references:
 * asm/player_statistics_57e0c_r41_decoded.asm
 * asm/anim_queue_e0c2_r38_decoded.asm
 * asm/level_status_b8fc_r41_decoded.asm
 * Native translation only: no CPU emulator or ROM bytes are embedded. */
static int valid_ram_range(uint32_t addr,unsigned length){
    return addr>=UINT32_C(0xff0000) &&
        addr<=UINT32_C(0x1000000)-length;
}

int zt_native_level_statistics_57e0c_r153(const ZTBus *bus){
    uint16_t level,target_class,actor_limit,found=0u,previous,queue_count=0u;
    uint32_t actor_ptr,map_addr;
    if(!bus||!bus->read8||!bus->read16||!bus->read32||
       !bus->write16||!bus->write32)return -1;
    /* $57E0C: already resolved; does not modify D0 or memory. */
    if(bus->read16(bus->context,0xff272cu)!=0u)return 0;
    target_class=bus->read16(bus->context,0xff272au);
    actor_limit=bus->read16(bus->context,0xff24e8u);
    actor_ptr=bus->read32(bus->context,0xff24eau)&UINT32_C(0xffffff);
    /* The original DBF loop is bounded by actor_limit, and stops at NULL. */
    for(unsigned i=0u;i<actor_limit && actor_ptr!=0u;i++){
        if(!valid_ram_range(actor_ptr,52u))return -2;
        if(bus->read8(bus->context,actor_ptr+50u)==(uint8_t)target_class &&
           (bus->read16(bus->context,actor_ptr+4u)&0x14u)==0x14u)
            found=(uint16_t)(found+1u);
        actor_ptr=bus->read32(bus->context,actor_ptr)&UINT32_C(0xffffff);
    }
    /* $57E4E LSL.W #8, then LSL.W #2: multiplication wraps at 16 bits.
     * The original program uses A6-relative RAM and ADDa.W sign extension. */
    level=bus->read16(bus->context,0xff272au);
    {
        uint16_t offset=(uint16_t)(level<<10u);
        map_addr=(uint32_t)((UINT32_C(0xff7cd6)+(int32_t)(int16_t)offset)&
                            UINT32_C(0xffffff));
    }
    if(!valid_ram_range(map_addr,1024u))return -3;
    for(unsigned i=0u;i<1024u;i++){
        uint8_t raw=bus->read8(bus->context,map_addr+i);
        uint8_t tile=bus->read8(bus->context,UINT32_C(0xff7bc6)+raw);
        /* $57E6C..$57E84: 0x29..0x2B, or 0x65..0x6A. */
        if((tile>=0x29u && tile<=0x2bu) ||
           (tile>=0x65u && tile<0x6bu)) found=(uint16_t)(found+1u);
    }
    if(found>99u)found=99u;
    previous=bus->read16(bus->context,0xff2730u);
    /* $57E9A invokes original $1E00E VDP counter when the number changes.
     * That helper waits for FF0002; do not partially apply a busy update. */
    if(found!=previous && bus->read16(bus->context,0xff0002u)!=0u)return -4;
    if(found==0u){
        queue_count=bus->read16(bus->context,0xff090eu);
        if(queue_count>16u)return -5;
    }
    if(found!=previous && zt_native_original_counter_1e00e(bus,found)!=0)
        return -6;
    bus->write16(bus->context,0xff272eu,found);
    if(found==0u){
        bus->write16(bus->context,0xff272cu,0x00e1u);
        /* $57EB2/$57EB8 enqueue retail ROM string $01E7B8 through $1E0C2.
         * The original queue stores 32-bit ROM addresses, not text copies. */
        if(queue_count!=16u){
            bus->write16(bus->context,0xff090eu,(uint16_t)(queue_count+1u));
            bus->write32(bus->context,0xff08ceu+4u*queue_count,0x0001e7b8u);
        }
    }
    return 0;
}

int zt_native_level_digits_b910_r153(const uint8_t *rom,size_t rom_len,
                                     const ZTBus *bus,uint16_t index,
                                     uint8_t *display_mode){
    uint16_t numeral=(uint16_t)(0xa5u-index),hundreds=0x2eu,tens=0x2eu;
    uint32_t glyph_index;
    if(!rom||!bus||!bus->read8||!bus->write16||!bus->write32||
       !display_mode)return -1;
    /* $B994 ten-word original glyph table through $B9A7. */
    if(rom_len<0xb9a8u)return -2;
    /* The cartridge's indexed world entry is a 16-level section. 
     * Reject out-of-bounds before mutating any RAM; input D0 is level. */
    if(index>=16u)return -3;
    bus->write16(bus->context,0xff1028u,index); /* $B910 */
    bus->write32(bus->context,0xff1024u,
                 (uint32_t)((UINT32_C(0xff7cd6)+
                     (int32_t)(int16_t)(uint16_t)(index<<10u))&0xffffffu));
    /* $B928..$B96C, sequential D1 refresh on each subtraction. */
    if(numeral>=100u){
        unsigned n=0u;
        while(numeral>=100u){numeral=(uint16_t)(numeral-100u);n++;}
        glyph_index=0xb992u+2u*n;
        if(glyph_index+1u>=rom_len)return -4;
        hundreds=(uint16_t)((uint16_t)rom[glyph_index]<<8u|rom[glyph_index+1u]);
    }
    bus->write16(bus->context,0xff6506u,hundreds);
    if(numeral>=10u){
        unsigned n=0u;
        while(numeral>=10u){numeral=(uint16_t)(numeral-10u);n++;}
        glyph_index=0xb992u+2u*n;
        if(glyph_index+1u>=rom_len)return -4;
        tens=(uint16_t)((uint16_t)rom[glyph_index]<<8u|rom[glyph_index+1u]);
    }
    bus->write16(bus->context,0xff650au,tens);
    glyph_index=0xb992u+2u*numeral;
    if(glyph_index+1u>=rom_len)return -4;
    bus->write16(bus->context,0xff650eu,
        (uint16_t)((uint16_t)rom[glyph_index]<<8u|rom[glyph_index+1u]));
    /* $B97C..$B984: source byte for the $1D46 mode dispatcher. */
    *display_mode=bus->read8(bus->context,0xff7cc6u+index);
    return 0; /* caller MUST still dispatch $1D46; nothing is faked */
}
