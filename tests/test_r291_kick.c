#include "native_game_r158.h"
#include "native_window3d_r176.h"
#include "native_quick_kick_r291.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static ZTR158Game g;
static uint8_t rom[2097152];
static unsigned word(unsigned at){return (unsigned)g.ram[at]*256+g.ram[at+1];}
static void wword(unsigned at,unsigned val){g.ram[at]=val>>8;g.ram[at+1]=val;}
static void step(unsigned b){assert(zt_r158_game_vblank(&g,(uint8_t)b,0)==ZT_R158_AT_VBLANK&&!g.cpu.fault);}
static void modern(unsigned prev,unsigned kick,unsigned buttons){ZTR160Motion m={.enabled=1,.previous=prev,.quick_kick=kick};assert(!zt_r158_game_modern_set(&g,&m));step(buttons);}
static int roster(void){if(g.irq_pc>=0xc63f4&&g.irq_pc<0xc650c)return 1;unsigned sp=g.cpu.a[7]&65535;for(unsigned a=sp;a<65532&&a<sp+160;a+=2){unsigned v=(uint32_t)g.ram[a]<<24|(uint32_t)g.ram[a+1]<<16|(uint32_t)g.ram[a+2]<<8|g.ram[a+3];if(v>=0xc63f4&&v<0xc650c)return 1;}return 0;}
static void boot(void){assert(!zt_r164_game_init_boot(&g,rom,sizeof rom));g.skip_intro_parts=1;assert(zt_r158_game_start(&g)==ZT_R158_AT_VBLANK);for(int i=0;i<1800&&zt_r165_game_intro_stage(&g)!=5;i++)step(0);assert(zt_r165_game_intro_stage(&g)==5);for(int i=0;i<2600&&!roster();i++){if(zt_r164_in_gameplay(&g))break;step(i%68<8?128:0);}assert(roster());for(int i=0;i<30;i++)step(0);for(int i=0;i<2600&&!zt_r164_in_gameplay(&g);i++)step(i%68<8?128:0);assert(zt_r164_in_gameplay(&g));for(int i=0;i<90;i++)step(0);assert(!zt_r165_game_set_options(&g,0,0,1,0,0));}
int main(int argc,char **argv){setvbuf(stdout,NULL,_IONBF,0);assert(argc==2);FILE *f=fopen(argv[1],"rb");assert(f&&fread(rom,1,sizeof rom,f)==sizeof rom);fclose(f);boot();
 uint8_t initial[5];memcpy(initial,g.ram+0x104a,5);printf("initial slots %u %u %u %u %u active=%u\n",initial[0],initial[1],initial[2],initial[3],initial[4],g.ram[0x1050]);
 modern(1,0,0);for(unsigned i=0;i<60;i++)modern(1,0,0);for(unsigned i=0;i<5;i++)assert(g.ram[0x104a+i]==initial[(i+4)%5]);
 for(unsigned i=0;i<10;i++){modern(0,0,0);}
 modern(1,0,0);modern(0,0,0);for(unsigned i=0;i<60;i++)modern(0,0,0);for(unsigned i=0;i<5;i++)assert(g.ram[0x104a+i]==initial[(i+3)%5]);
 for(unsigned j=0;j<2;j++){for(unsigned i=0;i<20;i++)modern(0,0,0x20);for(unsigned i=0;i<20;i++)modern(0,0,0);}assert(!memcmp(initial,g.ram+0x104a,5));puts("PASS previous holds/short press and next reverses both");
 /* Arm a handgun and keep it selected for the entire kick. */
 unsigned slot=g.ram[0x104a];assert(slot<5);wword(0x1036+4*slot,8);wword(0x1038+4*slot,90u*256u);g.ram[0x1051]=8;
 for(unsigned i=0;i<120;i++)modern(0,0,0);
 assert(g.ram[0x1050]==8&&!word(0x1058)&&!word(0x105a));uint8_t inventory[25];memcpy(inventory,g.ram+0x1036,25);
 unsigned kicks=0,last=0,visible=0,phase_mask=0;
 for(unsigned i=0;i<240;i++){modern(0,1,0);unsigned k=g.modern_kick_phase;if(k&&!last)kicks++;last=k;
 if(k>=2){phase_mask|=1u<<k;unsigned vx,vy;assert(!zt_r209_find_view(&g.vdp,NULL,&vx,&vy));assert(vx+256<=320&&vy+80<=224);unsigned px=0;for(unsigned y=0;y<88;y++)for(unsigned x=0;x<256;x++)if((y<80&&zt_r292_boot_at(rom,sizeof rom,g.vdp.cram,k,x+vx,y+vy))){assert(y<80);px++;}assert(px);visible++;}
 assert(g.ram[0x1050]==8&&!word(0x1058)&&!word(0x105a));assert(!memcmp(inventory,g.ram+0x1036,25));}
 assert(kicks==1&&!g.modern_kick_phase&&visible>0&&phase_mask==28);printf("PASS boot animation visible in %u native viewport samples\n",visible);puts("PASS kick never changes equipped handgun, transition, native attack counter or inventory; held button one kick");
 for(unsigned i=0;i<10;i++)modern(0,0,0);
 unsigned fire=0;kicks=0;last=0;
 for(unsigned i=0;i<180;i++){modern(0,1,i<30?0x10:0);unsigned k=g.modern_kick_phase;if(k&&!last)kicks++;last=k;assert(g.ram[0x1050]==8&&!word(0x1058));if(word(0x105a))fire=1;}
 assert(kicks==1&&fire&&word(0x1038+slot*4)<90u*256u);printf("PASS simultaneous kick and gun fire: ammunition=%u\n",word(0x1038+slot*4));
 zt_r158_game_stop(&g);return 0;}
