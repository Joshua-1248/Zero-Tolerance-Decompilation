#ifndef ZT_NATIVE_AUTOMAP_ZOOM_R347_H
#define ZT_NATIVE_AUTOMAP_ZOOM_R347_H
#include "native_automap_zoom_r342.h"
#include <string.h>
#define ZT_R347_MAP_MAX 256u
static inline unsigned zt_r347_cells(int z){return z==-5?32u:z<=0&&z>=-4?10u+(unsigned)(-z)*5u:0u;}
static inline int zt_r347_zoom_step(int z,unsigned in,unsigned out){
    if(!zt_r347_cells(z))z=0;
    if(in==out)return z;
    if(in&&z<0)return z+1;
    if(out&&z>-5)return z-1;
    return z;
}
/* Full-resolution original sprite texels. Never overwrite the native region. */
static inline void r347_marker(const ZTNativeMenuVDP *v,unsigned tile,int x,int y,
        unsigned offx,unsigned offy,unsigned side,uint32_t *out){
    for(unsigned j=0;j<8;j++)for(unsigned i=0;i<8;i++){
        int dx=x+(int)i,dy=y+(int)j;
        if(dx<0||dy<0||(unsigned)dx>=side||(unsigned)dy>=side||
           ((unsigned)dx>=offx&&(unsigned)dx<offx+80u&&(unsigned)dy>=offy&&(unsigned)dy<offy+80u))continue;
        unsigned b=v->vram[(tile&0x7ffu)*32u+j*4u+i/2u];
        unsigned n=(i&1u)?b&15u:b>>4;
        if(n)out[(unsigned)dy*side+(unsigned)dx]=r342_color(v,((tile>>9)&48u)+n);
    }
}
static inline void r347_extended_markers(const uint8_t *ram,const uint8_t *rom,size_t len,
        const ZTNativeMenuVDP *v,unsigned base,unsigned ox,unsigned oy,unsigned x0,unsigned y0,unsigned cells,uint32_t *out){
    if(len<0xeb5au)return;
    unsigned table=(ram[0x1062u]&128u)?0xe956u:0xeb4au;
    unsigned tile=r342_word(rom,table+2u*(r342_word(ram,0x0eb6u)&7u));
    if(tile<0xe34fu||tile>0xe353u)return;
    unsigned offx=(ox-x0)*8u,offy=(oy-y0)*8u,side=cells*8u,slots[64];
    /* EB5A..EBDE: flag 0x10, matching level byte, then spatial clip.
     * Only spatial clip is expanded. Reverse order preserves SAT priority. */
    for(unsigned n=r343_actors(ram,slots);n;){
        unsigned a=slots[--n],x=r342_word(ram,a+32u),y=r342_word(ram,a+34u);
        if(!(r342_word(ram,a+4u)&16u)||ram[a+50u]!=ram[0x1029u]||
           x<x0*256u||y<y0*256u||x>=(x0+cells)*256u||y>=(y0+cells)*256u||
           r343_in_native(x>>8,y>>8,ox,oy))continue;
        /* Original raw SAT offset (230,262) minus screen map origin
         * (232,264) gives -2 native pixels. */
        r347_marker(v,tile+5u,(int)((x-x0*256u)/32u)-2,(int)((y-y0*256u)/32u)-2,offx,offy,side,out);
    }
    /* EAF2..EB1C: only the nonnegative mode marks these descriptors.
     * Original raw sprite offset is +2 pixels from each map cell. */
    if(!(ram[0x1062u]&128u))for(unsigned y=y0;y<y0+cells;y++)for(unsigned x=x0;x<x0+cells;x++){
        unsigned d=ram[0x7bc6u+ram[base+y*32u+x]];
        if(!r343_in_native(x,y,ox,oy)&&((d>=41u&&d<=43u)||(d>=101u&&d<=107u)))
            r347_marker(v,tile+5u,(int)((x-x0)*8u)+2,(int)((y-y0)*8u)+2,offx,offy,side,out);
    }
}
/* R349: predecode the union of the candidate 10x10 windows (at most
 * 14x14 cells). Preserve the original candidate order, clamping and tie-break. */
