/* Retail SP weapon snapshot and native flash-bank separation. */
#include "../src/gui_x11.c"
#include "../src/multiplayer/zt_mp_boot.h"
#include <assert.h>
static ZTR158Game g;
static uint8_t rom[2097152],layer[256*88*4],layer0[256*88*4],owners[256*88],owners0[256*88],palette[320*224],under[320*224],fg[256*80];
static uint32_t frame[320*224],canvas[652*460],expected[652*460];
static ZTNativeMenuVDP snapshot;
static unsigned count;
static void pixel(void *ctx,unsigned x,unsigned y,uint32_t c){uint32_t *buf=ctx;assert(x<652&&y<460);buf[y*652+x]=c;count++;}
static unsigned be(const uint8_t *p){return p[0]*256u+p[1];}
static void fixture(ZTR282WeaponAsset *a,const ZTR282WeaponRecord *r,unsigned bank){
 a->bank=bank;a->tile=r->tile;a->tw=r->tw;a->th=r->th;a->palette=(r->attr>>13)&3;assert(a->palette==1);
 ZTR275Image *im=&a->image;unsigned w=r->tw*8,h=r->th*8;im->w=im->art_w=w;im->h=im->art_h=h;im->ref=calloc(w*h,4);im->art=malloc(w*h*4);assert(im->ref&&im->art);
 for(unsigned y=0;y<h;y++)for(unsigned x=0;x<w;x++){
  unsigned at=bank+(r->tile+x/8*r->th+y/8)*32+y%8*4+x%8/2,ci=(rom[at]>>((x&1)?0:4))&15,c=be(snapshot.cram+32+ci*2);uint8_t *p=im->ref+4*(y*w+x),*q=im->art+4*(y*w+x);
  p[0]=((c>>1)&7)*255/7;p[1]=((c>>5)&7)*255/7;p[2]=((c>>9)&7)*255/7;p[3]=ci?255:0;q[0]=0x12;q[1]=0x34;q[2]=0x56;q[3]=255;
 }
}
int main(int argc,char **argv){assert(argc==2);FILE*f=fopen(argv[1],"rb");assert(f&&fread(rom,1,sizeof rom,f)==sizeof rom);fclose(f);
 ZTR147CharacterView *v=calloc(1,sizeof *v);assert(v);v->game=&g;v->frame=frame;v->hud_view_valid=1;v->enhancements.hd_texture_mask_set=1;v->enhancements.hd_texture_mask=ZT_HD_WEAPONS;
 XImage im={.width=652,.height=460,.bits_per_pixel=32,.bytes_per_line=652*4,.red_mask=0xff0000,.green_mask=0xff00,.blue_mask=0xff,.data=(char*)canvas};const uint32_t endian=1;im.byte_order=*(const uint8_t*)&endian?LSBFirst:MSBFirst;
 unsigned cases=0,kicks=0;uint64_t total=0,lost=0;const unsigned levels[]={0,16,32},kinds[]={8,10,12};
 for(unsigned j=0;j<3;j++){
  assert(zt_mp_boot_match(&g,rom,sizeof rom,levels[j],0));
  assert(!zt_r165_game_set_options(&g,1,1,1,1,1));unsigned slot=g.ram[0x104a],k=kinds[j];assert(slot<5);g.ram[0x1036+slot*4]=0;g.ram[0x1037+slot*4]=k;g.ram[0x1038+slot*4]=0;g.ram[0x1039+slot*4]=90;g.ram[0x1051]=rom[0x11c1c+k];
  for(unsigned t=0;t<90;t++)assert(zt_r158_game_vblank(&g,0,0)==ZT_R158_AT_VBLANK&&!g.cpu.fault);
  assert(g.ram[0x1050]==k);
  ZTR282WeaponRecord rec[80];unsigned n=0,bank=0;const unsigned banks[]={0x16cfd8,0x16c558,0x16ca98};
  for(unsigned t=0;t<120;t++){
   assert(!zt_r286_present_owned(&g,NULL,NULL,frame,320,320,224,0,v->window3d_owner,palette,under,&snapshot));
   n=zt_r282_weapon_records(&snapshot,rec);if(n&&!memcmp(snapshot.vram+0xa000,rom+banks[j],672)){bank=banks[j];break;}
   assert(zt_r158_game_vblank(&g,0,0)==ZT_R158_AT_VBLANK&&!g.cpu.fault);
  }
  if(!bank){fprintf(stderr,"no matching bank level=%u kind=%u records=%u active=%u\n",levels[j],k,n,g.ram[0x1050]);for(unsigned b=0x16c038;b<=0x16e000;b+=672){unsigned equal=0;for(unsigned i=0;i<672;i++)equal+=snapshot.vram[0xa000+i]==rom[b+i];fprintf(stderr,"bank %x equal %u\n",b,equal);}}assert(bank);
  assert(!zt_r282_weapon_layer(&snapshot,layer0,owners0));for(unsigned i=0;i<n;i++)fixture(&v->whole_hud.full_weapons[i],&rec[i],bank);v->whole_hud.loaded=v->whole_hud.full_weapon_count=n;
  unsigned colors[]={0,2,14,0xeee,0};for(unsigned c=0;c<5;c++){
   snapshot.cram[0x7e]=colors[c]>>8;snapshot.cram[0x7f]=colors[c];
   assert(!zt_r282_weapon_layer(&snapshot,layer,owners));assert(!memcmp(layer,layer0,sizeof layer)&&!memcmp(owners,owners0,sizeof owners));
   assert(!zt_r225_vdp_frame_owner(&snapshot,frame,v->window3d_owner,palette,under,320,320,224));
   unsigned world63=0;for(unsigned y=40;y<120;y++)for(unsigned x=32;x<288;x++)if(v->window3d_owner[y*320+x]!=UINT16_MAX&&palette[y*320+x]==63)world63++;assert(!world63);
   v->scenery_vdp=snapshot;g.vdp=snapshot;g.vdp.vram[0xa000]^=1; /* controlled incompatible later live bank */
   for(unsigned scale=0;scale<2;scale++){
    ZTR159Viewport vp={3,5,640+scale,448+scale};memset(canvas,0xa5,sizeof canvas);memset(expected,0xa5,sizeof expected);
    count=0;size_t n0=zt_r289_weapon_draw(&v->whole_hud,rom,sizeof rom,&snapshot,layer,owners,frame,v->window3d_owner,vp.x,vp.y,vp.width,vp.height,pixel,expected);assert(n0&&n0==count);
    uint8_t later[256*88*4],later_owner[256*88];assert(!zt_r282_weapon_layer(&g.vdp,later,later_owner));count=0;size_t old=zt_r289_weapon_draw(&v->whole_hud,rom,sizeof rom,&g.vdp,later,later_owner,frame,v->window3d_owner,vp.x,vp.y,vp.width,vp.height,pixel,canvas);assert(!old&&!count);lost+=n0;
    r273_hud_blit(v,&im,&vp);assert(v->hud_samples==n0&&!memcmp(canvas,expected,sizeof canvas));total+=n0;cases++;
    g.modern_motion.enabled=1;g.modern_kick_phase=3;v->enhancements.quick_kick=1;
    assert(r291_kick_visible(v));unsigned vx,vy;assert(!zt_r209_find_view(&snapshot,NULL,&vx,&vy)&&!zt_r297_sprite_occlusion(&snapshot,vx,vy,fg));
    memset(canvas,0xa5,sizeof canvas);memset(expected,0xa5,sizeof expected);count=0;
    zt_r297_kick_draw(&v->whole_hud,rom,sizeof rom,snapshot.cram,fg,3,vx,vy,vp.x,vp.y,vp.width,vp.height,pixel,expected);assert(count);
    g.vdp.cram[32+2*15+1]^=0x0e;r291_kick_blit(v,&im,&vp);assert(!memcmp(canvas,expected,sizeof canvas));g.vdp.cram[32+2*15+1]^=0x0e;kicks++;
   }
  }
  g.vdp=snapshot;zt_r275_hud_free(&v->whole_hud);zt_r158_game_stop(&g);printf("PASS region=%u weapon=%u bank=%x records=%u\n",levels[j],k,bank,n);fflush(stdout);
 }
 printf("PASS %u weapon blits, %u kick blits, %llu HD pixels restored (controlled stale-live-bank test); weapon layers identical across flash steps\n",cases,kicks,(unsigned long long)total);assert(total==lost);free(v);return 0;
}
