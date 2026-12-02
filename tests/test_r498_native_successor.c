#include "../src/multiplayer/zt_mp_boot.h"
#include "zt_native_transaction.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static unsigned word(const uint8_t*r,unsigned a){return 256u*r[a]+r[a+1];}
static void put(uint8_t*r,unsigned a,unsigned v){r[a]=v>>8;r[a+1]=v;}
static unsigned amount(const uint8_t*r,const struct zt_native_bank*b,unsigned kind){if(b){for(unsigned i=0;i<15;i++)if(b->bank.items[i].kind==kind)return b->bank.items[i].amount;}else for(unsigned i=0;i<5;i++)if(word(r,0x1036+4*i)==kind)return word(r,0x1038+4*i);return 0;}
int main(int argc,char **argv){assert(argc==2);setvbuf(stdout,NULL,_IONBF,0);uint8_t *rom=malloc(2097152);FILE*f=fopen(argv[1],"rb");assert(rom&&f&&fread(rom,1,2097152,f)==2097152);fclose(f);unsigned cases=0;
for(unsigned expanded=0;expanded<2;expanded++)for(unsigned region=0;region<3;region++)for(unsigned ch=0;ch<5;ch++){
 ZTR158Game*g=calloc(1,sizeof *g);assert(g&&zt_mp_boot_match(g,rom,2097152,region*16,ch));
 uint8_t source[65536],saved[65536];memcpy(source,g->head_ram,sizeof source);put(source,0xde4,0);put(source,0xde6,0);put(source,0xde2,1);
 struct zt_native_bank bank={0},out={0},before={0};
 if(expanded){assert(!zt_native_import(&bank,source,65536,rom,2097152));for(unsigned k=1;k<=14;k++){unsigned cap=word(rom,0x11240+2*k);if(!amount(source,&bank,k))assert(zt_bank_pickup(&bank.bank,rom,2097152,k,cap/2,0,NULL)==0);}
  for(unsigned j=0;j<15;j++){if(bank.bank.items[j].amount>256)bank.bank.items[j].amount-=j+1;}assert(!zt_native_publish(&bank,source,65536,rom,2097152));before=bank;
 }else{unsigned kinds[5]={8,7,11,1,3};for(unsigned j=0;j<5;j++){unsigned k=kinds[(j+ch)%5];put(source,0x1036+4*j,k);put(source,0x1038+4*j,word(rom,0x11240+2*k)/2u&0xff00u);}}
 unsigned next=(ch+2)%5,available=(1u<<next)|(1u<<((ch+1)%5));if(region==2)available=1u<<next;
 memcpy(saved,source,sizeof saved);unsigned fields=999;assert(!zt_mp_boot_successor(g,source,expanded?&bank:NULL,expanded?&out:NULL,available,ch,&fields)&&fields==999);assert(!zt_mp_boot_successor(g,source,expanded?&bank:NULL,expanded?&out:NULL,0,next,&fields)&&fields==999);
 assert(zt_mp_boot_successor(g,source,expanded?&bank:NULL,expanded?&out:NULL,available,next,&fields));assert(!memcmp(source,saved,sizeof source));if(expanded)assert(!memcmp(&bank,&before,sizeof bank));
 assert(word(g->head_ram,0x1030)==next&&word(g->head_ram,0xde4)==100&&g->head_ram[0x28fc]==region*16);for(unsigned j=0;j<5;j++)assert(g->head_ram[0x28ec+j]==((available>>j)&1u));
 for(unsigned k=1;k<=14;k++){unsigned old=amount(source,expanded?&bank:NULL,k);if(!old)continue;unsigned expected=expanded?old:old&0xff00u;for(unsigned j=0;j<2;j++)if(word(rom,0xf98+8*next+4*j)==k){expected+=word(rom,0xf9a+8*next+4*j);unsigned cap=word(rom,0x11240+2*k);if(expected>cap)expected=cap;}unsigned got=amount(g->head_ram,expanded?&out:NULL,k);if(got!=expected)fprintf(stderr,"kind=%u old=%u expected=%u got=%u\n",k,old,expected,got);assert(got==expected);}
 printf("PASS expanded=%u region=%u character=%u -> %u mask=%02x fields=%u health=100 inventory preserved + native grants\n",expanded,region,ch,next,available,fields);cases++;zt_r158_game_stop(g);free(g);
}
free(rom);printf("PASS %u native successor cases\n",cases);return 0;}
