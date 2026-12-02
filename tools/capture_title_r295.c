#include "native_game_r158.h"
#include "retail_rom_check.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
static ZTR158Game g;static unsigned char rom[4<<20];
int main(int argc,char**argv){assert(argc==3);FILE*f=fopen(argv[1],"rb");assert(f);size_t n=fread(rom,1,sizeof rom,f);fclose(f);assert(zt_test_is_exact_retail_rom(rom,n));assert(!zt_r164_game_init_boot(&g,rom,n));int st=zt_r158_game_start(&g);unsigned count=0;for(unsigned i=0;i<2600&&st==ZT_R158_AT_VBLANK;i++){int stage=zt_r165_game_intro_stage(&g);if(i%12==0&&stage==5){char path[512];snprintf(path,sizeof path,"%s/%04u.bin",argv[2],i);f=fopen(path,"wb");assert(f);fwrite(g.vdp.vram,1,65536,f);fwrite(g.vdp.cram,1,128,f);fwrite(g.vdp.vsram,1,80,f);fwrite(g.vdp.reg,1,32,f);fclose(f);count++;}st=zt_r158_game_vblank(&g,i==2200?2:0,0);}printf("%u captures\n",count);zt_r158_game_stop(&g);}
