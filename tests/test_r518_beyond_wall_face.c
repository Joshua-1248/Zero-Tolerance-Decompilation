#include "../src/bzt/bzt_renderer_setup.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static unsigned w(const uint8_t*r,unsigned a){return r[a]*256u+r[a+1];}
static void sw(uint8_t*r,unsigned a,unsigned v){r[a]=v>>8;r[a+1]=v;}
static void sl(uint8_t*r,unsigned a,uint32_t v){sw(r,a,v>>16);sw(r,a+2,v);}
static int si(unsigned v){return (v&32768)?(int)(v&65535)-65536:(int)(v&65535);}
static void vec(uint8_t*r,unsigned at,unsigned x,unsigned y){int dx=si(x-w(r,0xdfa)),dy=si(y-w(r,0xdfc)),sn=si(w(r,0xe0e)),cs=si(w(r,0xe10));sl(r,at,(uint32_t)((int64_t)dx*sn+(int64_t)dy*cs));sl(r,at+4,(uint32_t)((int64_t)dy*sn-(int64_t)dx*cs));}
int main(int argc,char**argv){assert(argc==2);const BZTProfile*p=bzt_identify_file(argv[1]);assert(p==bzt_profile(BZT_PROTOTYPE_3M));FILE*f=fopen(argv[1],"rb");uint8_t*rom=malloc(p->size),*r=malloc(65536),*e=malloc(65536);assert(f&&rom&&r&&e&&fread(rom,1,p->size,f)==p->size);fclose(f);
 static const unsigned pc[]={0xce68,0xceea,0xcf2a,0xcea6},src[]={0x11ba,0x11c0,0x11be,0x11bc};
 static const unsigned corner[4][4]={{1,0,0,0},{0,0,0,1},{1,1,1,0},{0,1,1,1}};unsigned cases=0,cached=0,guards=0;
 for(unsigned a=0;a<512;a++)for(unsigned face=0;face<4;face++)for(unsigned parity=0;parity<2;parity++)for(unsigned suppress=0;suppress<2;suppress++)for(unsigned cache=0;cache<2;cache++){
  memset(r,0,65536);unsigned x=12+parity,y=10,cell=0xa5fa+32*y+x,idx=19+(y+7)*42+x+4,meta=0x3d9e + idx/2;unsigned ox=x*256,oy=y*256,nx=ox+256*corner[face][0],ny=oy+256*corner[face][1],cx=ox+256*corner[face][2],cy=oy+256*corner[face][3];
  sw(r,0x3c7c,42);sw(r,0x3c7e,43);sw(r,0x3c72,4);sw(r,0x3c74,7);sw(r,0x3c7a,19);sl(r,0x3d5e,0xff0000+cell);sl(r,0xea2,0xff0000+cell);sl(r,0xe96,0xff9cf2);r[cell]=1;r[0xa4eb]=1;r[meta]=0xa4;sw(r,0xea6,suppress);sw(r,0xdfa,0x0a97);sw(r,0xdfc,0x0b71);memcpy(r+0xe0e,rom+0x7a4e + 4*a,4);sw(r,0x9cf2+2*face,(a&1)?0xfff7:0x12);sw(r,src[face],0x9abc);sw(r,0xe66,0x1234);
  if(cache){sw(r,0xe76,nx);sw(r,0xe78,ny);sl(r,0xe7a,0x12345678);sl(r,0xe7e,0x9abcdef0);sl(r,0xe82,0x11223344);}else sl(r,0xe76,0xffffffff);
  memcpy(e,r,65536);if(!suppress)e[meta]|=(idx&1)?1:16;sw(e,0x11b8,0x9abc);sl(e,0xe9a,(uint32_t)(0xff8cea+((a&1)?-144:288)));
  int reuse=cache&&(face==1||face==3);if(reuse){e[0xe66]=255;memcpy(e+0xe6a,e+0xe7a,12);cached++;}else{sw(e,0xe66,0);vec(e,0xe6a,nx,ny);}sw(e,0xe76,cx);sw(e,0xe78,cy);vec(e,0xe7a,cx,cy);
  BZTRaySeed s={0};s.angle=(uint16_t)a;s.d[0]=(uint16_t)ox;s.d[1]=(uint16_t)oy;s.next_pc=pc[face];BZTRayTrace t={0};t.property=1;t.hit=0xff0000+cell;t.next_pc=pc[face];assert(!bzt_july_wall_face(p,r,&s,&t));assert(s.next_pc==0xd276&&t.next_pc==0xd276);assert(!memcmp(r,e,65536));cases++;
  if(a==0){s.next_pc=t.next_pc=pc[face];t.property=2;memcpy(e,r,65536);assert(bzt_july_wall_face(p,r,&s,&t)<0&&!memcmp(r,e,65536));guards++;}
 }
 printf("PASS %u full-RAM wall face comparisons, %u cached endpoints, %u guard rejections\n",cases,cached,guards);free(e);free(r);free(rom);return 0;}
