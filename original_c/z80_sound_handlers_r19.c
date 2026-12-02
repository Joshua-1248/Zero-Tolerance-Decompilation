#include "z80_sound_handlers_r19.h"

/* Every target is checked against the ROM's CP #id / JP Z,addr table.
 * Fixed argument lengths count calls to Z80 01D1 inside each handler,
 * including the initial selector read by helper 08A5.
 * 1E is data-dependent (two or four bytes). */
static const ZTZ80CommandSpecR19 zt_commands[] = {
    {0x00,0x09D6,2,0}, {0x01,0x09EA,2,0}, {0x02,0x09F8,0,0},
    {0x03,0x09FE,1,0}, {0x04,0x0A07,1,0}, {0x05,0x0A4B,1,0},
    {0x06,0x0A54,2,1}, {0x07,0x0A6D,2,1}, {0x0B,0x0A96,12,1},
    {0x0C,0x0AB1,0,1}, {0x0D,0x0AC9,0,1}, {0x0E,0x0ACF,2,1},
    {0x10,0x0A84,1,0}, {0x12,0x0A8D,1,0}, {0x14,0x0AE6,2,1},
    {0x16,0x0AF2,0,1}, {0x17,0x0B12,3,1}, {0x1A,0x0B4F,2,0},
    {0x1B,0x0B64,2,1}, {0x1C,0x0B75,1,1}, {0x1D,0x0B7F,1,1},
    {0x1E,0x0A10,0xFF,0}, {0x1F,0x0BA8,2,1}, {0x20,0x0BB4,1,1}
};
size_t zt_z80_sound_spec_count_r19(void) {
    return sizeof(zt_commands)/sizeof(zt_commands[0]);
}
const ZTZ80CommandSpecR19 *zt_z80_sound_spec_r19(uint8_t id) {
    size_t n;
    for(n=0;n<zt_z80_sound_spec_count_r19();n++) {
        if(zt_commands[n].id==id) return &zt_commands[n];
    }
    return NULL;
}
uint16_t zt_z80_sound_channel_address_r19(uint8_t selector) {
    return (uint16_t)(0x1B80u + ((uint16_t)(selector & 0x0Fu)<<5));
}
ZTZ80ApplyResultR19 zt_z80_sound_apply_r19(
    ZTZ80SoundQueueR17 *queue, uint8_t command,
    const uint8_t *args, size_t count,
    ZTZ80RefreshCallbackR19 refresh, void *user) {
    const ZTZ80CommandSpecR19 *spec;
    uint16_t address;
    size_t i;
    uint8_t *ram;
    if(!queue || (count!=0 && !args)) return ZT_Z80_R19_BAD_ARGUMENT;
    spec=zt_z80_sound_spec_r19(command);
    if(!spec) return ZT_Z80_R19_UNRESOLVED;
    if(spec->argument_count==0xFFu) {
        if(count!=2u && count!=4u) return ZT_Z80_R19_BAD_ARGUMENT;
    } else if(count!=spec->argument_count) return ZT_Z80_R19_BAD_ARGUMENT;
    if(!spec->has_native_local_model) return ZT_Z80_R19_UNRESOLVED;
    ram=queue->ram;
    address=zt_z80_sound_channel_address_r19(count?args[0]:0);
    switch(command) {
    case 0x06:
        ram[address+29u]=args[1];
        /* ROM calls 0E2F unless bit 6 is already set. */
        if(!(ram[address+6u]&0x40u)) return ZT_Z80_R19_DEFERRED;
        return ZT_Z80_R19_APPLIED;
    case 0x07:
        if(args[1]) ram[address+6u]|=0x40u;
        else ram[address+6u]&=(uint8_t)~0x40u;
        return ZT_Z80_R19_APPLIED;
    case 0x0B:
        /* Original 0A96 writes twelve bytes to its own image at 0AA5.
         * These must be placed into mutable Z80 RAM, NOT immutable ROM. */
        for(i=0;i<12u;i++) ram[0x0AA5u+i]=args[i];
        return ZT_Z80_R19_APPLIED;
    case 0x0C:
        for(i=0;i<16u;i++) ram[0x1B80u+i*32u+6u]&=(uint8_t)~0x10u;
        /* Original then calls 0CFB; this helper is not yet decompiled. */
        if(refresh) refresh(user);
        return ZT_Z80_R19_DEFERRED;
    case 0x0D:
        /* 0AC9 -> 0B89: mark active non-protected channels bit 4. */
        for(i=0;i<16u;i++) {
            uint8_t *f=&ram[0x1B80u+i*32u+6u];
            if((*f&0x21u)==0x01u) *f|=0x10u;
        }
        return ZT_Z80_R19_APPLIED;
    case 0x0E:
        if(args[1]) ram[address+6u]|=0x80u;
        else ram[address+6u]&=(uint8_t)~0x80u;
        return ZT_Z80_R19_APPLIED;
    case 0x14:
        ram[address+28u]=args[1];
        return ZT_Z80_R19_APPLIED;
    case 0x16:
        for(i=0;i<16u;i++) {
            uint8_t *channel=&ram[0x1B80u+i*32u];
            channel[6]=0; channel[11]=0; channel[12]=0;
        }
        if(refresh) refresh(user);
        return ZT_Z80_R19_DEFERRED;
    case 0x17:
        for(i=0;i<16u;i++) {
            uint8_t *channel=&ram[0x1B80u+i*32u];
            if((channel[6]&0x01u) && channel[14]==args[0] && channel[15]==args[1]) {
                if(args[2]&1u) channel[6]|=0x02u;
                else channel[6]&=(uint8_t)~0x02u;
            }
        }
        return ZT_Z80_R19_APPLIED;
    case 0x1B:
        ram[0x1B22u+args[0]]=args[1];
        return ZT_Z80_R19_APPLIED;
    case 0x1C:
        ram[address+6u]|=0x20u;
        return ZT_Z80_R19_APPLIED;
    case 0x1D:
        ram[address+6u]&=(uint8_t)~0x20u;
        return ZT_Z80_R19_APPLIED;
    case 0x1F:
        ram[address+30u]=args[1];
        return ZT_Z80_R19_APPLIED;
    case 0x20:
        ram[0x15D1u]=args[0];
        return ZT_Z80_R19_APPLIED;
    default:
        return ZT_Z80_R19_UNRESOLVED;
    }
}

