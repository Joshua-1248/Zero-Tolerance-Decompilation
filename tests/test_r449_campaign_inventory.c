#include "../src/multiplayer/zt_mp_transition.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
static uint8_t ram[65536],saved[65536],rom[2097152];
static void put(uint8_t *r,unsigned a,unsigned v){r[a]=(uint8_t)(v>>8);r[a+1]=(uint8_t)v;}
static unsigned rng=0x449;
static unsigned next(void){rng=rng*1664525u+1013904223u;return rng>>16;}
int main(void){
    unsigned cases=0,duplicates=0,empty=0;
    for(unsigned pattern=0;pattern<128;pattern++)for(unsigned hp=0;hp<=100;hp++){
        memset(ram,0x5a,sizeof ram);put(ram,0xde4,hp);
        unsigned kind[5],amount[5],limit[15];
        for(unsigned k=1;k<=14;k++){limit[k]=1+next()%32767;put(rom,0x11240+2*k,limit[k]);}
        ZtMpCampaignInventory expected={0},got;
        for(unsigned i=0;i<5;i++){
            kind[i]=pattern==0?0:pattern==1?14:next()%15;
            amount[i]=kind[i]?(pattern==2?limit[kind[i]]:pattern==3?0:next()%(limit[kind[i]]+1)):0;
            put(ram,0x1036+4*i,kind[i]);put(ram,0x1038+4*i,amount[i]);expected.kinds[i]=(uint8_t)kind[i];
            if(!kind[i])empty++;
            for(unsigned j=0;j<i;j++)if(kind[i]&&kind[i]==kind[j]){duplicates++;break;}
        }
        unsigned n=0;
        for(unsigned k=1;k<=14;k++)for(unsigned i=0;i<5;i++)if(kind[i]==k){expected.quantities[n++]=(uint8_t)((amount[i]?8*amount[i]-1:0)/limit[k]);break;}
        expected.health=(uint8_t)((hp?64*hp-1:0)/100);
        memcpy(saved,ram,sizeof ram);memset(&got,0xa5,sizeof got);
        assert(zt_mp_campaign_inventory_capture(ram,rom,sizeof rom,&got));
        assert(!memcmp(&got,&expected,sizeof got)&&!memcmp(saved,ram,sizeof ram));cases++;
    }
    ZtMpCampaignInventory got={0},expected={0};memset(&got,0x5a,sizeof got);expected=got;
    put(ram,0xde4,101);assert(!zt_mp_campaign_inventory_capture(ram,rom,sizeof rom,&got));put(ram,0xde4,100);
    put(ram,0x1036,15);assert(!zt_mp_campaign_inventory_capture(ram,rom,sizeof rom,&got));
    put(ram,0x1036,1);put(rom,0x11242,0);assert(!zt_mp_campaign_inventory_capture(ram,rom,sizeof rom,&got));
    put(rom,0x11242,100);put(ram,0x1038,101);assert(!zt_mp_campaign_inventory_capture(ram,rom,sizeof rom,&got));
    assert(!zt_mp_campaign_inventory_capture(ram,rom,0,&got));assert(!zt_mp_campaign_inventory_capture(NULL,rom,sizeof rom,&got));
    assert(!memcmp(&got,&expected,sizeof got));
    printf("PASS %u independent native serialization cases (%u duplicate slots, %u empty slots), all 101 health values, immutable RAM and rejection rollback\n",cases,duplicates,empty);return 0;
}
