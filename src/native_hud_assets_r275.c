#include "native_hud_assets_r275.h"
#include "native_quick_kick_r291.h"
#include <png.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
const char *const zt_r275_item_names[ZT_R275_ITEMS]={"01_bio_scanner","02_mine","03_bulletproof_vest","04_fire_extinguisher","05_fireproof_suit","06_flashlight","07_hand_grenade","08_handgun","09_night_vision","10_laser_aimed_gun","11_rocket_launcher","12_shotgun","13_flamethrower","14_pulse_laser"};
typedef struct {const char *name;unsigned x,y,w,h;int atomic;} Region;
/* Cards are drawn before portraits, so an optional portrait can supersede the card. */
static const Region regions[ZT_R275_FIXED]={
 {"frame/chassis",0,0,320,224,0},{"radio/complete_panel",0,128,100,96,0},{"automap/complete_bezel",100,128,92,96,0},
 {"cards/00_satoe_ishii",192,128,128,96,1},{"cards/01_scott_haile",192,128,128,96,1},{"cards/02_justin_wolf",192,128,128,96,1},{"cards/03_tony_ramos",192,128,128,96,1},{"cards/04_thomas_gjoerup",192,128,128,96,1},
 {"portraits/00_satoe_ishii",196,132,48,64,1},{"portraits/01_scott_haile",196,132,48,64,1},{"portraits/02_justin_wolf",196,132,48,64,1},{"portraits/03_tony_ramos",196,132,48,64,1},{"portraits/04_thomas_gjoerup",196,132,48,64,1}};
/* Replacement dimensions are independent of native geometry, including
   atlases. Original references must still retain their exact native layout. */
