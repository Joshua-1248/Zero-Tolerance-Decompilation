#ifndef ZT_NATIVE_DEDITHER_WORLD_R298_H
#define ZT_NATIVE_DEDITHER_WORLD_R298_H
#include "native_dedither_r298.h"
#include "native_present_r158.h"
/* The retail wall/actor art is 32x32, packed in vertical columns of
 * horizontal pairs. Require a complete opaque 3x3 checker in the source,
 * in both original indices and the actual shade table output. This catches
 * scaled checkerboards that no longer alternate in framebuffer space. */
static inline unsigned zt_r298_packed_checker(const uint8_t *art,const uint8_t *shade,unsigned pairx,unsigned y){
    if(!art||!shade||pairx>=16||y>=32)return 0;
    unsigned raw=art[pairx*32+y],a=raw>>4,b=raw&15u;
    unsigned shaded=shade[raw],sa=shaded>>4,sb=shaded&15u;
    if(!a||!b||a==b||!sa||!sb||sa==sb)return 0;
    /* Both lanes must be inside a complete 3x3 two-color source patch.
     * Check raw indices AND shaded indices, not a resized image. */
    for(int left=(int)(2u*pairx)-1;left<=(int)(2u*pairx);left++){
        if(left<0||left>29)continue;
        for(int top=(int)y-2;top<=(int)y;top++){
            if(top<0||top>29)continue;
            int ok=1;
            for(int j=top;j<top+3&&ok;j++)for(int x=left;x<left+3;x++){
                unsigned v=art[(unsigned)x/2u*32u+(unsigned)j],q=shade[v];
                unsigned ci=(x&1)?v&15u:v>>4,si=(x&1)?q&15u:q>>4;
                unsigned parity=((unsigned)x+(unsigned)j+y)&1u;
                if(ci!=(parity?b:a)||si!=(parity?sb:sa)){ok=0;break;}
            }
            if(ok)return shaded;
        }
    }
    return 0;
}
static inline uint32_t zt_r298_cram_rgb(const uint8_t *cram,unsigned i){
    unsigned v=(unsigned)cram[2*i]*256u+cram[2*i+1];
    return (((v>>1)&7u)*255u/7u)<<16|(((v>>5)&7u)*255u/7u)<<8|(((v>>9)&7u)*255u/7u);
}
static inline size_t zt_r298_world_dither_map(const ZTR206WallTrace *trace,
        const uint8_t *raster,const uint8_t *protect,const uint8_t *rom,size_t len,
        const uint8_t *cram,const uint32_t *raw,const uint16_t *owner,const uint8_t *palette,
        unsigned vx,unsigned vy,uint32_t *map,size_t *wall_count,size_t *actor_count){
    size_t n=0,wall=0,actor=0;
    if(!trace||!raster||!protect||!rom||!cram||!raw||!owner||!palette||!map||vx>64||vy>144)return 0;
    for(unsigned col=0;col<128;col++)for(unsigned y=0;y<80;y++){
        unsigned o=80u*(col&~3u)+(col&3u)+4u*y;
        const ZTR207ActorSample *s=&trace->sample[o];const ZTR206WallColumn *c=&trace->column[col];
        const uint8_t *art=NULL,*shade=NULL;unsigned pairx=0,ty=0,is_actor=0;
        if(trace->transparent[o].id||trace->transparent_prior[o].id)continue;
        if(s->id){
            if(s->id>trace->actor_count||s->id>ZT_R207_MAX_ACTORS||(protect[o]&2u)||s->source>=512||s->value!=raster[o])continue;
            uint32_t address=trace->actors[s->id-1].art;
            if(address>len||len-address<512||s->shade>len||len-s->shade<256)continue;
            art=rom+address;shade=rom+s->shade;pairx=s->source/32u;ty=s->source%32u;is_actor=1;
        }else if(c->valid&&trace->wall[o]&&!protect[o]&&c->direct_row[y]&&c->direct_row[y]<=64u){
            unsigned px=c->u256/256u;if(px>=64u)continue;
            unsigned row=c->direct_row[y]-1u,tex=c->tex[(px/16u)*2u+row/32u];
            size_t at=0x12ef26u+(size_t)tex*512u;
            if(tex>=255u||at>len||len-at<512u)continue;
            art=rom+at;shade=c->shade;pairx=px%16u;ty=row%32u;
        }else continue;
        unsigned pair=zt_r298_packed_checker(art,shade,pairx,ty);
        if(!pair||pair!=raster[o]||shade[art[pairx*32+ty]]!=pair)continue;
        for(unsigned lane=0;lane<2;lane++){
            size_t src=(size_t)(vy+y)*320u+vx+2u*col+lane;
            unsigned pi=palette[src],ci=lane?pair&15u:pair>>4;
            if(owner[src]!=o||pi>=64u||(pi&15u)!=ci||zt_r298_cram_rgb(cram,pi)!=(raw[src]&0xffffffu))continue;
            uint32_t a=zt_r298_cram_rgb(cram,(pi&48u)|(pair>>4)),b=zt_r298_cram_rgb(cram,(pi&48u)|(pair&15u));
            if(a==b)continue;
            if(!map[src])n++;
            map[src]=0x1000000u|zt_r298_midpoint(a,b);
            if(is_actor)actor++;else wall++;
        }
    }
    if(wall_count)*wall_count=wall;
    if(actor_count)*actor_count=actor;
    return n;
}
#endif
