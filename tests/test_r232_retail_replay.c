/* Retail ROM required, not included. Exercise original renderer snapshot
 * with the real pending DMA semaphore, not a fabricated art fixture. */
#include "native_present_r158.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static uint8_t rom[4u<<20];
static ZTR158Game game;
static ZTR206WallTrace trace;
static uint8_t raster[10240],actors[10240];
int main(int argc,char **argv){
    if(argc!=2)return 2;
    FILE *f=fopen(argv[1],"rb");if(!f)return 2;
    size_t n=fread(rom,1,sizeof rom,f);fclose(f);
    assert(!zt_r164_game_init_boot(&game,rom,n));game.skip_intro_parts=1;
    int st=zt_r158_game_start(&game);
    for(unsigned i=0;i<1800u&&st==ZT_R158_AT_VBLANK&&zt_r165_game_intro_stage(&game)!=5;i++)st=zt_r158_game_vblank(&game,0,0);
    for(unsigned i=0;i<40u&&st==ZT_R158_AT_VBLANK&&!zt_r164_in_gameplay(&game);i++){
        for(unsigned j=0;j<8u&&st==ZT_R158_AT_VBLANK&&!zt_r164_in_gameplay(&game);j++)st=zt_r158_game_vblank(&game,0x80,0);
        for(unsigned j=0;j<60u&&st==ZT_R158_AT_VBLANK&&!zt_r164_in_gameplay(&game);j++)st=zt_r158_game_vblank(&game,0,0);
    }
    assert(st==ZT_R158_AT_VBLANK&&zt_r164_in_gameplay(&game));
    assert(!zt_r208_game_options(&game,0,1));
    unsigned checked=0,locked=0,exact=0;uint64_t last=0;
    for(unsigned i=0;i<240u&&checked<6u;i++){
        st=zt_r158_game_vblank(&game,(uint8_t)(i<90u?1u:8u),0);assert(st==ZT_R158_AT_VBLANK);
        const ZTR208RenderSnapshot *s=zt_r208_displayed_snapshot(&game);
        if(!s||s->serial==last||!s->regs_valid)continue;
        last=s->serial;
        unsigned sem=s->ram[2]*256u+s->ram[3];
        if(!sem)continue;
        locked++;
        ZTR158Pose p={s->pose[0],s->pose[1],s->pose[2],(int16_t)s->pose[3],s->serial};
        uint8_t before[65536];memcpy(before,game.ram,sizeof before);
        uint64_t start=zt_r213_monotonic_ns();
        int rc=zt_r206_render_view_trace(&game,&p,raster,actors,&trace);
        double elapsed=(zt_r213_monotonic_ns()-start)/1e6;
        unsigned diff=0;for(unsigned j=0;j<10240u;j++)diff+=raster[j]!=s->raster[j];
        printf("R232 retail replay scene=%llu semaphore=%u rc=%d diff=%u columns=%u %.3f ms\n",(unsigned long long)s->serial,sem,rc,diff,trace.accepted,elapsed);fflush(stdout);
        assert(!rc&&trace.accepted>0);
        assert(!memcmp(before,game.ram,sizeof before));
        assert(sem==s->ram[2]*256u+s->ram[3]);
        checked++;exact+=!diff;
    }
    zt_r158_game_stop(&game);
    assert(checked==6&&locked==6);
    printf("PASS R232 %u actual locked snapshot replays; %u byte-identical original rasters; live RAM untouched\n",checked,exact);
    return 0;
}
