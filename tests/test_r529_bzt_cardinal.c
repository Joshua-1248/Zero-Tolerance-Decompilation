#include "bzt/bzt_renderer_setup.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static unsigned w(const uint8_t*r,unsigned a){return r[a]*256u+r[a+1];}
static uint32_t l(const uint8_t*r,unsigned a){return (uint32_t)w(r,a)<<16|w(r,a+2);}
static void sw(uint8_t*r,unsigned a,unsigned v){r[a]=v>>8;r[a+1]=v;}
static void sl(uint8_t*r,unsigned a,unsigned v){sw(r,a,v>>16);sw(r,a+2,v);}
int main(int argc,char**argv){assert(argc==2);const BZTProfile*p=bzt_identify_file(argv[1]);assert(p==bzt_profile(BZT_PROTOTYPE_3M));uint8_t*rom=malloc(p->size);FILE*f=fopen(argv[1],"rb");assert(rom&&f&&fread(rom,1,p->size,f)==p->size);fclose(f);
 static uint8_t r[65536],snapshot[65536];const unsigned base=0xa5fa,origin=base+16+32*16;
 const int delta[]={-32,1,32,-1};const unsigned normal[]={0xcea6,0xceea,0xce68,0xcf2a},exit[]={0xc48a,0xc5be,0xc526,0xc656},shape1[]={2,2,3,4},shape2[]={5,3,4,5},face1[]={0xd016,0xd016,0xd0f2,0xcfac},face2[]={0xd082,0xd0f2,0xcfac,0xd082};
 unsigned cases=0,guards=0;
 for(unsigned d=0;d<4;d++)for(unsigned limit=0;limit<=15;limit++)for(unsigned dist=1;dist<=16;dist++)for(unsigned kind=0;kind<6;kind++){
  memset(r,0,sizeof r);sl(r,0x104e,0xff0000+base);sw(r,0xdfa,0x1080);sw(r,0xdfc,0x1080);sw(r,0xede,limit);uint32_t pc;assert(!bzt_july_render_prefix(p,r,&pc));
  r[origin]=9;r[0xa4f3]=0x77;unsigned target=(unsigned)((int)origin+delta[d]*(int)dist);if(target>=base&&target<base+1024)r[target]=1;
  unsigned prop=kind==0?1:kind==1?shape1[d]:kind==2?shape2[d]:kind==3?0x77:kind==4?0x25:1;
  r[0xa4eb]=prop;if(kind==5)sl(r,0xea2,0xff0000+target);
  BZTRaySeed s;BZTRayTrace t;assert(!bzt_july_ray_seed(p,rom,p->size,r,d*128,&s));assert(!bzt_july_ray_walk(p,rom,p->size,r,&s,&t));
  if(dist>limit||kind==3||kind==5){assert(t.next_pc==exit[d]&&t.property==0);}
  else if(kind==4){assert(t.next_pc==0x8b50&&t.property==0);}
  else {assert(t.next_pc==(kind==0?normal[d]:kind==1?face1[d]:face2[d])&&t.property==prop&&t.hit==0xff0000+target);assert(l(r,0xea2)==t.hit&&l(r,0x3d5e)==t.hit&&l(r,0xe96)==0xff9cf2);assert(s.d[0]==((target-base)%32)*256&&s.d[1]==((target-base)/32)*256);}
  assert(t.next_pc==s.next_pc);cases++;
  if(limit==15&&dist==15&&kind==0){assert(!bzt_july_ray_seed(p,rom,p->size,r,d*128,&s));s.next_pc=0;memcpy(snapshot,r,sizeof r);assert(bzt_july_ray_walk(p,rom,p->size,r,&s,&t)<0&&!memcmp(snapshot,r,sizeof r));guards++;}
 }
 printf("PASS %u July cardinal adapter fixtures, %u invalid-entry guards (all four directions, native no-op/unsupported special, shape and duplicate tails)\n",cases,guards);free(rom);return 0;}