static uint8_t *loadpng(const char *path,unsigned w,unsigned h,unsigned *scale,unsigned *aw,unsigned *ah,int ref,size_t budget){
 png_image im={.version=PNG_IMAGE_VERSION};if(!png_image_begin_read_from_file(&im,path)){png_image_free(&im);return NULL;}
 unsigned s=im.width/w;int aligned=s&&im.width==w*s&&im.height==h*s;
 if(!im.width||!im.height||im.width>budget/4/im.height||(ref&&(!aligned||s!=1))){
  fprintf(stderr,"HD HUD: rejected %s (%ux%u; %s)\n",path,im.width,im.height,ref?"invalid native reference dimensions":"decoded image exceeds remaining memory budget");png_image_free(&im);return NULL;
 }
 im.format=PNG_FORMAT_RGBA;uint8_t *p=malloc(PNG_IMAGE_SIZE(im));if(!p||!png_image_finish_read(&im,NULL,p,0,NULL)){fprintf(stderr,"HD HUD: cannot decode %s: %s\n",path,im.message);free(p);png_image_free(&im);return NULL;}
 *scale=aligned?s:0;*aw=im.width;*ah=im.height;png_image_free(&im);return p;
}
static void clear(ZTR275Image *a){free(a->art);free(a->ref);memset(a,0,sizeof *a);}
void zt_r275_hud_free(ZTR275Hud *h){if(!h)return;for(unsigned i=0;i<ZT_R275_ITEMS;i++)clear(&h->items[i]);for(unsigned i=0;i<ZT_R275_FIXED;i++)clear(&h->fixed[i]);clear(&h->quantity);clear(&h->status_font);clear(&h->radio_font);for(unsigned i=0;i<ZT_R279_WEAPONS;i++)clear(&h->weapons[i]);for(unsigned i=0;i<ZT_R282_WEAPONS;i++)clear(&h->full_weapons[i].image);h->loaded=h->weapon_count=h->full_weapon_count=0;}
static int edit(const ZTR275Image *a){for(unsigned y=0;y<a->art_h;y++)for(unsigned x=0;x<a->art_w;x++){const uint8_t *p=a->art+4u*((size_t)y*a->art_w+x),*q=a->ref+4u*(((uint64_t)y*a->h/a->art_h)*a->w+(uint64_t)x*a->w/a->art_w);if(q[3]==255&&p[3]&&memcmp(p,q,3))return 1;}return 0;}
static int load(ZTR275Image *a,const char *dir,const char *name,unsigned w,unsigned h,size_t *used){
 char p[4096];unsigned s,rw,rh;size_t limit=512u*1024u*1024u;
 int n=snprintf(p,sizeof p,"%s/%s.png",dir,name);if(n<0||(size_t)n>=sizeof p)return 0;
 FILE *exists=fopen(p,"rb");if(!exists)return 0;fclose(exists);
 size_t refs=(size_t)w*h*4u;if(refs>limit-*used){fprintf(stderr,"HD HUD: decoded pack budget exhausted before %s\n",p);return 0;}
 a->art=loadpng(p,w,h,&a->scale,&a->art_w,&a->art_h,0,limit-*used-refs);a->w=w;a->h=h;
 if(!a->art){fprintf(stderr,"HD HUD: artwork not loaded: %s\n",p);clear(a);return 0;}
 n=snprintf(p,sizeof p,"%s/reference/%s.png",dir,name);if(n<0||(size_t)n>=sizeof p){clear(a);return 0;}
 a->ref=loadpng(p,w,h,&s,&rw,&rh,1,refs);if(!a->ref){fprintf(stderr,"HD HUD: missing/invalid original reference: %s\n",p);clear(a);return 0;}
 if(!edit(a)){clear(a);return 0;}
 *used+=refs+(size_t)a->art_w*a->art_h*4u;
 fprintf(stderr,"HD HUD: loaded %s (%ux%u -> %ux%u native layout%s)\n",name,a->art_w,a->art_h,w,h,(uint64_t)a->art_w*h!=(uint64_t)a->art_h*w?"; aspect fitted to slot":"");return 1;
}
int zt_r288_hud_load(ZTR275Hud *h,const char *dir,int hud,int weapons){if(!h||!dir)return -1;zt_r275_hud_free(h);size_t used=0;char name[128];
 if(hud){
 for(unsigned i=0;i<ZT_R275_ITEMS;i++){snprintf(name,sizeof name,"inventory/%s",zt_r275_item_names[i]);h->loaded+=(unsigned)load(&h->items[i],dir,name,32,32,&used);}
 for(unsigned i=0;i<ZT_R275_FIXED;i++)h->loaded+=(unsigned)load(&h->fixed[i],dir,regions[i].name,regions[i].w,regions[i].h,&used);
 h->loaded+=(unsigned)load(&h->quantity,dir,"fonts/inventory_quantity",40,6,&used);
 h->loaded+=(unsigned)load(&h->status_font,dir,"fonts/status_numbers",80,48,&used);
 h->loaded+=(unsigned)load(&h->radio_font,dir,"fonts/radio_text",80,32,&used);
 }
 if(weapons){
 /* Manifest lists whole captured frames, not user-defined screen regions. */
 char path[4096];int k=snprintf(path,sizeof path,"%s/weapons/frames.txt",dir);
 FILE *list=k>=0&&(size_t)k<sizeof path?fopen(path,"r"):NULL;
 if(list){char line[256];unsigned entries=0;
  while(entries<ZT_R279_WEAPONS&&fgets(line,sizeof line,list)){
   char id[80],extra;unsigned w0,h0;if(sscanf(line,"%79[A-Za-z0-9_] %u %u %c",id,&w0,&h0,&extra)!=3||!w0||!h0||w0>256||h0>88)continue;
   entries++;snprintf(name,sizeof name,"weapons/%s",id);
   if(load(&h->weapons[h->weapon_count],dir,name,w0,h0,&used)){h->weapon_count++;h->loaded++;}
  }fclose(list);
 }
 /* Full native sprite records are independent of their visible crop and placement. */
 k=snprintf(path,sizeof path,"%s/weapons_full/frames.txt",dir);
 list=k>=0&&(size_t)k<sizeof path?fopen(path,"r"):NULL;
 if(list){char line[256];unsigned entries=0;
  while(entries<ZT_R282_WEAPONS&&fgets(line,sizeof line,list)){
   char id[80],extra;unsigned bank,tile,tw,th,pal;
   if(sscanf(line,"%79[A-Za-z0-9_] %x %u %u %u %u %c",id,&bank,&tile,&tw,&th,&pal,&extra)!=6||tile>=21||!tw||tw>4||!th||th>4||tw*th>21-tile||pal>3)continue;
   entries++;snprintf(name,sizeof name,"weapons_full/%s",id);
   ZTR282WeaponAsset *a=&h->full_weapons[h->full_weapon_count];
   if(load(&a->image,dir,name,tw*8,th*8,&used)){a->bank=bank;a->tile=tile;a->tw=tw;a->th=th;a->palette=pal;h->full_weapon_count++;h->loaded++;}
  }fclose(list);
 }
 }
 return h->loaded?0:-1;}
