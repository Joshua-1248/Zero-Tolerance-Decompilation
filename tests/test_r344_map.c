#include "native_automap_zoom_r342.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include <time.h>
static uint8_t ram[65536],rom[0xeb5a];
static ZTNativeMenuVDP v;
static uint32_t frame[320*224],a[6400],b[6400];
static uint32_t rng=0x5841228u;
static unsigned rnd(void){rng^=rng<<13;rng^=rng>>17;rng^=rng<<5;return rng;}
static void w(uint8_t *p,unsigned i,unsigned n){p[i]=(uint8_t)(n>>8);p[i+1]=(uint8_t)n;}
extern int r344_reference(const uint8_t *,const uint8_t *,size_t,const ZTNativeMenuVDP *,const uint32_t *,size_t,unsigned,unsigned,int,uint32_t *);
static void fixture(unsigned px,unsigned py,unsigned diversity){
 memset(ram,0,sizeof ram);memset(&v,0,sizeof v);memset(rom,0,sizeof rom);
 const unsigned base=0x7000;
 v.reg[1]=0x40;v.reg[4]=6;v.reg[12]=1;v.reg[16]=1;v.reg[7]=rnd()&63u;
 w(ram,0x1024,0xff);w(ram,0x1026,base);
 for(unsigned i=0;i<256;i++){ram[0x7bc6+i]=(uint8_t)i;rom[0xe23eu+i]=(uint8_t)(i%diversity);}
 for(unsigned i=0;i<1024;i++)ram[base+i]=(uint8_t)rnd();
 for(unsigned i=0;i<64;i++)w(v.cram,i*2u,rnd()&0xeeeu);
 for(unsigned i=0;i<256*32;i++)v.vram[0x347*32+i]=(uint8_t)rnd();
 for(unsigned i=0;i<8;i++){w(rom,0xeb4a+i*2,0xe34f+i%5);w(rom,0xe956+i*2,0xe34f+i%5);}
 ram[0x1062]=(uint8_t)rnd();w(ram,0xeb6,rnd()&7u);
 w(ram,0x24e8,1);w(ram,0x24ea,0xff);w(ram,0x24ec,0x11e8);w(ram,0x11ec,16);w(ram,0x1208,rnd()&8191u);w(ram,0x120a,rnd()&8191u);
 unsigned ox=r342_clamp((int)px-5,22),oy=r342_clamp((int)py-5,22);
 for(unsigned y=0;y<10;y++)for(unsigned x=0;x<10;x++){
  unsigned tile=r342_tile(ram,rom,base,ox+x,oy+y);w(v.vram,0xc89a+y*128+x*2,tile);
  for(unsigned j=0;j<8;j++)for(unsigned i=0;i<8;i++)frame[(136+y*8+j)*320+104+x*8+i]=r342_texel(&v,tile,i,j);
 }
 for(unsigned i=0;i<25;i++)frame[(136+rnd()%80)*320+104+rnd()%80]=0xff000000u|(rnd()&0xffffffu);
}
static void compare(unsigned px,unsigned py,int zoom,int expect){
 memset(a,0x9a,sizeof a);memset(b,0x9a,sizeof b);
 int ref=r344_reference(ram,rom,sizeof rom,&v,frame,320,px,py,zoom,a);
 int got=zt_r342_automap(ram,rom,sizeof rom,&v,frame,320,px,py,zoom,b);
 assert(ref==expect&&ref==got&&!memcmp(a,b,sizeof a));
}
int main(void){
 for(unsigned i=0;i<400;i++){
  unsigned px=i%32,py=(i*13u)%32;
  fixture(px,py,1u+(i*31u)%256u);compare(px,py,-1,1);compare(px,py,1,1);
  /* Change the live palette and tile graphics; no stale cache allowed. */
  w(v.cram,98,rnd()&0xeeeu);v.vram[0x347*32]^=0xffu;compare(px,py,-1,1);
  v.dma_fill_active=1;compare(px,py,-1,0);v.dma_fill_active=0;
  compare(px,py,0,0);
 }
 puts("PASS 2000 full-buffer differential cases (400 scenes), both zooms, VRAM/CRAM changes, DMA and native bypass");
 fixture(16,16,16);
 const unsigned n=1500;volatile unsigned sum=0;clock_t t=clock();
 for(unsigned i=0;i<n;i++){assert(r344_reference(ram,rom,sizeof rom,&v,frame,320,16,16,-1,a));sum+=a[i%6400];}
 double ref=(double)(clock()-t)/CLOCKS_PER_SEC;t=clock();
 for(unsigned i=0;i<n;i++){assert(zt_r342_automap(ram,rom,sizeof rom,&v,frame,320,16,16,-1,b));sum+=b[i%6400];}
 double opt=(double)(clock()-t)/CLOCKS_PER_SEC;
 printf("Expanded-map fixture, %u calls: R343 %.3f s; R344 %.3f s; %.2fx; checksum %u\n",n,ref,opt,ref/opt,sum);
}
