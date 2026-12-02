#include "native_game_r158.h"
#include "native_dedither_r298.h"
#include "retail_rom_check.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
static ZTR158Game g; static unsigned char rom[2097152];
static int step(int b){int st=zt_r158_game_vblank(&g,b,0);assert(st==ZT_R158_AT_VBLANK&&!g.cpu.fault);return st;}
static int roster(void){if(g.irq_pc>=0xc63f4&&g.irq_pc<0xc650c)return 1; unsigned sp=g.cpu.a[7]&65535; for(unsigned a=sp;a<65532&&a<sp+160;a+=2){unsigned v=((uint32_t)g.ram[a]<<24)|((uint32_t)g.ram[a+1]<<16)|((uint32_t)g.ram[a+2]<<8)|g.ram[a+3];if(v>=0xc63f4&&v<0xc650c)return 1;}return 0;}
static uint32_t frame[320*224],oldmap[320*224],map[320*224];
static uint16_t layers[320*224];
static void audit(unsigned c){
    assert(!zt_native_menu_vdp_frame(&g.vdp,frame,320,320,224));
    assert(!zt_r298_dither_layers(&g.vdp,layers));
    size_t before=zt_r298_dither_map(frame,layers,320,224,oldmap);
    size_t guarded=zt_r301_card_ink_guard(frame,layers);assert(guarded);
    size_t after=zt_r298_dither_map(frame,layers,320,224,map);assert(after>0&&after<=before);
    unsigned ink=0,lost=0;
    for(unsigned y=196;y<218;y++)for(unsigned x=194;x<250;x++){
        size_t p=(size_t)y*320u+x;
        if((frame[p]&0xffffffu)==0x6d2400u){ink++;lost+=oldmap[p]!=0;assert(!map[p]);}
    }
    assert(ink&&guarded>=ink);
    printf("PASS retail card %u ink=%u old_lost=%u guard=%zu retained=%zu/%zu\n",c,ink,lost,guarded,after,before);
}
int main(int argc,char **argv){assert(argc==2);FILE*f=fopen(argv[1],"rb");assert(f&&fread(rom,1,sizeof rom,f)==sizeof rom);fclose(f);assert(zt_test_is_exact_retail_rom(rom,sizeof rom));for(int c=0;c<5;c++){assert(!zt_r164_game_init_boot(&g,rom,sizeof rom));g.skip_intro_parts=1;assert(zt_r158_game_start(&g)==ZT_R158_AT_VBLANK);for(int i=0;i<1800&&zt_r165_game_intro_stage(&g)!=5;i++)step(0);assert(zt_r165_game_intro_stage(&g)==5);for(int i=0;i<2600&&!roster();i++) {if(zt_r164_in_gameplay(&g))break;step(i%68<8?128:0);}fprintf(stderr,"roster %d pc %x character %u\n",roster(),g.irq_pc,RD16(&g.cpu,0xff1030));assert(roster());for(int i=0;i<30;i++)step(0);for(int j=0;j<c;j++){for(int i=0;i<8;i++)step(1);for(int i=0;i<45;i++)step(0);}fprintf(stderr,"selected %u\n",RD16(&g.cpu,0xff1030));assert(RD16(&g.cpu,0xff1030)==(unsigned)c);for(int i=0;i<2600&&!zt_r164_in_gameplay(&g);i++)step(i%68<8?128:0);assert(zt_r164_in_gameplay(&g));for(int i=0;i<90;i++)step(0);assert(RD16(&g.cpu,0xff1030)==(unsigned)c);audit((unsigned)c);zt_r158_game_stop(&g);}return 0;}
