/* Read-only retail save regression: measure host stack at identical game-loop heads. */
#define _POSIX_C_SOURCE 200809L
#include "native_game_r158.h"
#include "native_quicksave_r320.h"
#include "retail_rom_check.h"
#include <assert.h>
#include <inttypes.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static ZTR158Game old,game;
static uint8_t rom[2097152];
static uintptr_t first,lo,hi;
static unsigned heads;
static uint64_t hash=UINT64_C(14695981039346656037);
static void add(const void *p,size_t n){const unsigned char *b=p;for(size_t i=0;i<n;++i){hash^=b[i];hash*=UINT64_C(1099511628211);}}
static void head(ZTR158Game*g){
 volatile unsigned char probe=0;
 uintptr_t sp=(uintptr_t)&probe;
 if(!heads)first=lo=hi=sp;
 if(sp<lo)lo=sp;
 if(sp>hi)hi=sp;
 ++heads;
 if(heads<=256){add(g->ram,sizeof g->ram);add(g->cpu.d,sizeof g->cpu.d);add(g->cpu.a,sizeof g->cpu.a);add(&g->cpu.cycles,sizeof g->cpu.cycles);add(&g->cpu.steps,sizeof g->cpu.steps);}
 if(heads==256||heads%1024==0)printf("heads=%u stack_span=%" PRIuPTR " first_minus_current=%" PRIdPTR " state_hash=%016" PRIx64 "\n",heads,hi-lo,(intptr_t)(first-sp),hash);
}
int main(int argc,char **argv){
 setvbuf(stdout,NULL,_IONBF,0);assert(argc==4);FILE*f=fopen(argv[1],"rb");assert(f&&fread(rom,1,sizeof rom,f)==sizeof rom&&fgetc(f)==EOF);fclose(f);assert(zt_test_is_exact_retail_rom(rom,sizeof rom));
 assert(!zt_r164_game_init_boot(&old,rom,sizeof rom));old.skip_intro_parts=1;
 assert(zt_r158_game_start(&old)==ZT_R158_AT_VBLANK);
 assert(!zt_r325_prepare(&old,&game,argv[2]));
 game.tick_hook=head;
 assert(zt_r158_game_start(&game)==ZT_R158_AT_VBLANK);zt_r158_game_stop(&old);
 unsigned goal=(unsigned)strtoul(argv[3],NULL,10);assert(goal>=256);
 for(unsigned i=0;i<goal*12u&&heads<goal;i++){
  int st=zt_r158_game_vblank(&game,0,0);assert(st==ZT_R158_AT_VBLANK&&!game.cpu.fault);
 }
 assert(heads>=goal);printf("PASS heads=%u stack_span=%" PRIuPTR " no_clip=%u\n",heads,hi-lo,(unsigned)game.cheats.no_clip);
 zt_r158_game_stop(&game);return 0;
}