int zt_r275_hud_load(ZTR275Hud *h,const char *dir){return zt_r288_hud_load(h,dir,1,1);}
static unsigned be16(const uint8_t *p){return (unsigned)p[0]*256u+p[1];}
static uint32_t be32(const uint8_t *p){return (uint32_t)be16(p)<<16|be16(p+2);}
static uint32_t palette(const ZTNativeMenuVDP *v,unsigned idx){unsigned c=be16(v->cram+idx*2);return (((c>>1)&7)*255/7)<<16|(((c>>5)&7)*255/7)<<8|(((c>>9)&7)*255/7);}
static uint32_t rgb(const uint8_t *p){return (uint32_t)p[0]<<16|(uint32_t)p[1]<<8|p[2];}
static unsigned ceil_at(unsigned x,unsigned w,unsigned n){return (unsigned)(((uint64_t)x*w+n-1)/n);}
static int world(unsigned x,unsigned y,unsigned vx,unsigned vy){return x>=vx&&x<vx+256&&y>=vy&&y<vy+80;}
/* Per-native-pixel coverage is based on the verified live original, not the PNG rectangle. */
static size_t draw_region(const ZTR275Image *a,const uint32_t *f,const uint8_t *mask,unsigned source_x,unsigned source_y,unsigned region_w,unsigned region_h,unsigned rx,unsigned ry,unsigned vx,unsigned vy,unsigned x0,unsigned y0,unsigned w,unsigned h,ZTR274HudPixel put,void *ctx){
 size_t count=0;unsigned aw=a->art_w,ah=a->art_h;
 /* Partition arbitrary atlas sizes into integer source rectangles. For very
    small images adjacent logical cells may intentionally share a texel. */
 unsigned ax0=(unsigned)((uint64_t)source_x*aw/a->w),ax1=(unsigned)((uint64_t)(source_x+region_w)*aw/a->w);
 unsigned ay0=(unsigned)((uint64_t)source_y*ah/a->h),ay1=(unsigned)((uint64_t)(source_y+region_h)*ah/a->h);
 if(ax1==ax0)ax1=ax0+1;
 if(ay1==ay0)ay1=ay0+1;
 for(unsigned j=ceil_at(ry,h,224);j<ceil_at(ry+region_h,h,224);j++){
  unsigned ny=(unsigned)((uint64_t)j*224/h),sy=ay0+(unsigned)(((uint64_t)j*224-(uint64_t)ry*h)*(ay1-ay0)/((uint64_t)h*region_h));
  for(unsigned i=ceil_at(rx,w,320);i<ceil_at(rx+region_w,w,320);i++){
   unsigned nx=(unsigned)((uint64_t)i*320/w),sx=ax0+(unsigned)(((uint64_t)i*320-(uint64_t)rx*w)*(ax1-ax0)/((uint64_t)w*region_w));
   if(world(nx,ny,vx,vy)||!mask[(ny-ry)*region_w+nx-rx])continue;
   const uint8_t *p=a->art+4u*((size_t)sy*aw+sx);unsigned alpha=p[3];if(!alpha)continue;
   uint32_t c=rgb(p),bg=f[ny*320+nx];if(alpha!=255){uint32_t b=0;for(unsigned k=0;k<24;k+=8)b|=((((c>>k)&255)*alpha+((bg>>k)&255)*(255-alpha)+127)/255)<<k;c=b;}
   put(ctx,x0+i,y0+j,c);count++;
  }
 }return count;
}
static size_t draw(const ZTR275Image *a,const uint32_t *f,const uint8_t *mask,unsigned rx,unsigned ry,unsigned vx,unsigned vy,unsigned x0,unsigned y0,unsigned w,unsigned h,ZTR274HudPixel put,void *ctx){
 return draw_region(a,f,mask,0,0,a->w,a->h,rx,ry,vx,vy,x0,y0,w,h,put,ctx);
}
/* $1DF54 writes two 4x6 glyphs into bytes 104..127 of the slot.
   Recognize actual bytes, not a guessed quantity or a screen color alone.
   Blank/unknown halves remain native, including original out-of-range tens. */
#define QUANTITY_ROM 0x15a06eu
static int quantity_digit(const uint8_t *rom,const uint8_t *live,unsigned lane){
 for(unsigned d=0;d<10;d++){
  const uint8_t *g=rom+QUANTITY_ROM+(d/2)*24+(d%2)*2;
  unsigned y;for(y=0;y<6;y++)if(memcmp(live+104+y*4+lane*2,g+y*4,2))break;
  if(y==6)return (int)d;
 }return -1;
}
static size_t draw_quantity(const ZTR275Image *a,const uint8_t *rom,size_t len,const ZTNativeMenuVDP *v,const uint8_t *live,const uint32_t *f,unsigned rx,unsigned ry,unsigned vx,unsigned vy,unsigned x0,unsigned y0,unsigned w,unsigned h,ZTR274HudPixel put,void *ctx){
 if(!a->art||len<QUANTITY_ROM+120)return 0;
 size_t count=0;uint8_t mask[24];
 for(unsigned lane=0;lane<2;lane++){
  int d=quantity_digit(rom,live,lane);if(d<0)continue;
  unsigned gx=(unsigned)d*4;
  for(unsigned y=0;y<6;y++)for(unsigned x=0;x<4;x++){
   unsigned ix=(live[104+y*4+lane*2+x/2]>>(x%2?0:4))&15;
   const uint8_t *p=a->ref+4*(y*40+gx+x);uint32_t col=palette(v,48+ix);
   mask[y*4+x]=(uint8_t)(ix&&p[3]==255&&rgb(p)==col&&(f[(ry+26+y)*320+rx+lane*4+x]&0xffffffu)==col);
  }
  count+=draw_region(a,f,mask,gx,0,4,6,rx+lane*4,ry+26,vx,vy,x0,y0,w,h,put,ctx);
 }return count;
}
/* Original left display: $2B16 uploads the full 40-tile font bank;
   decimal digits are entries 26..35. Right display: $D98E uses ten
   32-byte masks at $16E618, ORed with one of five alternating colors.
   Read actual unscrolled plane-B tile words and verify all 32 bytes. */
