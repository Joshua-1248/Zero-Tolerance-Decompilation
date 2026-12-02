/* Test the production timing-boundary stack sentinel inside a real game worker.
 * The deliberately recursive test hook is synthetic, not original game code. */
#include "native_game_r158.h"
#include "native_quicksave_r320.h"
#include "retail_rom_check.h"
#include <assert.h>
#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
static ZTR158Game old, game;
static uint8_t rom[2097152];
static unsigned depth_seen;
static volatile unsigned sink;
__attribute__((noinline)) static void stress(ZTR158Game *g,unsigned depth){
    volatile unsigned char buf[2048];
    unsigned at=depth%(unsigned)sizeof buf;
    buf[at]=(unsigned char)depth;
    depth_seen=depth;
    g->cpu.raster_hook(&g->cpu);
    if(!g->cpu.fault && depth<8192u)stress(g,depth+1u);
    sink+=buf[at];
}
static void hook(ZTR158Game *g){stress(g,1);}
int main(int argc,char **argv){
    assert(argc==3);FILE *f=fopen(argv[1],"rb");assert(f&&fread(rom,1,sizeof rom,f)==sizeof rom&&fgetc(f)==EOF);fclose(f);
    assert(zt_test_is_exact_retail_rom(rom,sizeof rom));
    assert(!zt_r164_game_init_boot(&old,rom,sizeof rom));old.skip_intro_parts=1;
    assert(zt_r158_game_start(&old)==ZT_R158_AT_VBLANK);
    assert(!zt_r325_prepare(&old,&game,argv[2]));game.tick_hook=hook;
    int st=zt_r158_game_start(&game);zt_r158_game_stop(&old);
    for(unsigned i=0;i<120&&st==ZT_R158_AT_VBLANK;i++)st=zt_r158_game_vblank(&game,0,0);
    assert(st==ZT_R158_FAULTED&&game.cpu.fault_info==0x36100001u);
    assert(game.r361_stack_high>game.r361_stack_low&&game.r361_stack_min_free>64u*1024u&&game.r361_stack_min_free<=128u*1024u);
    printf("PASS reserve fault pc=%06X depth=%u capacity=%zu min_free=%zu sink=%u\n",game.cpu.fault_pc,depth_seen,(size_t)(game.r361_stack_high-game.r361_stack_low),game.r361_stack_min_free,sink);
    assert(!zt_r321_game_fault_details(&game,stdout));zt_r158_game_stop(&game);return 0;
}
