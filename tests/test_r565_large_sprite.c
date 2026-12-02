#include "bzt/bzt_game_motion_r540.h"
#include "native_shared_direct_sprite_r548.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
/* Compare July's translated large-height column with the existing
 * retail native $F104 leaf. ROM audit: 62 bytes, two relocated fields.
 * Deliberately test the original pre-increment and last-byte spill. */
int main(int argc,char**argv){assert(argc==2);FILE*f=fopen(argv[1],"rb");assert(f);size_t n=3145728;uint8_t*rom=malloc(n+769),*r=malloc(65536),*want=malloc(65536),*scratch=malloc(65536);assert(rom&&r&&want&&scratch&&fread(rom,1,n,f)==n);fclose(f);unsigned src=n,shade=n+513;for(unsigned i=0;i<513;i++)rom[src+i]=(i%7)?(uint8_t)(1+i%255):0;for(unsigned i=0;i<256;i++)rom[shade+i]=(uint8_t)(i^0xa5);n+=769;
 ZTDirectSpriteLayout p={0x101fc,0x10fea,0x624a,0x8a4a};unsigned cases=0,spills=0;unsigned widths[]={1,9,16,31};int xs[]={-7,0,62,127},ys[]={-92,-80,-41,-1,0,19,79};
 for(unsigned h=81;h<=93;h++)for(unsigned wi=0;wi<4;wi++)for(unsigned xi=0;xi<4;xi++)for(unsigned yi=0;yi<7;yi++)for(int flip=0;flip<2;flip++){
  unsigned width=widths[wi];int x=xs[xi],y=ys[yi];memset(r,0x5a,65536);for(unsigned k=0;k<128;k++){r[p.depth+2*k]=0;r[p.depth+2*k+1]=k%3?50:100;}memcpy(want,r,65536);unsigned off=0;
  if(y+(int)h>0)for(unsigned i=0;i<width;i++){
   if(width<16)off+=zt_sprite_r548_w(rom,p.horizontal_table+32*width+2*i);else off=32*(i*16/width);
   int col=x+(int)i;if(col<0||col>=128||(int16_t)zt_sprite_r548_w(want,p.depth+2*col)>75)continue;
   unsigned top=y<0?(unsigned)-y:0,bot=y+(int)h>80?(unsigned)(80-y):h,visible=bot-top,step=0x200000u/h;
   unsigned start=top*32/h,phase=((top*32%h)*step)>>5,dst=p.raster+80*((unsigned)col&~3u)+((unsigned)col&3u)+4*(unsigned)(y+(int)top);
   memset(scratch,0,65536);memcpy(scratch+0x4000,rom+src+(flip?480-off:off),33);memcpy(scratch+0x5000,rom+shade,256);
   for(unsigned k=0;k<=visible;k++)scratch[0x6000+4*k]=want[dst+4*k];
   ZTCpu c={0};c.ram=scratch;c.a[0]=0xff6000;c.a[1]=0xff4000+start;c.a[3]=0xff5000;c.d[2]=step;WR16(&c,0xff1090,visible-1);WR16(&c,0xff108e,phase);
   assert(!bzt_r540_native(&c,0xf104));assert(scratch[0x6000]==want[dst]);
   for(unsigned k=1;k<=visible;k++){if(k==visible&&y+(int)bot==80&&want[dst+4*k]!=scratch[0x6000+4*k])spills++;want[dst+4*k]=scratch[0x6000+4*k];}
  }
  assert(zt_shared_direct_sprite_flip_r564(rom,n,r,p,src,shade,x,y,width,h,75,flip)>=0);if(memcmp(r,want,65536)){fprintf(stderr,"mismatch h=%u w=%u x=%d y=%d flip=%d\n",h,width,x,y,flip);for(unsigned z=0;z<65536;z++)if(r[z]!=want[z])fprintf(stderr,"%04x got=%02x want=%02x\n",z,r[z],want[z]);return 1;}cases++;
 }
 printf("PASS %u large-sprite cases compared with native retail $F104, %u original bottom-edge writes\n",cases,spills);free(rom);free(r);free(want);free(scratch);return 0;}
