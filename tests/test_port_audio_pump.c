#include "port.h"
#include "z80_sound_handlers_r19.h"
#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void empty_fifo(ZTNativePort *p,unsigned start) {
    p->z80_commands.ram[ZT_Z80_RING_CURSOR_R17]=(uint8_t)start;
    p->z80_commands.ram[ZT_Z80_READ_CURSOR_R18]=(uint8_t)start;
}
static void packet(ZTNativePort *p, uint8_t id,
                   const uint32_t *args,size_t count) {
    assert(zt_z80_sound_command_r17(&p->z80_commands,id,args,count)==0);
}
int main(int argc,char **argv) {
    ZTNativePort *p;
    ZTNativeAudioPumpResult r;
    unsigned total_applied=0;
    assert(argc==2);
    p=calloc(1,sizeof(*p)); assert(p);
    assert(zt_port_load_rom(p,argv[1])==0);
    /* Original $07 updates the selected Z80 channel flag bit $40. */
    for(unsigned start=0;start<64u;start++) {
        const unsigned addr=zt_z80_sound_channel_address_r19(2u)+6u;
        uint32_t args[]={2u,1u};
        empty_fifo(p,start);
        p->z80_commands.ram[addr]&=(uint8_t)~0x40u;
        packet(p,0x07u,args,2u);
        assert(zt_port_pump_z80_sounds(p,4u,&r)==0);
        assert(r.applied==1u && !r.blocked && !r.incomplete);
        assert(p->z80_commands.ram[addr]&0x40u);
        assert(p->z80_commands.ram[ZT_Z80_READ_CURSOR_R18]==
               p->z80_commands.ram[ZT_Z80_RING_CURSOR_R17]);
        ++total_applied;
    }
    /* $02 has two NESTED Z80 input reads but the R19 metadata says zero.
     * It remains pending rather than silently misframing the next command. */
    empty_fifo(p,0u);
    {uint32_t args[]={2u,1u};packet(p,0x02u,args,2u);}
    {
        const unsigned before=p->z80_commands.ram[ZT_Z80_READ_CURSOR_R18];
        assert(zt_port_pump_z80_sounds(p,4u,&r)==0);
        assert(r.blocked && r.blocked_command==0x02u && !r.applied);
        assert(p->z80_commands.ram[ZT_Z80_READ_CURSOR_R18]==before);
    }
    /* Missing bytes do not consume an incomplete original Z80 command. */
    empty_fifo(p,60u);
    assert(zt_z80_sound_raw_byte_r17(&p->z80_commands,0xffu)==0);
    assert(zt_z80_sound_raw_byte_r17(&p->z80_commands,0x14u)==0);
    assert(zt_port_pump_z80_sounds(p,4u,&r)==0 && r.incomplete);
    assert(p->z80_commands.ram[ZT_Z80_READ_CURSOR_R18]==60u);
    assert(zt_z80_sound_raw_byte_r17(&p->z80_commands,4u)==0);
    assert(zt_port_pump_z80_sounds(p,4u,&r)==0 && r.incomplete);
    assert(p->z80_commands.ram[ZT_Z80_READ_CURSOR_R18]==60u);
    assert(zt_z80_sound_raw_byte_r17(&p->z80_commands,0x95u)==0);
    assert(zt_port_pump_z80_sounds(p,4u,&r)==0 && r.applied==1u);
    assert(p->z80_commands.ram[zt_z80_sound_channel_address_r19(4u)+28u]==0x95u);
    ++total_applied;
    /* Untagged bytes are discarded by the original dispatcher; this must
     * not strand the ring or discard a later fully supported packet. */
    empty_fifo(p,62u);
    assert(zt_z80_sound_raw_byte_r17(&p->z80_commands,0x27u)==0);
    {uint32_t args[]={3u,0u};packet(p,0x07u,args,2u);}
    assert(zt_port_pump_z80_sounds(p,4u,&r)==0);
    assert(r.applied==1u && r.ignored_untagged==1u);
    ++total_applied;
    /* $16 mutates local channel state but calls unresolved $0CFB. Do not
     * publish the partial changes or remove the original sound command. */
    empty_fifo(p,0u);
    packet(p,0x16u,NULL,0u);
    p->z80_commands.ram[0x1B80u+6u]=0xF1u;
    assert(zt_port_pump_z80_sounds(p,4u,&r)==0);
    assert(r.blocked && r.blocked_command==0x16u);
    assert(p->z80_commands.ram[0x1B80u+6u]==0xF1u);
    assert(p->z80_commands.ram[ZT_Z80_READ_CURSOR_R18]==0u);
    /* Invalid cursor cannot change any Z80 state. */
    p->z80_commands.ram[ZT_Z80_READ_CURSOR_R18]=64u;
    assert(zt_port_pump_z80_sounds(p,4u,&r)==-1);
    zt_port_free(p);free(p);
    printf("PASS R128 Z80 original R19 command reader: %u supported across wraps, incomplete/deferred/$02 pending\n",total_applied);
    return 0;
}
