/* Independently calculate the close-range 40+40-pixel projection from the
 * original CE74..CEAC / D69E..D6D6 loop. Both original ROM instruction
 * spans are verified by the accompanying ROM audit. */
#include "../src/bzt/bzt_renderer_setup.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static unsigned w(const uint8_t*r,unsigned a){return r[a]*256u+r[a+1];}
static void sw(uint8_t*r,unsigned a,unsigned v){r[a]=v>>8;r[a+1]=v;}
static void sl(uint8_t*r,unsigned a,uint32_t v){sw(r,a,v>>16);sw(r,a+2,v);}
static uint32_t rng=0x524ce74;static uint32_t rnd(void){rng^=rng<<13;rng^=rng>>17;rng^=rng<<5;return rng;}
static void close_reference(unsigned h,const uint8_t*u,const uint8_t*v,uint8_t*dst){
 assert(h>80&&h<=32767);
 for(unsigned y=0;y<40;y++){
  unsigned i=y?(64*y-1)/h:0; assert(i<32);
  dst[4*(39-y)]=u[31-i];dst[4*(40+y)]=v[i];
 }
}
int main(int argc,char**argv){
 assert(argc==2);const BZTProfile*p=bzt_identify_file(argv[1]);assert(p==bzt_profile(BZT_PROTOTYPE_3M));
 uint8_t*rom=malloc(p->size),*r=malloc(65536),*e=malloc(65536);FILE*f=fopen(argv[1],"rb");assert(f&&rom&&r&&e&&fread(rom,1,p->size,f)==p->size);fclose(f);
 unsigned drawn=0,culled=0;
 for(unsigned k=0;k<4096;k++){
  memset(r,0,65536);unsigned left=rnd()%128,right=left+rnd()%(128-left),width=right-left+1,h=81+k%432;
  sw(r,0xe72,h);sw(r,0xe82,h);sw(r,0xe74,left);sw(r,0xe84,right);sw(r,0x1094,0xffff);sw(r,0x1096,0xffff);sl(r,0xed4,0x3d60);sl(r,0x3d38,0xa5ff8);sl(r,0xe9a,0xff8cea);sw(r,0xe86,0);sw(r,0xe88,255);
  for(unsigned i=0;i<16;i++){sw(r,0x8cea+4*i,10+i*2);sw(r,0x8cec+4*i,11+i*2);}
  for(unsigned i=0;i<10240;i++)r[0x624a+i]=(uint8_t)rnd();
  for(unsigned i=0;i<160;i++)r[0x8b4a+i]=(uint8_t)rnd();
  for(unsigned i=0;i<128;i++)sw(r,0x8a4a+2*i,rnd()%600);
  memcpy(e,r,65536);BZTWallSpan s;assert(!bzt_july_span(p,r,&s)&&s.next_pc==0xd634);
  unsigned tx=16320/width,step=tx,local_drawn=0,local_culled=0;
  for(unsigned x=left;x<=right;x++){
   unsigned dest=0x624a+(x&3)+80*(x&~3u),di=0x8a4a+2*x,record=(tx/4096)*4,off=(tx/256%16)*32,base=0xa5ff8;
   unsigned up=base+512*w(e,0x8cea+record)+off,low=base+512*w(e,0x8cec+record)+off;
   if(h>=w(e,di)){sw(e,di,h);close_reference(h,rom+up,rom+low,e+dest);local_drawn++;}else local_culled++;
   tx+=step;
  }
  assert(!bzt_july_draw_span(p,rom,p->size,r,&s)&&s.next_pc==0xd756&&s.columns==width&&s.drawn==local_drawn&&s.culled==local_culled);
  if(memcmp(r+0x624a,e+0x624a,10240)||memcmp(r+0x8a4a,e+0x8a4a,256)){fprintf(stderr,"close span mismatch k=%u left=%u right=%u depth=%u\n",k,left,right,h);abort();}
  drawn+=s.drawn;culled+=s.culled;
 }
 printf("PASS 4096 close-range wall spans, depths 81..512 (%u drawn, %u culled columns)\n",drawn,culled);
 free(rom);free(r);free(e);return 0;
}
