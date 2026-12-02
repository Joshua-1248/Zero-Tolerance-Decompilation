#include "../src/multiplayer/zt_mp_boot.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
/* Boot through the existing native campaign and continue the actual $1442
 * loop on the worker, rather than exercising the multiplayer transaction. */
int main(int argc,char **argv){
    assert(argc==2);uint8_t*rom=malloc(2097152);FILE*f=fopen(argv[1],"rb");assert(rom&&f&&fread(rom,1,2097152,f)==2097152);fclose(f);
    for(unsigned env=0;env<3;env++){
        ZTR158Game*g=calloc(1,sizeof *g);assert(g&&zt_mp_boot_match(g,rom,2097152,16*env,0));
        uint64_t start=g->ticks;unsigned x=g->head_pose[1][0],y=g->head_pose[1][1],a=g->head_pose[1][2];
        for(unsigned i=0;i<180;i++){
            unsigned pad=i<30?0:i<60?1:i<90?4:i<120?16:0;
            assert(zt_r158_game_vblank(g,(uint8_t)pad,0)==ZT_R158_AT_VBLANK&&!g->cpu.fault);
        }
        assert(g->ticks>start&&g->head_valid&&g->head_ram[0x28fc]==16*env);
        printf("PASS native single-player env=%u 180 VBlanks, %llu completed loop passes, pose %u,%u,%u -> %u,%u,%u\n",env,(unsigned long long)(g->ticks-start),x,y,a,g->head_pose[1][0],g->head_pose[1][1],g->head_pose[1][2]);
        zt_r158_game_stop(g);free(g);
    }free(rom);return 0;
}