#define STATUS_RIGHT_ROM 0x16e618u
#define STATUS_LEFT_ROM 0x16ea98u
static const unsigned status_colors[5]={0x55,0x65,0x66,0x76,0x77};
static size_t draw_status(const ZTR275Image *a,const uint8_t *rom,size_t len,const ZTNativeMenuVDP *v,const uint32_t *f,unsigned vx,unsigned vy,unsigned x0,unsigned y0,unsigned w,unsigned h,ZTR274HudPixel put,void *ctx){
 if(!a->art||len<STATUS_LEFT_ROM+320||!(v->reg[12]&1)||!(v->reg[1]&0x40)||(v->reg[12]&14u)||(v->reg[11]&7u)||((v->reg[16]&3u)!=1u))return 0;
 unsigned scroll=(v->reg[13]&63u)<<10;
 if(be16(v->vram+((scroll+2)&65535u))|| (be16(v->vsram+2)&2047u))return 0;
 unsigned base=(v->reg[4]&7u)<<13; size_t count=0;
 static const unsigned columns[4]={1,2,37,38};
 for(unsigned i=0;i<4;i++){
  unsigned col=columns[i],rx=col*8,ry=72,at=be16(v->vram+((base+2*(9*64+col))&65535u));
  if((at&0xf800u)!=0xe000u)continue;
  const uint8_t *live=v->vram+(at&2047u)*32;int digit=-1,row=-1;
  for(unsigned r=i<2?0u:1u;r<(i<2?1u:6u);r++)for(unsigned d=0;d<10;d++){
   const uint8_t *g=rom+(r?STATUS_RIGHT_ROM:STATUS_LEFT_ROM)+32*d;unsigned j;
   for(j=0;j<32;j++){
    unsigned m=r?status_colors[r-1]:0;
    if((j/4)&1)m=((m<<4)|(m>>4))&255u;
    if(live[j]!=(g[j]|m))break;
   }
   if(j==32){digit=(int)d;row=(int)r;}
  }
  if(digit<0)continue;
  unsigned gx=(unsigned)digit*8,gy=(unsigned)row*8;
  uint8_t mask[64];
  for(unsigned y=0;y<8;y++)for(unsigned x=0;x<8;x++){
   unsigned ix=(live[y*4+x/2]>>(x%2?0:4))&15;
   const uint8_t *p=a->ref+4*((gy+y)*80+gx+x);uint32_t c=palette(v,48+ix);
   mask[y*8+x]=(uint8_t)(ix!=15&&ix!=0&&p[3]==255&&rgb(p)==c&&(f[(ry+y)*320+rx+x]&0xffffffu)==c);
  }
  count+=draw_region(a,f,mask,gx,gy,8,8,rx,ry,vx,vy,x0,y0,w,h,put,ctx);
 }return count;
}
/* R278: radio messages use the original 40-glyph bank uploaded at $2B16.
   The tile number disambiguates identical glyph bitmaps; compare ROM bytes
   and the composed frame before submitting any original foreground pixels. */
