#define main prior_shared_tick_main
#include "test_r420_shared_tick.c"
#undef main
#include "../src/native_window3d_r176.h"
#include "../src/native_window_scale_r159.h"
int r481_reference_wall(const ZTR206WallTrace *,const uint8_t *,const uint8_t *,size_t,const uint8_t *,const uint32_t *,const uint16_t *,const uint8_t *,const uint8_t *,const uint8_t *,unsigned,unsigned,unsigned,unsigned,uint32_t *,size_t,unsigned,ZTR176WindowStats *,int);
static uint64_t oldns,newns,serialns,pixels;static unsigned jobs;static unsigned long frames,metadata_cases;static uint64_t metadata_pixels;
static void audit(const ZtMpRenderView *v,const uint32_t *frame,unsigned fw,unsigned fh,const uint8_t *rom,int stationary_frame){
 (void)frame;(void)stationary_frame;
 unsigned vx,vy,x0,y0,w,h;assert(!zt_r209_find_view(&v->vdp,v->owner,&vx,&vy));assert(!zt_r208_window_rect(fw,fh,vx,vy,&x0,&y0,&w,&h));
 size_t stride=w+3u,n=stride*h;uint32_t *a=malloc(n*4),*b=malloc(n*4);assert(a&&b);
 for(unsigned mode=0;mode<4;mode++){
  memset(a,0xa5,n*4);memset(b,0xa5,n*4);ZTR176WindowStats sa={0},sb={0};int used=0;
  uint64_t t=zt_r213_monotonic_ns();assert(!r481_reference_wall(&v->walls,v->raster,rom,2097152,v->vdp.cram,v->raw,v->owner,v->protect,v->palette,v->under,fw,fh,vx,vy,a,n,stride,&sa,mode));oldns+=zt_r213_monotonic_ns()-t;
  t=zt_r213_monotonic_ns();assert(!zt_r481_wall_overlay_at(&v->walls,v->raster,rom,2097152,v->vdp.cram,v->raw,v->owner,v->protect,v->palette,v->under,fw,fh,vx,vy,b,n,stride,&sb,mode,1,&used));newns+=zt_r213_monotonic_ns()-t;
  assert(!memcmp(a,b,n*4)&&!memcmp(&sa,&sb,sizeof sa));assert(used==((size_t)w*h>=200000u));jobs+=used;
  memset(b,0xa5,n*4);memset(&sb,0,sizeof sb);used=1;
  t=zt_r213_monotonic_ns();assert(!zt_r481_wall_overlay_at(&v->walls,v->raster,rom,2097152,v->vdp.cram,v->raw,v->owner,v->protect,v->palette,v->under,fw,fh,vx,vy,b,n,stride,&sb,mode,0,&used));serialns+=zt_r213_monotonic_ns()-t;
  assert(!used&&!memcmp(a,b,n*4)&&!memcmp(&sa,&sb,sizeof sa));pixels+=(uint64_t)w*h;
 }
 if(frames%4u==0){
  uint8_t *bad=malloc(320u*224u);assert(bad);memcpy(bad,v->palette,320u*224u);
  for(unsigned i=0;i<320u*224u;i+=7u)bad[i]=255u;
  for(unsigned i=3;i<320u*224u;i+=11u)bad[i]^=15u;
  for(unsigned variant=0;variant<4;variant++)for(unsigned mode=0;mode<4;mode++){
   const uint8_t *palette=variant<2?bad:NULL,*under=variant%2?NULL:v->under;
   memset(a,0xa5,n*4);memset(b,0xa5,n*4);ZTR176WindowStats sa={0},sb={0};int used=0;
   assert(!r481_reference_wall(&v->walls,v->raster,rom,2097152,v->vdp.cram,v->raw,v->owner,v->protect,palette,under,fw,fh,vx,vy,a,n,stride,&sa,mode));
   assert(!zt_r481_wall_overlay_at(&v->walls,v->raster,rom,2097152,v->vdp.cram,v->raw,v->owner,v->protect,palette,under,fw,fh,vx,vy,b,n,stride,&sb,mode,1,&used));
   assert(!memcmp(a,b,n*4)&&!memcmp(&sa,&sb,sizeof sa));assert(used==((size_t)w*h>=200000u));jobs+=used;metadata_cases++;metadata_pixels+=(uint64_t)w*h;
  }
  free(bad);
 }
 free(a);free(b);frames++;
}
int main(int argc,char **argv){assert(argc==2);uint8_t *rom=malloc(2097152);FILE*f=fopen(argv[1],"rb");assert(rom&&f&&fread(rom,1,2097152,f)==2097152);fclose(f);
 for(unsigned env=0;env<3;env++){ZtMpSetup s;zt_mp_defaults(&s);s.enabled=1;s.humans=1;s.bots=1;s.level=env*16;s.deathmatch=0;memset(s.character,0,sizeof s.character);ZtMpMode*m=zt_mp_mode_start(rom,2097152,&s,0,0,100,1);assert(m);assert(zt_mp_mode_cheat_toggle(m,0,ZT_MP_CHEAT_INVINCIBLE));ZTR160Enhancements opt={0};opt.remove_checkerboarding=1;zt_mp_mode_options(m,&opt,100,1);ZtMpCommand cmd[36]={0};
 for(unsigned j=0;j<16;j++){cmd[0].pad=j<8?0:(j%2?1:4)|16;assert(zt_mp_mode_tick(m,cmd)==1);zt_mp_mode_interpolate(m,1,.5);const uint32_t*p;unsigned w,h;assert(zt_mp_mode_frame(m,&p,&w,&h));const ZtMpRenderView*v=zt_mp_mode_view(m,0);assert(v&&v->trace_valid);audit(v,p,j%2?2057:960,j%2?1440:672,rom,j<8);}
 zt_mp_mode_stop(m);}
 printf("PASS %lu retail frames, %llu wall pixels, all 4 modes and exact stats; R480 serial %.3f ms/case parallel %.3f ms/case\n",frames,(unsigned long long)pixels,oldns/1e6/(4*frames),newns/1e6/(4*frames));printf("PASS serial implementation %.3f ms/case against oracle\n",serialns/1e6/(4*frames));printf("PASS %lu missing/mismatched palette and lower-layer cases, %llu pixels\n",metadata_cases,(unsigned long long)metadata_pixels);assert(jobs);printf("PASS %u actual helper dispatches\n",jobs);free(rom);return 0;}
