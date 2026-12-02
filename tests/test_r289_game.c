#include "native_game_r158.h"
#include "native_hud_assets_r275.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static ZTR158Game g;
static uint8_t rom[2097152],layer[256*88*4],owners[256*88];
static uint32_t frame[320*224];static uint16_t own[320*224];
static ZTR275Hud hud;
static unsigned char seen[1280*896];static unsigned count;
static void draw(void *ctx,unsigned x,unsigned y,uint32_t color){(void)ctx;(void)color;assert(x<1280&&y<896);assert(!seen[y*1280+x]);seen[y*1280+x]=1;count++;}
static unsigned word(unsigned at){return (unsigned)g.ram[at]*256+g.ram[at+1];}
static void wword(unsigned at,unsigned val){g.ram[at]=val>>8;g.ram[at+1]=val;}
static void step(unsigned b){assert(zt_r158_game_vblank(&g,(uint8_t)b,0)==ZT_R158_AT_VBLANK&&!g.cpu.fault);}
static void modern(unsigned prev,unsigned kick,unsigned buttons){ZTR160Motion m={.enabled=1,.previous=prev,.quick_kick=kick};assert(!zt_r158_game_modern_set(&g,&m));step(buttons);}
static int roster(void){if(g.irq_pc>=0xc63f4&&g.irq_pc<0xc650c)return 1;unsigned sp=g.cpu.a[7]&65535;for(unsigned a=sp;a<65532&&a<sp+160;a+=2){unsigned v=(uint32_t)g.ram[a]<<24|(uint32_t)g.ram[a+1]<<16|(uint32_t)g.ram[a+2]<<8|g.ram[a+3];if(v>=0xc63f4&&v<0xc650c)return 1;}return 0;}
static void boot(void){assert(!zt_r164_game_init_boot(&g,rom,sizeof rom));g.skip_intro_parts=1;assert(zt_r158_game_start(&g)==ZT_R158_AT_VBLANK);for(int i=0;i<1800&&zt_r165_game_intro_stage(&g)!=5;i++)step(0);assert(zt_r165_game_intro_stage(&g)==5);for(int i=0;i<2600&&!roster();i++){if(zt_r164_in_gameplay(&g))break;step(i%68<8?128:0);}assert(roster());for(int i=0;i<30;i++)step(0);for(int i=0;i<2600&&!zt_r164_in_gameplay(&g);i++)step(i%68<8?128:0);assert(zt_r164_in_gameplay(&g));for(int i=0;i<90;i++)step(0);assert(!zt_r165_game_set_options(&g,0,0,1,0,0));}
static void verify_fist(const char *pack){
 assert(!zt_r288_hud_load(&hud,pack,0,1));assert(hud.full_weapon_count==1);assert(hud.full_weapons[0].image.art_w==1086&&hud.full_weapons[0].image.art_h==1448);
 assert(!zt_r282_weapon_layer(&g.vdp,layer,owners));assert(!zt_native_menu_vdp_frame(&g.vdp,frame,320,320,224));for(unsigned i=0;i<320*224;i++)own[i]=UINT16_MAX;
 /* Install an intentionally conflicting legacy cropped frame matching the same exact hardware layer. */
 unsigned l=256,t=88,r=0,b=0;for(unsigned y=0;y<88;y++)for(unsigned x=0;x<256;x++)if(layer[(y*256+x)*4+3]){if(x<l)l=x;if(y<t)t=y;if(x+1>r)r=x+1;if(y+1>b)b=y+1;}
 assert(l<r&&t<b);ZTR275Image *a=&hud.weapons[0];a->w=a->art_w=r-l;a->h=a->art_h=b-t;size_t len=(size_t)a->w*a->h*4;a->art=malloc(len);a->ref=malloc(len);assert(a->art&&a->ref);for(unsigned y=0;y<a->h;y++)memcpy(a->ref+y*a->w*4,layer+((t+y)*256+l)*4,a->w*4);for(size_t i=0;i<len;i+=4){a->art[i]=255;a->art[i+1]=0;a->art[i+2]=255;a->art[i+3]=255;}hud.weapon_count=1;
 memset(seen,0,sizeof seen);count=0;size_t old=zt_r279_weapon_draw(&hud,layer,frame,own,0,0,1280,896,draw,NULL);assert(old&&count==old);
 memset(seen,0,sizeof seen);count=0;size_t full=zt_r282_weapon_draw(&hud,rom,sizeof rom,&g.vdp,layer,owners,frame,own,0,0,1280,896,draw,NULL);assert(full&&count==full);
 memset(seen,0,sizeof seen);count=0;size_t combined=zt_r289_weapon_draw(&hud,rom,sizeof rom,&g.vdp,layer,owners,frame,own,0,0,1280,896,draw,NULL);assert(combined==full&&count==full);
 unsigned n=hud.full_weapon_count;hud.full_weapon_count=0;memset(seen,0,sizeof seen);count=0;assert(zt_r289_weapon_draw(&hud,rom,sizeof rom,&g.vdp,layer,owners,frame,own,0,0,1280,896,draw,NULL)==old);hud.full_weapon_count=n;zt_r275_hud_free(&hud);
 printf("PASS exact submitted 1086x1448 fist: %zu full pixels, %zu conflicting legacy pixels excluded, legacy fallback exact\n",full,old);
}
int main(int argc,char **argv){assert(argc==3);FILE *f=fopen(argv[1],"rb");assert(f&&fread(rom,1,sizeof rom,f)==sizeof rom);fclose(f);boot();
 uint8_t initial[5];memcpy(initial,g.ram+0x104a,5);printf("initial slots %u %u %u %u %u active=%u\n",initial[0],initial[1],initial[2],initial[3],initial[4],g.ram[0x1050]);
 modern(1,0,0);for(unsigned i=0;i<60;i++)modern(1,0,0);for(unsigned i=0;i<5;i++)assert(g.ram[0x104a+i]==initial[(i+4)%5]);
 for(unsigned i=0;i<10;i++){modern(0,0,0);}
 modern(1,0,0);modern(0,0,0);for(unsigned i=0;i<60;i++)modern(0,0,0);for(unsigned i=0;i<5;i++)assert(g.ram[0x104a+i]==initial[(i+3)%5]);
 for(unsigned j=0;j<2;j++){for(unsigned i=0;i<20;i++)modern(0,0,0x20);for(unsigned i=0;i<20;i++)modern(0,0,0);}assert(!memcmp(initial,g.ram+0x104a,5));puts("PASS previous holds/short press and next reverses both");
 /* Diagnostic arm selected original slot as handgun; native weapon upload/transition. */
 unsigned slot=g.ram[0x104a];assert(slot<5);wword(0x1036+4*slot,8);wword(0x1038+4*slot,90);g.ram[0x1051]=8;for(unsigned i=0;i<120;i++)modern(0,0,0);assert(g.ram[0x1050]==8&&!word(0x1058)&&!word(0x105a));uint8_t inventory[25];memcpy(inventory,g.ram+0x1036,25);unsigned kicks=0,last=0;
 modern(0,1,0);for(unsigned i=0;i<240;i++){modern(0,1,0);unsigned k=g.modern_kick_phase;if(k&&!last)kicks++;last=k;assert(g.ram[0x1050]==8&&!word(0x1058)&&!word(0x105a));}
 assert(kicks==1&&!g.modern_kick_phase);assert(!memcmp(inventory,g.ram+0x1036,25));puts("PASS independent melee, one action per press, equipped weapon and ammo unchanged");
 /* Native unarmed mirrored sprite pair and exact user replacement. */
 wword(0x1036+4*slot,0);g.ram[0x1051]=0;for(unsigned i=0;i<120;i++)modern(0,0,0);assert(g.ram[0x1050]==0&&!word(0x1058));verify_fist(argv[2]);zt_r158_game_stop(&g);return 0;}
