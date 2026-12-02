/* Retail multiplayer filter test: verify VDP foreground pixels are not changed
 * by the RGB striping pass, at native and projected sizes. */
#define main prior_shared_tick_main
#include "test_r420_shared_tick.c"
#undef main
#include "../src/native_window3d_r176.h"
#include "r470_compositor_extract.h"
static unsigned long protected_pixels, legacy_damage, projected_pixels, projected_legacy_damage, changed, frames, geometry_pixels, geometry_replaced, disabled_pixels;
static void inspect(const ZtMpRenderView *v,const uint32_t *frame,unsigned fw,unsigned fh,const uint8_t *rom){
 unsigned vx,vy,x0,y0,w,h;assert(!zt_r209_find_view(&v->vdp,v->owner,&vx,&vy));
 uint32_t legacy[256*80];uint8_t mask[256*80]={0};
 for(unsigned y=0;y<80;y++)memcpy(legacy+y*256,v->raw+(vy+y)*320+vx,256*4);
 /* R472 stripe-only path has no trace or guard. */
 zt_r288_destripe_masked(legacy,256,256,80,mask);
 assert(v->trace_valid);
 memset(mask,0,sizeof mask);zt_r301_actor_filter_guard(&v->walls,v->protect,320,224,vx,vy,mask);
 for(unsigned y=0;y<80;y++)for(unsigned x=0;x<256;x++){
  unsigned i=(vy+y)*320+vx+x;uint32_t a=v->raw[i],b=frame[i];
  if(v->owner[i]==UINT16_MAX){protected_pixels++;legacy_damage+=legacy[y*256+x]!=a;assert(a==b);}
  if(mask[y*256+x])assert(a==b);
  changed+=a!=b;
 }
 assert(!zt_r208_window_rect(fw,fh,vx,vy,&x0,&y0,&w,&h));
 R217OverlayWorker *o=calloc(1,sizeof *o);assert(o);o->key=(R217OverlayKey){.fw=fw,.fh=fh,.vx=vx,.vy=vy,.w=w,.h=h,.destripe=1};memcpy(o->key.cram,v->vdp.cram,128);o->rom=rom;o->rom_len=2097152;o->walls=v->walls;
 memcpy(o->raster,v->raster,sizeof o->raster);memcpy(o->protect,v->protect,sizeof o->protect);memcpy(o->raw,v->raw,sizeof o->raw);memcpy(o->base,v->base,sizeof o->base);memcpy(o->owner,v->owner,sizeof o->owner);memcpy(o->palette,v->palette,sizeof o->palette);memcpy(o->under,v->under,sizeof o->under);
 r454_overlay_compose(o);assert(o->ok);
 size_t n=(size_t)w*h;uint32_t *old=malloc(n*4);uint8_t *oldmask=calloc(n,1);assert(old&&oldmask);
 for(unsigned y=0;y<h;y++)for(unsigned x=0;x<w;x++){unsigned i=((y+y0)*224/fh)*320+(x+x0)*320/fw;old[y*w+x]=v->base[i]&0xffffffu;}
 zt_r301_actor_filter_guard(&v->walls,v->protect,fw,fh,vx,vy,oldmask);zt_r288_destripe_masked(old,w,w,h,oldmask);
 for(unsigned y=0;y<h;y++)for(unsigned x=0;x<w;x++){unsigned i=((y+y0)*224/fh)*320+(x+x0)*320/fw,j=y*w+x;if(v->owner[i]==UINT16_MAX){projected_pixels++;projected_legacy_damage+=old[j]!=(v->raw[i]&0xffffffu);assert(o->pixels[j]==(v->raw[i]&0xffffffu));}}
 /* Production HD path: wall/actor projection plus the stripe filter. */
 o->key.geometry=1;r454_overlay_compose(o);assert(o->ok);geometry_replaced+=o->stats.replaced_pixels;
 for(unsigned y=0;y<h;y++)for(unsigned x=0;x<w;x++){unsigned i=((y+y0)*224/fh)*320+(x+x0)*320/fw,j=y*w+x;if(v->owner[i]==UINT16_MAX){geometry_pixels++;assert(o->pixels[j]==(v->raw[i]&0xffffffu));}}
 free(oldmask);free(old);free(o->pixels);free(o);frames++;
}
int main(int argc,char **argv){assert(argc==2);uint8_t *rom=malloc(2097152);FILE *f=fopen(argv[1],"rb");assert(rom&&f&&fread(rom,1,2097152,f)==2097152&&fgetc(f)==EOF);fclose(f);
 for(unsigned env=0;env<3;env++){
 ZtMpSetup s;zt_mp_defaults(&s);s.enabled=1;s.humans=1;s.bots=1;s.level=env*16;s.deathmatch=0;memset(s.character,0,sizeof s.character);
 ZtMpMode*m=zt_mp_mode_start(rom,2097152,&s,0,0,100,1);assert(m);assert(zt_mp_mode_cheat_toggle(m,0,ZT_MP_CHEAT_INVINCIBLE));assert(zt_mp_mode_cheat_toggle(m,1,ZT_MP_CHEAT_INVINCIBLE));
 ZTR160Enhancements opt={0};opt.remove_vertical_striping=1;zt_mp_mode_options(m,&opt,100,1);ZtMpCommand cmd[36]={0};
 for(unsigned t=0;t<24;t++){cmd[0].pad=(t%8<4?1:4)|(t%3?16:0);assert(zt_mp_mode_tick(m,cmd)==1);const uint32_t*p;unsigned w,h;zt_mp_mode_interpolate(m,1,(t%3)/2.0);assert(zt_mp_mode_frame(m,&p,&w,&h)&&w==320&&h==224);const ZtMpRenderView*v=zt_mp_mode_view(m,0);assert(v);inspect(v,p,t%2?1257:960,t%2?879:672,rom);
 uint32_t saved[320*224];memcpy(saved,v->raw,sizeof saved);opt.remove_vertical_striping=0;zt_mp_mode_options(m,&opt,100,1);assert(zt_mp_mode_frame(m,&p,&w,&h));v=zt_mp_mode_view(m,0);assert(v&&!v->trace_valid);unsigned vx,vy;assert(!zt_r209_find_view(&v->vdp,v->owner,&vx,&vy));
 for(unsigned y=vy;y<vy+80;y++)for(unsigned x=vx;x<vx+256;x++){unsigned i=y*320+x;assert(saved[i]==v->raw[i]&&p[i]==saved[i]);disabled_pixels++;}
 opt.remove_vertical_striping=1;zt_mp_mode_options(m,&opt,100,1);}
 zt_mp_mode_stop(m);printf("region=%u frames=%lu foreground=%lu old_damage=%lu projected_foreground=%lu projected_old_damage=%lu changed=%lu\n",env,frames,protected_pixels,legacy_damage,projected_pixels,projected_legacy_damage,changed);fflush(stdout);}
 assert(protected_pixels&&projected_pixels&&changed);printf("PASS %lu frames native protected=%lu legacy damaged=%lu projected protected=%lu legacy damaged=%lu changed=%lu\n",frames,protected_pixels,legacy_damage,projected_pixels,projected_legacy_damage,changed);printf("PASS geometry foreground=%lu wall replacements=%lu disabled native pixels=%lu\n",geometry_pixels,geometry_replaced,disabled_pixels);assert(geometry_pixels&&geometry_replaced&&disabled_pixels);free(rom);return 0;}
