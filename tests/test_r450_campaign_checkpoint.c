#include "../new/multiplayer/zt_mp_transition.h"
#include "../src/native_m68k_rt_r158.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
extern void module_dispatch(ZTCpu *,uint32_t,uint32_t);
static uint8_t ram[65536],saved[65536],ref[65536],rom[2097152];
static void put(uint8_t *r,unsigned a,unsigned v){r[a]=(uint8_t)(v>>8);r[a+1]=(uint8_t)v;}
static unsigned rng=450;
static unsigned next(void){rng=rng*1664525u+1013904223u;return rng>>16;}
int main(void){
    unsigned cases=0;
    for(unsigned k=1;k<=14;k++)put(rom,0x11240+2*k,8+3*k);
    for(unsigned i=0;i<32;i++)rom[0x585ea+i]=(uint8_t)('A'+i);
    for(unsigned pattern=0;pattern<16;pattern++){
        for(unsigned i=0;i<56;i++)rom[0x5862a+i]=(uint8_t)i;
        if(pattern)for(unsigned i=55;i>0;i--){unsigned j=next()%(i+1);uint8_t t=rom[0x5862a+i];rom[0x5862a+i]=rom[0x5862a+j];rom[0x5862a+j]=t;}
        for(unsigned region=0;region<3;region++)for(unsigned hp=0;hp<=100;hp++){
            memset(ram,0x5a,sizeof ram);put(ram,0x271c,region);put(ram,0x272a,15);put(ram,0xde4,hp);
            for(unsigned i=0;i<5;i++)ram[0x28ec+i]=(uint8_t)(next()&1);
            ZtMpCampaignInventory expected={0};unsigned amounts[5];
            for(unsigned i=0;i<5;i++){
                unsigned k=pattern==0?0:pattern==1?14:next()%15;
                unsigned amount=k?next()%(9+3*k):0;
                put(ram,0x1036+4*i,k);put(ram,0x1038+4*i,amount);expected.kinds[i]=(uint8_t)k;amounts[i]=amount;
            }
            unsigned n=0;for(unsigned k=1;k<=14;k++)for(unsigned i=0;i<5;i++)if(expected.kinds[i]==k){expected.quantities[n++]=(uint8_t)((amounts[i]?8*amounts[i]-1:0)/(8+3*k));break;}
            expected.health=(uint8_t)((hp?64*hp-1:0)/100);
            memcpy(saved,ram,sizeof ram);memcpy(ref,ram,sizeof ram);
            memcpy(ref+0x28f1,expected.kinds,5);memcpy(ref+0x28f6,expected.quantities,5);ref[0x28fb]=expected.health;ref[0x28fc]=(uint8_t)(16*region+15);
            ZTCpu c={0};c.ram=ref;c.rom=rom;c.rom_len=sizeof rom;c.a[6]=0xff8000;c.a[7]=0xffef00;c.a[0]=0xff2732;c.irq_at=INT64_MAX;c.step_limit=20000;
            module_dispatch(&c,0x58720,0);assert(!c.fault&&c.a[7]==0xffef04);
            ZtMpCampaignCheckpoint got;memset(&got,0xa5,sizeof got);
            assert(zt_mp_campaign_checkpoint_capture(ram,rom,sizeof rom,&got));
            assert(!memcmp(&got.inventory,&expected,sizeof expected));assert(got.completed_level==16*region+15);
            assert(!memcmp(got.checkpoint,ref+0x2732,9));assert(!memcmp(saved,ram,sizeof ram));cases++;
        }
    }
    ZtMpCampaignCheckpoint got,old;memset(&got,0x5a,sizeof got);old=got;
    put(ram,0x271c,3);assert(!zt_mp_campaign_checkpoint_capture(ram,rom,sizeof rom,&got));put(ram,0x271c,2);
    unsigned char p=rom[0x5862a];rom[0x5862a]=56;assert(!zt_mp_campaign_checkpoint_capture(ram,rom,sizeof rom,&got));rom[0x5862a]=rom[0x5862b];assert(!zt_mp_campaign_checkpoint_capture(ram,rom,sizeof rom,&got));rom[0x5862a]=p;
    put(ram,0xde4,101);assert(!zt_mp_campaign_checkpoint_capture(ram,rom,sizeof rom,&got));assert(!zt_mp_campaign_checkpoint_capture(ram,rom,0,&got));assert(!memcmp(&old,&got,sizeof got));
    printf("PASS %u campaign checkpoint cases (3 regions, 101 health values, 16 inventory/permutation patterns), 9-byte native encoder parity, immutable RAM, rejected malformed inputs\n",cases);return 0;
}