int zt_z80_sound_consume_r19(ZTZ80CommandStreamR19 *stream,
                             ZTZ80RefreshCallbackR19 refresh,void *user,
                             ZTZ80ApplyResultR19 *result,uint8_t *completed_id) {
    const ZTZ80CommandSpecR19 *spec;
    uint8_t b;
    int read_result;
    if(!stream || !stream->reader || !stream->reader->queue || !result ||
       !completed_id) return -1;
    if(stream->halted) return -2;
    if(!stream->command_pending) {
        read_result=zt_z80_sound_next_command_r18(stream->reader,&b);
        if(read_result<=0) return read_result;
        spec=zt_z80_sound_spec_r19(b);
        if(!spec || spec->argument_count==0xFFu) {
            /* Unknown and dynamic-length commands require a handler-specific
             * parser. Do not consume their payload as unrelated commands. */
            stream->halted=1;
            return -2;
        }
        stream->command=b;
        stream->expected=spec->argument_count;
        stream->consumed=0;
        stream->command_pending=1;
    }
    while(stream->consumed<stream->expected) {
        read_result=zt_z80_sound_pop_byte_r18(stream->reader->queue,&b);
        if(read_result<=0) return read_result;
        stream->arguments[stream->consumed++]=b;
    }
    *result=zt_z80_sound_apply_r19(stream->reader->queue,
                                   stream->command,stream->arguments,
                                   stream->expected,refresh,user);
    *completed_id=stream->command;
    stream->command_pending=0;
    stream->expected=0;
    stream->consumed=0;
    return 1;
}