#define RADIO_ROM 0x16e758u
static size_t draw_radio(const ZTR275Image *a,const uint8_t *rom,size_t len,const ZTNativeMenuVDP *v,const uint32_t *f,unsigned vx,unsigned vy,unsigned x0,unsigned y0,unsigned w,unsigned h,ZTR274HudPixel put,void *ctx){
 if(!a->art||len<RADIO_ROM+40*32||!(v->reg[12]&1)||!(v->reg[1]&0x40)||(v->reg[12]&14u)||(v->reg[11]&7u)||((v->reg[16]&3u)!=1u))return 0;
 unsigned scroll=(v->reg[13]&63u)<<10;
 if(be16(v->vram+((scroll+2)&65535u))||(be16(v->vsram+2)&2047u))return 0;
 unsigned base=(v->reg[4]&7u)<<13;size_t count=0;
 for(unsigned row=20;row<24;row++)for(unsigned col=2;col<11;col++){
  unsigned at=be16(v->vram+((base+2*(row*64+col))&65535u)),tile=at&2047u;
  if((at&0xf800u)!=0xe000u||tile<0x574u||tile>=0x59cu)continue;
  unsigned glyph=tile-0x574u,gx=(glyph%10)*8,gy=(glyph/10)*8;
  const uint8_t *live=v->vram+tile*32;
  if(memcmp(live,rom+RADIO_ROM+glyph*32,32))continue;
  uint8_t mask[64];unsigned rx=col*8,ry=row*8;
  for(unsigned y=0;y<8;y++)for(unsigned x=0;x<8;x++){
   unsigned ix=(live[y*4+x/2]>>(x%2?0:4))&15;
   const uint8_t *p=a->ref+4*((gy+y)*80+gx+x);uint32_t c=palette(v,48+ix);
   mask[y*8+x]=(uint8_t)(ix==7&&p[3]==255&&rgb(p)==c&&(f[(ry+y)*320+rx+x]&0xffffffu)==c);
  }
  count+=draw_region(a,f,mask,gx,gy,8,8,rx,ry,vx,vy,x0,y0,w,h,put,ctx);
 }
 return count;
}
static const unsigned slot_x[5]={40,88,144,200,248};
static int is_slot(unsigned x,unsigned y){if(y!=3)return 0;for(unsigned i=0;i<5;i++)if(x==slot_x[i])return 1;return 0;}
size_t zt_r275_hud_draw(const ZTR275Hud *h,const uint8_t *rom,size_t len,const ZTNativeMenuVDP *v,const uint32_t *f,unsigned vx,unsigned vy,unsigned x0,unsigned y0,unsigned w,unsigned height,ZTR274HudPixel put,void *ctx){
 if(!h||!h->loaded||!v||!rom||len<0x10b00||!f||!put||vx>64||vy>144||!w||!height||w>8192||height>8192||x0>8192-w||y0>8192-height)return 0;
 size_t count=0;uint8_t mask[320*224];
 for(unsigned i=0;i<ZT_R275_FIXED;i++){
  const Region *r=&regions[i];const ZTR275Image *a=&h->fixed[i];if(!a->art)continue;int mismatch=0;
  for(unsigned y=0;y<r->h;y++)for(unsigned x=0;x<r->w;x++){unsigned off=y*r->w+x;const uint8_t *p=a->ref+4u*off;int same=p[3]==255&&(f[(r->y+y)*320+r->x+x]&0xffffffu)==rgb(p);mask[off]=(uint8_t)same;if(p[3]==255&&!same)mismatch=1;}
  if(!r->atomic||!mismatch)count+=draw(a,f,mask,r->x,r->y,vx,vy,x0,y0,w,height,put,ctx);
 }
 count+=draw_status(&h->status_font,rom,len,v,f,vx,vy,x0,y0,w,height,put,ctx);
 count+=draw_radio(&h->radio_font,rom,len,v,f,vx,vy,x0,y0,w,height,put,ctx);
 /* Follow live hardware sprite links. Recognize inventory item by exact ROM
    bytes outside the six rows occupied by the original numeric field. */
 if(!(v->reg[12]&1)||!(v->reg[1]&0x40))return count;
 unsigned base=(v->reg[5]&0x7eu)<<9,idx=0;uint8_t seen[80]={0};
 for(unsigned n=0;n<80&&idx<80&&!seen[idx];n++){
  seen[idx]=1;const uint8_t *sat=v->vram+base+8*idx,*yl=v->sat_cache_live?v->sat_cache[idx]:sat;
  unsigned y=(be16(yl)&511),x=(be16(sat+6)&511),sl=be16(yl+2),at=be16(sat+4);idx=sl&127;
  if(x>=128&&y>=128&&is_slot(x-128,y-128)&&((sl>>8)&15)==15&&(at&0x7800u)==0x6000u){
   unsigned addr=(at&2047)*32;if(addr<=65536-512){const uint8_t *live=v->vram+addr;
    for(unsigned k=0;k<ZT_R275_ITEMS;k++){
     const ZTR275Image *a=&h->items[k];if(!a->art&&!h->quantity.art)continue;uint32_t off=be32(rom+0x10ac8+4*k);
     if(off>len||len-off<512||memcmp(live,rom+off,104)||memcmp(live+128,rom+off+128,384))continue;
     if(a->art){
     for(unsigned yy=0;yy<32;yy++)for(unsigned xx=0;xx<32;xx++){
      unsigned b=(xx/8*4+yy/8)*32+(yy%8)*4+xx%8/2,ix=(live[b]>>(xx%2?0:4))&15;
      const uint8_t *p=a->ref+4u*(yy*32+xx);uint32_t col=palette(v,48+ix);
      mask[yy*32+xx]=(uint8_t)(ix&&(b<104||b>=128)&&p[3]==255&&rgb(p)==col&&(f[(y-128+yy)*320+x-128+xx]&0xffffffu)==col);
     }
     count+=draw(a,f,mask,x-128,y-128,vx,vy,x0,y0,w,height,put,ctx);}
     count+=draw_quantity(&h->quantity,rom,len,v,live,f,x-128,y-128,vx,vy,x0,y0,w,height,put,ctx);break;
    }
   }
  }
  if(!idx)break;
 }return count;
}

