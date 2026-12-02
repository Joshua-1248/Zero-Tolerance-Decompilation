#include "../new/multiplayer/zt_mp_boot.h"
#include "../new/multiplayer/zt_mp_actor_pool.h"
#include <assert.h>
#include <stdlib.h>
#include <stdio.h>
static uint8_t rom[2097152];
static unsigned word(const uint8_t*r,unsigned a){return r[a]*256u+r[a+1];}
int main(int argc,char**argv){
    assert(argc==4);FILE*f=fopen(argv[1],"rb");assert(f&&fread(rom,1,sizeof rom,f)==sizeof rom);fclose(f);
    unsigned map=(unsigned)atoi(argv[2]),ch=(unsigned)atoi(argv[3]);ZTR158Game*g=calloc(1,sizeof *g);assert(g);
    assert(zt_mp_boot_match(g,rom,sizeof rom,map,ch));ZtMpActorLife life={0};assert(zt_mp_pool_refresh(g->head_ram,&life));
    const uint8_t*r=g->head_ram;printf("PASS native new match map=%u floor=%u char=%u actor_count=%u health=%u selected=%u active=%u inventory=",r[0x28fc],r[0x1029],word(r,0x1030),life.snapshot.count,word(r,0xde4),r[0x104a],r[0x1050]);for(unsigned i=0;i<5;i++)printf(" %u:%u",word(r,0x1036+4*i),word(r,0x1038+4*i));puts("");
    zt_r158_game_stop(g);free(g);return 0;
}
