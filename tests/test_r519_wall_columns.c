#include "../src/bzt/bzt_renderer_setup.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static unsigned w(const uint8_t*r,unsigned a){return r[a]*256u+r[a+1];}
static unsigned l(const uint8_t*r,unsigned a){return w(r,a)*65536u+w(r,a+2);}
static int si(unsigned x){return x<32768?(int)x:(int)x-65536;}
static void sw(uint8_t*r,unsigned a,unsigned v){r[a]=v>>8;r[a+1]=v;}
static void sl(uint8_t*r,unsigned a,uint32_t v){sw(r,a,v>>16);sw(r,a+2,v);}
/* Test-only execution of the actual ROM callback instruction subset,
 * including stack callback and tail jump. The game has no such decoder. */
static void reference(const uint8_t*rom,unsigned table,unsigned height,const uint8_t*bg,const uint8_t*u,const uint8_t*v,uint8_t*dst){
 unsigned h=height&~1u,pc=l(rom,table+2*h),fill=l(rom,table+328+2*h),a0=0,a5=0,ret=0,steps=0;int a[2]={0,0};uint8_t d0=0;const uint8_t*tex[2]={u,v};
 while(1){assert(++steps<1000);unsigned op=w(rom,pc);pc+=2;
  switch(op){
   case 0x266f:{unsigned displacement=w(rom,pc);pc+=2;assert(displacement==4||displacement==8);break;}
   case 0x4e93:assert(!ret);ret=pc;pc=fill;break;
   case 0x4ed3:assert(!ret);pc=fill;break;
   case 0x4e75:if(ret){pc=ret;ret=0;}else{assert(a0==320&&a5==80&&!a[0]&&!a[1]);return;}break;
   case 0x5848:a0+=4;break;
   case 0x109d:assert(a0<320&&a5<80);dst[a0]=bg[a5++];break;
   case 0x1091:case 0x1092:case 0x1099:case 0x109a:case 0x10a9:case 0x10aa:{unsigned i=(op&7)-1;int index=a[i];if(op==0x10a9||op==0x10aa){index+=si(w(rom,pc));pc+=2;}assert(index>=0&&index<32&&a0<320);dst[a0]=tex[i][index];if(op==0x1099||op==0x109a)a[i]++;break;}
   case 0x1019:case 0x101a:{unsigned i=(op&7)-1;assert(a[i]>=0&&a[i]<32);d0=tex[i][a[i]++];break;}
   case 0x1080:assert(a0<320);dst[a0]=d0;break;
   case 0x5449:case 0x544a:a[(op&7)-1]+=2;break;
   case 0x43e9:case 0x45ea:a[op==0x45ea]+=si(w(rom,pc));pc+=2;break;
   case 0x4bed:a5+=w(rom,pc);pc+=2;break;
   default:fprintf(stderr,"unsupported callback opcode %04x at %x\n",op,pc-2);abort();
  }
 }
}
static uint32_t rng=0x519634;static uint32_t rnd(void){rng^=rng<<13;rng^=rng>>17;rng^=rng<<5;return rng;}
int main(int argc,char**argv){assert(argc==2||argc==3);const BZTProfile*p=bzt_identify_file(argv[1]);assert(p==bzt_profile(BZT_PROTOTYPE_3M));uint8_t*rom=malloc(p->size),*r=malloc(65536),*e=malloc(65536);FILE*f=fopen(argv[1],"rb");assert(f&&rom&&r&&e&&fread(rom,1,p->size,f)==p->size);fclose(f);uint8_t*retail=NULL;
 if(argc==3){retail=malloc(2097152);f=fopen(argv[2],"rb");assert(retail&&f&&fread(retail,1,2097152,f)==2097152&&fgetc(f)==EOF);fclose(f);}
 unsigned cases=0,spans=0,drawn=0,culled=0;
 for(unsigned height=0;height<=80;height++)for(unsigned k=0;k<128;k++){
  uint8_t bg[80],a[32],b[32],native[320],ref[320];for(unsigned i=0;i<80;i++)bg[i]=(uint8_t)rnd();for(unsigned i=0;i<32;i++){a[i]=(uint8_t)rnd();b[i]=(uint8_t)rnd();}memset(native,0x9a,320);memcpy(ref,native,320);reference(rom,0x3d60,height,bg,a,b,ref);assert(!bzt_july_draw_column(height,bg,a,b,native,sizeof native));assert(!memcmp(native,ref,320));if(retail){memset(ref,0x9a,320);reference(retail,0x4436,height,bg,a,b,ref);assert(!memcmp(native,ref,320));}cases++;
 }
 /* Synthetic genuine texture data spans with varying depth, all four
  * interleave lanes, culls, texture increments and record crossings.
  * Reference addresses derive from original D5CA/D6E2/D714 math. */
 for(unsigned k=0;k<2048;k++){
  memset(r,0,65536);unsigned left=rnd()%128,right=left+rnd()%(128-left),width=right-left+1,h0=rnd()%81,h1=rnd()%81;
  sw(r,0xe72,h0);sw(r,0xe82,h1);sw(r,0xe74,left);sw(r,0xe84,right);sw(r,0x1094,0xffff);sw(r,0x1096,0xffff);sl(r,0xed4,0x3d60);sl(r,0x3d38,0xa5ff8);sl(r,0xe9a,0xff8cea);sw(r,0xe86,0);sw(r,0xe88,255);
  for(unsigned i=0;i<16;i++){sw(r,0x8cea+4*i,10+i*2);sw(r,0x8cec+4*i,11+i*2);}for(unsigned i=0;i<160;i++)r[0x8b4a+i]=(uint8_t)rnd();for(unsigned i=0;i<128;i++)sw(r,0x8a4a+2*i,rnd()%81);
  memcpy(e,r,65536);BZTWallSpan s;assert(!bzt_july_span(p,r,&s)&&s.next_pc==0xd634);assert(s.a[0]==0xff624a+(left&3)+80*(left&~3u));assert(s.d[5]==width&&s.d[0]==3-(left&3));
  int depth=(int)h0*256,inc=((int)h1-(int)h0)*256/(int)width,step=16320/(int)width;unsigned tx=step,local_drawn=0,local_culled=0;
  for(unsigned x=left;x<=right;x++){
   unsigned d=(unsigned)(depth/256),dest=0x624a+(x&3)+80*(x&~3u),di=0x8a4a+2*x,record=(tx/4096)*4,off=(tx/256%16)*32,base=0xa5ff8,up;
   up=base+512*w(e,0x8cea+record)+off;unsigned low=base+512*w(e,0x8cec+record)+off;
   if(d>=w(e,di)){sw(e,di,d);reference(rom,0x3d60,d,e+0x8b4a+((x&1)?0:80),rom+up,rom+low,e+dest);local_drawn++;}else local_culled++;
   depth+=inc;tx+=step;
  }
  assert(!bzt_july_draw_span(p,rom,p->size,r,&s)&&s.next_pc==0xd756&&s.columns==width&&s.drawn==local_drawn&&s.culled==local_culled);
  if(memcmp(r+0x624a,e+0x624a,10240)||memcmp(r+0x8a4a,e+0x8a4a,256)){fprintf(stderr,"span mismatch k=%u left=%u right=%u h=%u/%u step=%d\n",k,left,right,h0,h1,step);abort();}
  spans++;drawn+=s.drawn;culled+=s.culled;
 }
 printf("PASS %u ROM-callback raster comparisons, %u full wall spans (%u drawn, %u culled columns)\n",cases,spans,drawn,culled);if(retail)printf("PASS %u independent retail ROM callback comparisons through the same shared native code\n",cases);free(retail);free(e);free(r);free(rom);return 0;
}
