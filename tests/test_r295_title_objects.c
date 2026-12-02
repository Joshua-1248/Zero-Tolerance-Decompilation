#include "native_game_r158.h"
#include "native_world_hd_r281.h"
#include "retail_rom_check.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static ZTR158Game g;static uint8_t rom[4<<20];static ZTR284Walls pack;
static uint32_t frame[320*224],map[320*224],rgb[320*224];
static const ZTR284Wall *assets[6];static size_t writes[6];
static unsigned w=641,h=449;
static void put(void *ctx,unsigned x,unsigned y,uint32_t c){
 (void)ctx;assert(x<w&&y<h);unsigned i=(unsigned)((uint64_t)y*224/h)*320+(unsigned)((uint64_t)x*320/w),k=map[i]>>16,j=map[i]&65535u;
 assert(k>=1&&k<=5&&assets[k]&&rgb[i]==frame[i]);const ZTR284Wall *e=assets[k];assert(j<e->rw*e->rh&&e->ref[4*j+3]);
 const uint8_t *r=e->ref+4*j;unsigned orig=frame[i]&0xffffffu,expected=0;
 for(unsigned t=0;t<3;t++){int q=(int)((orig>>(16-8*t))&255u)+((t==1)?0:255)-r[t];if(q<0)q=0;if(q>255)q=255;expected=(expected<<8)|(unsigned)q;}
 assert(c==expected&&c!=orig);writes[k]++;
}
int main(int argc,char **argv){
 assert(argc==4);FILE*f=fopen(argv[1],"rb");assert(f);size_t n=fread(rom,1,sizeof rom,f);fclose(f);assert(zt_test_is_exact_retail_rom(rom,n));
 assert(!zt_r295_title_load(&pack,argv[2])&&pack.count==0);assert(!zt_r295_title_load(&pack,argv[3])&&pack.count==5);
 for(unsigned i=0;i<pack.count;i++){assert(pack.entries[i].id>=1&&pack.entries[i].id<=5);assets[pack.entries[i].id]=&pack.entries[i];}
 assert(!zt_r164_game_init_boot(&g,rom,n));int st=zt_r158_game_start(&g);unsigned count=0,down=0,up=0;size_t visible[6]={0};
 for(unsigned step=0;step<2600&&st==ZT_R158_AT_VBLANK;step++){
  if(step%12==0&&zt_r165_game_intro_stage(&g)==5){
   assert(!zt_r295_title_objects(&g.vdp,rom,n,map,rgb));assert(!zt_native_menu_vdp_frame(&g.vdp,frame,320,320,224));count++;
   for(unsigned i=0;i<320*224;i++)if(map[i]!=UINT32_MAX){unsigned k=map[i]>>16,j=map[i]&65535u;assert(k>=1&&k<=5&&assets[k]&&rgb[i]==frame[i]);const ZTR284Wall*e=assets[k];assert(j<e->rw*e->rh&&e->ref[4*j+3]);if(k!=1)assert((frame[i]&0xffffffu)==((uint32_t)e->ref[4*j]<<16|(uint32_t)e->ref[4*j+1]<<8|e->ref[4*j+2]));visible[k]++;if(k==3){if(i/320>=168)down++;else up++;}}
   size_t before=0,after=0;for(unsigned i=1;i<=5;i++)before+=writes[i];size_t drawn=zt_r295_title_draw(&pack,&g.vdp,rom,n,frame,0,0,w,h,put,NULL);for(unsigned i=1;i<=5;i++)after+=writes[i];assert(drawn==after-before);
   /* Corrupt a bank byte: object replacement must stop, not select another sprite by color. */
   g.vdp.vram[0x355u*32u]^=1u;assert(zt_r295_title_draw(&pack,&g.vdp,rom,n,frame,0,0,w,h,put,NULL)==0);g.vdp.vram[0x355u*32u]^=1u;
  }
  st=zt_r158_game_vblank(&g,step==2200?2:0,0);
 }
 assert(count&&up&&down);printf("PASS title captures=%u cursor_up=%u cursor_down=%u\n",count,up,down);
 for(unsigned i=1;i<=5;i++){assert(visible[i]&&writes[i]);printf("asset=%u visible=%zu writes=%zu\n",i,visible[i],writes[i]);}zt_r158_game_stop(&g);zt_r284_wall_free(&pack);return 0;
}