static inline unsigned r349_map_origin(const uint8_t *ram,const uint8_t *rom,unsigned base,
        unsigned cx,unsigned cy,const uint16_t live[100],unsigned *ox,unsigned *oy){
    const unsigned left=r342_clamp((int)cx-2,22),top=r342_clamp((int)cy-2,22);
    const unsigned width=r342_clamp((int)cx+2,22)-left+10u;
    const unsigned height=r342_clamp((int)cy+2,22)-top+10u;
    uint16_t decoded[14][14];
    for(unsigned j=0;j<height;j++)for(unsigned i=0;i<width;i++)
        decoded[j][i]=r342_tile(ram,rom,base,left+i,top+j);
    *ox=cx;*oy=cy;
    /* R351: a perfect centered match has the maximum possible score
     * and minimum possible distance. No other candidate can beat it,
     * even when clamping duplicates candidates at the map edges. */
    unsigned row=0;
    for(;row<10u;row++)
        if(memcmp(decoded[cy-top+row]+(cx-left),live+row*10u,10u*sizeof(uint16_t)))break;
    if(row==10u)return 100u;
    unsigned best=0,dist=UINT32_MAX;
    for(int dy=-2;dy<=2;dy++)for(int dx=-2;dx<=2;dx++){
        unsigned x=r342_clamp((int)cx+dx,22),y=r342_clamp((int)cy+dy,22),score=0;
        unsigned d=(unsigned)(dx*dx+dy*dy);
        for(unsigned j=0;j<10;j++)for(unsigned i=0;i<10;i++)
            score+=decoded[y-top+j][x-left+i]==live[j*10+i];
        if(score>best||(score==best&&d<dist)){best=score;dist=d;*ox=x;*oy=y;}
    }
    return best;
}
/* R350: the VDP palette is immutable during a synchronous sample. Decode
 * CRAM once, then expand each packed VRAM byte into two original texels. */
static inline void r350_palette(const ZTNativeMenuVDP *v,uint32_t palette[64]){
    for(unsigned i=0;i<64;i++)palette[i]=r342_color(v,i);
}
static inline void r350_tile_decode(const ZTNativeMenuVDP *v,unsigned tile,
        const uint32_t palette[64],uint32_t out[64]){
    uint32_t colors[16];
    colors[0]=palette[v->reg[7]&63u];
    for(unsigned i=1;i<16;i++)colors[i]=palette[((tile>>9)&48u)+i];
    const uint8_t *packed=v->vram+(tile&0x7ffu)*32u;
    for(unsigned i=0;i<32;i++){
        unsigned b=packed[i];out[2u*i]=colors[b>>4];out[2u*i+1u]=colors[b&15u];
    }
}
static inline int zt_r347_automap(const uint8_t *ram,const uint8_t *rom,size_t len,
        const ZTNativeMenuVDP *v,const uint32_t *frame,size_t stride,
        unsigned px,unsigned py,int zoom,uint32_t out[ZT_R347_MAP_MAX*ZT_R347_MAP_MAX]){
    unsigned cells=zt_r347_cells(zoom),side=cells*8u;
    if(!ram||!rom||!v||!frame||!out||len<0xe33eu||stride<320u||
       cells<=10u||px>31u||py>31u||!zt_r346_map_sample_safe(v))return 0;
    unsigned ptr=(r342_word(ram,0x1024u)<<16)|r342_word(ram,0x1026u);
    if(ptr<0xff0000u||ptr>0xfffc00u)return 0;
    unsigned base=ptr&65535u,cx=r342_clamp((int)px-5,22),cy=r342_clamp((int)py-5,22);
    unsigned ox,oy;
    uint16_t live[100];
    for(unsigned y=0;y<10;y++)for(unsigned x=0;x<10;x++)live[y*10+x]=(uint16_t)r342_word(v->vram,0xc89au+y*128u+x*2u);
    unsigned best=r349_map_origin(ram,rom,base,cx,cy,live,&ox,&oy);
    if(best<95u)return 0;
    unsigned extra=(cells-10u)/2u,x0=r342_clamp((int)ox-(int)extra,32u-cells),y0=r342_clamp((int)oy-(int)extra,32u-cells);
    unsigned offx=(ox-x0)*8u,offy=(oy-y0)*8u;
    /* Decode each original 8x8 tile once, retaining every texel. */
    uint8_t ready[256]={0};uint32_t decoded[256][64],palette[64];
    r350_palette(v,palette);
    for(unsigned y=0;y<cells;y++)for(unsigned x=0;x<cells;x++){
        if(r343_in_native(x+x0,y+y0,ox,oy))continue;
        unsigned tile=r342_tile(ram,rom,base,x+x0,y+y0),key=tile-0xe347u;
        if(!ready[key]){
            r350_tile_decode(v,tile,palette,decoded[key]);
            ready[key]=1;
        }
        for(unsigned j=0;j<8;j++)memcpy(out+(y*8u+j)*side+x*8u,decoded[key]+j*8u,8u*sizeof(uint32_t));
    }
    /* Copy the composed native region without guessing individual marker pixels. */
    for(unsigned y=0;y<80;y++)memcpy(out+(offy+y)*side+offx,frame+(136u+y)*stride+104u,80u*sizeof(uint32_t));
    r347_extended_markers(ram,rom,len,v,base,ox,oy,x0,y0,cells,out);
    return 1;
}
/* Single final scaling pass. Nearest for enlargement, area coverage for
 * minification. Use integer weights, not brightest-pixel selection. */
