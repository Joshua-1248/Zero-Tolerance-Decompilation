#include "native_hud_assets_r275.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
static uint8_t rom[2097152];static ZTNativeMenuVDP v;static uint32_t f[320*224];
static unsigned hits[1280*896],calls;
static unsigned be16(const uint8_t *p){return p[0]*256u+p[1];}
static unsigned be32(const uint8_t *p){return be16(p)*65536u+be16(p+2);}
static void wr16(uint8_t *p,unsigned x){p[0]=x>>8;p[1]=x;}
static void readfile(const char *path,void *p,size_t n){FILE *fp=fopen(path,"rb");assert(fp&&fread(p,1,n,fp)==n);fclose(fp);}
static unsigned pal(unsigned n){unsigned c=be16(v.cram+(48+n)*2);return (((c>>1)&7)*255/7)<<16|(((c>>5)&7)*255/7)<<8|(((c>>9)&7)*255/7);}
static void put(void *ctx,unsigned x,unsigned y,uint32_t rgb){(void)ctx;assert(x<1280&&y<896);assert(rgb>=0x0100a0&&rgb<=0x0a00a0);hits[y*1280+x]=rgb;calls++;}
static unsigned sample(unsigned d,unsigned x,unsigned y){unsigned o=0x15a06eu+(d/2)*24+(d%2)*2+y*4+x/2;return (rom[o]>>(x%2?0:4))&15;}
static void digit(uint8_t *live,unsigned lane,unsigned d){for(unsigned y=0;y<6;y++)memcpy(live+104+y*4+lane*2,rom+0x15a06eu+(d/2)*24+(d%2)*2+y*4,2);}
static size_t draw(ZTR275Hud *h,size_t len){return zt_r275_hud_draw(h,rom,len,&v,f,32,40,0,0,1280,896,put,NULL);}
int main(int argc,char **argv){assert(argc==4);readfile(argv[1],rom,sizeof rom);readfile(argv[2],v.cram,128);ZTR275Hud h={0};assert(!zt_r275_hud_load(&h,argv[3])&&h.loaded==1&&h.quantity.art);const unsigned xx[5]={40,88,144,200,248};v.reg[12]=1;v.reg[1]=0x40;v.reg[5]=0x5c;unsigned cases=0;
 for(unsigned item=0;item<14;item++)for(unsigned slot=0;slot<5;slot++)for(unsigned value=0;value<100;value++){
  unsigned x=xx[slot],y=3,addr=0x9600,off=be32(rom+0x10ac8+4*item);uint8_t *sat=v.vram+0xb800,*live=v.vram+addr;wr16(sat,y+128);wr16(sat+2,0xf00);wr16(sat+4,0xe4b0);wr16(sat+6,x+128);memcpy(live,rom+off,512);memset(live+104,0,24);if(value>=10)digit(live,0,value/10);digit(live,1,value%10);
  unsigned expected=0;memset(f,0,sizeof f);memset(hits,0,sizeof hits);calls=0;
  for(unsigned yy=0;yy<6;yy++)for(unsigned z=0;z<8;z++){unsigned d=z<4?value/10:value%10,n=(z<4&&value<10)?0:sample(d,z%4,yy);if(n){f[(29+yy)*320+x+z]=0xff000000|pal(n);expected+=16;}}
  assert(draw(&h,sizeof rom)==expected&&calls==expected);
  for(unsigned yy=0;yy<6;yy++)for(unsigned z=0;z<8;z++){unsigned d=z<4?value/10:value%10,n=(z<4&&value<10)?0:sample(d,z%4,yy);for(unsigned j=0;j<4;j++)for(unsigned k=0;k<4;k++)assert(hits[((29+yy)*4+j)*1280+(x+z)*4+k]==(n?((d+1)<<16)|0xa0:0));}
  cases++;
 }
 printf("PASS %u item/slot/quantity cases (14 x 5 x 100); actual ROM glyph identity, blank tens, transparent pixels and exact per-digit atlas mapping\n",cases);
 uint8_t *live=v.vram+0x9600;calls=0;assert(!draw(&h,0x15a06e));memset(live+104,0x11,24);assert(!draw(&h,sizeof rom));digit(live,1,9);for(unsigned i=0;i<320*224;i++)f[i]=0xff123456;assert(!draw(&h,sizeof rom));live[0]^=1;assert(!draw(&h,sizeof rom));assert(!calls);zt_r275_hud_free(&h);assert(!h.loaded&&!h.quantity.art);puts("PASS truncated ROM, unknown glyphs, palette/frame mismatch, unrecognized item and free");return 0;}
