#include "port.h"
#include "tile_events_r13.h"
#include "tile_events_r14.h"
#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static uint16_t word(const uint8_t *ram,unsigned o){
    return (uint16_t)(((uint16_t)ram[o]<<8u)|ram[o+1u]);
}
static uint32_t longword(const uint8_t *ram,unsigned o){
    return ((uint32_t)word(ram,o)<<16u)|word(ram,o+2u);
}
static void setword(uint8_t *ram,unsigned o,uint16_t v){
    ram[o]=(uint8_t)(v>>8u);ram[o+1u]=(uint8_t)v;
}
static void setlong(uint8_t *ram,unsigned o,uint32_t v){
    setword(ram,o,(uint16_t)(v>>16u));setword(ram,o+2u,(uint16_t)v);
}
static void init_center(ZTNativePort *p,unsigned event){
    unsigned prop=256u,base=(unsigned)(p->grid.grid_address&0xffffu);
    for(unsigned k=0;k<256u;k++)
        if(zt_tile_event_codes_r13[k]==event){prop=k;break;}
    assert(prop<256u);
    assert(base<=65536u-1024u);
    /* Entirely isolated test cell, not a modification to the retail ROM. */
    p->native.ram[base+16u*32u+16u]=0xf0u;
    p->native.ram[0x7BC6u+0xf0u]=(uint8_t)prop;
    setword(p->native.ram,0x0DECu,0x1080u);
    setword(p->native.ram,0x0DEEu,0x1080u);
    setword(p->native.ram,0x0DF0u,0);
    setword(p->native.ram,0x0DF2u,0);
    for(unsigned j=0x0E7Eu;j<=0x0E89u;j++)p->native.ram[j]=0;
    p->native.ram[0x0E00u]=p->native.ram[0x0E01u]=0;
    p->native.ram[0x0E02u]=p->native.ram[0x0E03u]=0;
    setword(p->native.ram,0x2912u,0u); /* single-player */
    setlong(p->native.ram,0x0EC2u,ZT_EVENT_QUEUE_START_R14);
}
int main(int argc,char **argv){
    ZTNativePort *p,*saved;
    unsigned event_id=99,success=0,blocked=0;
    if(argc!=2)return 2;
    p=calloc(1,sizeof(*p));saved=malloc(sizeof(*saved));
    assert(p&&saved&&zt_port_load_rom(p,argv[1])==0);
    /* The event IDs and handler destinations are from ORIGINAL ROM tables,
     * not a guessed native map of environmental effects. */
    assert(memcmp(p->native.rom+0xA20Au,zt_tile_event_codes_r13,256u)==0);
    for(unsigned i=0;i<12u;i++){
        unsigned o=0xA30Au+i*4u;
        uint32_t raw=((uint32_t)p->native.rom[o]<<24u)|
                     ((uint32_t)p->native.rom[o+1u]<<16u)|
                     ((uint32_t)p->native.rom[o+2u]<<8u)|p->native.rom[o+3u];
        assert(raw==zt_tile_event_handlers_r13[i]);
    }
    /* All original level slots, with the original game's installed tiles. */
    for(unsigned w=0;w<3;w++)for(unsigned l=0;l<16;l++){
        int r;
        assert(zt_port_load_level(p,w,l)==0);
        {
            ZTMapCollisionR11 map={0};
            ZTTileEventSelectionR13 select;
            unsigned base=(unsigned)(p->grid.grid_address&0xffffu);
            map.grid=p->native.ram+base;
            map.grid_length=1024u;
            map.property=p->native.ram+0x7BC6u;
            map.shape=p->native.rom+0xE23Eu;
            for(unsigned cell=0;cell<1024u;cell++){
                unsigned x=cell&31u,y=cell>>5u;
                assert(zt_tile_event_select_r13(&map,(int32_t)((x<<8u)|0x80u),
                     (int32_t)((y<<8u)|0x80u),&select)==0);
                assert(select.cell_index==(int32_t)cell);
                assert(select.tile_id==map.grid[cell]);
                assert(select.property==map.property[map.grid[cell]]);
                assert(select.event_id==p->native.rom[0xA20Au+select.property]);
            }
        }
        memcpy(saved,p,sizeof(*p));
        r=zt_port_step_player_event_slice(p,0,0,&event_id);
        if(r>=0){
            assert(event_id<=12u);
            success++;
            assert(p->native.unsupported_reads==0&&p->native.unsupported_writes==0);
            {
                uint16_t x=word(p->native.ram,0x0DECu),y=word(p->native.ram,0x0DEEu);
                assert(longword(p->native.ram,0x0E12u)==p->grid.grid_address+
                       ((unsigned)(y>>8u)*32u+(unsigned)(x>>8u)));
            }
        }else {
            assert(r==-22 || r==-23 || r==-24 || r==-25);
            assert(memcmp(p,saved,sizeof(*p))==0);
            blocked++;
        }
    }
    /* Exercise all twelve ROM-coded event handlers at a bounded interior
     * point. No unverified 68000/HW callback is allowed to mutate the port. */
    for(unsigned event=0;event<=12;event++){
        int r;
        assert(zt_port_load_level(p,1,0)==0);
        init_center(p,event);
        p->native.ram[0x62F3u]=0x77u;
        p->native.ram[0x62F4u]=0x88u;
        setword(p->native.ram,0x0014u,4u); /* R16 enable class-1 audio */
        setword(p->native.ram,0x270Au,13u);
        setlong(p->native.ram,0x270Cu,0xFFFFFFFFu); /* original negative slot sentinel */
        memcpy(saved,p,sizeof(*p));
        r=zt_port_step_player_event_slice(p,0,0,&event_id);
        assert(r>=0);
        assert(event_id==event);
        assert(longword(p->native.ram,0x0E12u)==p->grid.grid_address+
               ((unsigned)(word(p->native.ram,0x0DEEu)>>8u)*32u+
                (unsigned)(word(p->native.ram,0x0DECu)>>8u)));
        assert(p->native.unsupported_reads==0 && p->native.unsupported_writes==0);
        if(event==11||event==12){
            unsigned base=(unsigned)(p->grid.grid_address&0xffffu),idx=16u*32u+16u;
            assert(p->native.ram[base+idx]==(event==11?0x77u:0x88u));
            assert(p->map[idx]==p->native.ram[base+idx]);
            assert(longword(p->native.ram,0x0EC2u)==ZT_EVENT_QUEUE_START_R14+14u);
            assert(longword(p->native.ram,0x0EC6u)==p->grid.grid_address+idx);
            assert(word(p->native.ram,0x0ECAu)==0x0020u);
            assert(word(p->native.ram,0x0ECCu)==0x00F0u);
            assert(word(p->native.ram,0x0EB8u)==1u);
            /* R16 0x67 is class 1: original R17 channel commands. */
            {
                unsigned prior=saved->z80_commands.ram[ZT_Z80_RING_CURSOR_R17];
                unsigned after=p->z80_commands.ram[ZT_Z80_RING_CURSOR_R17];
                assert(after==((prior+8u)&63u));
                assert(p->z80_commands.ram[ZT_Z80_RING_DATA_R17+prior]==0xffu);
                assert(p->z80_commands.ram[ZT_Z80_RING_DATA_R17+((prior+1u)&63u)]==2u);
                assert(p->z80_commands.ram[ZT_Z80_RING_DATA_R17+((prior+4u)&63u)]==0xffu);
                assert(p->z80_commands.ram[ZT_Z80_RING_DATA_R17+((prior+5u)&63u)]==0u);
            }
        }
    }
    /* Genuine missing original startup/link initialization must fail
       without publishing any portion of a gameplay update. */
    for(unsigned event=11;event<=12;event++){
        int r;
        assert(zt_port_load_level(p,1,0)==0);
        init_center(p,event);
        setlong(p->native.ram,0x0EC2u,0u); /* startup routine absent */
        memcpy(saved,p,sizeof(*p));
        r=zt_port_step_player_event_slice(p,0,0,&event_id);
        assert(r==-23 && memcmp(p,saved,sizeof(*p))==0);
        setlong(p->native.ram,0x0EC2u,ZT_EVENT_QUEUE_START_R14);
        setword(p->native.ram,0x2912u,1u); /* linked packets not integrated */
        memcpy(saved,p,sizeof(*p));
        r=zt_port_step_player_event_slice(p,0,0,&event_id);
        assert(r==-24 && memcmp(p,saved,sizeof(*p))==0);
    }
    /* Full original tile-change queue: the original game exits without
     * modifying either tile or Z80 state, even for an event-11 cell. */
    assert(zt_port_load_level(p,1,0)==0);
    init_center(p,11u);
    p->native.ram[0x62F3u]=0x77u;
    setlong(p->native.ram,0x0EC2u,ZT_EVENT_QUEUE_END_R14);
    memcpy(saved,p,sizeof(*p));
    assert(zt_port_step_player_event_slice(p,0,0,&event_id)>=0);
    assert(event_id==11u);
    assert(p->native.ram[(unsigned)(p->grid.grid_address&0xffffu)+528u]==0xf0u);
    assert(p->z80_commands.ram[ZT_Z80_RING_CURSOR_R17]==
           saved->z80_commands.ram[ZT_Z80_RING_CURSOR_R17]);
    /* The R17 producer must not accept an invalid native Z80 ring cursor.
     * A mid-handler failure must roll back the entire game tick. */
    assert(zt_port_load_level(p,1,0)==0);
    init_center(p,12u);
    p->native.ram[0x62F4u]=0x88u;
    setword(p->native.ram,0x0014u,4u);
    setword(p->native.ram,0x270Au,13u);
    setlong(p->native.ram,0x270Cu,0xffffffffu);
    p->z80_commands.ram[ZT_Z80_RING_CURSOR_R17]=64u;
    memcpy(saved,p,sizeof(*p));
    assert(zt_port_step_player_event_slice(p,0,0,&event_id)==-25);
    assert(memcmp(saved,p,sizeof(*p))==0);
    printf("PASS R127 original R13/R14 events all 13 IDs; 49,152 retail cell selections; 48 real levels: %u supported, %u blocked; R16/R17 sound bytes; transactions\n",success,blocked);
    zt_port_free(p);free(saved);free(p);
    return 0;
}