/* R279: match an entire visible sprite frame, independent of its absolute
 * placement. Never draw on a native background cell or a raster-owned cell.
 * The live frame and actual VDP sprite layer must also agree in RGB. */
size_t zt_r279_weapon_draw(const ZTR275Hud *h,const uint8_t *layer,const uint32_t *f,const uint16_t *owner,unsigned x0,unsigned y0,unsigned w,unsigned height,ZTR274HudPixel put,void *ctx){
 if(!h||!h->weapon_count||!layer||!f||!owner||!put||!w||!height||w>8192||height>8192||x0>8192-w||y0>8192-height)return 0;
 unsigned left=256,top=88,right=0,bottom=0;
 for(unsigned y=0;y<88;y++)for(unsigned x=0;x<256;x++)if(layer[4u*(y*256+x)+3]){if(x<left)left=x;if(y<top)top=y;if(x+1>right)right=x+1;if(y+1>bottom)bottom=y+1;}
 if(left>=right||top>=bottom)return 0;
 unsigned rw=right-left,rh=bottom-top,rx=left+32,ry=top+40;
 for(unsigned k=0;k<h->weapon_count;k++){
  const ZTR275Image *a=&h->weapons[k];if(!a->art||a->w!=rw||a->h!=rh)continue;
  unsigned row=0;for(;row<rh;row++)if(memcmp(a->ref+4u*row*rw,layer+4u*((top+row)*256+left),4u*rw))break;
  if(row!=rh)continue;
  size_t count=0;
  for(unsigned j=ceil_at(ry,height,224);j<ceil_at(ry+rh,height,224);j++){
   unsigned ny=(unsigned)((uint64_t)j*224/height),sy=(unsigned)(((uint64_t)j*224-(uint64_t)ry*height)*a->art_h/((uint64_t)height*rh));
   for(unsigned i=ceil_at(rx,w,320);i<ceil_at(rx+rw,w,320);i++){
    unsigned nx=(unsigned)((uint64_t)i*320/w),sx=(unsigned)(((uint64_t)i*320-(uint64_t)rx*w)*a->art_w/((uint64_t)w*rw));
    const uint8_t *r=a->ref+4u*((ny-ry)*rw+nx-rx);unsigned pos=ny*320+nx;
    if(r[3]!=255||owner[pos]!=UINT16_MAX||(f[pos]&0xffffffu)!=rgb(r))continue;
    const uint8_t *p=a->art+4u*((size_t)sy*a->art_w+sx);unsigned alpha=p[3];if(!alpha)continue;
    uint32_t c=rgb(p);if(alpha<255){uint32_t bg=f[pos],out=0;for(unsigned b=0;b<24;b+=8)out|=((((c>>b)&255u)*alpha+((bg>>b)&255u)*(255u-alpha)+127u)/255u)<<b;c=out;}
    put(ctx,x0+i,y0+j,c);count++;
   }
  }return count;
 }return 0;
}

/* Full authored sprite replacement. Match the actual ROM bank and native
 * SAT shape, not a screen crop. Hardware flip bits select source coordinates;
 * only the original winning sprite entry may paint a host pixel. */
