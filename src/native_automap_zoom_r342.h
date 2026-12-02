#ifndef ZT_NATIVE_AUTOMAP_ZOOM_R342_H
#define ZT_NATIVE_AUTOMAP_ZOOM_R342_H
#include "native_game_r158.h"
/* Host-only zoom: -1 = 20 cells, 0 = original 10, +1 = 5. */
static inline int zt_r342_zoom_step(int zoom,unsigned in,unsigned out){
    if(in==out)return zoom;
    if(in&&zoom<1)return zoom+1;
    if(out&&zoom> -1)return zoom-1;
    return zoom;
}
static inline unsigned r342_word(const uint8_t *p,unsigned a){return p[a]*256u+p[a+1u];}
static inline unsigned r342_clamp(int n,unsigned limit){return n<0?0u:(unsigned)n>limit?limit:(unsigned)n;}
static inline uint16_t r342_tile(const uint8_t *ram,const uint8_t *rom,unsigned base,unsigned x,unsigned y){
    return (uint16_t)(0xe347u+rom[0xe23eu+ram[0x7bc6u+ram[base+y*32u+x]]]);
}
static inline uint32_t r342_color(const ZTNativeMenuVDP *v,unsigned i){
    unsigned c=r342_word(v->cram,2u*(i&63u));
    return 0xff000000u|(((c>>1)&7u)*255u/7u)<<16|(((c>>5)&7u)*255u/7u)<<8|(((c>>9)&7u)*255u/7u);
}
static inline uint32_t r342_texel(const ZTNativeMenuVDP *v,unsigned tile,unsigned x,unsigned y){
    unsigned a=(tile&0x7ffu)*32u+y*4u+x/2u,b=v->vram[a];
    unsigned n=(x&1u)?b&15u:b>>4;
    return r342_color(v,n?((tile>>9)&48u)+n:v->reg[7]&63u);
}
static inline unsigned r342_light(uint32_t c){return ((c>>16)&255u)+((c>>8)&255u)+(c&255u);}
/* Retail gameplay uses plane B at C000 (reg4=6) and plane A at E000.
 * The earlier R209 fixture used plane A at C000. Accept either, with the
 * actual 100 name-table words checked in both cases. */
static inline int zt_r342_map_layout(const ZTNativeMenuVDP *v){
    return zt_r209_map_layout(v);
}
/* R343: the original EB5A actor list is 64 fixed 76-byte records.
 * Validate the complete chain before drawing; a broken chain is ignored. */
static inline unsigned r343_long(const uint8_t *p,unsigned a){return (r342_word(p,a)<<16)|r342_word(p,a+2u);}
static inline unsigned r343_actors(const uint8_t *ram,unsigned slots[64]){
    unsigned n=r342_word(ram,0x24e8u),a=r343_long(ram,0x24eau);uint64_t seen=0;
    if(n>64u)return 0;
    for(unsigned i=0;i<n;i++){
        if(a<0xff11e8u||a>=0xff24e8u||(a-0xff11e8u)%76u)return 0;
        unsigned slot=(a-0xff11e8u)/76u;
        if(seen&(UINT64_C(1)<<slot))return 0;
        seen|=UINT64_C(1)<<slot;slots[i]=a&65535u;a=r343_long(ram,slots[i]);
    }
    return a?0:n;
}
static inline int r343_in_native(unsigned x,unsigned y,unsigned ox,unsigned oy){
    return x>=ox&&x<ox+10u&&y>=oy&&y<oy+10u;
}
/* Original SAT marker patterns are 8x8, transparent index 0. Reduce to
 * 4x4 using only opaque texels, and never touch the original map region. */
