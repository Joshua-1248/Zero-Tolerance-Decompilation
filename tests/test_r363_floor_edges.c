/* R362 runtime coverage expansion. Controlled level selection at retail roster;
 * ordinary pad input thereafter, no no-clip or state injection during play. */
#define main unused_parity_main
#include "test_r311_off_parity.c"
#undef main
#include <stdlib.h>
static void boot_slot(unsigned selector){
 assert(!zt_r164_game_init_boot(&g,rom,sizeof rom));g.skip_intro_parts=1;
 assert(zt_r158_game_start(&g)==ZT_R158_AT_VBLANK);
 for(unsigned i=0;i<1800&&zt_r165_game_intro_stage(&g)!=5;i++)step(0);
 assert(zt_r165_game_intro_stage(&g)==5);
 unsigned selected=0;
 for(unsigned i=0;i<2600&&!zt_r164_in_gameplay(&g);i++){
  unsigned sp=g.cpu.a[7]&65535u;
  for(unsigned j=sp;j<65532u&&j<sp+160u;j+=2)if(RD32(&g.cpu,0xff0000u+j)==0xe10){g.ram[0x28fc]=(uint8_t)selector;selected=1;break;}
  step(i%68<8?128:0);
 }
 assert(selected&&zt_r164_in_gameplay(&g)&&g.ram[0x28fc]==selector);
}
int main(int argc,char**argv){
 setvbuf(stdout,NULL,_IONBF,0);assert(argc==3);unsigned slot=(unsigned)strtoul(argv[2],NULL,16);assert(slot<48);
 FILE*f=fopen(argv[1],"rb");assert(f&&fread(rom,1,sizeof rom,f)==sizeof rom&&fgetc(f)==EOF);fclose(f);assert(zt_test_is_exact_retail_rom(rom,sizeof rom));
 boot_slot(slot);assert(!g.cheats.no_clip);
 const unsigned pad[]={0,1,4,17,8,16,2,32,1,0,128,0,128,0};
 uint64_t start=g.vblanks;unsigned playing=0;
 for(unsigned i=0;i<420;i++){
  step(pad[i/30]);playing+=!!zt_r164_in_gameplay(&g);
  add(g.ram,sizeof g.ram);add(g.cpu.d,sizeof g.cpu.d);add(g.cpu.a,sizeof g.cpu.a);add(&g.cpu.cycles,sizeof g.cpu.cycles);add(&g.cpu.steps,sizeof g.cpu.steps);add(&g.irq_pc,sizeof g.irq_pc);
 }
 assert(g.vblanks-start==420&&g.r361_stack_high&&g.r361_stack_min_free>128u*1024u);
 printf("PASS slot=%02x vblanks=420 playing=%u ticks=%llu digest=%016llx min_free=%zu\n",slot,playing,(unsigned long long)g.ticks,(unsigned long long)hash,g.r361_stack_min_free);
 zt_r158_game_stop(&g);return 0;
}