static size_t draw_full_weapon(int *matched,const ZTR275Hud *h,const uint8_t *rom,size_t rom_len,const ZTNativeMenuVDP *v,const uint8_t *layer,const uint8_t *owners,const uint32_t *f,const uint16_t *owner,unsigned x0,unsigned y0,unsigned w,unsigned height,ZTR274HudPixel put,void *ctx){
 if(!h||!h->full_weapon_count||!rom||!v||!layer||!owners||!f||!owner||!put||!w||!height||w>8192||height>8192||x0>8192-w||y0>8192-height)return 0;
 ZTR282WeaponRecord rec[80];unsigned n=zt_r282_weapon_records(v,rec);size_t count=0;
 for(unsigned k=0;k<n;k++){
  const ZTR282WeaponRecord *r=&rec[k];unsigned rw=r->tw*8,rh=r->th*8,pal=(r->attr>>13)&3;
  int l=r->x>32?r->x:32,t=r->y>40?r->y:40,rr=r->x+(int)rw,b=r->y+(int)rh;
  if(rr>288)rr=288;
  if(b>128)b=128;
  if(l>=rr||t>=b)continue;
  const ZTR275Image *a=NULL;
  for(unsigned z=0;z<h->full_weapon_count;z++){
   const ZTR282WeaponAsset *s=&h->full_weapons[z];
   if(s->tile!=r->tile||s->tw!=r->tw||s->th!=r->th||s->palette!=pal||s->bank>rom_len||rom_len-s->bank<672||memcmp(v->vram+0xa000,rom+s->bank,672))continue;
   /* A stale or edited native reference must not identify unrelated art. */
   unsigned ok=1;
   for(unsigned y=0;y<rh&&ok;y++)for(unsigned x=0;x<rw;x++){
    unsigned at=s->bank+(s->tile+(x/8)*s->th+y/8)*32+(y%8)*4+(x%8)/2;
    unsigned ci=(rom[at]>>((x&1)?0:4))&15;
    const uint8_t *p=s->image.ref+4u*(y*rw+x);
    if((p[3]!=0)!=(ci!=0)||(ci&&(p[3]!=255||rgb(p)!=palette(v,pal*16+ci)))){ok=0;break;}
   }
   if(ok){a=&s->image;break;}
  }
  if(!a)continue;
  if(matched)*matched=1;
  for(unsigned j=ceil_at((unsigned)t,height,224);j<ceil_at((unsigned)b,height,224);j++){
   unsigned ny=(unsigned)((uint64_t)j*224/height),oy=(unsigned)((int)ny-r->y),sy=(unsigned)(((int64_t)j*224-(int64_t)r->y*height)*a->art_h/((uint64_t)height*rh));
   if(r->attr&0x1000){oy=rh-1-oy;sy=a->art_h-1-sy;}
   for(unsigned i=ceil_at((unsigned)l,w,320);i<ceil_at((unsigned)rr,w,320);i++){
    unsigned nx=(unsigned)((uint64_t)i*320/w),ox=(unsigned)((int)nx-r->x),sx=(unsigned)(((int64_t)i*320-(int64_t)r->x*w)*a->art_w/((uint64_t)w*rw));
    unsigned at=(ny-40)*256+nx-32,pos=ny*320+nx;
    if(owners[at]!=r->index||owner[pos]!=UINT16_MAX)continue;
    if(r->attr&0x800){ox=rw-1-ox;sx=a->art_w-1-sx;}
    const uint8_t *ref=a->ref+4u*(oy*rw+ox),*native=layer+4u*at;
    if(ref[3]!=255||native[3]!=255||memcmp(ref,native,4)||(f[pos]&0xffffffu)!=rgb(ref))continue;
    const uint8_t *p=a->art+4u*((size_t)sy*a->art_w+sx);unsigned alpha=p[3];if(!alpha)continue;
    uint32_t c=rgb(p);if(alpha<255){uint32_t bg=f[pos],out=0;for(unsigned ch=0;ch<24;ch+=8)out|=((((c>>ch)&255u)*alpha+((bg>>ch)&255u)*(255u-alpha)+127u)/255u)<<ch;c=out;}
    put(ctx,x0+i,y0+j,c);count++;
   }
  }
 }
 return count;
}
size_t zt_r282_weapon_draw(const ZTR275Hud *h,const uint8_t *rom,size_t rom_len,const ZTNativeMenuVDP *v,const uint8_t *layer,const uint8_t *owners,const uint32_t *f,const uint16_t *owner,unsigned x0,unsigned y0,unsigned w,unsigned height,ZTR274HudPixel put,void *ctx){
 return draw_full_weapon(NULL,h,rom,rom_len,v,layer,owners,f,owner,x0,y0,w,height,put,ctx);
}
size_t zt_r289_weapon_draw(const ZTR275Hud *h,const uint8_t *rom,size_t rom_len,const ZTNativeMenuVDP *v,const uint8_t *layer,const uint8_t *owners,const uint32_t *f,const uint16_t *owner,unsigned x0,unsigned y0,unsigned w,unsigned height,ZTR274HudPixel put,void *ctx){
 int matched=0;size_t n=draw_full_weapon(&matched,h,rom,rom_len,v,layer,owners,f,owner,x0,y0,w,height,put,ctx);
 return matched?n:zt_r279_weapon_draw(h,layer,f,owner,x0,y0,w,height,put,ctx);
}

/* Independent kick uses the same authored bank/shape IDs as the unarmed
 * weapon renderer, without replacing the equipped gun's live VRAM bank. */
