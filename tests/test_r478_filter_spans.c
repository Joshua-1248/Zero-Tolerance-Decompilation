#define main prior_shared_tick_main
#include "test_r420_shared_tick.c"
#undef main
#include "../src/native_window3d_r176.h"
#include "../src/native_world_hd_r281.h"
#include "../src/native_destripe_r265.h"
#include "../src/native_dedither_r298.h"
#include "r478_reference_guard.h"
static uint64_t times[2][6],pixels[2],changes[2];static unsigned cases[2];
static void compare(const ZTR206WallTrace*t,const uint8_t*protect,const uint16_t*owner,const uint32_t*raw,const uint32_t*map,unsigned fw,unsigned fh,unsigned vx,unsigned vy,unsigned kind){
 unsigned x0,y0,w,h;assert(!zt_r208_window_rect(fw,fh,vx,vy,&x0,&y0,&w,&h));if(!w||!h)return;
 size_t n=(size_t)w*h;uint8_t*a=malloc(n+16),*b=malloc(n+16);uint32_t*c=malloc((n+4)*4),*d=malloc((n+4)*4);assert(a&&b&&c&&d);
 for(size_t i=0;i<n+16;i++){a[i]=(uint8_t)(i%7);}memcpy(b,a,n+16);
 uint64_t ts=zt_r213_monotonic_ns();ref_actor(t,protect,fw,fh,vx,vy,a);times[kind][0]+=zt_r213_monotonic_ns()-ts;
 ts=zt_r213_monotonic_ns();zt_r301_actor_filter_guard(t,protect,fw,fh,vx,vy,b);times[kind][1]+=zt_r213_monotonic_ns()-ts;assert(!memcmp(a,b,n+16));
 ts=zt_r213_monotonic_ns();ref_vdp(owner,fw,fh,vx,vy,a);times[kind][2]+=zt_r213_monotonic_ns()-ts;
 ts=zt_r213_monotonic_ns();zt_r473_vdp_filter_guard(owner,fw,fh,vx,vy,b);times[kind][3]+=zt_r213_monotonic_ns()-ts;assert(!memcmp(a,b,n+16));
 for(unsigned y=0;y<h;y++)for(unsigned x=0;x<w;x++){size_t at=(size_t)y*w+x,src=(size_t)((y+y0)*224u/fh)*320u+(x+x0)*320u/fw;c[at]=(at%7==0?raw[src]^0x010000u:raw[src])^(at%3==0?0xff000000u:0);}
 for(size_t i=n;i<n+4;i++){c[i]=0xdeadbeef;}memcpy(d,c,(n+4)*4);
 unsigned count=0;ts=zt_r213_monotonic_ns();for(unsigned y=0;y<h;y++)for(unsigned x=0;x<w;x++){size_t at=(size_t)y*w+x,src=(size_t)((y+y0)*224u/fh)*320u+(x+x0)*320u/fw;uint32_t old=c[at],v=zt_r298_dither_sample(old,raw[src],map[src]);count+=old!=v;c[at]=v;}times[kind][4]+=zt_r213_monotonic_ns()-ts;
 ts=zt_r213_monotonic_ns();unsigned got=zt_r478_dither_scaled(d,raw,map,fw,fh,vx,vy);times[kind][5]+=zt_r213_monotonic_ns()-ts;assert(count==got&&!memcmp(c,d,(n+4)*4));
 cases[kind]++;pixels[kind]+=n;changes[kind]+=got;free(a);free(b);free(c);free(d);
}
static void synthetic(void){ZTR206WallTrace*t=calloc(1,sizeof*t);uint8_t*protect=calloc(10240,1);uint16_t*owner=calloc(320*224,2);uint32_t*raw=calloc(320*224,4),*map=calloc(320*224,4);assert(t&&protect&&owner&&raw&&map);
 for(unsigned k=0;k<128;k++){for(unsigned i=0;i<10240;i++){protect[i]=(i+k)%((k%5)?137:3)==0;t->sample[i].id=(i+k)%353==0;t->transparent[i].id=(i+k)%677==0;t->transparent_prior[i].id=(i+k)%499==0;}
 for(unsigned i=0;i<320*224;i++){owner[i]=(i+k)%((k%3)?41:2)?(uint16_t)(i%10240):UINT16_MAX;raw[i]=0xff000000u|((i*331+k*7)&0xffffff);map[i]=(i+k)%((k%4)?29:1)?0:0x1000000u|((i*791+k)&0xffffff);}
 compare(t,protect,owner,raw,map,17+k*23,11+k*13,k%65,(k*17)%145,0);}
 free(t);free(protect);free(owner);free(raw);free(map);}
int main(int argc,char**argv){assert(argc==2);synthetic();uint8_t*rom=malloc(2097152);FILE*f=fopen(argv[1],"rb");assert(rom&&f&&fread(rom,1,2097152,f)==2097152);fclose(f);
 for(unsigned env=0;env<3;env++){ZtMpSetup s;zt_mp_defaults(&s);s.enabled=1;s.humans=1;s.bots=1;s.level=env*16;s.deathmatch=0;memset(s.character,0,sizeof s.character);ZtMpMode*m=zt_mp_mode_start(rom,2097152,&s,0,0,100,1);assert(m);assert(zt_mp_mode_cheat_toggle(m,0,ZT_MP_CHEAT_INVINCIBLE));ZTR160Enhancements opt={0};opt.remove_checkerboarding=1;opt.remove_vertical_striping=1;zt_mp_mode_options(m,&opt,100,1);ZtMpCommand cmd[36]={0};
 for(unsigned j=0;j<16;j++){cmd[0].pad=j<4?0:(j%2?1:4)|16;assert(zt_mp_mode_tick(m,cmd)==1);zt_mp_mode_interpolate(m,1,.5);const uint32_t*p;unsigned w,h;assert(zt_mp_mode_frame(m,&p,&w,&h));const ZtMpRenderView*v=zt_mp_mode_view(m,0);assert(v&&v->trace_valid);unsigned vx,vy;assert(!zt_r209_find_view(&v->vdp,v->owner,&vx,&vy));compare(&v->walls,v->protect,v->owner,v->raw,v->dither_map,j%2?2560:960,j%2?1440:672,vx,vy,1);}zt_mp_mode_stop(m);}
 for(unsigned k=0;k<2;k++){printf("PASS %s %u cases, %llu pixels, %llu dither replacements; exact independent masks, RGB/alpha, counts, canaries\n",k?"retail":"synthetic",cases[k],(unsigned long long)pixels[k],(unsigned long long)changes[k]);for(unsigned j=0;j<3;j++)printf("stage %u old %.3f ms new %.3f ms\n",j,times[k][2*j]/1e6/cases[k],times[k][2*j+1]/1e6/cases[k]);}assert(changes[0]);free(rom);return 0;}
