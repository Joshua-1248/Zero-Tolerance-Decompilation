#include "native_hud_assets_r275.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
static uint8_t rom[2097152];static ZTNativeMenuVDP v;static uint32_t f[320*224],hits[1280*896];static size_t calls;
static void rd(const char *p,void *d,size_t n){FILE *fp=fopen(p,"rb");assert(fp&&fread(d,1,n,fp)==n);fclose(fp);}
static unsigned pal(unsigned n){unsigned c=v.cram[96+2*n]*256u+v.cram[97+2*n];return (((c>>1)&7)*255/7)<<16|(((c>>5)&7)*255/7)<<8|(((c>>9)&7)*255/7);}
static unsigned be(const uint8_t *p){return p[0]*256u+p[1];}
static void wr(uint8_t *p,unsigned n){p[0]=n>>8;p[1]=n;}
static void put(void *ctx,unsigned x,unsigned y,uint32_t c){(void)ctx;assert(x<1280&&y<896);hits[y*1280+x]=c;calls++;}
static size_t draw(ZTR275Hud *h,size_t len){return zt_r275_hud_draw(h,rom,len,&v,f,32,40,0,0,1280,896,put,NULL);}
static unsigned color(unsigned g){return 0x0100a0u+g*0x10000u;}
static void reset(void){memset(v.vram,0,sizeof v.vram);memset(v.vsram,0,sizeof v.vsram);memset(f,0,sizeof f);memset(hits,0,sizeof hits);calls=0;v.reg[1]=0x40;v.reg[4]=6;v.reg[12]=0x81;v.reg[13]=0x2f;v.reg[16]=1;}
static unsigned expected_at(unsigned x,unsigned y){unsigned row=y/8,col=x/8;if(row<20||row>=24||col<2||col>=11)return 0;unsigned at=be(v.vram+0xc000+2*(row*64+col)),tile=at&2047;if((at&0xf800)!=0xe000||tile<0x574||tile>=0x59c)return 0;unsigned g=tile-0x574;const uint8_t *raw=v.vram+tile*32;if(memcmp(raw,rom+0x16e758+32*g,32))return 0;unsigned n=(raw[(y%8)*4+(x%8)/2]>>(x%2?0:4))&15;return n==7&&(f[y*320+x]&0xffffff)==pal(7)?color(g):0;}
static size_t verify(ZTR275Hud *h){size_t n=draw(h,sizeof rom),expected=0;for(unsigned y=160;y<192;y++)for(unsigned x=16;x<88;x++){unsigned c=expected_at(x,y);if(c)expected+=16;for(unsigned j=0;j<4;j++)for(unsigned k=0;k<4;k++)assert(hits[(y*4+j)*1280+x*4+k]==c);}assert(n==expected&&calls==expected);return n;}
int main(int argc,char **argv){assert(argc==5);rd(argv[1],rom,sizeof rom);rd(argv[2],v.cram,128);ZTR275Hud h={0};assert(!zt_r275_hud_load(&h,argv[3])&&h.loaded==1&&h.radio_font.art);unsigned cases=0;
 for(unsigned row=20;row<24;row++)for(unsigned col=2;col<11;col++)for(unsigned g=0;g<40;g++){
 reset();unsigned tile=0x574+g;wr(v.vram+0xc000+2*(row*64+col),0xe000|tile);memcpy(v.vram+tile*32,rom+0x16e758+32*g,32);
 for(unsigned y=0;y<8;y++)for(unsigned x=0;x<8;x++){unsigned n=(v.vram[tile*32+y*4+x/2]>>(x%2?0:4))&15;f[(row*8+y)*320+col*8+x]=pal(n);}
 assert(verify(&h)>0);cases++;
 }
 printf("PASS %u exact ROM glyph/position cases\n",cases);
 calls=0;assert(!draw(&h,0x16e758));v.vsram[3]=1;assert(!draw(&h,sizeof rom));v.vsram[3]=0;v.vram[(0x59b)*32]^=1;assert(!draw(&h,sizeof rom));v.vram[(0x59b)*32]^=1;memset(f,0,sizeof f);assert(!draw(&h,sizeof rom));assert(!calls);
 unsigned scenes=0,active=0;size_t total=0;char path[1024];
 for(unsigned k=0;k<360;k+=6){reset();snprintf(path,sizeof path,"%s/game_%u.vram",argv[4],k);rd(path,v.vram,65536);snprintf(path,sizeof path,"%s/game_%u.cram",argv[4],k);rd(path,v.cram,128);snprintf(path,sizeof path,"%s/game_%u.reg",argv[4],k);rd(path,v.reg,32);snprintf(path,sizeof path,"%s/game_%u.ppm",argv[4],k);FILE *fp=fopen(path,"rb");unsigned w,hh,m;assert(fp&&fscanf(fp,"P6 %u %u %u",&w,&hh,&m)==3&&w==320&&hh==224&&m==255);assert(fgetc(fp)=='\n');for(unsigned j=0;j<320*224;j++){unsigned char b[3];assert(fread(b,1,3,fp)==3);f[j]=((unsigned)b[0]<<16)|((unsigned)b[1]<<8)|b[2];}fclose(fp);size_t n=verify(&h);scenes++;if(n){active++;total+=n;}}
 assert(active>0&&active<scenes);printf("PASS %u original captured frames, %u active radio frames, %zu HD writes; idle fallback preserved\n",scenes,active,total);zt_r275_hud_free(&h);assert(!h.radio_font.art&&!h.loaded);puts("PASS truncated ROM, scrolling, unknown tile, unmatched frame and cleanup");return 0;}