static size_t kick_draw(const uint8_t *foreground,int centered,const ZTR275Hud *h,const uint8_t *rom,size_t len,const uint8_t *cram,unsigned phase,unsigned vx,unsigned vy,unsigned x0,unsigned y0,unsigned w,unsigned height,ZTR274HudPixel put,void *ctx){
 if(!rom||!cram||len<0x16c2d8u||phase<2||phase>4||!put||!w||!height||w>8192||height>8192||x0>8192-w||y0>8192-height||vx>64||vy>144)return 0;
 const uint8_t *d=rom+0x121b2u+(phase-2u)*8u;
 unsigned sx=be16(d+6)&511u,sy=be16(d)&511u,sz=be16(d+2),attr=be16(d+4),tw=((sz>>10)&3u)+1u,th=((sz>>8)&3u)+1u,pal=(attr>>13)&3u;
 unsigned tile=(attr&0x7ffu)-0x500u,rw=tw*8u,rh=th*8u;
 if(sx<128||sy<128||tile>=21||tw*th>21-tile)return 0;
 sx-=128;sy-=128;
 const unsigned source_x=sx;
 if(centered)sx=vx+(256u-rw)/2u;
 unsigned l=sx>vx?sx:vx,t=sy>vy?sy:vy,r=sx+rw,b=sy+rh;
 if(r>vx+256)r=vx+256;
 if(b>vy+80)b=vy+80;
 if(l>=r||t>=b)return 0;
 const ZTR275Image *a=NULL;
 if(h)for(unsigned i=0;i<h->full_weapon_count;i++){
  const ZTR282WeaponAsset *s=&h->full_weapons[i];
  if(s->bank!=0x16c038u||s->tile!=tile||s->tw!=tw||s->th!=th||s->palette!=pal)continue;
  const ZTR275Image *im=&s->image;
  if(!im->ref||!im->art||im->w!=rw||im->h!=rh||!im->art_w||!im->art_h)continue;
  int ok=1;
  for(unsigned y=0;y<rh&&ok;y++)for(unsigned x=0;x<rw;x++){
   unsigned at=0x16c038u+(tile+(x/8)*th+y/8)*32+(y%8)*4+(x%8)/2;
   unsigned ci=(rom[at]>>((x&1)?0:4))&15u,c=be16(cram+pal*32+ci*2);
   uint32_t col=(((c>>1)&7u)*255u/7u<<16)|(((c>>5)&7u)*255u/7u<<8)|(((c>>9)&7u)*255u/7u);
   const uint8_t *p=im->ref+4u*(y*rw+x);
   if((ci!=0)!=(p[3]!=0)||(ci&&(p[3]!=255||rgb(p)!=col))){ok=0;break;}
  }
  if(ok){a=im;break;}
 }
 size_t count=0;
 for(unsigned y=ceil_at(t,height,224);y<ceil_at(b,height,224);y++)for(unsigned x=ceil_at(l,w,320);x<ceil_at(r,w,320);x++){
  unsigned nx=(unsigned)((uint64_t)x*320/w),ny=(unsigned)((uint64_t)y*224/height);
  if(foreground&&foreground[(ny-vy)*256u+nx-vx])continue;
  uint32_t c=zt_r292_boot_at(rom,len,cram,phase,source_x+(nx-sx),ny);
  if(!(c>>24))continue;
  c&=0xffffffu;
  if(a){
   unsigned ax=(unsigned)(((uint64_t)x*320-(uint64_t)sx*w)*a->art_w/((uint64_t)w*rw));
   unsigned ay=(unsigned)(((uint64_t)y*224-(uint64_t)sy*height)*a->art_h/((uint64_t)height*rh));
   if(attr&0x800)ax=a->art_w-1-ax;
   if(attr&0x1000)ay=a->art_h-1-ay;
   const uint8_t *p=a->art+4u*((size_t)ay*a->art_w+ax);unsigned alpha=p[3];
   if(alpha){uint32_t out=0,art=rgb(p);for(unsigned k=0;k<24;k+=8)out|=((((art>>k)&255u)*alpha+((c>>k)&255u)*(255-alpha)+127)/255)<<k;c=out;count++;}
  }
  put(ctx,x0+x,y0+y,c);
 }
 return count;
}

size_t zt_r293_kick_draw(const ZTR275Hud *h,const uint8_t *rom,size_t len,const uint8_t *cram,unsigned phase,unsigned vx,unsigned vy,unsigned x0,unsigned y0,unsigned w,unsigned height,ZTR274HudPixel put,void *ctx){return kick_draw(NULL,0,h,rom,len,cram,phase,vx,vy,x0,y0,w,height,put,ctx);}
size_t zt_r297_kick_draw(const ZTR275Hud *h,const uint8_t *rom,size_t len,const uint8_t *cram,const uint8_t *foreground,unsigned phase,unsigned vx,unsigned vy,unsigned x0,unsigned y0,unsigned w,unsigned height,ZTR274HudPixel put,void *ctx){if(!foreground)return 0;return kick_draw(foreground,1,h,rom,len,cram,phase,vx,vy,x0,y0,w,height,put,ctx);}
