#define main prior_shared_tick_main
#include "test_r420_shared_tick.c"
#undef main
#include "../src/native_window3d_r176.h"
#include "../src/native_world_hd_r281.h"
#include "../src/native_destripe_r265.h"
#include "r476_reference_stripe.h"
static uint64_t oldns[2],newns[2],pixels[2];static unsigned cases[2];
static void compare(const uint32_t *a,const uint8_t *mask,unsigned stride,unsigned w,unsigned h,unsigned kind){
 size_t n=(size_t)stride*h;uint32_t *old=malloc(n*4),*now=malloc(n*4);assert(old&&now);memcpy(old,a,n*4);memcpy(now,a,n*4);
 uint64_t t=zt_r213_monotonic_ns();unsigned c=r475_ref_zt_r288_destripe_masked(old,stride,w,h,mask);oldns[kind]+=zt_r213_monotonic_ns()-t;
 t=zt_r213_monotonic_ns();unsigned d=zt_r288_destripe_masked(now,stride,w,h,mask);newns[kind]+=zt_r213_monotonic_ns()-t;
 assert(c==d&&!memcmp(old,now,n*4));pixels[kind]+=(uint64_t)w*h;cases[kind]++;free(old);free(now);
}
static uint32_t rng=1234567;static uint32_t rand32(void){rng^=rng<<13;rng^=rng>>17;rng^=rng<<5;return rng;}
static void synthetic(void){
 for(unsigned k=0;k<2048;k++){
  unsigned w=5+rand32()%256,h=1+rand32()%48,stride=w+rand32()%7;size_t n=(size_t)stride*h;uint32_t *a=malloc(n*4);uint8_t *mask=malloc((size_t)w*h);assert(a&&mask);
  for(unsigned y=0;y<h;y++){
   if(y&&rand32()%4){memcpy(a+y*stride,a+(y-1)*stride,stride*4);memcpy(mask+y*w,mask+(y-1)*w,w);if(rand32()%5==0)mask[y*w+rand32()%w]^=1;if(rand32()%5==0)a[y*stride+rand32()%w]^=0x1000000;}
   else for(unsigned x=0;x<stride;x++){a[y*stride+x]=((x/(1+k%7))&1?0x112233u:0x334455u)|(rand32()%3==0?0xff000000u:0u);if(x<w)mask[y*w+x]=(uint8_t)(rand32()%9==0);}
  }
  compare(a,k%3?mask:NULL,stride,w,h,0);free(a);free(mask);
 }
}
static void audit(const ZtMpRenderView *v,unsigned fw,unsigned fh,const uint8_t *rom){
 unsigned vx,vy,x0,y0,w,h;assert(!zt_r209_find_view(&v->vdp,v->owner,&vx,&vy));assert(!zt_r208_window_rect(fw,fh,vx,vy,&x0,&y0,&w,&h));
 size_t n=(size_t)w*h;uint32_t *a=malloc(n*4);uint8_t *mask=calloc(n,1);assert(a&&mask);
 for(unsigned mode=0;mode<2;mode++){
  memset(mask,0,n);memset(a,0,n*4);
  if(mode){ZTR176WindowStats st={0};assert(!zt_r272_wall_overlay_at(&v->walls,v->raster,rom,2097152,v->vdp.cram,v->raw,v->owner,v->protect,v->palette,v->under,fw,fh,vx,vy,a,n,w,&st));}
  for(unsigned y=0;y<h;y++)for(unsigned x=0;x<w;x++){unsigned off=y*w+x,src=((y+y0)*224/fh)*320+(x+x0)*320/fw;a[off]=(a[off]?a[off]:v->raw[src])&0xffffffu;}
  zt_r301_actor_filter_guard(&v->walls,v->protect,fw,fh,vx,vy,mask);zt_r473_vdp_filter_guard(v->owner,fw,fh,vx,vy,mask);
  compare(a,mask,w,w,h,1);
 }
 free(a);free(mask);
}
int main(int argc,char **argv){assert(argc==2);synthetic();uint8_t *rom=malloc(2097152);FILE*f=fopen(argv[1],"rb");assert(rom&&f&&fread(rom,1,2097152,f)==2097152);fclose(f);
 for(unsigned env=0;env<3;env++){ZtMpSetup s;zt_mp_defaults(&s);s.enabled=1;s.humans=1;s.bots=1;s.level=env*16;s.deathmatch=0;memset(s.character,0,sizeof s.character);ZtMpMode*m=zt_mp_mode_start(rom,2097152,&s,0,0,100,1);assert(m);assert(zt_mp_mode_cheat_toggle(m,0,ZT_MP_CHEAT_INVINCIBLE));ZTR160Enhancements opt={0};opt.remove_checkerboarding=1;zt_mp_mode_options(m,&opt,100,1);ZtMpCommand cmd[36]={0};
 for(unsigned j=0;j<16;j++){cmd[0].pad=j<8?0:(j%2?1:4)|16;assert(zt_mp_mode_tick(m,cmd)==1);zt_mp_mode_interpolate(m,1,.5);const uint32_t*p;unsigned w,h;assert(zt_mp_mode_frame(m,&p,&w,&h));const ZtMpRenderView*v=zt_mp_mode_view(m,0);assert(v&&v->trace_valid);audit(v,j%2?2057:960,j%2?1440:672,rom);}
 zt_mp_mode_stop(m);}
 for(unsigned k=0;k<2;k++)printf("PASS %s %u cases, %llu pixels, exact output and counts; R475 %.3f ms/case R476 %.3f ms/case\n",k?"retail native/HD-wall":"synthetic",cases[k],(unsigned long long)pixels[k],oldns[k]/1e6/cases[k],newns[k]/1e6/cases[k]);
 free(rom);return 0;}
