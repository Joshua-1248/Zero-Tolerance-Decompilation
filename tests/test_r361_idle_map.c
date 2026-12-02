/* Original full-screen map idle regression: actual retail ROM and save. */
#define _POSIX_C_SOURCE 200809L
#include "native_game_r158.h"
#include "native_quicksave_r320.h"
#include "retail_rom_check.h"
#include <assert.h>
#include <inttypes.h>
#include <stdio.h>
#include <stdlib.h>
static ZTR158Game old,game;
static uint8_t rom[2097152];
static uintptr_t lo,hi;
static unsigned samples;
static uint64_t hash=UINT64_C(14695981039346656037);
static void add(const void *p,size_t n){const unsigned char *b=p;for(size_t i=0;i<n;++i){hash^=b[i];hash*=UINT64_C(1099511628211);}}
void zt_r361_probe(ZTR158Game*g){
 if(g!=&game || (g->irq_pc!=0x1a38u && g->irq_pc!=0x1a3cu))return;
 uint32_t sp=g->cpu.a[7];if(sp<0xff0000u||sp>0xfffffcu)return;
 uint32_t ret=RD32(&g->cpu,sp);
 if(ret!=0x2e4au)return;
 volatile unsigned char probe=0;uintptr_t p=(uintptr_t)&probe;
 if(!samples)lo=hi=p;
 if(p<lo)lo=p;
 if(p>hi)hi=p;
 ++samples;
 if(samples<=256){add(g->ram,sizeof g->ram);add(g->cpu.d,sizeof g->cpu.d);add(g->cpu.a,sizeof g->cpu.a);add(&g->cpu.cycles,sizeof g->cpu.cycles);add(&g->cpu.steps,sizeof g->cpu.steps);}
 if(samples==1||samples==128||samples==256||samples%1024==0)printf("map samples=%u stack_span=%" PRIuPTR " state_hash=%016" PRIx64 " guest_return=%06X\n",samples,hi-lo,hash,ret);
}
static void step(unsigned b){int s=zt_r158_game_vblank(&game,(uint8_t)b,0);assert(s==ZT_R158_AT_VBLANK&&!game.cpu.fault);}
int main(int argc,char **argv){
 setvbuf(stdout,NULL,_IONBF,0);assert(argc==4);FILE*f=fopen(argv[1],"rb");assert(f&&fread(rom,1,sizeof rom,f)==sizeof rom&&fgetc(f)==EOF);fclose(f);assert(zt_test_is_exact_retail_rom(rom,sizeof rom));
 assert(!zt_r164_game_init_boot(&old,rom,sizeof rom));old.skip_intro_parts=1;
 assert(zt_r158_game_start(&old)==ZT_R158_AT_VBLANK);
 assert(!zt_r325_prepare(&old,&game,argv[2]));assert(zt_r158_game_start(&game)==ZT_R158_AT_VBLANK);zt_r158_game_stop(&old);
 for(unsigned i=0;i<120;i++)step(0);
 for(unsigned i=0;i<8;i++)step(128);
 for(unsigned i=0;i<600&&!samples;i++)step(0);
 assert(samples);printf("entered original map wait: ticks=%" PRIu64 " vblank=%" PRIu64 "\n",game.ticks,game.vblanks);
 unsigned goal=(unsigned)strtoul(argv[3],NULL,10);assert(goal>=256);
 uint64_t ticks=game.ticks;
 for(unsigned i=0;i<goal*2u&&samples<goal;i++)step(0);
 assert(samples>=goal&&game.ticks==ticks);printf("PASS idle map samples=%u stack_span=%" PRIuPTR " no_clip=%u state_hash=%016" PRIx64 "\n",samples,hi-lo,(unsigned)game.cheats.no_clip,hash);
 for(unsigned i=0;i<8;i++)step(128);
 for(unsigned i=0;i<600&&game.ticks==ticks;i++)step(0);
 assert(game.ticks>ticks);printf("PASS resume original gameplay\n");
 assert(game.r361_stack_high && game.r361_stack_min_free>128u*1024u);
 printf("PASS stack sentinel capacity=%zu min_free=%zu\n",(size_t)(game.r361_stack_high-game.r361_stack_low),game.r361_stack_min_free);
 zt_r158_game_stop(&game);return 0;
}
