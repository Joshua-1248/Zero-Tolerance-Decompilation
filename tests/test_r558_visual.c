#define main r547_historical_main
#include "test_r547_kind8.c"
#undef main
#include "native_window3d_r176.h"
#include "native_dedither_flash_r491.h"
#include "native_destripe_r265.h"
#define N (320u*224u)
static unsigned differences(const uint32_t*a,const uint32_t*b){unsigned n=0;for(unsigned i=0;i<N;i++)n+=a[i]!=b[i];return n;}
int main(int argc,char**argv){assert(argc==2);setbuf(stdout,NULL);
 BZTFrontend*f=cold(argv[1],0),*before=malloc(sizeof *before),*scratch=calloc(1,sizeof *scratch);assert(before&&scratch);complete(f,0);for(unsigned i=0;i<32;i++)complete(f,0);
 uint32_t *a=malloc(N*4),*b=malloc(N*4),*c=malloc(N*4),*map=malloc(N*4);uint16_t *owner=malloc(N*2),*layers=malloc(N*2);assert(a&&b&&c&&map&&owner&&layers);
 ZTR160Enhancements e={0};unsigned stripe=0,dither=0,view_x=0,view_y=0;
 for(unsigned i=0;i<12;i++){
  memcpy(before,f,sizeof *f);
  assert(!zt_native_menu_vdp_frame(&f->vdp,a,320,320,224));assert(!bzt_frontend_present_frame(f,&e,b));assert(!differences(a,b));
  assert(!zt_r205_vdp_frame_owner(&f->vdp,c,owner,320,320,224));assert(!differences(a,c));assert(!zt_r209_find_view(&f->vdp,owner,&view_x,&view_y));
  e.remove_vertical_striping=1;assert(!bzt_frontend_present_frame(f,&e,b));stripe+=differences(a,b);
  for(unsigned j=0;j<N;j++){unsigned x=j%320,y=j/320;if(owner[j]>=10240||x<view_x||x>=view_x+256||y<view_y||y>=view_y+80)assert(a[j]==b[j]);}
  e.remove_vertical_striping=0;e.remove_checkerboarding=1;assert(!bzt_frontend_present_frame(f,&e,b));dither+=differences(a,b);
  zt_r491_game_dither_map(&f->vdp,a,owner,1,layers,map);for(unsigned j=0;j<N;j++)assert(b[j]==zt_r298_dither_sample(a[j],a[j],map[j]));
  e.remove_checkerboarding=0;assert(!memcmp(f,before,sizeof *f));complete(f,4);
 }
 printf("PASS 12 live poses, viewport %u,%u; stripe differences=%u, checkerboard differences=%u; foreground and authoritative state preserved\n",view_x,view_y,stripe,dither);
 /* Make a detached alternating raster fixture when the real room does not
  * contain enough alternating bands. No ROM or gameplay state modified. */
 memcpy(before,f,sizeof *f);for(unsigned j=0;j<10240;j++){unsigned col=(j/320)*4+(j&3);f->vdp.vram[0x20+j]=(col&1)?0x22:0x33;}
 f->vdp.cram[4]=0;f->vdp.cram[5]=0x66;f->vdp.cram[6]=0;f->vdp.cram[7]=0x88;
 assert(!bzt_frontend_present_frame(f,&e,a));e.remove_vertical_striping=1;assert(!bzt_frontend_present_frame(f,&e,b));unsigned synthetic=differences(a,b);printf("PASS detached striped raster changed=%u\n",synthetic);assert(synthetic||stripe);
 memcpy(f,before,sizeof *f);e.remove_checkerboarding=1;
 ZTR156ScenePose prev;unsigned heading;assert(bzt_frontend_pose(f,&prev,&heading));complete(f,4);complete(f,4);memcpy(before,f,sizeof *f);
 assert(!bzt_frontend_present_pose_enhanced(f,scratch,&prev,heading,.5,&e,a));assert(!memcmp(f,before,sizeof *f));assert(!bzt_frontend_present_pose(f,scratch,&prev,heading,.5,b));printf("PASS enhanced detached interpolation differences=%u; live state identical\n",differences(a,b));
 assert(!bzt_frontend_present_frame(f,&e,a));assert(!memcmp(f,before,sizeof *f));
 free(a);free(b);free(c);free(map);free(owner);free(layers);free(before);free(scratch);close_f(f);return 0;
}
