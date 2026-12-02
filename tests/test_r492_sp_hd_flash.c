/* Direct production SP HUD blit on an in-memory XImage. */
#include "../src/gui_x11.c"
#include "../src/multiplayer/zt_mp_boot.h"
#include <assert.h>
static ZTR158Game g;
static ZTNativeMenuVDP displayed;
static uint8_t rom[2097152],mask[320*224],palette[320*224],under[320*224];
static uint16_t owners[320*224],layers[320*224];
static uint32_t neutral[320*224],live[320*224],map[320*224],canvas[652*460];
static unsigned writes;
static void count_pixel(void *ctx,unsigned x,unsigned y,uint32_t c){(void)ctx;(void)x;(void)y;(void)c;writes++;}
static void rgba(uint8_t *p,uint32_t c){p[0]=c>>16;p[1]=c>>8;p[2]=c;p[3]=255;}
static void fixture(uint8_t **ref,uint8_t **art,unsigned x,unsigned y,unsigned w,unsigned h,uint32_t color){
 *ref=malloc(w*h*4);*art=malloc(w*h*4);assert(*ref&&*art);
 for(unsigned j=0;j<h;j++)for(unsigned i=0;i<w;i++){unsigned k=4*(j*w+i);rgba(*ref+k,neutral[(y+j)*320+x+i]);rgba(*art+k,color);}
}
int main(int argc,char **argv){
 assert(argc==2);FILE *f=fopen(argv[1],"rb");assert(f&&fread(rom,1,sizeof rom,f)==sizeof rom);fclose(f);
 ZTR147CharacterView *v=calloc(1,sizeof *v);assert(v);v->game=&g;v->frame=malloc(sizeof live);assert(v->frame);v->hud_view_valid=1;v->enhancements.hd_texture_mask_set=1;v->enhancements.hd_texture_mask=ZT_HD_HUD;
 XImage im={.width=652,.height=460,.bits_per_pixel=32,.bytes_per_line=652*4,.red_mask=0xff0000,.green_mask=0xff00,.blue_mask=0xff,.data=(char*)canvas};const uint32_t endian=1;im.byte_order=*(const uint8_t*)&endian?LSBFirst:MSBFirst;
 const unsigned levels[]={0,16,32,16,16,16,16},chars[]={0,0,0,1,2,3,4},colors[]={0,2,6,14,0xeee,0};
 uint64_t old_lost=0,protected=0,enhanced=0;unsigned cases=0;
 for(unsigned j=0;j<7;j++){
  assert(zt_mp_boot_match(&g,rom,sizeof rom,levels[j],chars[j]));g.vdp.cram[0x7e]=g.vdp.cram[0x7f]=0;
  assert(!zt_r286_present_owned(&g,NULL,NULL,neutral,320,320,224,0,owners,palette,under,&displayed));
  assert(!zt_r491_dither_layers(&displayed,layers,mask));assert(!zt_r209_find_view(&displayed,owners,&v->hud_vx,&v->hud_vy));
  unsigned pick=ZT_R274_COMPONENTS;
  for(unsigned i=0;i<ZT_R274_COMPONENTS;i++){
   const ZTR274HudRegion *r=&zt_r274_regions[i];if(!r->atomic||r->y>=40)continue;
   unsigned n=0;for(unsigned y=0;y<r->h;y++)for(unsigned x=0;x<r->w;x++)n+=!!mask[(r->y+y)*320+r->x+x];
   if(n&&n<r->w*r->h){pick=i;break;}
  }
  assert(pick<ZT_R274_COMPONENTS);const ZTR274HudRegion *r=&zt_r274_regions[pick];
  ZTR274HudVariant *a=&v->hd_hud.variants[pick][0];a->art_w=r->w;a->art_h=r->h;a->changed_cells[0]=1;v->hd_hud.loaded=1;fixture(&a->reference,&a->art,r->x,r->y,r->w,r->h,0x123456);
  ZTR275Image *b=&v->whole_hud.fixed[1];b->w=b->art_w=100;b->h=b->art_h=96;v->whole_hud.loaded=1;fixture(&b->ref,&b->art,0,128,100,96,0x654321);
  for(unsigned k=0;k<6;k++){
   unsigned c=colors[k];g.vdp.cram[0x7e]=c>>8;g.vdp.cram[0x7f]=c;
   assert(!zt_r286_present_owned(&g,NULL,NULL,live,320,320,224,0,owners,palette,under,&displayed));assert(!zt_r491_dither_layers(&displayed,layers,mask));
   v->scenery_vdp=displayed;memcpy(v->frame,live,sizeof live);
   /* Snapshot and live palette disagree deliberately. */
   g.vdp.cram[0x7e]=0;g.vdp.cram[0x7f]=c?0:14;
   for(unsigned mode=0;mode<2;mode++)for(unsigned scale=0;scale<2;scale++){
    ZTR159Viewport vp={.x=3,.y=5,.width=640+scale,.height=448+scale};v->enhancements.remove_checkerboarding=mode;
    if(mode)zt_r491_game_dither_map(&displayed,live,owners,1,layers,map);else memset(map,0,sizeof map);
    memset(canvas,0xa5,sizeof canvas);uint64_t exp=0,keep=0,atomic_exp=0;
    for(unsigned y=0;y<vp.height;y++)for(unsigned x=0;x<vp.width;x++){
     unsigned nx=x*320/vp.width,ny=y*224/vp.height,i=ny*320+nx;canvas[(y+vp.y)*652+x+vp.x]=zt_r298_dither_sample(live[i],live[i],map[i])&0xffffff;
     int atomic=nx>=r->x&&nx<r->x+r->w&&ny>=r->y&&ny<r->y+r->h;
     if(atomic||(nx<100&&ny>=128)){if(c&&mask[i])keep++;else {exp++;atomic_exp+=atomic;}}
    }
    writes=0;size_t old=zt_r274_hud_draw(&v->hd_hud,live,v->hud_vx,v->hud_vy,vp.x,vp.y,vp.width,vp.height,count_pixel,NULL);
    assert(old==writes);if(c){assert(!old&&atomic_exp);old_lost+=atomic_exp;}else assert(old==atomic_exp);
    r273_hud_blit(v,&im,&vp);assert(v->hud_samples==exp);
    for(unsigned y=0;y<vp.height;y++)for(unsigned x=0;x<vp.width;x++){
     unsigned nx=x*320/vp.width,ny=y*224/vp.height,i=ny*320+nx;int atomic=nx>=r->x&&nx<r->x+r->w&&ny>=r->y&&ny<r->y+r->h;
     uint32_t expected=zt_r298_dither_sample(live[i],live[i],map[i])&0xffffff;
     if(c&&mask[i]){if(atomic||(nx<100&&ny>=128))assert(expected==(live[i]&0xffffff));}
     else if(atomic)expected=0x123456;else if(nx<100&&ny>=128)expected=0x654321;
     assert((canvas[(y+vp.y)*652+x+vp.x]&0xffffff)==expected);
    }
    assert(canvas[0]==0xa5a5a5a5);if(c){assert(keep&&exp);protected+=keep;enhanced+=exp;}cases++;
   }
  }
  v->scenery_vdp=displayed;v->scenery_vdp.reg[12]|=8;v->scenery_vdp.cram[0x7f]=14;writes=0;
  assert(!zt_r492_hud_draw(&v->hd_hud,&v->whole_hud,rom,sizeof rom,&v->scenery_vdp,live,v->hud_vx,v->hud_vy,3,5,641,449,count_pixel,NULL)&&!writes);
  zt_r274_hud_free(&v->hd_hud);zt_r275_hud_free(&v->whole_hud);zt_r158_game_stop(&g);printf("PASS level=%u char=%u atomic=%s\n",levels[j],chars[j],r->name);fflush(stdout);
 }
 printf("PASS %u production SP blits: %llu old lost atomic pixels, %llu native flash pixels preserved, %llu unaffected enhanced pixels during flashes\n",cases,(unsigned long long)old_lost,(unsigned long long)protected,(unsigned long long)enhanced);free(v->frame);free(v);return 0;
}
