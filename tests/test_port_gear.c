#include "port.h"
#include "tile_events_r13.h"
#include "item_inventory_r24.h"
#include "z80_driver_r18.h"
#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void put16(uint8_t *ram, unsigned off, unsigned v) {
    ram[off] = (uint8_t)(v >> 8u);
    ram[off + 1u] = (uint8_t)v;
}
static unsigned get16(const uint8_t *ram, unsigned off) {
    return ((unsigned)ram[off] << 8u) | ram[off + 1u];
}
static void prepare_player(ZTNativePort *p) {
    uint8_t *ram = p->native.ram;
    unsigned prop=256u, base=(unsigned)(p->grid.grid_address & 0xffffu);
    for(unsigned i=0;i<256u;i++) if(zt_tile_event_codes_r13[i]==0u){prop=i;break;}
    assert(prop<256u);
    ram[base + 16u*32u + 16u] = 0xF0u;
    ram[0x7BC6u + 0xF0u] = (uint8_t)prop;
    put16(ram,0x0DECu,0x1080u);
    put16(ram,0x0DEEu,0x1080u);
    put16(ram,0x0DF0u,0u);
    put16(ram,0x0DF2u,0u);
    put16(ram,0x0DE2u,0u);
    for(unsigned j=0x0E7Eu;j<=0x0E89u;j++)ram[j]=0u;
    for(unsigned j=0x0E00u;j<=0x0E03u;j++)ram[j]=0u;
    for(unsigned i=0u;i<5u;i++) {
        put16(ram,0x1036u + i*4u,1u+i);
        put16(ram,0x1038u + i*4u,10u);
        ram[0x104Au+i]=(uint8_t)i;
    }
    ram[0x104Fu]=5u;
    ram[0x1051u]=0u;
    put16(ram,0x0014u,4u);
    put16(ram,0x270Au,13u);
    put16(ram,0x270Cu,0xFFFFu);
    put16(ram,0x270Eu,0xFFFFu);
    put16(ram,0x2912u,0u);
}
int main(int argc,char**argv) {
    ZTNativePort *p,*previous;
    unsigned event_id=99u;
    unsigned ring_before;
    assert(argc==2);
    p=calloc(1u,sizeof(*p));
    previous=malloc(sizeof(*previous));
    assert(p&&previous);
    assert(zt_port_load_rom(p,argv[1])==0);
    assert(memcmp(p->z80_commands.ram,
                  p->native.rom + ZT_Z80_DRIVER_ROM_START_R18,
                  ZT_Z80_DRIVER_LENGTH_R18)==0);
    for(size_t i=ZT_Z80_DRIVER_LENGTH_R18;i<ZT_Z80_RAM_BYTES_R17;i++)
        assert(p->z80_commands.ram[i]==0u);
    assert(p->z80_boot.bus_requests==1u && p->z80_boot.bus_releases==1u);
    assert(p->z80_boot.reset_asserts==1u && p->z80_boot.reset_releases==2u);
    assert(!p->z80_boot.bus_owned && !p->z80_boot.reset_held);
    assert(zt_port_load_level(p,1u,0u)==0);
    prepare_player(p);
    ring_before=p->z80_commands.ram[ZT_Z80_RING_CURSOR_R17];
    assert(zt_port_step_player_event_slice(p,0x20u,0u,&event_id)>=0);
    assert(event_id==0u);
    for(unsigned i=0;i<5u;i++) assert(p->native.ram[0x104Au+i]==(uint8_t)((i+1u)%5u));
    assert(p->native.ram[0x1051u]==p->native.rom[0x11C1Cu+2u]);
    assert(p->z80_commands.ram[ZT_Z80_RING_CURSOR_R17]!=ring_before);
    assert(p->native.ram[0x002Eu]==0x20u);
    memcpy(previous,p,sizeof(*p));
    assert(zt_port_step_player_event_slice(p,0x20u,0x20u,&event_id)>=0);
    for(unsigned i=0;i<5u;i++)assert(p->native.ram[0x104Au+i]==previous->native.ram[0x104Au+i]);
    assert(p->z80_commands.ram[ZT_Z80_RING_CURSOR_R17]==
           previous->z80_commands.ram[ZT_Z80_RING_CURSOR_R17]);
    assert(zt_port_step_player_event_slice(p,0u,0x20u,&event_id)>=0);
    assert(zt_port_step_player_event_slice(p,0x20u,0u,&event_id)>=0);
    for(unsigned i=0;i<5u;i++) assert(p->native.ram[0x104Au+i]==(uint8_t)((i+2u)%5u));
    /* An invalid inventory entry must prevent ANY game tick publication. */
    p->native.ram[0x104Au]=5u;
    memcpy(previous,p,sizeof(*p));
    assert(zt_port_step_player_event_slice(p,0x20u,0u,&event_id)==-27);
    assert(memcmp(previous,p,sizeof(*p))==0);
    p->native.ram[0x104Au]=2u;
    /* Invalid original Z80 cursor also rolls back weapon, movement, tiles. */
    p->z80_commands.ram[ZT_Z80_RING_CURSOR_R17]=64u;
    memcpy(previous,p,sizeof(*p));
    assert(zt_port_step_player_event_slice(p,0x20u,0u,&event_id)==-27);
    assert(memcmp(previous,p,sizeof(*p))==0);
    p->z80_commands.ram[ZT_Z80_RING_CURSOR_R17]=0u;
    /* Without the running Z80, the host must not overwrite unread sound
     * packets as the original 68000 producer would on an overloaded bus. */
    p->z80_commands.ram[ZT_Z80_RING_CURSOR_R17]=61u;
    p->z80_commands.ram[ZT_Z80_READ_CURSOR_R18]=0u;
    memcpy(previous,p,sizeof(*p));
    assert(zt_port_step_player_event_slice(p,0x20u,0u,&event_id)==-27);
    assert(memcmp(previous,p,sizeof(*p))==0);
    p->z80_commands.ram[ZT_Z80_RING_CURSOR_R17]=0u;
    p->z80_commands.ram[ZT_Z80_READ_CURSOR_R18]=64u;
    memcpy(previous,p,sizeof(*p));
    assert(zt_port_step_player_event_slice(p,0x20u,0u,&event_id)==-27);
    assert(memcmp(previous,p,sizeof(*p))==0);
    p->z80_commands.ram[ZT_Z80_READ_CURSOR_R18]=0u;
    /* Original R10 skips item selection when scripted phase is nonzero. */
    put16(p->native.ram,0x0DE2u,1u);
    /* A fire input must not silently succeed while the genuine action and
     * damage handler remain unreconstructed in this native tick. */
    memcpy(previous,p,sizeof(*p));
    assert(zt_port_step_player_event_slice(p,0x10u,0u,&event_id)==-28);
    assert(memcmp(previous,p,sizeof(*p))==0);
    assert(zt_port_step_player_event_slice(p,0x30u,0u,&event_id)==-28);
    assert(memcmp(previous,p,sizeof(*p))==0);
    assert(zt_port_step_player_event_slice(p,0x10u,0x10u,&event_id)==-28);
    assert(memcmp(previous,p,sizeof(*p))==0);
    assert(zt_port_step_player_event_slice(p,0x20u,0u,&event_id)>=0);
    assert(p->native.ram[0x104Au]==previous->native.ram[0x104Au]);
    assert(p->z80_commands.ram[ZT_Z80_RING_CURSOR_R17]==0u);
    /* A fresh ROM load must reproduce the driver, discarding stale Z80 RAM. */
    assert(zt_port_load_rom(p,argv[1])==0);
    assert(memcmp(p->z80_commands.ram,
                  p->native.rom+ZT_Z80_DRIVER_ROM_START_R18,
                  ZT_Z80_DRIVER_LENGTH_R18)==0);
    assert(p->z80_commands.ram[ZT_Z80_RING_CURSOR_R17]==0u);
    assert(get16(p->native.ram,0x0DE2u)==0u);
    zt_port_free(p);
    free(p);free(previous);
    puts("PASS R128 original Z80 driver boot, weapon R24 selection/sound, held/released edges, atomic rollback");
    return 0;
}
