/* Same retail ROM and input schedule for both old and new CPU objects. */
#define main r356_unused_parity_main
#include "test_r311_off_parity.c"
#undef main
static void frame(unsigned b){
 step(b);
 add(g.ram,sizeof g.ram);add(g.vdp.vram,sizeof g.vdp.vram);add(g.vdp.cram,sizeof g.vdp.cram);add(g.vdp.reg,sizeof g.vdp.reg);
 add(g.cpu.d,sizeof g.cpu.d);add(g.cpu.a,sizeof g.cpu.a);add(&g.cpu.cycles,sizeof g.cpu.cycles);add(&g.cpu.steps,sizeof g.cpu.steps);add(&g.irq_pc,sizeof g.irq_pc);add(&g.ticks,sizeof g.ticks);
}
int main(int argc,char **argv){
 assert(argc==2);FILE*f=fopen(argv[1],"rb");assert(f&&fread(rom,1,sizeof rom,f)==sizeof rom&&fgetc(f)==EOF);fclose(f);assert(zt_test_is_exact_retail_rom(rom,sizeof rom));
 assert(!zt_r164_game_init_boot(&g,rom,sizeof rom));g.skip_intro_parts=1;
 assert(zt_r158_game_start(&g)==ZT_R158_AT_VBLANK);
 for(unsigned i=0;i<1800&&zt_r165_game_intro_stage(&g)!=5;i++)frame(0);
 assert(zt_r165_game_intro_stage(&g)==5);
 for(unsigned i=0;i<2400;i++)frame(0);
 printf("PASS frontend idle 2400 VBlanks digest=%016llx\n",(unsigned long long)hash);
 for(unsigned i=0;i<2600&&!roster();i++)frame(i%68<8?128:0);
 assert(roster());
 for(unsigned i=0;i<1800;i++)frame(0);
 assert(roster());
 printf("PASS roster idle 1800 VBlanks digest=%016llx\n",(unsigned long long)hash);
 for(unsigned i=0;i<2600&&!zt_r164_in_gameplay(&g);i++)frame(i%68<8?128:0);
 assert(zt_r164_in_gameplay(&g));
 for(unsigned i=0;i<600;i++)frame(i%60<12?32:i%60<24?16:0);
 printf("PASS gameplay 600 VBlanks digest=%016llx\n",(unsigned long long)hash);
 zt_r158_game_stop(&g);return 0;
}
