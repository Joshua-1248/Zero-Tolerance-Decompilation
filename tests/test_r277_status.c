#include "native_hud_assets_r275.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
static uint8_t rom[2097152];static ZTNativeMenuVDP v;static uint32_t f[320*224],hits[1280*896];
static unsigned calls;
static void readfile(const char *p,void *data,size_t n){FILE *fp=fopen(p,"rb");assert(fp&&fread(data,1,n,fp)==n);fclose(fp);}
static unsigned pal(unsigned n){unsigned c=v.cram[96+2*n]*256u+v.cram[97+2*n];return (((c>>1)&7)*255/7)<<16|(((c>>5)&7)*255/7)<<8|(((c>>9)&7)*255/7);}
static void wr(uint8_t *p,unsigned n){p[0]=n>>8;p[1]=n;}
static unsigned expected_color(unsigned r,unsigned d){return (r+1)*65536+(d+1)*256+160;}
static void put(void *ctx,unsigned x,unsigned y,uint32_t c){(void)ctx;assert(x<1280&&y<896);hits[y*1280+x]=c;calls++;}
static size_t draw(ZTR275Hud *h,size_t len){return zt_r275_hud_draw(h,rom,len,&v,f,32,40,0,0,1280,896,put,NULL);}
static const unsigned colors[]={0x55,0x65,0x66,0x76,0x77};
static const unsigned cols[]={1,2,37,38};
static unsigned byte(unsigned r,unsigned d,unsigned j){unsigned m=r?colors[r-1]:0;if((j/4)&1)m=((m<<4)|(m>>4))&255;return rom[(r?0x16e618:0x16ea98)+d*32+j]|m;}
static void reset(void){memset(v.vram,0,sizeof v.vram);memset(v.vsram,0,sizeof v.vsram);memset(f,0,sizeof f);memset(hits,0,sizeof hits);calls=0;v.reg[1]=0x40;v.reg[4]=6;v.reg[12]=0x81;v.reg[13]=0x2f;v.reg[16]=1;}
int main(int argc,char **argv){assert(argc==4);readfile(argv[1],rom,sizeof rom);readfile(argv[2],v.cram,128);ZTR275Hud h={0};assert(!zt_r275_hud_load(&h,argv[3])&&h.loaded==1&&h.status_font.art);unsigned cases=0;
 for(unsigned i=0;i<4;i++)for(unsigned r=i<2?0:1;r<(i<2?1:6);r++)for(unsigned d=0;d<10;d++){
  reset();unsigned rx=cols[i]*8;uint8_t *live=v.vram+0x2000;wr(v.vram+0xc000+2*(9*64+cols[i]),0xe100);for(unsigned j=0;j<32;j++)live[j]=byte(r,d,j);
  unsigned expected=0;for(unsigned y=0;y<8;y++)for(unsigned x=0;x<8;x++){unsigned ix=(live[y*4+x/2]>>(x%2?0:4))&15;f[(72+y)*320+rx+x]=0xff000000|pal(ix);if(ix&&ix!=15)expected+=16;}
  assert(draw(&h,sizeof rom)==expected&&calls==expected);
  for(unsigned y=0;y<8;y++)for(unsigned x=0;x<8;x++){unsigned ix=(live[y*4+x/2]>>(x%2?0:4))&15;for(unsigned j=0;j<4;j++)for(unsigned k=0;k<4;k++)assert(hits[((72+y)*4+j)*1280+(rx+x)*4+k]==(ix&&ix!=15?expected_color(r,d):0));}
  cases++;
 }
 printf("PASS %u ROM-backed glyph/position/color cases; exact pixel mapping and background preservation\n",cases);
 calls=0;assert(!draw(&h,0x16ea98));v.vsram[3]=1;assert(!draw(&h,sizeof rom));v.vsram[3]=0;v.vram[0x2000]^=1;assert(!draw(&h,sizeof rom));v.vram[0x2000]^=1;memset(f,0,sizeof f);assert(!draw(&h,sizeof rom));assert(!calls);zt_r275_hud_free(&h);assert(!h.status_font.art&&!h.loaded);puts("PASS truncated ROM, scrolling, unknown tile, unmatched frame, cleanup");return 0;}
