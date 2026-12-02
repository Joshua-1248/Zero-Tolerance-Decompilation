#include "../src/gui_x11.c"
#include <assert.h>
static uint64_t pix,old_ns,new_ns;
static unsigned cases;
static unsigned ref(uint32_t *p,const uint32_t *raw,const uint32_t *base,unsigned fw,unsigned fh,unsigned x0,unsigned y0,unsigned w,unsigned h){
 unsigned n=0,sx[4096];for(unsigned x=0;x<w;x++)sx[x]=(unsigned)((uint64_t)(x+x0)*320u/fw);
 for(unsigned y=0;y<h;y++){unsigned sy=(unsigned)((uint64_t)(y+y0)*224u/fh);for(unsigned x=0;x<w;x++){size_t off=(size_t)y*w+x,src=sy*320u+sx[x];uint32_t c=p[off];if(c&&c!=raw[src])n++;p[off]=(c?c:base[src])&0xffffffu;}}
 return n;
}
static uint32_t rng=123456789u;static uint32_t next(void){rng^=rng<<13;rng^=rng>>17;rng^=rng<<5;return rng;}
static void cmp(const uint32_t *s,const uint32_t *r,const uint32_t *b,unsigned fw,unsigned fh,unsigned x,unsigned y,unsigned w,unsigned h){
 size_t n=(size_t)w*h;uint32_t *a=malloc(n*4),*c=malloc(n*4);assert(a&&c);memcpy(a,s,n*4);memcpy(c,s,n*4);
 uint64_t start=zt_r213_monotonic_ns();unsigned p=ref(a,r,b,fw,fh,x,y,w,h);old_ns+=zt_r213_monotonic_ns()-start;
 start=zt_r213_monotonic_ns();unsigned q=r480_fill_overlay(c,r,b,fw,fh,x,y,w,h);new_ns+=zt_r213_monotonic_ns()-start;
 assert(p==q&&!memcmp(a,c,n*4));free(a);free(c);pix+=n;cases++;
}
int main(int argc,char **argv){
 assert(argc==2);uint32_t *r=malloc(320*224*4),*b=malloc(320*224*4);assert(r&&b);
 for(unsigned j=0;j<320*224;j++){r[j]=next();b[j]=next();}
 for(unsigned k=0;k<96;k++){
  unsigned fw=320+next()%2300,fh=224+next()%1500,vx=next()%65,vy=next()%145,x,y,w,h;
  assert(!zt_r208_window_rect(fw,fh,vx,vy,&x,&y,&w,&h));uint32_t *s=malloc((size_t)w*h*4);assert(s);
  for(unsigned j=0;j<h;j++)for(unsigned i=0;i<w;i++){unsigned mode=next()%4;size_t src=((uint64_t)(j+y)*224u/fh)*320u+(uint64_t)(i+x)*320u/fw;s[(size_t)j*w+i]=mode==0?0:mode==1?r[src]:mode==2?0x01000000u:next();}
  cmp(s,r,b,fw,fh,x,y,w,h);free(s);
 }
 printf("PASS synthetic %u cases %llu pixels old %.3f ms new %.3f ms\n",cases,(unsigned long long)pix,old_ns/1e6/cases,new_ns/1e6/cases);cases=0;pix=old_ns=new_ns=0;free(r);free(b);
 uint8_t *rom=malloc(2097152);FILE*f=fopen(argv[1],"rb");assert(rom&&f&&fread(rom,1,2097152,f)==2097152);fclose(f);
 for(unsigned env=0;env<3;env++){
  ZtMpSetup setup;zt_mp_defaults(&setup);setup.enabled=1;setup.humans=1;setup.bots=1;setup.level=env*16;memset(setup.character,0,sizeof setup.character);ZtMpMode*m=zt_mp_mode_start(rom,2097152,&setup,0,0,100,1);assert(m);assert(zt_mp_mode_cheat_toggle(m,0,ZT_MP_CHEAT_INVINCIBLE));ZTR160Enhancements opt={0};opt.window_resolution_3d=1;opt.smooth_gradients=1;opt.remove_checkerboarding=1;opt.remove_vertical_striping=1;zt_mp_mode_options(m,&opt,100,1);ZtMpCommand cmd[36]={0};
  for(unsigned k=0;k<16;k++){
   cmd[0].pad=k<4?0:(k%2?1:4)|16;assert(zt_mp_mode_tick(m,cmd)==1);zt_mp_mode_interpolate(m,1,.5);const uint32_t *p;unsigned sw,sh;assert(zt_mp_mode_frame(m,&p,&sw,&sh));const ZtMpRenderView *v=zt_mp_mode_view(m,0);assert(v&&v->trace_valid);
   unsigned fw=k%2?2057:960,fh=k%2?1440:672,vx,vy,x,y,w,h;assert(!zt_r209_find_view(&v->vdp,v->owner,&vx,&vy));assert(!zt_r208_window_rect(fw,fh,vx,vy,&x,&y,&w,&h));size_t n=(size_t)w*h;uint32_t *s=malloc(n*4);assert(s);ZTR176WindowStats st;
   assert(!zt_r272_wall_overlay_at(&v->walls,v->raster,rom,2097152,v->vdp.cram,v->raw,v->owner,v->protect,v->palette,v->under,fw,fh,vx,vy,s,n,w,&st));unsigned edges,actors;
   assert(!zt_r212_wall_edges(&v->walls,v->raster,rom,2097152,v->vdp.cram,v->raw,v->owner,v->protect,v->palette,fw,fh,vx,vy,s,n,w,&edges));assert(!zt_r301_actor_overlay_at(&v->walls,v->raster,rom,2097152,v->vdp.cram,v->raw,v->owner,v->protect,v->palette,v->under,fw,fh,vx,vy,s,n,w,&actors,1));
   zt_r301_smooth_background(&v->walls,v->raster,v->protect,v->vdp.cram,v->raw,v->owner,v->palette,fw,fh,vx,vy,s,n,w,NULL,1);
   cmp(s,v->raw,v->base,fw,fh,x,y,w,h);free(s);
  }zt_mp_mode_stop(m);
 }
 printf("PASS retail %u cases %llu pixels old %.3f ms new %.3f ms\n",cases,(unsigned long long)pix,old_ns/1e6/cases,new_ns/1e6/cases);free(rom);return 0;
}