static inline void r343_marker(const ZTNativeMenuVDP *v,unsigned tile,int x,int y,
        unsigned offx,unsigned offy,uint32_t out[6400]){
    for(unsigned j=0;j<4;j++)for(unsigned i=0;i<4;i++){
        int dx=x+(int)i,dy=y+(int)j;
        if(dx<0||dy<0||dx>=80||dy>=80||
           ((unsigned)dx>=offx&&(unsigned)dx<offx+40u&&(unsigned)dy>=offy&&(unsigned)dy<offy+40u))continue;
        unsigned best=0;uint32_t color=0;
        for(unsigned sy=0;sy<2;sy++)for(unsigned sx=0;sx<2;sx++){
            unsigned px=i*2u+sx,py=j*2u+sy;
            unsigned b=v->vram[(tile&0x7ffu)*32u+py*4u+px/2u];
            unsigned n=(px&1u)?b&15u:b>>4;
            if(n){uint32_t c=r342_color(v,((tile>>9)&48u)+n);unsigned light=r342_light(c)+1u;
                if(light>best){best=light;color=c;}}
        }
        if(best)out[(unsigned)dy*80u+(unsigned)dx]=color;
    }
}
static inline void r343_extended_markers(const uint8_t *ram,const uint8_t *rom,size_t len,
        const ZTNativeMenuVDP *v,unsigned base,unsigned ox,unsigned oy,unsigned x0,unsigned y0,uint32_t out[6400]){
    if(len<0xeb5au)return;
    unsigned table=(ram[0x1062u]&128u)?0xe956u:0xeb4au;
    unsigned tile=r342_word(rom,table+2u*(r342_word(ram,0x0eb6u)&7u));
    if(tile<0xe34fu||tile>0xe353u)return;
    unsigned offx=(ox-x0)*4u,offy=(oy-y0)*4u,slots[64];
    /* EB5A..EBDE: flag 0x10, matching level byte, then spatial clip.
     * Only spatial clip is expanded. Reverse order preserves SAT priority. */
    for(unsigned n=r343_actors(ram,slots);n;){
        unsigned a=slots[--n],x=r342_word(ram,a+32u),y=r342_word(ram,a+34u);
        if(!(r342_word(ram,a+4u)&16u)||ram[a+50u]!=ram[0x1029u]||
           x<x0*256u||y<y0*256u||x>=(x0+20u)*256u||y>=(y0+20u)*256u||
           r343_in_native(x>>8,y>>8,ox,oy))continue;
        /* Original raw SAT offset (230,262) minus screen map origin
         * (232,264) gives -2 native pixels; half scale gives -1. */
        r343_marker(v,tile+5u,(int)((x-x0*256u)/64u)-1,(int)((y-y0*256u)/64u)-1,offx,offy,out);
    }
    /* EAF2..EB1C: only the nonnegative mode marks these descriptors.
     * Original raw sprite offset is +2 pixels from each map cell. */
    if(!(ram[0x1062u]&128u))for(unsigned y=y0;y<y0+20u;y++)for(unsigned x=x0;x<x0+20u;x++){
        unsigned d=ram[0x7bc6u+ram[base+y*32u+x]];
        if(!r343_in_native(x,y,ox,oy)&&((d>=41u&&d<=43u)||(d>=101u&&d<=107u)))
            r343_marker(v,tile+5u,(int)((x-x0)*4u)+1,(int)((y-y0)*4u)+1,offx,offy,out);
    }
}
/* R346: cached and fresh zoom pixels obey identical display guards. */
static inline int zt_r346_map_sample_safe(const ZTNativeMenuVDP *v){
    return v&&!(v->reg[12]&14u)&&!v->dma_68k_active&&!v->dma_fill_active&&
           !v->dma_copy_active&&zt_r342_map_layout(v);
}
/* Match the composed original 10x10 map to level cells near the player.
 * Never modify the original RAM, VDP, discovery, or gameplay timing. */
