#include "native_hud_assets_r275.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static uint8_t rom[2097152];static ZTNativeMenuVDP v;static uint32_t f[320*224],out[1280*896];
static unsigned hits[1280*896];static unsigned calls;static void put(void *ctx,unsigned x,unsigned y,uint32_t rgb){(void)ctx;assert(x<1280&&y<896);out[y*1280+x]=rgb;hits[y*1280+x]++;calls++;}
static void loadfile(const char *path,void *p,size_t n){FILE *file=fopen(path,"rb");assert(file&&fread(p,1,n,file)==n);fclose(file);}
static unsigned be16(const uint8_t *p){return p[0]*256u+p[1];}static unsigned be32(const uint8_t *p){return be16(p)*65536u+be16(p+2);}
static void wr16(uint8_t *p,unsigned x){p[0]=x>>8;p[1]=x;}
static unsigned pal(unsigned n){unsigned c=be16(v.cram+(48+n)*2);return (((c>>1)&7)*255/7)<<16|(((c>>5)&7)*255/7)<<8|(((c>>9)&7)*255/7);}
int main(int argc,char **argv){assert(argc==5);loadfile(argv[1],rom,sizeof rom);loadfile(argv[2],v.cram,128);ZTR275Hud h={0};assert(!zt_r275_hud_load(&h,argv[3])&&h.loaded==14);static const unsigned xx[5]={40,88,144,200,248};v.reg[12]=1;v.reg[1]=0x40;v.reg[5]=0x5c;
 for(unsigned item=0;item<14;item++)for(unsigned slot=0;slot<5;slot++){
  unsigned x=xx[slot],y=3,addr=0x9600,off=be32(rom+0x10ac8+4*item);uint8_t *sat=v.vram+0xb800;wr16(sat,y+128);wr16(sat+2,0xf00);wr16(sat+4,0xe4b0);wr16(sat+6,x+128);memcpy(v.vram+addr,rom+off,512);memset(v.vram+addr+104,0x77,24);
  for(unsigned i=0;i<320*224;i++)f[i]=0xff123456;
  unsigned expected=0;
  for(unsigned yy=0;yy<32;yy++)for(unsigned z=0;z<32;z++){
   unsigned b=(z/8*4+yy/8)*32+yy%8*4+z%8/2,n=(v.vram[addr+b]>>(z%2?0:4))&15;
   if(n){f[(y+yy)*320+x+z]=0xff000000|pal(n);if(b<104||b>=128)expected+=16;}
  }
  memset(hits,0,sizeof hits);calls=0;assert(zt_r275_hud_draw(&h,rom,sizeof rom,&v,f,32,40,0,0,1280,896,put,NULL)==expected&&calls==expected);
  for(unsigned yy=0;yy<32;yy++)for(unsigned z=0;z<32;z++){
   unsigned b=(z/8*4+yy/8)*32+yy%8*4+z%8/2,n=(v.vram[addr+b]>>(z%2?0:4))&15;
   for(unsigned j=0;j<4;j++)for(unsigned k=0;k<4;k++){unsigned p=((y+yy)*4+j)*1280+(x+z)*4+k;assert(hits[p]==(unsigned)(n&&(b<104||b>=128)));if(hits[p])assert(out[p]==0xff00ff);}
  }
  v.vram[addr]^=1;assert(!zt_r275_hud_draw(&h,rom,sizeof rom,&v,f,32,40,0,0,1280,896,put,NULL));
 }
 puts("PASS 14 ROM-identified inventory sprites in all five slots; 70 exact placements; live quantity untouched, transparent background untouched, corrupted source rejected");zt_r275_hud_free(&h);
 assert(!zt_r275_hud_load(&h,argv[4])&&h.loaded==5);/* references and synthetic edited portraits */
 for(unsigned c=0;c<5;c++){const ZTR275Image *a=&h.fixed[8+c];assert(a->ref);for(unsigned i=0;i<320*224;i++)f[i]=0xff123456;
 for(unsigned y=0;y<64;y++)for(unsigned x=0;x<48;x++){const uint8_t *p=a->ref+4*(y*48+x);f[(132+y)*320+196+x]=0xff000000|((unsigned)p[0]<<16)|((unsigned)p[1]<<8)|p[2];}
 memset(hits,0,sizeof hits);calls=0;assert(zt_r275_hud_draw(&h,rom,sizeof rom,&v,f,32,40,0,0,1280,896,put,NULL)==48*64*16&&calls==48*64*16);assert(out[(132*4)*1280+196*4]==0xff00ff);
 f[132*320+196]^=1;assert(!zt_r275_hud_draw(&h,rom,sizeof rom,&v,f,32,40,0,0,1280,896,put,NULL));}
 puts("PASS 5 whole portrait state references; exact match and changed-state fallback");zt_r275_hud_free(&h);return 0;
}
