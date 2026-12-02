#include "native_game_r158.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
static ZTR158Game g; static unsigned char rom[2097152];
static int step(int b){int st=zt_r158_game_vblank(&g,b,0);assert(st==ZT_R158_AT_VBLANK&&!g.cpu.fault);return st;}
static int roster(void){if(g.irq_pc>=0xc63f4&&g.irq_pc<0xc650c)return 1; unsigned sp=g.cpu.a[7]&65535; for(unsigned a=sp;a<65532&&a<sp+160;a+=2){unsigned v=((uint32_t)g.ram[a]<<24)|((uint32_t)g.ram[a+1]<<16)|((uint32_t)g.ram[a+2]<<8)|g.ram[a+3];if(v>=0xc63f4&&v<0xc650c)return 1;}return 0;}
static void dump(const char *dir,int c,int n){char p[512];static unsigned char rgba[256*88*4];assert(!zt_r279_weapon_layer(&g.vdp,rgba));snprintf(p,sizeof p,"%s/state%02d_%03d.rgba",dir,c,n);FILE*f=fopen(p,"wb");assert(f);assert(fwrite(rgba,1,sizeof rgba,f)==sizeof rgba);fclose(f);if(n==0){snprintf(p,sizeof p,"%s/state%02d.vdp",dir,c);f=fopen(p,"wb");assert(f);assert(fwrite(&g.vdp,1,sizeof g.vdp,f)==sizeof g.vdp);fclose(f);}}
int main(int argc,char **argv){
 assert(argc==3);FILE*f=fopen(argv[1],"rb");assert(f&&fread(rom,1,sizeof rom,f)==sizeof rom);fclose(f);
 const unsigned states[]={2,4,7,10,11,13,14};
 for(unsigned k=0;k<sizeof states/sizeof states[0];k++){
  unsigned c=states[k];assert(rom[0x11c1c+c]==c);
  assert(!zt_r164_game_init_boot(&g,rom,sizeof rom));g.skip_intro_parts=1;assert(zt_r158_game_start(&g)==ZT_R158_AT_VBLANK);
  for(int i=0;i<1800&&zt_r165_game_intro_stage(&g)!=5;i++)step(0);assert(zt_r165_game_intro_stage(&g)==5);
  for(int i=0;i<2600&&!roster();i++){if(zt_r164_in_gameplay(&g))break;step(i%68<8?128:0);}assert(roster());for(int i=0;i<30;i++)step(0);
  for(int i=0;i<2600&&!zt_r164_in_gameplay(&g);i++)step(i%68<8?128:0);assert(zt_r164_in_gameplay(&g));for(int i=0;i<90;i++)step(0);
  assert(!zt_r165_game_set_options(&g,1,1,1,1,1));
  /* Diagnostic inventory provisioning while parked. Original renderer and weapon selection execute normally. */
  unsigned slot=g.ram[0x104a];assert(slot<5);g.ram[0x1036+slot*4]=0;g.ram[0x1037+slot*4]=c;g.ram[0x1038+slot*4]=0;g.ram[0x1039+slot*4]=90;g.ram[0x1051]=rom[0x11c1c+c];
  for(int i=0;i<90;i++)step(0);assert(g.ram[0x1050]==c);
  int n=0;for(;n<200&&g.ram[0x1050]==c;n++){dump(argv[2],c,n);step((n>=10&&n<110)||n==140||n==175?16:0);}
  fprintf(stderr,"state %02u: %d parked frames, final active=%u\n",c,n,g.ram[0x1050]);zt_r158_game_stop(&g);
 }return 0;
}
