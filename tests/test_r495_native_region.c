#include "../new/multiplayer/zt_mp_boot.h"
#include "../new/multiplayer/zt_mp_transition.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static unsigned word(const uint8_t*r,unsigned a){return 256u*r[a]+r[a+1];}
static void put(uint8_t*r,unsigned a,unsigned v){r[a]=v>>8;r[a+1]=v;}
int main(int argc,char **argv){assert(argc==2);uint8_t *rom=malloc(2097152);FILE*f=fopen(argv[1],"rb");assert(rom&&f&&fread(rom,1,2097152,f)==2097152);fclose(f);
unsigned cases=0;
for(unsigned region=0;region<2;region++)for(unsigned ch=0;ch<5;ch++){
 ZTR158Game*g=calloc(1,sizeof *g);assert(g&&zt_mp_boot_match(g,rom,2097152,region*16,ch));
 uint8_t source[65536],saved[65536];memcpy(source,g->head_ram,sizeof source);put(source,0xde4,57+ch);put(source,0xde6,57+ch);
 unsigned kinds[5]={8,7,11,1,3};for(unsigned j=0;j<5;j++){unsigned k=kinds[(j+ch)%5];put(source,0x1036+4*j,k);put(source,0x1038+4*j,word(rom,0x11240+2*k)/2u&0xff00u);}
 memcpy(saved,source,sizeof source);ZtMpCampaignRegionPlan plan;assert(zt_mp_campaign_region_plan(source,rom,2097152,&plan));
 unsigned fields=0;assert(zt_mp_boot_advance(g,source,NULL,NULL,&fields));assert(!memcmp(source,saved,sizeof source));
 assert(g->head_ram[0x28fc]==16*(region+1)&&word(g->head_ram,0xde4)==57+ch&&word(g->head_ram,0x1030)==ch);
 printf("PASS region=%u -> %u character=%u fields=%u hp=%u\n",region,region+1,ch,fields,word(g->head_ram,0xde4));fflush(stdout);cases++;zt_r158_game_stop(g);free(g);
}
free(rom);printf("PASS %u complete original transitions\n",cases);return 0;}
