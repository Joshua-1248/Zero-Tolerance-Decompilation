#include "../src/multiplayer/zt_mp_mode.c"
#include "native_window3d_r176.h"
#include <assert.h>
static ZTR275Hud whole;
static uint32_t canvas[641*449],neutral[320*224],neutral_map[320*224];
static unsigned writes;
static void pixel(void *ctx,unsigned x,unsigned y,uint32_t rgb){(void)ctx;assert(x>=3&&y>=5&&x<644&&y<454);canvas[(y-5)*641+x-3]=rgb&0xffffff;writes++;}
static void rgba(uint8_t*p,uint32_t c){p[0]=c>>16;p[1]=c>>8;p[2]=c;p[3]=255;}
static void frame(ZtMpMode*m){const uint32_t*p;unsigned w,h;assert(zt_mp_mode_frame(m,&p,&w,&h)&&p&&w==640&&h==224);}
int main(int argc,char **argv){assert(argc==2);uint8_t*rom=malloc(2097152);FILE*f=fopen(argv[1],"rb");assert(rom&&f&&fread(rom,1,2097152,f)==2097152);fclose(f);
for(unsigned dm=0;dm<2;dm++){
 ZtMpSetup s;zt_mp_defaults(&s);s.enabled=1;s.humans=2;s.bots=0;s.deathmatch=dm;s.level=16;s.character[0]=0;s.character[1]=4;s.score_limit=s.time_limit=0;
 ZtMpMode*m=zt_mp_mode_start(rom,2097152,&s,0,0,100,1);assert(m);ZtMpCombatMember*b=m->session.actors[1];
 ZTR160Enhancements e={0};e.hd_texture_mask_set=1;e.hd_texture_mask=ZT_HD_HUD;e.remove_checkerboarding=1;zt_mp_mode_options(m,&e,100,1);
 assert(zt_mp_native_hit(b->ram,b->bank,16,0,512,0,0,rom,2097152,zt_mp_combat_native_hit,NULL)==1);unsigned flash=word(b->ram,0x1072);assert(flash);
 put(b->ram,0x1072,0);frame(m);const ZtMpRenderView*v=zt_mp_mode_view(m,1);assert(v&&!v->hud_flash_valid);memcpy(neutral,v->raw,sizeof neutral);memcpy(neutral_map,v->dither_map,sizeof neutral_map);
 unsigned vx,vy;assert(!zt_r209_find_view(&v->vdp,v->owner,&vx,&vy));
 for(unsigned hd=1;;hd--){e.hd_texture_mask=hd?ZT_HD_HUD:0;zt_mp_mode_options(m,&e,100,1);put(b->ram,0x1072,flash);frame(m);unsigned affected=0,bad=0,other=0;
  for(unsigned y=0;y<224;y++)for(unsigned x=0;x<320;x++){
   if(x>=vx&&x<vx+256&&y>=vy&&y<vy+80)continue;
   unsigned i=y*320+x;
   /* A palette-only difference is independent of the new mask. */
   if(v->raw[i]!=neutral[i]){affected++;bad+=v->dither_map[i]!=0;}
   else other+=v->dither_map[i]!=0;
  }
  printf("mode=%u HD=%u affected=%u wrongly mapped=%u unaffected corrections=%u\n",dm,hd,affected,bad,other);fflush(stdout);
  assert(affected&&other&&!bad&&v->hud_flash_valid);
  assert(!zt_mp_mode_view(m,0)->hud_flash_valid);
  if(!hd)break;
 }
 e.hd_texture_mask=ZT_HD_HUD;zt_mp_mode_options(m,&e,100,1);frame(m);
 /* Whole radio panel reference, independent noninteger destination scale and origin. */
 ZTR275Image*a=&whole.fixed[1];a->w=a->art_w=100;a->h=a->art_h=96;a->art=malloc(100*96*4);a->ref=malloc(100*96*4);assert(a->art&&a->ref);whole.loaded=1;
 for(unsigned y=0;y<96;y++)for(unsigned x=0;x<100;x++){unsigned k=y*100+x;rgba(a->ref+k*4,neutral[(128+y)*320+x]);rgba(a->art+k*4,0x123456);}
 unsigned exp=0,preserved=0;for(unsigned y=0;y<449;y++)for(unsigned x=0;x<641;x++){unsigned nx=x*320/641,ny=y*224/449,i=ny*320+nx;canvas[y*641+x]=v->raw[i]&0xffffff;if(nx<100&&ny>=128){if(v->hud_flash[i])preserved++;else exp++;}}
 printf("panel candidates: exp=%u preserved=%u\n",exp,preserved);fflush(stdout);assert(exp&&preserved);writes=0;assert(zt_mp_hud_draw_hd(v,NULL,&whole,rom,2097152,vx,vy,3,5,641,449,pixel,NULL)==exp&&writes==exp);
 for(unsigned y=0;y<449;y++)for(unsigned x=0;x<641;x++){unsigned nx=x*320/641,ny=y*224/449,i=ny*320+nx;int replaced=nx<100&&ny>=128&&!v->hud_flash[i];assert(canvas[y*641+x]==(replaced?0x123456:v->raw[i]&0xffffff));}
 printf("whole radio panel: %u flash pixels preserved, %u enhanced pixels at 641x449\n",preserved,exp);zt_r275_hud_free(&whole);
 assert(zt_mp_mode_spy(m,0,1,0,1));frame(m);const ZtMpRenderView*spy=zt_mp_mode_view(m,0);assert(spy->subject==1&&spy->hud_flash_valid&&!memcmp(spy->dither_map,v->dither_map,sizeof v->dither_map));
 put(b->ram,0x1072,0);frame(m);assert(!v->hud_flash_valid&&!memcmp(neutral_map,v->dither_map,sizeof neutral_map));zt_mp_mode_stop(m);
}free(rom);puts("PASS R490 HD/dedither flash, radio panel, spy, neutral restoration");}