static inline int zt_r342_automap(const uint8_t *ram,const uint8_t *rom,size_t len,
        const ZTNativeMenuVDP *v,const uint32_t *frame,size_t stride,
        unsigned px,unsigned py,int zoom,uint32_t out[6400]){
    if(!ram||!rom||!v||!frame||!out||len<0xe33eu||stride<320u||
       (zoom!=1&&zoom!= -1)||px>31u||py>31u||!zt_r346_map_sample_safe(v))return 0;
    unsigned ptr=(r342_word(ram,0x1024u)<<16)|r342_word(ram,0x1026u);
    if(ptr<0xff0000u||ptr>0xfffc00u)return 0;
    unsigned base=ptr&65535u,cx=r342_clamp((int)px-5,22),cy=r342_clamp((int)py-5,22);
    unsigned ox=cx,oy=cy,best=0,dist=UINT32_MAX;
    uint16_t live[100];
    for(unsigned y=0;y<10;y++)for(unsigned x=0;x<10;x++)live[y*10+x]=(uint16_t)r342_word(v->vram,0xc89au+y*128u+x*2u);
    for(int dy=-2;dy<=2;dy++)for(int dx=-2;dx<=2;dx++){
        unsigned x=r342_clamp((int)cx+dx,22),y=r342_clamp((int)cy+dy,22),score=0;
        unsigned d=(unsigned)(dx*dx+dy*dy);
        for(unsigned j=0;j<10;j++)for(unsigned i=0;i<10;i++)score+=r342_tile(ram,rom,base,x+i,y+j)==live[j*10+i];
        if(score>best||(score==best&&d<dist)){best=score;dist=d;ox=x;oy=y;}
    }
    if(best<95u)return 0;
    const uint32_t *src=frame+136u*stride+104u;
    if(zoom==1){
        unsigned x0=r342_clamp((int)px-(int)ox-2,5)*8u,y0=r342_clamp((int)py-(int)oy-2,5)*8u;
        for(unsigned y=0;y<80;y++)for(unsigned x=0;x<80;x++)out[y*80+x]=src[(y0+y/2)*stride+x0+x/2];
        return 1;
    }
    unsigned x0=r342_clamp((int)ox-5,12),y0=r342_clamp((int)oy-5,12);
    /* R344: resolve each cell once, downsample each distinct tile at most
     * once per call. Map words E347..E446 give 256 possible entries.
     * Local cache observes all VRAM/CRAM changes on the next call.
     * Strict > and row-major order preserve equal-brightness tie behavior. */
    uint8_t ready[256]={0};
    uint32_t reduced[256][16];
    for(unsigned ty=y0;ty<y0+20u;ty++)for(unsigned tx=x0;tx<x0+20u;tx++){
        unsigned tile=r342_tile(ram,rom,base,tx,ty);
        if(tx>=ox&&tx<ox+10&&ty>=oy&&ty<oy+10)tile=live[(ty-oy)*10+tx-ox];
        unsigned key=tile-0xe347u;
        uint32_t *block=reduced[key];
        if(!ready[key]){
            for(unsigned y=0;y<4;y++)for(unsigned x=0;x<4;x++){
                unsigned sx=x*2u,sy=y*2u;
                uint32_t color=r342_texel(v,tile,sx,sy);
                unsigned light=r342_light(color);
                for(unsigned j=0;j<2;j++)for(unsigned i=0;i<2;i++){
                    uint32_t p=r342_texel(v,tile,sx+i,sy+j);
                    unsigned l=r342_light(p);
                    if(l>light){color=p;light=l;}
                }
                block[y*4+x]=color;
            }
            ready[key]=1;
        }
        unsigned dx=(tx-x0)*4u,dy=(ty-y0)*4u;
        for(unsigned y=0;y<4;y++)for(unsigned x=0;x<4;x++)out[(dy+y)*80u+dx+x]=block[y*4+x];
    }
    /* Expand only markers permitted by the original display rules. */
    r343_extended_markers(ram,rom,len,v,base,ox,oy,x0,y0,out);
    /* Preserve existing marker pixels exactly as before. */
    unsigned offx=(ox-x0)*4u,offy=(oy-y0)*4u;
    for(unsigned y=0;y<80;y++)for(unsigned x=0;x<80;x++){
        unsigned tile=live[(y/8)*10+x/8];uint32_t p=src[y*stride+x];
        if((p&0xffffffu)!=(r342_texel(v,tile,x%8,y%8)&0xffffffu))out[(offy+y/2)*80+offx+x/2]=p;
    }
    return 1;
}
/* R345: one successful zoom sample per two virtual VBlanks. A zoom or
 * floor change bypasses the clock; invalid samples are never reused. */
typedef struct {uint64_t slot;unsigned level;int zoom,valid;} ZTR345MapClock;
static inline int zt_r345_zoom_due(const ZTR345MapClock *c,uint64_t vblank,unsigned level,int zoom){
    return !c->valid||c->slot!=zt_r345_map_slot(vblank)||c->level!=level||c->zoom!=zoom;
}
static inline void zt_r345_zoom_commit(ZTR345MapClock *c,uint64_t vblank,unsigned level,int zoom,int valid){
    c->slot=zt_r345_map_slot(vblank);c->level=level;c->zoom=zoom;c->valid=valid;
}
/* Invalidate a successful sample as soon as eligibility is lost, even
 * within the same VBlank slot. Returning to a safe layout forces a sample. */
typedef enum {ZT_R346_MAP_HIDDEN,ZT_R346_MAP_REUSE,ZT_R346_MAP_SAMPLE} ZTR346MapPlan;
static inline ZTR346MapPlan zt_r346_zoom_plan(ZTR345MapClock *c,int active,
        const ZTNativeMenuVDP *v,uint64_t vblank,unsigned level,int zoom){
    if(!active||(zoom!=1&&zoom!= -1)||!zt_r346_map_sample_safe(v)){
        c->valid=0;return ZT_R346_MAP_HIDDEN;
    }
    return zt_r345_zoom_due(c,vblank,level,zoom)?ZT_R346_MAP_SAMPLE:ZT_R346_MAP_REUSE;
}
/* A presentation cache hit is not valid if the overlay must change. */
static inline int zt_r346_zoom_same_frame(ZTR346MapPlan plan,int was_visible){
    return plan!=ZT_R346_MAP_SAMPLE&&!!was_visible==(plan==ZT_R346_MAP_REUSE);
}
#endif
