#include "native_game_r158.h"
#include "retail_rom_check.h"
#include "native_present_r158.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
static ZTR158Game g;static uint8_t rom[2097152];
static void step(unsigned b){int st=zt_r158_game_vblank(&g,(uint8_t)b,0);if(st!=ZT_R158_AT_VBLANK||g.cpu.fault)fprintf(stderr,"FAULT state=%d pc=%x info=%x last=%x ticks=%llu\n",st,g.cpu.fault_pc,g.cpu.fault_info,g.cpu.last_pc,(unsigned long long)g.ticks);assert(st==ZT_R158_AT_VBLANK&&!g.cpu.fault);}
static int roster(void){if(g.irq_pc>=0xc63f4&&g.irq_pc<0xc650c)return 1;unsigned sp=g.cpu.a[7]&65535;for(unsigned a=sp;a<65532&&a<sp+160;a+=2){unsigned v=(uint32_t)g.ram[a]<<24|(uint32_t)g.ram[a+1]<<16|(uint32_t)g.ram[a+2]<<8|g.ram[a+3];if(v>=0xc63f4&&v<0xc650c)return 1;}return 0;}
static void boot(unsigned ch){assert(!zt_r164_game_init_boot(&g,rom,sizeof rom));g.skip_intro_parts=1;g.r311_inventory_requested=0;assert(zt_r158_game_start(&g)==ZT_R158_AT_VBLANK);for(int i=0;i<1800&&zt_r165_game_intro_stage(&g)!=5;i++)step(0);assert(zt_r165_game_intro_stage(&g)==5);for(int i=0;i<2600&&!roster();i++){if(zt_r164_in_gameplay(&g))break;step(i%68<8?128:0);}assert(roster());for(int i=0;i<30;i++)step(0);for(unsigned j=0;j<ch;j++){for(int i=0;i<8;i++)step(1);for(int i=0;i<45;i++)step(0);}assert(RD16(&g.cpu,0xff1030)==ch);for(int i=0;i<2600&&!zt_r164_in_gameplay(&g);i++)step(i%68<8?128:0);assert(zt_r164_in_gameplay(&g));for(int i=0;i<90;i++)step(0);}
static uint64_t hash=UINT64_C(14695981039346656037);
static void add(const void*p,size_t n){const unsigned char*b=p;for(size_t i=0;i<n;i++){hash^=b[i];hash*=UINT64_C(1099511628211);}}
int main(int argc,char**argv){assert(argc==2);FILE*f=fopen(argv[1],"rb");assert(f&&fread(rom,1,sizeof rom,f)==sizeof rom&&fgetc(f)==EOF);fclose(f);assert(zt_test_is_exact_retail_rom(rom,sizeof rom));
 for(unsigned ch=0;ch<5;ch++){
  boot(ch);hash=UINT64_C(14695981039346656037);
  for(unsigned i=0;i<300;i++){
   step((i%60<12)?32:(i%60<24)?16:0);assert(!g.r311_inventory_display);
   add(g.ram,sizeof g.ram);add(g.vdp.vram,sizeof g.vdp.vram);add(g.vdp.cram,sizeof g.vdp.cram);add(g.cpu.d,sizeof g.cpu.d);add(g.cpu.a,sizeof g.cpu.a);add(&g.cpu.cycles,sizeof g.cpu.cycles);add(&g.cpu.last_pc,sizeof g.cpu.last_pc);
  }
  printf("character %u 300 VBlanks off hash %016llx\n",ch,(unsigned long long)hash);zt_r158_game_stop(&g);
 }
 return 0;
}
