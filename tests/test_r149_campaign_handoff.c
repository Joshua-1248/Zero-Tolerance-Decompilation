#include "port.h"
#include "native_original_startup.h"
#include "boot_stage2.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static uint16_t get16(const uint8_t *p,size_t n){
    return (uint16_t)(((uint16_t)p[n]<<8u)|p[n+1u]);
}
int main(int argc,char **argv){
    ZTNativePort *p,*r;
    ZTNativeCampaignHandoff h;
    ZTNativeOriginalStartup st;
    unsigned verified=0;
    /* Level tile/progress counts from independently inspecting the retail
     * original's $57E0C property ranges on all 48 author-authored maps.
     * Actors are cleared by the preceding original $133A4 reset. */
    static const uint8_t expected_remaining[3][16] = {
      {60,79,22,56,60,99,99,90,75,99,11,58,1,0,67,56},
      {48,45,30,20,56,43,49,41,59,54,46,66,41,43,0,1},
      {60,85,99,86,99,99,99,99,99,99,95,52,0,0,0,0}
    };
    assert(argc==2);
    p=(ZTNativePort*)calloc(1u,sizeof(*p));
    r=(ZTNativePort*)calloc(1u,sizeof(*r));
    assert(p && r);
    assert(zt_port_load_rom(p,argv[1])==0);
    assert(zt_port_load_rom(r,argv[1])==0);
    /* The genuine original menu controller rejects unavailable characters. */
    memset(&h,0xa5,sizeof(h));
    assert(zt_port_begin_campaign_from_menu(p,&h)==-2);
    for(unsigned world=0;world<3u;world++){
      for(unsigned level=0;level<16u;level++){
        const unsigned character=(world+level)%5u;
        const uint8_t selector=(uint8_t)((world<<4u)|level);
        ZTNativeMenuVDP before_vdp;
        ZTZ80SoundQueueR17 before_audio;
        uint8_t menu_flags[5];
        /* Start with independent normal level load as a reference for all
         * 48 original authored layouts; preserve live menu RAM in the new path. */
        assert(zt_port_load_level(r,world,level)==0);
        p->native.ram[0x1030u]=0u;
        p->native.ram[0x1031u]=(uint8_t)character;
        p->native.ram[0x28fcu]=selector;
        for(unsigned i=0;i<5u;i++)p->native.ram[0x28ecu+i]=(uint8_t)(i==character);
        memcpy(menu_flags,p->native.ram+0x28ecu,sizeof(menu_flags));
        before_vdp=p->native.menu_vdp;
        before_audio=p->z80_commands;
        assert(zt_port_begin_campaign_from_menu(p,&h)==0);
        assert(h.selector==selector && h.character==character);
        assert(h.environment==world && h.level==level);
        assert(h.next_unimplemented_pc==0x57ec4u);
        assert(get16(p->native.ram,0x272eu)==expected_remaining[world][level]);
        assert(get16(p->native.ram,0x272cu)==
               (expected_remaining[world][level]?0u:0xe1u));
        assert(p->level.bytes_copied==22800u);
        assert(memcmp(p->map,r->map,1024u)==0);
        assert(memcmp(p->properties,r->properties,256u)==0);
        assert(p->spawn.tile_index==r->spawn.tile_index);
        assert(p->spawn.world_x==r->spawn.world_x);
        assert(p->spawn.world_y==r->spawn.world_y);
        assert(p->grid.grid_address==r->grid.grid_address);
        assert(memcmp(p->native.ram+0x28ecu,menu_flags,5u)==0);
        assert(get16(p->native.ram,0x1030u)==character);
        assert(p->native.menu_vdp.transfers==before_vdp.transfers+64u+5u*128u*2u+8u+2u);
        assert(get16(p->native.ram,0x0de2u)==0u);
        assert(p->native.ram[0x0de5u]==p->native.ram[0x28fbu]);
        assert(get16(p->native.ram,0x1034u)==0u);
        assert(get16(p->native.ram,0x105eu)==0xffffu);
        assert(get16(p->native.ram,0x1066u)==0xffffu);
        assert(p->native.ram[0x1050u]==0xffu);
        assert(p->native.ram[0x1051u]==0u);
        assert(get16(p->native.ram,0x1058u)==0x20u);
        assert(get16(p->native.ram,0x105au)==0u);
        assert(p->native.menu_vdp.control_writes>=before_vdp.control_writes+2u);
        /* Original $A9CE remaps all earlier 1,024-cell level records, but
         * does not remap the selected level grid. Compare independently
         * against the original ROM lookup and the unmodified R4 loader. */
        for(unsigned previous=0u;previous<level;previous++){
            size_t start=0x7cd6u+(size_t)previous*1024u;
            for(unsigned cell=0u;cell<1024u;cell++){
                uint8_t raw=r->native.ram[start+cell];
                uint8_t prop=r->native.ram[0x7bc6u+raw];
                uint8_t code=p->native.rom[0xaa0cu+prop];
                uint8_t expected=code==0xffu ? raw : r->native.ram[0x62c6u+code];
                assert(p->native.ram[start+cell]==expected);
            }
        }
        assert(memcmp(p->native.ram+0x7cd6u+(size_t)level*1024u,
                      r->native.ram+0x7cd6u+(size_t)level*1024u,1024u)==0);
        assert(memcmp(&p->z80_commands,&before_audio,sizeof(before_audio))==0);
        verified++;
      }
    }
    /* Prove that the handoff is usable by the *existing original R10-R12
     * movement/collision slice*, not merely that 22,800 bytes were copied.
     * This is NOT a complete original gameplay tick. */
    {
        uint8_t previous=0u;
        for(unsigned i=0;i<60u;i++) {
            uint8_t buttons=(uint8_t)(i<30u ? 1u : 8u);
            int step=zt_port_step_player_slice(p,buttons,previous);
            assert(step==0 || step==1);
            previous=buttons;
        }
    }
    /* A busy original FF0002 graphic command queue must not partially
     * publish campaign state when $109E6 would wait for VDP availability. */
    {
      ZTNativePort *snapshot=(ZTNativePort *)malloc(sizeof(*snapshot));
      assert(snapshot);
      p->native.ram[0x1030u]=0u;
      p->native.ram[0x1031u]=0u;
      p->native.ram[0x28ecu]=1u;
      p->native.ram[0x28fcu]=0u;
      p->native.ram[0x0002u]=0x01u;
      memcpy(snapshot,p,sizeof(*snapshot));
      assert(zt_port_begin_campaign_from_menu(p,&h)!=0);
      assert(memcmp(p->native.ram,snapshot->native.ram,65536u)==0);
      assert(memcmp(&p->native.menu_vdp,&snapshot->native.menu_vdp,
                    sizeof(p->native.menu_vdp))==0);
      assert(memcmp(p->map,snapshot->map,1024u)==0);
      p->native.ram[0x0002u]=0u;
      free(snapshot);
    }
    /* Rejected confirmation cannot damage the existing loaded game state. */
    {
      ZTNativePort *snapshot=(ZTNativePort*)malloc(sizeof(*snapshot));
      assert(snapshot);
      memcpy(snapshot,p,sizeof(*snapshot));
      p->native.ram[0x1030u]=0u;
      p->native.ram[0x1031u]=5u;
      assert(zt_port_begin_campaign_from_menu(p,&h)==-2);
      p->native.ram[0x1030u]=snapshot->native.ram[0x1030u];
      p->native.ram[0x1031u]=snapshot->native.ram[0x1031u];
      assert(memcmp(p->native.ram,snapshot->native.ram,65536u)==0);
      assert(memcmp(p->map,snapshot->map,1024u)==0);
      free(snapshot);
    }
    /* Validate live original character confirm -> native campaign handoff. */
    assert(zt_port_joypad_detect(p)==0);
    assert(zt_vdp_init_bf2(p->native.rom,p->native.rom_len,&p->bus)==0);
    assert(zt_native_original_title_graphics_with_audio(&p->bus,&p->z80_commands,&st)==-4);
    assert(st.blocked_pc==0u);
    p->native.ram[0x28ecu]=1u;
    p->native.ram[0x1030u]=0u;
    p->native.ram[0x1031u]=0u;
    p->native.ram[0x28fcu]=0u;
    zt_port_joypad_set_buttons(p,0x80u);
    assert(zt_native_original_menu_step_with_audio(&p->bus,&p->z80_commands,&st)==0);
    assert(zt_port_begin_campaign_from_menu(p,&h)==0);
    assert(h.character==0u && h.environment==0u && h.level==0u);
    assert(p->level.bytes_copied==22800u);
    printf("PASS R149 original character confirmation -> native campaign map handoff (%u world/level cases; gameplay callback 0x%06X still missing)\n",verified,h.next_unimplemented_pc);
    zt_port_free(p);zt_port_free(r);free(p);free(r);
    return 0;
}
