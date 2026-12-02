#define main prior_shared_tick_main
#include "test_r420_shared_tick.c"
#undef main
#include "../src/native_window3d_r176.h"
#include "../src/native_world_hd_r281.h"
#include "r477_reference_gradient.h"
static uint64_t oldns[2],newns[2],pixels[2],changes[2];static unsigned cases[2];
static void compare(const ZTR206WallTrace *t,const uint8_t *raster,const uint8_t *protect,const uint8_t *cram,const uint32_t *raw,const uint16_t *owner,const uint8_t *pal,unsigned fw,unsigned fh,unsigned vx,unsigned vy,const uint32_t *input,int mode,unsigned kind){
 unsigned x0,y0,w,h;assert(!zt_r208_window_rect(fw,fh,vx,vy,&x0,&y0,&w,&h));if(!w||!h)return;
 unsigned stride=w+3;size_t n=(size_t)stride*h,m=(size_t)w*h;uint32_t *a=malloc(n*4),*b=malloc(n*4);uint8_t *ma=malloc(m),*mb=malloc(m);assert(a&&b&&ma&&mb);
 for(unsigned y=0;y<h;y++){memcpy(a+y*stride,input+y*w,w*4);for(unsigned x=w;x<stride;x++)a[y*stride+x]=0xdeadbeef;}
 memcpy(b,a,n*4);memset(ma,2,m);memcpy(mb,ma,m);
 uint64_t tm=zt_r213_monotonic_ns();unsigned ca=r476_smooth_background(t,raster,protect,cram,raw,owner,pal,fw,fh,vx,vy,a,n,stride,ma,mode);oldns[kind]+=zt_r213_monotonic_ns()-tm;
 tm=zt_r213_monotonic_ns();unsigned cb=mode==0?zt_r290_smooth_background(t,raster,protect,cram,raw,owner,pal,fw,fh,vx,vy,b,n,stride,mb):zt_r301_smooth_background(t,raster,protect,cram,raw,owner,pal,fw,fh,vx,vy,b,n,stride,mb,mode==2);newns[kind]+=zt_r213_monotonic_ns()-tm;
 if(ca!=cb||memcmp(a,b,n*4)||memcmp(ma,mb,m)){fprintf(stderr,"FAIL %ux%u at %u,%u mode %d counts %u/%u\n",fw,fh,vx,vy,mode,ca,cb);abort();}
 cases[kind]++;pixels[kind]+=m;changes[kind]+=ca;free(a);free(b);free(ma);free(mb);
}
static void audit(const ZtMpRenderView*v,unsigned fw,unsigned fh,const uint8_t*rom){
 unsigned vx,vy,x0,y0,w,h;assert(!zt_r209_find_view(&v->vdp,v->owner,&vx,&vy));assert(!zt_r208_window_rect(fw,fh,vx,vy,&x0,&y0,&w,&h));if(!w||!h)return;
 size_t n=(size_t)w*h;uint32_t *a=malloc(n*4);assert(a);
 for(int mode=0;mode<3;mode++){
  if(mode==2){ZTR176WindowStats st={0};memset(a,0,n*4);assert(!zt_r272_wall_overlay_at(&v->walls,v->raster,rom,2097152,v->vdp.cram,v->raw,v->owner,v->protect,v->palette,v->under,fw,fh,vx,vy,a,n,w,&st));}
  else for(unsigned y=0;y<h;y++)for(unsigned x=0;x<w;x++)a[y*w+x]=v->raw[((y+y0)*224/fh)*320+(x+x0)*320/fw];
  compare(&v->walls,v->raster,v->protect,v->vdp.cram,v->raw,v->owner,v->palette,fw,fh,vx,vy,a,mode,1);
 }
 free(a);
}
static void synthetic(void){
 ZTR206WallTrace *t=calloc(1,sizeof *t);uint8_t *raster=calloc(10240,1),*protect=calloc(10240,1),*pal=calloc(320*224,1);uint32_t *raw=calloc(320*224,4);uint16_t *owner=calloc(320*224,2);uint8_t cram[128]={0};assert(t&&raster&&protect&&pal&&raw&&owner);t->gradient_valid=1;
 for(unsigned i=1;i<16;i++)cram[2*i+1]=(uint8_t)(i*14);
 for(unsigned k=0;k<96;k++){
  unsigned vx=k%65,vy=(k*17)%145,fw=31+k*23,fh=19+k*15,x0,y0,w,h;assert(!zt_r208_window_rect(fw,fh,vx,vy,&x0,&y0,&w,&h));
  for(unsigned y=0;y<80;y++){unsigned ci=1+(y+k)%15;t->gradient_tables[y]=ci*17;t->gradient_tables[80+y]=(y%7)?ci*17:0;
   for(unsigned x=0;x<256;x++){unsigned o=off(x/2,y),src=(vy+y)*320+vx+x;t->gradient_source[o]=(uint8_t)(1+(x/2+y+k)%3);t->wall[o]=(x/2+y)%9==0;protect[o]=(x/2+y)%11==0;raster[o]=ci*17;pal[src]=(uint8_t)ci;raw[src]=color(cram,ci);owner[src]=(x+y)%13?o:UINT16_MAX;}}
  size_t n=(size_t)w*h;uint32_t *a=malloc(n*4);assert(a);for(int mode=0;mode<3;mode++){
   for(unsigned y=0;y<h;y++)for(unsigned x=0;x<w;x++){unsigned src=((y+y0)*224/fh)*320+(x+x0)*320/fw;a[y*w+x]=mode==2?((x+y)%3==0?ZT_R301_GRADIENT_TAG:((x+y)%3==1?0:raw[src])):raw[src];}
   compare(t,raster,protect,cram,raw,owner,pal,fw,fh,vx,vy,a,mode,0);
  }free(a);
 }free(t);free(raster);free(protect);free(pal);free(raw);free(owner);
}
int main(int argc,char **argv){assert(argc==2);synthetic();uint8_t *rom=malloc(2097152);FILE*f=fopen(argv[1],"rb");assert(rom&&f&&fread(rom,1,2097152,f)==2097152);fclose(f);
 for(unsigned env=0;env<3;env++){ZtMpSetup s;zt_mp_defaults(&s);s.enabled=1;s.humans=1;s.bots=1;s.level=env*16;s.deathmatch=0;memset(s.character,0,sizeof s.character);ZtMpMode*m=zt_mp_mode_start(rom,2097152,&s,0,0,100,1);assert(m);assert(zt_mp_mode_cheat_toggle(m,0,ZT_MP_CHEAT_INVINCIBLE));ZTR160Enhancements opt={0};opt.smooth_gradients=1;opt.remove_checkerboarding=1;zt_mp_mode_options(m,&opt,100,1);ZtMpCommand cmd[36]={0};
 for(unsigned j=0;j<16;j++){cmd[0].pad=j<4?0:(j%2?1:4)|16;assert(zt_mp_mode_tick(m,cmd)==1);zt_mp_mode_interpolate(m,1,.5);const uint32_t*p;unsigned w,h;assert(zt_mp_mode_frame(m,&p,&w,&h));const ZtMpRenderView*v=zt_mp_mode_view(m,0);assert(v&&v->trace_valid);audit(v,j%2?2057:960,j%2?1440:672,rom);}zt_mp_mode_stop(m);}
 for(unsigned k=0;k<2;k++){printf("PASS %s %u cases, %llu pixels, %llu replaced, exact RGB/alpha/mask/count/padding; R476 %.3f ms/case R477 %.3f ms/case\n",k?"retail":"synthetic",cases[k],(unsigned long long)pixels[k],(unsigned long long)changes[k],oldns[k]/1e6/cases[k],newns[k]/1e6/cases[k]);}
 assert(changes[0]&&changes[1]);free(rom);return 0;}
