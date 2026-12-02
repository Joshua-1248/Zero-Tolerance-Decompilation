#include "native_shared_direct_sprite_r548.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
/* Test the shared leaf on genuine ROM lookup tables, transparent and opaque
 * fixture pixels, all four screen edges and mixed signed depth columns. */
int main(int argc,char**argv){assert(argc==2);FILE*f=fopen(argv[1],"rb");assert(f);size_t n=3145728;uint8_t*rom=malloc(n+768),*r=malloc(65536),*expected=malloc(65536);assert(rom&&r&&expected&&fread(rom,1,n,f)==n);fclose(f);unsigned src=n,shade=n+512;for(unsigned i=0;i<512;i++)rom[src+i]=(i%7)?(uint8_t)(1+i%255):0;for(unsigned i=0;i<256;i++)rom[shade+i]=(uint8_t)(i^0xa5);n+=768;ZTDirectSpriteLayout p={0x101fc,0x10fea,0x624a,0x8a4a};unsigned widths[]={1,2,5,9,15,16,18,32},heights[]={1,4,16,18,32,80};int xs[]={-15,-1,0,50,127,128},ys[]={-20,-1,0,40,79,80};unsigned cases=0,changed=0;
for(unsigned a=0;a<8;a++)for(unsigned b=0;b<6;b++)for(unsigned c=0;c<6;c++)for(unsigned d=0;d<6;d++){unsigned wi=widths[a],he=heights[b];int x=xs[c],y=ys[d];memset(r,0x5a,65536);for(unsigned k=0;k<128;k++){r[p.depth+2*k]=0;r[p.depth+2*k+1]=(k%3)?50:100;}memcpy(expected,r,65536);unsigned rows=zt_sprite_r548_l(rom,p.vertical_table+4*he);unsigned column=0;for(unsigned i=0;i<wi;i++){if(wi<16)column+=zt_sprite_r548_w(rom,p.horizontal_table+32*wi+2*i);else column=32*(16*i/wi);int px=x+(int)i;if(px<0||px>=128||px%3==0)continue;for(unsigned j=0;j<he;j++){int py=y+(int)j;if(py<0||py>=80)continue;unsigned v=rom[src+column+rom[rows+j]];if(v){unsigned offset=p.raster+80*((unsigned)px&~3u)+((unsigned)px&3u)+4*(unsigned)py;expected[offset]=rom[shade+v];changed++;}}}assert(zt_shared_direct_sprite_r548(rom,n,r,p,src,shade,x,y,wi,he,75)>=0);assert(!memcmp(r,expected,65536));cases++;}
printf("PASS %u direct sprite fixtures, %u opaque depth-passing pixel writes, exact whole-RAM comparison\n",cases,changed);assert(changed);free(expected);free(r);free(rom);return 0;}
