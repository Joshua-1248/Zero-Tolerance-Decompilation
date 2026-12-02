#include "../src/multiplayer/zt_mp_mode.c"
#include "native_window3d_r176.h"
#include <assert.h>
static ZTR274Hud legacy;
static ZTR275Hud whole;
static uint32_t canvas[640*448],neutral[320*224];
static unsigned writes;
static void pixel(void *ctx,unsigned x,unsigned y,uint32_t rgb){(void)ctx;assert(x<640&&y<448);canvas[y*640+x]=rgb&0xffffff;writes++;}
static void frame(ZtMpMode*m){const uint32_t*p;unsigned w,h;assert(zt_mp_mode_frame(m,&p,&w,&h)&&p&&w==640&&h==224);}
static void rgba(uint8_t*p,uint32_t c){p[0]=c>>16;p[1]=c>>8;p[2]=c;p[3]=255;}
int main(int argc,char **argv){assert(argc==2);uint8_t*rom=malloc(2097152);FILE*f=fopen(argv[1],"rb");assert(rom&&f&&fread(rom,1,2097152,f)==2097152);fclose(f);
 for(unsigned dm=0;dm<2;dm++){
 ZtMpSetup s;zt_mp_defaults(&s);s.enabled=1;s.humans=2;s.bots=0;s.deathmatch=dm;s.level=16;s.character[0]=0;s.character[1]=4;s.score_limit=s.time_limit=0;
 ZtMpMode*m=zt_mp_mode_start(rom,2097152,&s,0,0,100,1);assert(m);ZTR160Enhancements e={0};e.hd_texture_mask_set=1;e.hd_texture_mask=ZT_HD_HUD;zt_mp_mode_options(m,&e,100,1);ZtMpCombatMember*b=m->session.actors[1];frame(m);const ZtMpRenderView*v=zt_mp_mode_view(m,1);assert(v&&!v->hud_flash_valid);memcpy(neutral,v->raw,sizeof neutral);
 unsigned hp=word(b->ram,0xde4);assert(zt_mp_native_hit(b->ram,b->bank,16,0,512,0,0,rom,2097152,zt_mp_combat_native_hit,NULL)==1);assert(word(b->ram,0xde4)<hp&&word(b->ram,0x1072));frame(m);assert(v->hud_flash_valid&&!zt_mp_mode_view(m,0)->hud_flash_valid);
 unsigned vx,vy;assert(!zt_r209_find_view(&v->vdp,v->owner,&vx,&vy));
 /* A controlled palette-only comparison: native injury also updates HP HUD,
  * so capture the neutral frame after injury with only the flash removed. */
 unsigned flash=word(b->ram,0x1072);put(b->ram,0x1072,0);frame(m);memcpy(neutral,v->raw,sizeof neutral);put(b->ram,0x1072,flash);frame(m);assert(v->hud_flash_valid);
 unsigned changed=0;for(unsigned y=0;y<224;y++)for(unsigned x=0;x<320;x++){if(x>=vx&&x<vx+256&&y>=vy&&y<vy+80)continue;unsigned i=y*320+x;assert((v->raw[i]!=neutral[i])==!!v->hud_flash[i]);if(v->hud_flash[i]){assert((neutral[i]&0xffffff)==0);changed++;}}assert(changed);
 unsigned pick=ZT_R274_COMPONENTS,flash_pixels=0,normal_pixels=0;
 for(unsigned j=0;j<ZT_R274_COMPONENTS;j++){const ZTR274HudRegion*r=&zt_r274_regions[j];if(!r->atomic)continue;unsigned a=0,b0=0;for(unsigned y=0;y<r->h;y++)for(unsigned x=0;x<r->w;x++){unsigned i=(r->y+y)*320+r->x+x;a+=v->hud_flash[i]!=0;b0+=v->hud_flash[i]==0;}if(a&&b0){pick=j;flash_pixels=a;normal_pixels=b0;break;}}
 assert(pick<ZT_R274_COMPONENTS);const ZTR274HudRegion*r=&zt_r274_regions[pick];ZTR274HudVariant*a=&legacy.variants[pick][0];a->art_w=r->w;a->art_h=r->h;a->art=malloc(r->w*r->h*4);a->reference=malloc(r->w*r->h*4);assert(a->art&&a->reference);a->changed_cells[0]=1;legacy.loaded=1;
 for(unsigned y=0;y<r->h;y++)for(unsigned x=0;x<r->w;x++){unsigned k=y*r->w+x;rgba(a->reference+4*k,neutral[(r->y+y)*320+r->x+x]);rgba(a->art+4*k,0x123456);}
 writes=0;assert(!zt_r274_hud_draw(&legacy,v->raw,vx,vy,0,0,640,448,pixel,NULL)&&!writes); /* R488 failure */
 for(unsigned y=0;y<448;y++)for(unsigned x=0;x<640;x++)canvas[y*640+x]=v->raw[(y/2)*320+x/2]&0xffffff;
 writes=0;size_t n=zt_mp_hud_draw_hd(v,&legacy,&whole,rom,2097152,vx,vy,0,0,640,448,pixel,NULL);assert(n==writes&&n==normal_pixels*4u);
 for(unsigned y=0;y<r->h*2;y++)for(unsigned x=0;x<r->w*2;x++){unsigned nx=r->x+x/2,ny=r->y+y/2,i=ny*320+nx;assert(canvas[(r->y*2+y)*640+r->x*2+x]==(v->hud_flash[i]?(v->raw[i]&0xffffff):0x123456));}
 assert(zt_mp_mode_spy(m,0,1,0,1));frame(m);const ZtMpRenderView*spy=zt_mp_mode_view(m,0);assert(spy->subject==1&&spy->hud_flash_valid&&!memcmp(spy->hud_flash,v->hud_flash,sizeof v->hud_flash));
 put(b->ram,0x1072,0);frame(m);assert(!v->hud_flash_valid);writes=0;assert(zt_mp_hud_draw_hd(v,&legacy,&whole,rom,2097152,vx,vy,0,0,640,448,pixel,NULL)==(flash_pixels+normal_pixels)*4u);
 printf("mode %u: %u exact HUD flash pixels; atomic %s: %u native flash and %u enhanced pixels at 2x; spy and neutral pass\n",dm,changed,r->name,flash_pixels*4,normal_pixels*4);zt_r274_hud_free(&legacy);zt_mp_mode_stop(m);
 }free(rom);puts("PASS R489 HD flash coverage");}
