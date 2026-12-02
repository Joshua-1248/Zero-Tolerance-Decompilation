/* R363 full original intro and all five roster selections, no forced state. */
#define main unused_parity_main
#include "test_r311_off_parity.c"
#undef main
#include <stdlib.h>
int main(int argc,char**argv){
 assert(argc==3);unsigned ch=(unsigned)strtoul(argv[2],NULL,10);assert(ch<5);
 FILE*f=fopen(argv[1],"rb");assert(f&&fread(rom,1,sizeof rom,f)==sizeof rom&&fgetc(f)==EOF);fclose(f);assert(zt_test_is_exact_retail_rom(rom,sizeof rom));
 assert(!zt_r164_game_init_boot(&g,rom,sizeof rom));g.skip_intro_parts=0;
 assert(zt_r158_game_start(&g)==ZT_R158_AT_VBLANK);
 unsigned intro=0;
 for(unsigned i=0;i<1800&&zt_r165_game_intro_stage(&g)!=5;i++){int st=zt_r165_game_intro_stage(&g);if(st>=1&&st<=4)intro|=1u<<st;step(0);}
 assert(intro&&zt_r165_game_intro_stage(&g)==5&&!g.r231_skipped_calls);
 for(unsigned i=0;i<2600&&!roster();i++)step(i%68<8?128:0);
 assert(roster());for(unsigned i=0;i<30;i++)step(0);
 for(unsigned j=0;j<ch;j++){for(unsigned i=0;i<8;i++)step(1);for(unsigned i=0;i<45;i++)step(0);}
 assert(RD16(&g.cpu,0xff1030)==ch);
 for(unsigned i=0;i<2600&&!zt_r164_in_gameplay(&g);i++)step(i%68<8?128:0);
 assert(zt_r164_in_gameplay(&g)&&!g.cheats.no_clip);
 for(unsigned i=0;i<600;i++){
  step(i%90<20?1:i%90<40?4:i%90<60?16:0);
  add(g.ram,sizeof g.ram);add(g.cpu.d,sizeof g.cpu.d);add(g.cpu.a,sizeof g.cpu.a);add(&g.cpu.cycles,sizeof g.cpu.cycles);add(&g.cpu.steps,sizeof g.cpu.steps);add(&g.irq_pc,sizeof g.irq_pc);
 }
 assert(g.r361_stack_high&&g.r361_stack_min_free>128u*1024u);
 printf("PASS character=%u intro_mask=%x vblanks=600 ticks=%llu digest=%016llx min_free=%zu\n",ch,intro,(unsigned long long)g.ticks,(unsigned long long)hash,g.r361_stack_min_free);
 zt_r158_game_stop(&g);return 0;
}
