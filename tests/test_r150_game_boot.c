/* R150 original new-game roster and cartridge $1198-$1252 setup. */
#include "port.h"
#include "native_campaign_setup_r149.h"
#include "native_new_game_roster_r150.h"
#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static uint16_t r16(const uint8_t*r,unsigned x){return (uint16_t)((uint16_t)r[x]<<8u|r[x+1u]);}
static uint32_t r32(const uint8_t*r,unsigned x){return ((uint32_t)r16(r,x)<<16u)|r16(r,x+2u);}
static void w16(uint8_t*r,unsigned x,uint16_t v){r[x]=(uint8_t)(v>>8u);r[x+1u]=(uint8_t)v;}
static unsigned calls;
static int sample(void *opaque,unsigned index,uint16_t*value){
    const uint16_t *v=(const uint16_t*)opaque;
    assert(index==calls++);
    *value=v[index%4u];
    return 0;
}
static int fail(void *opaque,unsigned index,uint16_t*value){
    (void)opaque;(void)value;
    return index==20u?-1:0;
}
int main(int argc,char**argv){
    static const uint16_t hv_cases[4]={0x0000u,0x7fffu,0x8000u,0xffffu};
    ZTNativePort *p=(ZTNativePort*)calloc(1,sizeof(*p));
    uint8_t *ram;
    unsigned checks=0;
    assert(argc==2 && p);
    assert(zt_port_load_rom(p,argv[1])==0);
    ram=p->native.ram;
    for(unsigned mode=0;mode<3;mode++){
        memset(ram+0x28ecu,0,16u);
        w16(ram,0x06dcu,(uint16_t)mode);
        assert(zt_native_new_game_roster_fc0(&p->bus)==(mode==0?1:0));
        assert(ram[0x2732u]==0u && ram[0x28fbu]==100u && ram[0x28fcu]==0u);
        for(unsigned i=0;i<5u;i++)assert(ram[0x28ecu+i]==1u);
        for(unsigned i=0;i<10u;i++)assert(ram[0x28f1u+i]==0u);
        checks++;
    }
    w16(ram,0x06dcu,0u);
    ram[0x800au]=0x34u;
    memset(ram+0x28ecu,0xab,16u);
    assert(zt_native_new_game_roster_fc0(&p->bus)==-2);
    for(unsigned i=0;i<16u;i++)assert(ram[0x28ecu+i]==0xabu);
    ram[0x800au]=0u;
    for(unsigned variant=0;variant<3;variant++)for(unsigned mode=0;mode<2;mode++){
        unsigned table=variant==0?0x1cf338u:variant==1?0x1cf408u:0x1cf4d8u;
        uint32_t expected_seed=UINT32_C(0x82647359);
        unsigned old_vdp=p->native.menu_vdp.transfers;
        for(unsigned i=0;i<10000u;i++)expected_seed+=(uint32_t)(int32_t)(int16_t)hv_cases[i%4u];
        w16(ram,0x271cu,(uint16_t)variant);
        w16(ram,0x271au,(uint16_t)(variant&1u));
        w16(ram,0x06dcu,(uint16_t)mode);
        calls=0;
        assert(zt_native_campaign_setup_1198_1252(&p->bus,p->native.rom,
               p->native.rom_len,sample,(void*)hv_cases)==0);
        assert(calls==10000u);
        assert(r16(ram,0x2708u)==variant);
        assert(r32(ram,0x271eu)==((variant&1u)?0x1553e6u:0x153106u));
        assert(r32(ram,0x0544u)==0xffffffffu);
        assert(r32(ram,0x0036u)==0x00ff0544u);
        assert(r32(ram,0x0ec2u)==0x00ff0ec6u);
        assert(r16(ram,0x06d8u)==0u);
        assert(r16(ram,0x06dau)==200u);
        assert(r32(ram,0x06deu)==table+(mode==1u?4u:0u));
        if(mode==0u)assert(r32(ram,0x0006u)==expected_seed);
        else{
            const uint8_t *r=p->native.rom+table;
            uint32_t original=((uint32_t)r[0]<<24u)|((uint32_t)r[1]<<16u)|
                              ((uint32_t)r[2]<<8u)|r[3];
            assert(r32(ram,0x0006u)==original);
        }
        assert(p->native.menu_vdp.transfers>=old_vdp+8u);
        assert(p->native.unsupported_reads==0u);
        assert(p->native.unsupported_writes==0u);
        checks++;
    }
    /* Unreconstructed ROM-writing hardware branch is rejected before writes. */
    w16(ram,0x06dcu,2u);
    {
       ZTNativeMenuVDP snapshot=p->native.menu_vdp;
       uint32_t old_seed=r32(ram,0x0006u);
       assert(zt_native_campaign_setup_1198_1252(&p->bus,p->native.rom,
                     p->native.rom_len,sample,(void*)hv_cases)==-2);
       assert(memcmp(&snapshot,&p->native.menu_vdp,sizeof(snapshot))==0);
       assert(r32(ram,0x0006u)==old_seed);
    }
    w16(ram,0x06dcu,0u);
    {
       ZTNativeMenuVDP snapshot=p->native.menu_vdp;
       uint32_t old_seed=r32(ram,0x0006u);
       assert(zt_native_campaign_setup_1198_1252(&p->bus,p->native.rom,
                     p->native.rom_len,fail,NULL)==-3);
       assert(memcmp(&snapshot,&p->native.menu_vdp,sizeof(snapshot))==0);
       assert(r32(ram,0x0006u)==old_seed);
    }
    printf("PASS R150 original New Game roster and $1198-$1252 campaign setup: %u paths, 60,000 deterministic HV samples, rollback guards\n",checks);
    zt_port_free(p);free(p);
    return 0;
}
