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
static int roster(void){if(g.irq_pc>=0xc63f4&&g.irq_pc<0xc650c)return 1;unsigned sp=g.cpu.a[7]&65535;for(unsigned a=sp;a<65532&&a<sp+160;a+=2){unsigned v=(uint32_t)g.ram[a]<<24|(uint32_t)g.ram[a+1]<<16|(uint32_t)g.ram[a+2]<<8|g.ram[a+3];if(v>=0xc63f4&&v<0xc650c)return 1;}return 0;}
static void boot(void){assert(!zt_r164_game_init_boot(&g,rom,sizeof rom));g.skip_intro_parts=1;assert(zt_r158_game_start(&g)==ZT_R158_AT_VBLANK);for(int i=0;i<1800&&zt_r165_game_intro_stage(&g)!=5;i++)step(0);assert(zt_r165_game_intro_stage(&g)==5);for(int i=0;i<2600&&!roster();i++){if(zt_r164_in_gameplay(&g))break;step(i%68<8?128:0);}assert(roster());for(int i=0;i<30;i++)step(0);for(int i=0;i<2600&&!zt_r164_in_gameplay(&g);i++)step(i%68<8?128:0);assert(zt_r164_in_gameplay(&g));for(int i=0;i<90;i++)step(0);assert(!zt_r165_game_set_options(&g,0,0,1,0,0));}
int main(int argc,char **argv){setvbuf(stdout,NULL,_IONBF,0);assert(argc==2);FILE *f=fopen(argv[1],"rb");assert(f&&fread(rom,1,sizeof rom,f)==sizeof rom);fclose(f);boot();
 unsigned slot=g.ram[0x104a];assert(slot<5);wword(0x1036+slot*4,0);wword(0x1038+slot*4,0);g.ram[0x1051]=0;
 for(unsigned i=0;i<120;i++){step(0);}assert(g.ram[0x1050]==0);
 unsigned mask=0,frames=0,pixels=0,compared=0;
 static uint8_t foreground[256*80];
 static unsigned char rgba[256*88*4],owner[256*88];
 for(unsigned i=0;i<240;i++){step(i<50?0x12:0);if(word(0x105c)!=1||memcmp(g.vdp.vram+0xa000,rom+0x16c038,672))continue;
  ZTR282WeaponRecord records0[80];unsigned n0=zt_r282_weapon_records(&g.vdp,records0);if(n0!=1)continue;
  unsigned phase=0;for(unsigned j=2;j<=4;j++){const uint8_t *d=rom+0x121b2+(j-2)*8;unsigned sz=zt_r292_be16(d+2),attr=zt_r292_be16(d+4);if(records0[0].x==(int)zt_r292_be16(d+6)-128&&records0[0].y==(int)zt_r292_be16(d)-128&&records0[0].tile==(attr&0x7ff)-0x500&&records0[0].tw==((sz>>10)&3)+1&&records0[0].th==((sz>>8)&3)+1){phase=j;break;}}
  if(!phase)continue;
  assert(!zt_r282_weapon_layer(&g.vdp,rgba,owner));unsigned vx,vy;assert(!zt_r209_find_view(&g.vdp,NULL,&vx,&vy));assert(vx==32&&vy==40);assert(!zt_r297_sprite_occlusion(&g.vdp,vx,vy,foreground));for(unsigned p=0;p<256*80;p++){assert(!!foreground[p]==!!rgba[p*4+3]);compared++;}
  unsigned count=0;for(unsigned y=0;y<80;y++)for(unsigned x=0;x<256;x++){unsigned q=(y*256+x)*4;uint32_t actual=rgba[q+3]?0xff000000u|((uint32_t)rgba[q]<<16)|((uint32_t)rgba[q+1]<<8)|rgba[q+2]:0;uint32_t expected=zt_r292_boot_at(rom,sizeof rom,g.vdp.cram,phase,vx+x,vy+y);if(actual!=expected){fprintf(stderr,"mismatch i=%u phase=%u counter=%u xy=%u,%u actual=%08x expected=%08x\n",i,phase,word(0x105a),vx+x,vy+y,actual,expected);ZTR282WeaponRecord records[80];unsigned n=zt_r282_weapon_records(&g.vdp,records);for(unsigned k=0;k<n;k++)fprintf(stderr,"record %u: x=%d y=%d tile=%u tw=%u th=%u attr=%x\n",k,records[k].x,records[k].y,records[k].tile,records[k].tw,records[k].th,records[k].attr);abort();}if(expected)count++;}
  assert(count);mask|=1u<<phase;frames++;pixels+=count;
 }assert(mask==28);printf("PASS native Down+Attack kick selector 1: %u captures, %u matching opaque sprite pixels, all three frames\n",frames,pixels);printf("PASS retail sprite mask: %u samples match original visible sprite layer\n",compared);zt_r158_game_stop(&g);return 0;}
