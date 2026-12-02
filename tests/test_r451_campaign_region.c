#include "../src/multiplayer/zt_mp_transition.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
static uint8_t ram[65536],saved[65536],rom[2097152];
static void put(uint8_t *r,unsigned a,unsigned v){r[a]=(uint8_t)(v>>8);r[a+1]=(uint8_t)v;}
static unsigned rng=451;
static unsigned next(void){rng=rng*1664525u+1013904223u;return rng>>16;}
int main(void){
    unsigned cases=0,advance=0,final=0;
    for(unsigned k=1;k<=14;k++)put(rom,0x11240+2*k,300+3*k);
    for(unsigned i=0;i<32;i++)rom[0x585ea+i]=(uint8_t)('A'+i);
    for(unsigned i=0;i<56;i++)rom[0x5862a+i]=(uint8_t)i;
    for(unsigned pattern=0;pattern<16;pattern++)for(unsigned region=0;region<3;region++)for(unsigned hp=0;hp<=100;hp++){
        memset(ram,0x5a,sizeof ram);put(ram,0x6dc,0);put(ram,0x271c,region);put(ram,0x272a,15);put(ram,0xde4,hp);
        uint8_t expected[12]={0};
        for(unsigned i=0;i<5;i++){
            unsigned kind=pattern==0?0:pattern==1?14:next()%15;
            unsigned amount=kind?next()%(301+3*kind):0;
            put(ram,0x1036+4*i,kind);put(ram,0x1038+4*i,amount);
            expected[i]=(uint8_t)kind;expected[5+i]=(uint8_t)(amount>>8);
        }
        expected[10]=(uint8_t)hp;expected[11]=(uint8_t)(16*(region+1));
        memcpy(saved,ram,sizeof ram);
        ZtMpCampaignRegionPlan p;memset(&p,0xa5,sizeof p);
        ZtMpCampaignCheckpoint cp;
        assert(zt_mp_campaign_checkpoint_capture(ram,rom,sizeof rom,&cp));
        assert(zt_mp_campaign_region_plan(ram,rom,sizeof rom,&p));
        assert(!memcmp(&p.checkpoint,&cp,sizeof cp));assert(!memcmp(saved,ram,sizeof ram));
        if(region==2){uint8_t zero[12]={0};assert(!p.loader_valid&&p.next_region==2&&p.entry_pc==0x976&&!memcmp(p.loader_bytes,zero,12));final++;}
        else {assert(p.loader_valid==1&&p.next_region==region+1&&p.entry_pc==0x102c&&!memcmp(expected,p.loader_bytes,12));advance++;}
        cases++;
    }
    ZtMpCampaignRegionPlan p,old;memset(&p,0xa5,sizeof p);old=p;
    put(ram,0x6dc,3);assert(!zt_mp_campaign_region_plan(ram,rom,sizeof rom,&p));put(ram,0x6dc,0);
    put(ram,0x271c,3);assert(!zt_mp_campaign_region_plan(ram,rom,sizeof rom,&p));put(ram,0x271c,2);
    put(ram,0xde4,101);assert(!zt_mp_campaign_region_plan(ram,rom,sizeof rom,&p));put(ram,0xde4,100);
    rom[0x5862a]=56;assert(!zt_mp_campaign_region_plan(ram,rom,sizeof rom,&p));rom[0x5862a]=0;
    assert(!zt_mp_campaign_region_plan(ram,rom,0,&p));assert(!zt_mp_campaign_region_plan(NULL,rom,sizeof rom,&p));assert(!memcmp(&p,&old,sizeof p));
    printf("PASS %u region cases: %u next-region loader payloads, %u final-completion branches; native E78 bytes, checkpoint parity, immutable RAM and invalid-state rejection\n",cases,advance,final);return 0;
}
