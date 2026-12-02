#include "../src/multiplayer/zt_mp_boot.h"
#include "../src/native_present_r158.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
int main(int argc,char **argv){assert(argc==2);uint8_t *rom=malloc(2097152);FILE*f=fopen(argv[1],"rb");assert(rom&&f&&fread(rom,1,2097152,f)==2097152);fclose(f);ZTR158Game*g=calloc(1,sizeof *g);assert(g&&zt_mp_boot_match(g,rom,2097152,32,0));uint8_t *seed=malloc(65536);assert(seed);memcpy(seed,g->head_ram,65536);assert(zt_mp_boot_finish_start(g,seed,NULL));for(unsigned i=0;i<600;i++){assert(zt_r158_game_vblank(g,i>=250&&i%60<8?128:0,0)==ZT_R158_AT_VBLANK&&!g->cpu.fault);unsigned sp=g->cpu.a[7]&65535u;unsigned ret=sp<=65532?(unsigned)g->ram[sp]<<24|(unsigned)g->ram[sp+1]<<16|(unsigned)g->ram[sp+2]<<8|g->ram[sp+3]:0; if(i%10==0||g->irq_pc<0xa00)printf("%u pc=%x ret=%x level=%u headage=%llu\n",i,g->irq_pc,ret,g->ram[0x28fc],(unsigned long long)(g->vblanks-g->head_seen_vblank));}zt_r158_game_stop(g);free(g);free(seed);free(rom);}
