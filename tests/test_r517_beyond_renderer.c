#include "../src/bzt/bzt_renderer_setup.h"
#include "../src/bzt/bzt_map.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static unsigned w(const uint8_t*p,unsigned a){return p[a]*256u+p[a+1];}
static uint32_t l(const uint8_t*p,unsigned a){return (uint32_t)w(p,a)<<16|w(p,a+2);}
static void sw(uint8_t*p,unsigned a,unsigned v){p[a]=v>>8;p[a+1]=v;}
static void sl(uint8_t*p,unsigned a,uint32_t v){sw(p,a,v>>16);sw(p,a+2,v);}
/* Closed-form source indices for two 80-byte rows, independent of the
 * production error accumulator. Mirror source/destination for negative scale. */
static void expected_scale(const uint8_t*s,int raw,uint8_t*out){
 unsigned a=raw<0?-raw:raw,stretch=5*a/4,free_rows=40-stretch;
 for(unsigned row=0;row<2;row++)for(unsigned j=0;j<80;j++){
  unsigned index=j<stretch?0:j<40?(j-stretch)*40/free_rows:40+(j-40)*40/(40+stretch);
  unsigned dst=row*80+(raw<0?79-j:j),src=row*80+(raw<0?79-index:index);out[dst]=s[src];
 }
}
int main(int argc,char**argv){assert(argc==2);const BZTProfile*p=bzt_identify_file(argv[1]);assert(p==bzt_profile(BZT_PROTOTYPE_3M));FILE*f=fopen(argv[1],"rb");uint8_t*rom=malloc(p->size),*r=malloc(65536),*e=malloc(65536);assert(f&&rom&&r&&e&&fread(rom,1,p->size,f)==p->size);fclose(f);
 unsigned cases=0,guards=0,coords=0,rays=0;
 static const unsigned slots[]={0x3d2c,0x3d24,0x3d28,0x3d30,0x3d34};static const unsigned limits[]={16,5,5,12,5};
 for(unsigned region=0;region<4;region++)for(unsigned mode=0;mode<5;mode++)for(int raw=-32;raw<=32;raw++)for(unsigned gate=0;gate<2;gate++){
  memset(r,0xa5,65536);sw(r,0x3c70,region);assert(!bzt_july_region_resources(p,rom,p->size,region,r));sw(r,0x1094,65535);sw(r,0x1096,gate?0:65535);sw(r,0xedc,65535);sw(r,0xe28,(unsigned)raw);memcpy(e,r,65536);
  uint32_t src=l(e,slots[mode]),walls=l(e,0x3d20),obj=l(e,0x3d1c);sw(e,0xedc,mode);sw(e,0xede,gate?16:limits[mode]);sw(e,0xe2c,(unsigned)raw);sl(e,0xed4,mode?0x3cbc:0x3d60);sl(e,0xed8,src);
  if(mode)for(unsigned i=0;i<8;i++)sl(e,0xeb4+4*i,walls+(mode==2?2048:0)+256*i);
  for(unsigned i=0;i<5;i++)sl(e,0x3d48+4*i,obj+(mode==2?1536:mode?256:0)+(mode?256*i:0));
  expected_scale(rom+src,raw,e+0x8b4a);assert(!bzt_july_mode(p,rom,p->size,r,(uint16_t)(0xab00|mode)));assert(!memcmp(r,e,65536));cases++;
  assert(!bzt_july_scale(p,rom,p->size,r,0)&&!memcmp(r,e,65536));assert(!bzt_july_scale(p,rom,p->size,r,1)&&!memcmp(r,e,65536));
  /* Equal mode must not rewrite the tables even when the scale changes. */
  sw(r,0xe28,1234);sw(e,0xe28,1234);assert(!bzt_july_mode(p,rom,p->size,r,(uint16_t)mode)&&!memcmp(r,e,65536));
  assert(bzt_july_scale(p,rom,p->size,r,1)<0&&!memcmp(r,e,65536));guards++;
 }
 /* Exhaustive tile coordinates, representative fractional positions and
  * all three actual range limits, full RAM write-footprint comparison. */
 static const unsigned fractions[]={0,1,128,255},range[]={5,12,16};
 for(unsigned x=0;x<32;x++)for(unsigned y=0;y<32;y++)for(unsigned i=0;i<4;i++)for(unsigned j=0;j<3;j++){
  memset(r,0x5a,65536);unsigned fx=fractions[i],fy=fractions[3-i],lim=range[j],cell=0xa5fa+32*y+x;sw(r,0xdfa,256*x+fx);sw(r,0xdfc,256*y+fy);sw(r,0xede,lim);sl(r,0x104e,0xffa5fa);r[cell]=123;r[0xa4ea+123]=(uint8_t)(i%2?0x77:4);memcpy(e,r,65536);
  sw(e,0x11c6,0);sl(e,0xe76,0xffffffff);sl(e,0xee4,0xff0fd0);sl(e,0xee8,0xff0ff8);sl(e,0x11b0,0xff10e8);memset(e+0x8a4a,0,256);sl(e,0xea2,0);
  sw(e,0xe14,x);sw(e,0xe16,y);sw(e,0xe62,0u-(x<lim?x:lim));sw(e,0xe60,31-x<lim?31-x:lim);sw(e,0xe5c,0u-(y<lim?y:lim));sw(e,0xe5e,31-y<lim?31-y:lim);
  sw(e,0xe1c,fx);sw(e,0xe18,255-fx);sw(e,0xe1e,fy);sw(e,0xe1a,255-fy);sl(e,0xe20,0xff0000+cell);sw(e,0xe9e,0);uint32_t next=0;assert(!bzt_july_render_prefix(p,r,&next)&&next==(i%2?0xc21c:0xc23e));assert(!memcmp(r,e,65536));coords++;
 }
 /* Real trigonometric table, every supported quadrant-IV heading,
  * four independent fractional offsets. Verify initial grid candidates. */
 for(unsigned angle=385;angle<512;angle++)for(unsigned i=0;i<4;i++)for(unsigned j=0;j<4;j++){
  memset(r,0,65536);unsigned fx=fractions[i],fy=fractions[j];sw(r,0xdfa,0x1a00+fx);sw(r,0xdfc,0x0a00+fy);sw(r,0xede,16);sl(r,0x104e,0xffa5fa);unsigned cell=0xa5fa+32*10+26;r[cell]=123;r[0xa4ea+123]=0x77;sw(r,0xe12,(angle+64)&511);uint32_t next=0;assert(!bzt_july_render_prefix(p,r,&next)&&next==0xc21c);BZTRaySeed s;assert(!bzt_july_first_ray(p,rom,p->size,r,&s));unsigned a=0x824e + 4*angle;unsigned dy=(fx*w(rom,a))/256+255-fy,dx=(fy*w(rom,a+2))/256+255-fx;
  assert(s.angle==angle&&s.a4==a&&s.a5==0xffa4ea&&s.next_pc==0xcae4);assert(s.a0==0xff0000+cell-1-(dy/256)*32&&s.a1==0xff0000+cell-32-dx/256);assert(s.d[0]==65535&&s.d[1]==(uint16_t)(0u-dy/256)&&s.d[4]==(uint16_t)(0u-dx/256)&&s.d[5]==65535&&s.d[2]==dy%256&&s.d[6]==dx%256&&s.d[7]==255);rays++;
 }
 /* Explicit rejection before any mutation for unsupported palette gate,
  * invalid source, coordinate and non-spawn dispatch. */
 memset(r,0,65536);memcpy(e,r,65536);assert(bzt_july_mode(p,rom,p->size,r,0)<0&&!memcmp(r,e,65536));guards++;
 sw(r,0x1094,65535);sw(r,0xedc,65535);sl(r,0x3d2c,p->size);memcpy(e,r,65536);assert(bzt_july_mode(p,rom,p->size,r,0)<0&&!memcmp(r,e,65536));guards++;
 uint32_t next;assert(bzt_july_render_prefix(p,r,&next)<0&&!memcmp(r,e,65536));guards++;
 printf("PASS %u mode/scale full-RAM cases, %u camera-prefix full-RAM cases, %u quadrant-IV ray seeds, %u guard rejections\n",cases,coords,rays,guards);free(e);free(r);free(rom);return 0;
}
