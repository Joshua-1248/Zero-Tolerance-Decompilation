#define main prior_shared_tick_main
#include "test_r420_shared_tick.c"
#undef main
#include "../src/native_window3d_r176.h"
#include "r470_compositor_extract.h"
#include "r474_legacy_stripe.h"
#include "../src/native_window_scale_r159.h"
static uint64_t oldns,newns,stationary_ns,moving_ns,oldoverlay_ns;static unsigned long pixels,frames,stationary,moving;
static void audit(const ZtMpRenderView *v,const uint32_t *frame,unsigned fw,unsigned fh,const uint8_t *rom,int stationary_frame){
 unsigned vx,vy,x0,y0,w,h;assert(!zt_r209_find_view(&v->vdp,v->owner,&vx,&vy));assert(!zt_r208_window_rect(fw,fh,vx,vy,&x0,&y0,&w,&h));
 size_t n=(size_t)w*h;uint32_t *a=malloc(n*4),*b=malloc(n*4);uint8_t *ma=malloc(n),*mb=malloc(n);assert(a&&b&&ma&&mb);
 for(unsigned y=0;y<h;y++)for(unsigned x=0;x<w;x++)a[y*w+x]=v->raw[((y+y0)*224/fh)*320+(x+x0)*320/fw]&0xffffffu;
 for(unsigned rep=0;rep<3;rep++){
  memcpy(b,a,n*4);memset(ma,0,n);memset(mb,0,n);zt_r301_actor_filter_guard(&v->walls,v->protect,fw,fh,vx,vy,ma);memcpy(mb,ma,n);
  uint32_t *old=malloc(n*4);assert(old);memcpy(old,a,n*4);
  uint64_t t=zt_r213_monotonic_ns();legacy_zt_r473_vdp_filter_guard(v->owner,fw,fh,vx,vy,ma);unsigned c=legacy_zt_r288_destripe_masked(old,w,w,h,ma);oldns+=zt_r213_monotonic_ns()-t;
  t=zt_r213_monotonic_ns();zt_r473_vdp_filter_guard(v->owner,fw,fh,vx,vy,mb);unsigned d=zt_r288_destripe_masked(b,w,w,h,mb);newns+=zt_r213_monotonic_ns()-t;
  assert(c==d&&!memcmp(ma,mb,n)&&!memcmp(old,b,n*4));free(old);pixels+=n;
 }
 /* Checkerboard-only overlay must reproduce the already filtered native frame
    at every host sample. This directly verifies that skipping it is safe. */
 R217OverlayWorker *o=calloc(1,sizeof *o);assert(o);o->key=(R217OverlayKey){.fw=fw,.fh=fh,.vx=vx,.vy=vy,.w=w,.h=h,.dedither=1};memcpy(o->key.cram,v->vdp.cram,128);o->rom=rom;o->rom_len=2097152;o->walls=v->walls;
 memcpy(o->raster,v->raster,sizeof o->raster);memcpy(o->protect,v->protect,sizeof o->protect);memcpy(o->raw,v->raw,sizeof o->raw);memcpy(o->base,v->base,sizeof o->base);memcpy(o->owner,v->owner,sizeof o->owner);memcpy(o->palette,v->palette,sizeof o->palette);memcpy(o->under,v->under,sizeof o->under);memcpy(o->dither_map,v->dither_map,sizeof o->dither_map);
 uint64_t t=zt_r213_monotonic_ns();r454_overlay_compose(o);oldoverlay_ns+=zt_r213_monotonic_ns()-t;assert(o->ok);
 for(unsigned y=0;y<h;y++)for(unsigned x=0;x<w;x++){unsigned i=((y+y0)*224/fh)*320+(x+x0)*320/fw;assert(o->pixels[y*w+x]==(frame[i]&0xffffffu));}
 /* Time actual full high-resolution composition, without cache. */
 o->key.geometry=1;o->key.destripe=1;t=zt_r213_monotonic_ns();r454_overlay_compose(o);uint64_t dur=zt_r213_monotonic_ns()-t;assert(o->ok);if(stationary_frame){stationary_ns+=dur;stationary++;}else{moving_ns+=dur;moving++;}
 free(o->pixels);free(o);free(a);free(b);free(ma);free(mb);frames++;
}
int main(int argc,char **argv){assert(argc==2);uint8_t *rom=malloc(2097152);FILE*f=fopen(argv[1],"rb");assert(rom&&f&&fread(rom,1,2097152,f)==2097152);fclose(f);
 for(unsigned env=0;env<3;env++){ZtMpSetup s;zt_mp_defaults(&s);s.enabled=1;s.humans=1;s.bots=1;s.level=env*16;s.deathmatch=0;memset(s.character,0,sizeof s.character);ZtMpMode*m=zt_mp_mode_start(rom,2097152,&s,0,0,100,1);assert(m);assert(zt_mp_mode_cheat_toggle(m,0,ZT_MP_CHEAT_INVINCIBLE));ZTR160Enhancements opt={0};opt.remove_checkerboarding=1;zt_mp_mode_options(m,&opt,100,1);ZtMpCommand cmd[36]={0};
 for(unsigned j=0;j<16;j++){cmd[0].pad=j<8?0:(j%2?1:4)|16;assert(zt_mp_mode_tick(m,cmd)==1);zt_mp_mode_interpolate(m,1,.5);const uint32_t*p;unsigned w,h;assert(zt_mp_mode_frame(m,&p,&w,&h));const ZtMpRenderView*v=zt_mp_mode_view(m,0);assert(v&&v->trace_valid);audit(v,p,j%2?2057:960,j%2?1440:672,rom,j<8);}
 zt_mp_mode_stop(m);}
 printf("PASS %lu retail frames; %lu exact legacy/optimized filter pixels; legacy %.3f ms/frame, optimized %.3f ms/frame (3 repetitions); skipped checker-only compose %.3f ms/frame\n",frames,pixels,oldns/1e6/(3*frames),newns/1e6/(3*frames),oldoverlay_ns/1e6/frames);
 printf("Forced full enhanced composition: idle-input %.3f ms (%lu), moving-input %.3f ms (%lu). No cache, no X11, not gameplay FPS.\n",stationary_ns/1e6/stationary,stationary,moving_ns/1e6/moving,moving);free(rom);return 0;}
