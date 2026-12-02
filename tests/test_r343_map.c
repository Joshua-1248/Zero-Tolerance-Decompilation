#include "native_automap_zoom_r342.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
static uint8_t ram[65536],rom[0xeb5a];
static ZTNativeMenuVDP v;
static uint32_t out[6400],frame[320*224];
static void w(uint8_t *p,unsigned a,unsigned n){p[a]=(uint8_t)(n>>8);p[a+1]=(uint8_t)n;}
static void l(uint8_t *p,unsigned a,unsigned n){w(p,a,n>>16);w(p,a+2,n);}
static void actor(unsigned i,unsigned next,unsigned flag,unsigned x,unsigned y,unsigned level){
 unsigned a=0x11e8u+i*76u;l(ram,a,next);w(ram,a+4,flag);w(ram,a+32,x);w(ram,a+34,y);ram[a+50]=(uint8_t)level;
}
static void clear(void){memset(out,0,sizeof out);}
int main(void){
 const unsigned base=0x7000;unsigned slots[64];
 w(rom,0xeb4a,0xe34f);w(rom,0xe956,0xe34f);
 w(v.cram,2*49,0x00ee);memset(v.vram+0x354*32,0x11,32);
 uint32_t color=r342_color(&v,49);
 /* expanded origin (6,6), native (11,11), native pixels 20..59 */
 w(ram,0x24e8,5);l(ram,0x24ea,0xff11e8);ram[0x1029]=2;
 actor(0,0xff11e8+76,16,8*256+128,8*256+128,2);
 actor(1,0xff11e8+2*76,0,9*256+128,8*256+128,2);
 actor(2,0xff11e8+3*76,16,8*256+128,9*256+128,3);
 actor(3,0xff11e8+4*76,16,16*256,16*256,2);
 actor(4,0,16,26*256,8*256,2);
 assert(r343_actors(ram,slots)==5);
 r343_extended_markers(ram,rom,sizeof rom,&v,base,11,11,6,6,out);
 assert(out[9*80+9]==color);assert(!out[9*80+13]);assert(!out[13*80+9]);assert(!out[40*80+40]);assert(!out[9*80+79]);
 /* Exact inclusive lower and exclusive upper bounds, clipped sprite. */
 actor(0,0xff11e8+76,16,6*256,6*256,2);clear();r343_extended_markers(ram,rom,sizeof rom,&v,base,11,11,6,6,out);assert(out[0]==color);
 /* All original descriptor ranges, branch gate, off-by-one exclusions. */
 w(ram,0x24e8,0);l(ram,0x24ea,0);clear();
 const unsigned types[]={40,41,43,44,100,101,107,108};
 for(unsigned i=0;i<8;i++){ram[base+7*32+7+i]=(uint8_t)(i+1);ram[0x7bc6+i+1]=(uint8_t)types[i];}
 r343_extended_markers(ram,rom,sizeof rom,&v,base,11,11,6,6,out);
 for(unsigned i=0;i<8;i++)assert((out[5*80+5+i*4]!=0)==(i==1||i==2||i==5||i==6));
 ram[0x1062]=128;clear();r343_extended_markers(ram,rom,sizeof rom,&v,base,11,11,6,6,out);for(unsigned i=0;i<6400;i++)assert(!out[i]);
 /* Invalid, cyclic, misaligned, oversized chains reject before drawing. */
 w(ram,0x24e8,2);l(ram,0x24ea,0xff11e8);actor(0,0xff11e8,16,6*256,6*256,2);assert(!r343_actors(ram,slots));
 clear();r343_extended_markers(ram,rom,sizeof rom,&v,base,11,11,6,6,out);assert(!out[0]);
 l(ram,0x24ea,0xff11e9);assert(!r343_actors(ram,slots));w(ram,0x24e8,65);assert(!r343_actors(ram,slots));
 /* Entire public zoom path: original view untouched, expanded actor visible. */
 memset(ram,0,sizeof ram);memset(v.vram+0x347*32,0,32);w(ram,0x1024,0xff);w(ram,0x1026,base);v.reg[1]=0x40;v.reg[4]=6;v.reg[12]=1;v.reg[16]=1;
 for(unsigned y=0;y<10;y++)for(unsigned x=0;x<10;x++)w(v.vram,0xc89a+y*128+x*2,0xe347);
 for(unsigned i=0;i<320*224;i++)frame[i]=r342_color(&v,0);
 w(ram,0x24e8,1);l(ram,0x24ea,0xff11e8);actor(0,0,16,8*256+128,8*256+128,0);
 uint8_t saved[65536];memcpy(saved,ram,sizeof ram);
 assert(zt_r342_automap(ram,rom,sizeof rom,&v,frame,320,16,16,-1,out));assert(out[9*80+9]==color);assert(!memcmp(saved,ram,sizeof ram));
 assert(!zt_r342_automap(ram,rom,sizeof rom,&v,frame,320,16,16,0,out));
 puts("PASS R343 actor visibility, level filter, descriptor branches, edge clipping, bad chains, native region and RAM preservation");
}