typedef struct {unsigned first,last,lo,hi,unit;} ZTR347MapSpan;
static inline ZTR347MapSpan r347_span(unsigned p,unsigned dst,unsigned src){
    if(dst>=src){unsigned i=(unsigned)(((uint64_t)p*2u+1u)*src/(2u*dst));return (ZTR347MapSpan){i,i,0,1,1};}
    unsigned lo=p*src,hi=lo+src;
    return (ZTR347MapSpan){lo/dst,(hi-1u)/dst,lo,hi,dst};
}
static inline unsigned r347_weight(ZTR347MapSpan s,unsigned i){
    if(s.first==s.last)return s.hi-s.lo;
    unsigned a=i*s.unit,b=a+s.unit;
    return (b<s.hi?b:s.hi)-(a>s.lo?a:s.lo);
}
static inline uint32_t zt_r347_map_pixel(const uint32_t *src,unsigned side,unsigned x,unsigned y,unsigned w,unsigned h){
    ZTR347MapSpan a=r347_span(x,w,side),b=r347_span(y,h,side);
    if(a.first==a.last&&b.first==b.last)return src[b.first*side+a.first];
    unsigned r=0,g=0,bl=0,total=(a.hi-a.lo)*(b.hi-b.lo);
    for(unsigned j=b.first;j<=b.last;j++)for(unsigned i=a.first;i<=a.last;i++){
        unsigned weight=r347_weight(a,i)*r347_weight(b,j),c=src[j*side+i];
        r+=((c>>16)&255u)*weight;g+=((c>>8)&255u)*weight;bl+=(c&255u)*weight;
    }
    return 0xff000000u|((r+total/2u)/total)<<16|((g+total/2u)/total)<<8|((bl+total/2u)/total);
}
static inline ZTR346MapPlan zt_r347_zoom_plan(ZTR345MapClock *c,int active,
        const ZTNativeMenuVDP *v,uint64_t vblank,unsigned level,int zoom){
    if(!active||zoom>=0||!zt_r347_cells(zoom)||!zt_r346_map_sample_safe(v)){
        c->valid=0;return ZT_R346_MAP_HIDDEN;
    }
    return zt_r345_zoom_due(c,vblank,level,zoom)?ZT_R346_MAP_SAMPLE:ZT_R346_MAP_REUSE;
}
#endif
