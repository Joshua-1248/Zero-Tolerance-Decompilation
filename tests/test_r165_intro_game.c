/* Retail-ROM check for true boot-only skipping; does not ship the ROM. */
#include "native_game_r158.h"
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

static uint8_t rom[4u<<20];
static ZTR158Game g;
static int run_title(unsigned skip,unsigned n){
    int st,seen_intro=0,seen_title=0;
    if(zt_r164_game_init_boot(&g,rom,n)!=0)return 1;
    g.skip_intro_parts=(int)skip;
    st=zt_r158_game_start(&g);
    for(unsigned i=0;i<1800u && st==ZT_R158_AT_VBLANK;i++){
        int stage=zt_r165_game_intro_stage(&g);
        if(stage>=1 && stage<=4)seen_intro=1;
        if(stage==5){seen_title=1;break;}
        st=zt_r158_game_vblank(&g,0,0);
    }
    int fail=!seen_title || g.cpu.fault || g.z80_faults ||
        (skip?(seen_intro || g.r231_skipped_calls!=2u):(!seen_intro || g.r231_skipped_calls));
    printf("R231 boot skip=%u title=%d intro=%d skipped=%u VBlanks=%llu\n",
           skip,seen_title,seen_intro,g.r231_skipped_calls,(unsigned long long)g.vblanks);
    /* Original title -> briefing -> character selection -> gameplay.
     * Repeated discrete Start presses match the established X11 smoke test. */
    if(!fail){
        unsigned count=g.r231_skipped_calls;
        for(unsigned i=0;i<40u && st==ZT_R158_AT_VBLANK && !zt_r164_in_gameplay(&g);i++){
            for(unsigned j=0;j<8u && st==ZT_R158_AT_VBLANK && !zt_r164_in_gameplay(&g);j++)
                st=zt_r158_game_vblank(&g,0x80,0);
            for(unsigned j=0;j<60u && st==ZT_R158_AT_VBLANK && !zt_r164_in_gameplay(&g);j++)
                st=zt_r158_game_vblank(&g,0,0);
        }
        if(st!=ZT_R158_AT_VBLANK||g.cpu.fault||g.z80_faults||!zt_r164_in_gameplay(&g)||g.r231_skipped_calls!=count)fail=1;
        printf("R231 skip=%u reached original gameplay=%d\n",skip,zt_r164_in_gameplay(&g));
    }
    zt_r158_game_stop(&g);
    return fail;
}
int main(int argc,char **argv){
    FILE *f;size_t n;
    if(argc!=2)return 2;
    f=fopen(argv[1],"rb");if(!f)return 2;
    n=fread(rom,1,sizeof rom,f);fclose(f);
    if(run_title(1u,(unsigned)n)||run_title(0u,(unsigned)n))return 1;
    puts("PASS R231 retail boot skip, original title input and New Game");return 0;
}
