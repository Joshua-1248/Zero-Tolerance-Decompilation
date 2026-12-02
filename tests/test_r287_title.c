#include "native_game_r158.h"
#include "native_world_hd_r281.h"
#include "retail_rom_check.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static ZTR158Game g;static unsigned char rom[4<<20];
static uint32_t frame[320*224],map[320*224],rgb[320*224];
static uint8_t ref[1024*96*4],color[4]={255,0,255,255};static ZTR284Walls pack;
static size_t actual;static unsigned w=641,h=449;
static void pixel(void *ctx,unsigned x,unsigned y,uint32_t c){(void)ctx;assert(x<w&&y<h&&c==0xff00ff);unsigned i=(unsigned)((uint64_t)y*224/h)*320+(unsigned)((uint64_t)x*320/w);assert(map[i]!=UINT32_MAX&&rgb[i]==frame[i]);actual++;}
int main(int argc,char**argv){assert(argc==3);FILE*f=fopen(argv[1],"rb");assert(f);size_t n=fread(rom,1,sizeof rom,f);fclose(f);assert(zt_test_is_exact_retail_rom(rom,n));assert(!zt_r287_title_load(&pack,argv[2])&&pack.count==0);assert(!zt_r164_game_init_boot(&g,rom,n));int st=zt_r158_game_start(&g);unsigned count=0,active=0;unsigned long long visible=0,writes=0;
for(unsigned step=0;step<2600&&st==ZT_R158_AT_VBLANK;step++){
 if(step%12==0&&zt_r165_game_intro_stage(&g)==5&&!zt_r287_title_visible(&g.vdp,rom,n,map,rgb)){
  assert(!zt_native_menu_vdp_frame(&g.vdp,frame,320,320,224));unsigned seen=0;
  for(unsigned y=0;y<96;y++)for(unsigned x=0;x<1024;x++){
   unsigned o=0x119b8eu+2*((y/8)*128+x/8),t=rom[o]*256u+rom[o+1],tx=t&2048?7-(x&7):x&7,ty=t&4096?7-(y&7):y&7;
   unsigned b=rom[0x11b38eu+(t&2047)*32+ty*4+tx/2],ci=tx&1?b&15:b>>4,p=((t>>9)&48)|ci,c=g.vdp.cram[p*2]*256u+g.vdp.cram[p*2+1];size_t j=4u*(y*1024+x);
   ref[j]=((c>>1)&7)*255/7;ref[j+1]=((c>>5)&7)*255/7;ref[j+2]=((c>>9)&7)*255/7;ref[j+3]=ci?255:0;
  }
  for(unsigned i=0;i<320*224;i++)if(map[i]!=UINT32_MAX){assert(map[i]<1024*96&&rgb[i]==frame[i]);uint8_t *r=ref+4*map[i];assert(r[3]&&((uint32_t)r[0]<<16|(uint32_t)r[1]<<8|r[2])==(rgb[i]&0xffffff));seen++;}
  pack.count=1;pack.entries[0]=(ZTR284Wall){0x119b8e,1,1,1024,96,ref,color};actual=0;size_t d=zt_r287_title_draw(&pack,&g.vdp,rom,n,frame,0,0,w,h,pixel,NULL);assert(d==actual);pack.count=0;visible+=seen;writes+=d;active+=d!=0;count++;
 }
 st=zt_r158_game_vblank(&g,0,0);
}
assert(count&&active&&writes);printf("PASS title captures=%u active=%u native_visible=%llu replacement_writes=%llu\n",count,active,visible,writes);zt_r158_game_stop(&g);return 0;}
