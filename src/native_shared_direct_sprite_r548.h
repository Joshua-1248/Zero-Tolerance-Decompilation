#ifndef ZT_NATIVE_SHARED_DIRECT_SPRITE_R548_H
#define ZT_NATIVE_SHARED_DIRECT_SPRITE_R548_H
#include <stdint.h>
#include <stddef.h>
/* Ordinary 16x32 direct sprite (optionally horizontally mirrored). The shared retail/July
 * scaling tables are cartridge data, not instructions. The two native
 * renderers have different raster/depth/colour-table addresses; this
 * bounded leaf accepts those as layout data. The original large-width
 * path uses an error accumulator (16/width), the small-width path uses
 * the ROM's cumulative byte offsets, and the vertical path uses a
 * ROM-authored source-row lookup through height 80; the original
 * large-height branch ($F9E4/$FB2E in July) uses a 16.16 accumulator. */
typedef struct {uint32_t vertical_table,horizontal_table;unsigned raster,depth;} ZTDirectSpriteLayout;
static inline unsigned zt_sprite_r548_w(const uint8_t*r,unsigned a){return ((unsigned)r[a]<<8)|r[a+1];}
static inline uint32_t zt_sprite_r548_l(const uint8_t*r,unsigned a){return (uint32_t)zt_sprite_r548_w(r,a)<<16|zt_sprite_r548_w(r,a+2);}
static inline int zt_shared_direct_sprite_flip_r564(const uint8_t*rom,size_t n,uint8_t*r,ZTDirectSpriteLayout p,uint32_t src,uint32_t shade,int x,int y,unsigned width,unsigned height,unsigned depth,int flip){
 if(!width||!height||x>=128||y>=80||x+(int)width<=0||y+(int)height<=0)return 0;
 if(height>32767||width>32767||p.raster>65536u-10240u||p.depth>65536u-256u||src>n||n-src<512||shade>n||n-shade<256 )return -1;
 unsigned top=y<0?(unsigned)-y:0,bottom=(y+(int)height>80)?(unsigned)(80-y):height;
 uint8_t sampled[80];
 if(height<=80){
  if(p.vertical_table>n||n-p.vertical_table<4*(height+1))return -1;
  uint32_t rows=zt_sprite_r548_l(rom,p.vertical_table+4*height);
  if(rows>n||n-rows<height)return -1;
  for(unsigned i=0;i<height;i++)if(rom[rows+i]>=32)return -1;
  for(unsigned j=top;j<bottom;j++)sampled[j-top]=rom[rows+j];
 }else{
  /* The original large-column routine advances the destination before
   * its first write. It can write one byte beyond the clipped bottom,
   * and fetch the next source byte on the final carry. Preserve this
   * cartridge behavior inside the 64 KiB RAM buffer. */
  if(n-src<513||p.raster>65536u-10244u)return -1;
 }

 unsigned offsets[16]={0};
 if(width<16){
  if(p.horizontal_table>n||n-p.horizontal_table<32*(width+1))return -1;
  unsigned off=0;for(unsigned i=0;i<width;i++){off+=zt_sprite_r548_w(rom,p.horizontal_table+32*width+2*i);if(off>480)return -1;offsets[i]=off;}
 }
 unsigned first=x<0?(unsigned)-x:0,last=(x+(int)width>128)?(unsigned)(128-x):width;
 for(unsigned i=first;i<last;i++){
  unsigned col=(unsigned)(x+(int)i),offset=width<16?offsets[i]:32*((i*16)/width);
  if(flip)offset=480-offset;
  if((int16_t)depth<(int16_t)zt_sprite_r548_w(r,p.depth+2*col))continue;
  unsigned dst=p.raster+80*(col&~3u)+(col&3u);
  if(height<=80){
   for(unsigned j=top;j<bottom;j++){
    unsigned v=rom[src+offset+sampled[j-top]];
    if(v)r[dst+4*(unsigned)(y+(int)j)]=rom[shade+v];
   }
  }else{
   unsigned step=0x200000u/height,row=top*32u/height;
   unsigned phase=((top*32u%height)*step)>>5;
   unsigned raw=rom[src+offset+row],value=raw?rom[shade+raw]:0;
   for(unsigned j=top;j<bottom;j++){
    unsigned sum=phase+step,carry=sum>>16;phase=sum&65535u;
    if(carry){row++;raw=rom[src+offset+row];value=raw?rom[shade+raw]:0;}
    if(carry?raw!=0:value!=0)r[dst+4*(unsigned)(y+(int)j+1)]=(uint8_t)value;
   }
  }
 }
 return 1;
}
static inline int zt_shared_direct_sprite_r548(const uint8_t*rom,size_t n,uint8_t*r,ZTDirectSpriteLayout p,uint32_t src,uint32_t shade,int x,int y,unsigned width,unsigned height,unsigned depth){
 return zt_shared_direct_sprite_flip_r564(rom,n,r,p,src,shade,x,y,width,height,depth,0);
}
#endif
