/* Deliberately recursive test-only hook invoking the real generated indirect dispatcher.
 * Timing hooks are disabled only during this fixture so R361 cannot catch it first. */
#include "native_game_r158.h"
#include "native_quicksave_r320.h"
#include "retail_rom_check.h"
#include <assert.h>
#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
static ZTR158Game old,game;
static uint8_t rom[2097152];
static unsigned depth_seen,completed;
static volatile unsigned sink;
extern void module_dispatch(ZTCpu *,uint32_t,uint32_t);
#define SITE 0x3C10u /* synthetic caller PC, not a claim of an observed edge */
#define TARGET 0x80Au /* original one-instruction RTS entry */
__attribute__((noinline)) static void stress(ZTR158Game*g,unsigned depth){
 volatile unsigned char buf[2048];unsigned at=depth%(unsigned)sizeof buf;
 buf[at]=(unsigned char)depth;depth_seen=depth;
 uint32_t sp=g->cpu.a[7];uint64_t steps=g->cpu.steps;int64_t cycles=g->cpu.cycles;
 module_dispatch(&g->cpu,TARGET,SITE);
 if(!g->cpu.fault){
  assert(g->cpu.a[7]==sp+4u&&g->cpu.steps==steps+1u&&g->cpu.cycles==cycles+16);
  g->cpu.a[7]=sp;completed++;
  assert(depth<8192u);stress(g,depth+1u);
 }else assert(g->cpu.a[7]==sp&&g->cpu.steps==steps&&g->cpu.cycles==cycles);
 sink+=buf[at];
}
static void hook(ZTR158Game*g){
 void (*irq)(ZTCpu*)=g->cpu.irq;void (*raster)(ZTCpu*)=g->cpu.raster_hook;
 g->cpu.irq=NULL;g->cpu.raster_hook=NULL;
 uint64_t before=g->r362_dispatch_count;stress(g,1);
 assert(g->r362_dispatch_count-before==completed+1u);
 g->cpu.irq=irq;g->cpu.raster_hook=raster;
}
int main(int argc,char**argv){
 assert(argc==3);FILE*f=fopen(argv[1],"rb");assert(f&&fread(rom,1,sizeof rom,f)==sizeof rom&&fgetc(f)==EOF);fclose(f);
 assert(zt_test_is_exact_retail_rom(rom,sizeof rom));assert(rom[TARGET]==0x4e&&rom[TARGET+1]==0x75);
 /* Non-worker dispatch still works, rejects unknown target normally, and never
  * executes a destination after a preexisting fault. */
 ZTCpu c={0};c.step_limit=10;c.a[7]=0xff8000;module_dispatch(&c,0xAB000000u|TARGET,SITE);
 assert(!c.fault&&c.a[7]==0xff8004&&c.steps==1&&c.cycles==16);
 module_dispatch(&c,0xFFFFFF,SITE);assert(c.fault&&c.fault_info==0xFFFFFFu);
 module_dispatch(&c,TARGET,SITE);assert(c.steps==1&&c.a[7]==0xff8004);
 assert(!zt_r164_game_init_boot(&old,rom,sizeof rom));old.skip_intro_parts=1;
 assert(zt_r158_game_start(&old)==ZT_R158_AT_VBLANK);
 assert(!zt_r325_prepare(&old,&game,argv[2]));game.tick_hook=hook;
 int st=zt_r158_game_start(&game);zt_r158_game_stop(&old);
 for(unsigned i=0;i<120&&st==ZT_R158_AT_VBLANK;i++)st=zt_r158_game_vblank(&game,0,0);
 assert(st==ZT_R158_FAULTED&&game.cpu.fault_info==0x36100001u&&game.cpu.fault_pc==SITE);
 assert(game.r361_stack_min_free>64u*1024u&&game.r361_stack_min_free<=128u*1024u);
 unsigned slot=(unsigned)((game.r362_dispatch_count-1u)&15u);
 assert(game.r362_dispatch_site[slot]==SITE&&game.r362_dispatch_target[slot]==TARGET);
 printf("PASS indirect guard pc=%06X target=%06X depth=%u completed=%u capacity=%zu min_free=%zu sink=%u\n",game.cpu.fault_pc,TARGET,depth_seen,completed,(size_t)(game.r361_stack_high-game.r361_stack_low),game.r361_stack_min_free,sink);
 assert(!zt_r321_game_fault_details(&game,stdout));zt_r158_game_stop(&game);return 0;
}
