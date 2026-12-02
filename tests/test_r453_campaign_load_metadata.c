#include "../src/multiplayer/zt_mp_transition.h"
#include "../src/original_c/level_loader_r4.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
static uint8_t ram[65536],saved[65536],expected[65536],out[65536],rom[2097152];
static void put(uint8_t *r,unsigned a,unsigned v){r[a]=(uint8_t)(v>>8);r[a+1]=(uint8_t)v;}
static void w8(void *ctx,uint32_t a,uint8_t v){assert(a>=0xff0000&&a<=0xffffff);((uint8_t *)ctx)[a&65535]=v;}
static void w16(void *ctx,uint32_t a,uint16_t v){assert(a>=0xff0000&&a<0xffffff);put(ctx,a&65535,v);}
static unsigned rng=453;
static unsigned next(void){rng=rng*1664525u+1013904223u;return rng>>16;}
int main(void){
    unsigned cases=0,entries=0,list_bytes=0,missing=0,duplicates=0;
    ZTBus bus={.context=expected,.write8=w8,.write16=w16};
    for(unsigned region=0;region<2;region++)for(unsigned pattern=0;pattern<64;pattern++){
        unsigned src=region?0x16602c:0x160424, pos=src+22800;
        for(unsigned i=0;i<65536;i++)ram[i]=(uint8_t)next();
        put(ram,0x6dc,0);put(ram,0x271c,region);
        ZtMpCampaignRegionPlan p={.next_region=(uint16_t)(region+1),.entry_pc=0x102c,.loader_valid=1};
        for(unsigned i=0;i<5;i++){p.loader_bytes[i]=(uint8_t)(next()%15);p.loader_bytes[5+i]=(uint8_t)next();}
        p.loader_bytes[10]=(uint8_t)(next()%101);p.loader_bytes[11]=(uint8_t)(16*(region+1));
        for(unsigned i=0;i<22800;i++)rom[src+i]=(uint8_t)next();
        /* Third fixed transfer is the forward tile-ID table. */
        uint8_t *tiles=rom+src+4096+2048;
        for(unsigned i=0;i<256;i++){
            if(pattern%4==0)tiles[i]=(uint8_t)i;
            else if(pattern%4==1)tiles[i]=(uint8_t)(255-i);
            else if(pattern%4==2)tiles[i]=17;
            else tiles[i]=(uint8_t)next();
        }
        unsigned n=pattern%17;
        for(unsigned j=0;j<n;j++){
            unsigned bytes=6+2*(next()%80);put(rom,pos,bytes);
            for(unsigned i=2;i<bytes;i++)rom[pos+i]=(uint8_t)next();
            pos+=bytes;entries++;
        }
        if(pattern==63){unsigned bytes=0xccd4-0xbcd6-(pos-(src+22800));assert(bytes>=6);put(rom,pos,bytes);memset(rom+pos+2,0x55,bytes-2);pos+=bytes;entries++;}
        put(rom,pos,0);pos+=2;
        memcpy(saved,ram,sizeof ram);memcpy(expected,ram,sizeof ram);memcpy(expected+0x28f1,p.loader_bytes,12);
        ZTLevelLoadR4 state;
        assert(!zt_level_init_102c(&bus,p.loader_bytes[11],&state));assert(state.rom_data_offset==src);
        assert(!zt_level_copy_10dc(rom,sizeof rom,&bus,&state));assert(state.bytes_copied==22800);
        unsigned bytes=pos-(src+22800);memcpy(expected+0xbcd6,rom+src+22800,bytes);
        for(unsigned id=0;id<256;id++){
            unsigned first=256,count=0;
            for(unsigned j=0;j<256;j++)if(tiles[j]==id){if(first==256)first=j;count++;}
            missing+=!count;duplicates+=count>1;
            expected[0x62c6+id]=(uint8_t)first;
        }
        assert(zt_mp_campaign_region_load_metadata(ram,rom,sizeof rom,&p,out));
        if(memcmp(out,expected,sizeof out)){for(unsigned i=0;i<65536;i++)if(out[i]!=expected[i]){fprintf(stderr,"region=%u pattern=%u offset=%x actual=%x expected=%x\n",region,pattern,i,out[i],expected[i]);break;}return 1;}
        assert(!memcmp(ram,saved,sizeof ram));cases++;list_bytes+=bytes;
    }
    ZtMpCampaignRegionPlan p={.next_region=2,.entry_pc=0x102c,.loader_valid=1,.loader_bytes={[10]=100,[11]=32}};
    unsigned pos=0x16602c+22800;memcpy(saved,ram,sizeof ram);memset(out,0xa5,sizeof out);memcpy(expected,out,sizeof out);
    const unsigned invalid[]={1,2,3,4,5,7,4096,65534};
    for(unsigned i=0;i<sizeof invalid/sizeof *invalid;i++){put(rom,pos,invalid[i]);assert(!zt_mp_campaign_region_load_metadata(ram,rom,sizeof rom,&p,out));}
    put(rom,pos,4094);put(rom,pos+4094,6);assert(!zt_mp_campaign_region_load_metadata(ram,rom,sizeof rom,&p,out));
    put(rom,pos,0);p.loader_valid=0;assert(!zt_mp_campaign_region_load_metadata(ram,rom,sizeof rom,&p,out));p.loader_valid=1;
    p.loader_bytes[11]=33;assert(!zt_mp_campaign_region_load_metadata(ram,rom,sizeof rom,&p,out));p.loader_bytes[11]=32;
    p.loader_bytes[0]=15;assert(!zt_mp_campaign_region_load_metadata(ram,rom,sizeof rom,&p,out));p.loader_bytes[0]=0;
    assert(!zt_mp_campaign_region_load_metadata(ram,rom,sizeof rom,&p,ram));assert(!zt_mp_campaign_region_load_metadata(ram,rom,sizeof rom,&p,rom));
    assert(!zt_mp_campaign_region_load_metadata(ram,rom,0,&p,out));assert(!memcmp(out,expected,sizeof out));assert(!memcmp(ram,saved,sizeof ram));
    printf("PASS %u full RAM region-metadata comparisons, %u reverse indices, %u absent IDs, %u duplicated IDs; %u animated records, %u list bytes; malformed and alias rejection\n",cases,cases*256,missing,duplicates,entries,list_bytes);return 0;
}
