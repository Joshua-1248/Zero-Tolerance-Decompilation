/* R364 mixed-input runtime coverage expansion. Controlled level selection at retail roster;
 * ordinary pad input thereafter, no no-clip or state injection during play. */
#define main unused_parity_main
#include "test_r311_off_parity.c"
#undef main
#include <stdlib.h>
static void boot_slot(unsigned selector,unsigned expanded){
 assert(!zt_r164_game_init_boot(&g,rom,sizeof rom));g.skip_intro_parts=1;g.r311_inventory_requested=expanded;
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
 setvbuf(stdout,NULL,_IONBF,0);assert(argc==4);unsigned slot=(unsigned)strtoul(argv[2],NULL,16);assert(slot<48);
 FILE*f=fopen(argv[1],"rb");assert(f&&fread(rom,1,sizeof rom,f)==sizeof rom&&fgetc(f)==EOF);fclose(f);assert(zt_test_is_exact_retail_rom(rom,sizeof rom));
 unsigned expanded=(unsigned)strtoul(argv[3],NULL,10);assert(expanded<=1);boot_slot(slot,expanded);assert(!g.cheats.no_clip);
 const unsigned pad[]={0,1,17,0,4,16,64,0,64,0,8,18,2,32,0,65,9,0,128,0,0,128,0,5,16,0,64,0,10,16,0,1,32,0,8,16,0,2,4,0};
 uint64_t start=g.vblanks;unsigned playing=0,inv_frames=0,moves=0,turns=0;unsigned x=RD16(&g.cpu,0xff0dec),y=RD16(&g.cpu,0xff0dee),a=RD16(&g.cpu,0xff0e04);
 for(unsigned i=0;i<1200;i++){
  step(pad[i/30]);playing+=!!zt_r164_in_gameplay(&g);assert(!g.cheats.no_clip);inv_frames+=!!g.r311_inventory_display;unsigned nx=RD16(&g.cpu,0xff0dec),ny=RD16(&g.cpu,0xff0dee),na=RD16(&g.cpu,0xff0e04);moves+=(nx!=x||ny!=y);turns+=na!=a;x=nx;y=ny;a=na;
  add(g.ram,sizeof g.ram);add(g.vdp.vram,sizeof g.vdp.vram);add(g.cpu.d,sizeof g.cpu.d);add(g.cpu.a,sizeof g.cpu.a);add(&g.cpu.cycles,sizeof g.cpu.cycles);add(&g.cpu.steps,sizeof g.cpu.steps);add(&g.irq_pc,sizeof g.irq_pc);
 }
 assert(g.vblanks-start==1200&&g.r361_stack_high&&g.r361_stack_min_free>128u*1024u);
 printf("PASS slot=%02x expanded=%u vblanks=1200 playing=%u moves=%u turns=%u inventory_frames=%u ticks=%llu digest=%016llx min_free=%zu\n",slot,expanded,playing,moves,turns,inv_frames,(unsigned long long)g.ticks,(unsigned long long)hash,g.r361_stack_min_free);
 zt_r158_game_stop(&g);return 0;
}
