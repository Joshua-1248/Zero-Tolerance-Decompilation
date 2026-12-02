#include "native_hud_assets_r275.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static uint32_t f[320*224];static uint16_t owner[320*224];static uint8_t layer[256*88*4];static ZTR275Hud hud;
static unsigned hits;static unsigned shiftx,shifty;static int guard;
static void pixel(void *unused,unsigned x,unsigned y,uint32_t c){(void)unused;assert(x>=7&&y>=9);unsigned sx=(x-7)*320u/1366u,sy=(y-9)*224u/901u;assert(sx>=32&&sx<288&&sy>=40&&sy<128);assert(layer[4*((sy-40)*256+sx-32)+3]);assert(owner[sy*320+sx]==UINT16_MAX);assert(c==0xff00ff);if(guard)assert(sx!=shiftx||sy!=shifty);hits++;}
static void read_exact(const char *p,void *out,size_t n){FILE *a=fopen(p,"rb");assert(a);assert(fread(out,1,n,a)==n);assert(fgetc(a)==EOF);fclose(a);}
static void init(void){for(unsigned i=0;i<320*224;i++){f[i]=0xff123456;owner[i]=UINT16_MAX;}for(unsigned y=0;y<88;y++)for(unsigned x=0;x<256;x++){const uint8_t *p=layer+4*(y*256+x);if(p[3])f[(y+40)*320+x+32]=0xff000000u|((uint32_t)p[0]<<16)|((uint32_t)p[1]<<8)|p[2];}}
static size_t draw(void){hits=0;size_t n=zt_r279_weapon_draw(&hud,layer,f,owner,7,9,1366,901,pixel,NULL);assert(n==hits);return n;}
int main(int argc,char **argv){assert(argc==3||argc==4);assert(!zt_r275_hud_load(&hud,argv[1]));assert(hud.weapon_count==(argc==4?49u:13u));char p[1024];size_t total=0;
 for(unsigned c=0;c<5;c++)for(unsigned i=0;i<120;i++){snprintf(p,sizeof p,"%s/char%u_%03u.rgba",argv[2],c,i);read_exact(p,layer,sizeof layer);init();size_t n=draw();assert(n);total+=n;if(!i){ZTNativeMenuVDP v;snprintf(p,sizeof p,"%s/char%u.vdp",argv[2],c);read_exact(p,&v,sizeof v);uint8_t check[sizeof layer];assert(!zt_r279_weapon_layer(&v,check));assert(!memcmp(check,layer,sizeof layer));assert(!zt_native_menu_vdp_frame(&v,f,320,320,224));assert(draw()==n);}
 }
 if(argc==4){
  const unsigned states[]={2,4,7,10,11,13,14},counts[]={200,50,200,200,200,54,200};size_t more=0;unsigned samples=0,blank=0;
  for(unsigned k=0;k<7;k++)for(unsigned i=0;i<counts[k];i++){
   snprintf(p,sizeof p,"%s/state%02u_%03u.rgba",argv[3],states[k],i);read_exact(p,layer,sizeof layer);init();size_t n=draw();assert((n==0)==(states[k]==2));more+=n;samples++;if(!n)blank++;
   if(!i){ZTNativeMenuVDP v;snprintf(p,sizeof p,"%s/state%02u.vdp",argv[3],states[k]);read_exact(p,&v,sizeof v);uint8_t check[sizeof layer];assert(!zt_r279_weapon_layer(&v,check));assert(!memcmp(check,layer,sizeof layer));assert(!zt_native_menu_vdp_frame(&v,f,320,320,224));assert(draw()==n);}
  }
  printf("PASS R280 %u additional retail frames, %u blank, %zu exact HD writes\n",samples,blank,more);
  snprintf(p,sizeof p,"%s/char4_119.rgba",argv[2]);read_exact(p,layer,sizeof layer);
 }
 init();size_t base=draw();for(unsigned y=0;y<88&&!guard;y++)for(unsigned x=0;x<256;x++)if(layer[4*(y*256+x)+3]){shiftx=x+32;shifty=y+40;guard=1;break;}
 assert(guard);owner[shifty*320+shiftx]=0;assert(draw()<base);owner[shifty*320+shiftx]=UINT16_MAX;f[shifty*320+shiftx]^=1;assert(draw()<base);f[shifty*320+shiftx]^=1;layer[4*((shifty-40)*256+shiftx-32)]^=1;assert(draw()==0);memset(layer,0,sizeof layer);assert(draw()==0);zt_r275_hud_free(&hud);assert(!hud.weapon_count);printf("PASS R279 600 retail captured frames, %zu exact HD writes, original VDP replay, owner/color/unknown/blank fallback\n",total);return 0;}
