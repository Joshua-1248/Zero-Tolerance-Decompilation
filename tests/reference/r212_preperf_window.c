#include "native_window3d_r176.h"
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

static unsigned diff_limit(uint32_t a,uint32_t b){
    unsigned max=0;
    for(unsigned shift=0;shift<=16;shift+=8){
        unsigned aa=(a>>shift)&255u,bb=(b>>shift)&255u;
        unsigned d=aa>bb?aa-bb:bb-aa;
        if(d>max)max=d;
    }
    return max;
}

static int wall_overlay(const ZTR162WorldScene *scene,
                          const uint32_t *original,size_t orig_pixels,
                          unsigned orig_stride,uint32_t *out,size_t out_pixels,
                          unsigned out_stride,unsigned width,unsigned height,
                          ZTR176WindowStats *stats,
                          const uint16_t *owner,const uint8_t *actor,
                          unsigned fit_w,unsigned fit_h,unsigned x0,unsigned y0){
    ZTR176WindowStats st={0};
    uint32_t *low=NULL,*hi=NULL;
    int ret=-1;
    /* Never overwrite output on invalid arguments or failed world lookup. */
    if(!scene||!original||!out||!width||!height||
       width>4096u||height>4096u||width<16u||height<16u||
       orig_stride<320u||
       orig_pixels<(size_t)orig_stride*224u||
       out_stride<width||out_stride>SIZE_MAX/height||
       out_pixels<(size_t)out_stride*height)return -1;
    low=(uint32_t*)malloc((size_t)ZT_R176_VIEW_W*ZT_R176_VIEW_H*sizeof(*low));
    hi=(uint32_t*)malloc((size_t)width*height*sizeof(*hi));
    if(!low||!hi)goto cleanup;
    if(zt_r162_world_render(scene,low,
          (size_t)ZT_R176_VIEW_W*ZT_R176_VIEW_H,ZT_R176_VIEW_W,
          ZT_R176_VIEW_W,ZT_R176_VIEW_H,NULL)!=0)goto cleanup;
    if(zt_r162_world_render(scene,hi,(size_t)width*height,
                            width,width,height,NULL)!=0)goto cleanup;
    /* Pixel correspondence uses the original 256x80 view; never replace
     * pixels belonging to a dissimilar original sprite/weapon/foreground.
     * This is a conservative guard, not a substitute for sprite depth. */
    for(unsigned y=0;y<height;y++){
        const unsigned oy=fit_h?(unsigned)((uint64_t)(y+y0)*224u/fit_h)-ZT_R176_VIEW_Y:
                                   (unsigned)((uint64_t)y*ZT_R176_VIEW_H/height);
        uint32_t *dst=out+(size_t)y*out_stride;
        for(unsigned x=0;x<width;x++){
            const unsigned ox=fit_w?(unsigned)((uint64_t)(x+x0)*320u/fit_w)-ZT_R176_VIEW_X:
                                       (unsigned)((uint64_t)x*ZT_R176_VIEW_W/width);
            uint32_t detailed=hi[(size_t)y*width+x];
            uint32_t model=low[(size_t)oy*ZT_R176_VIEW_W+ox];
            uint32_t old=original[(size_t)(ZT_R176_VIEW_Y+oy)*orig_stride+
                                  ZT_R176_VIEW_X+ox];
            dst[x]=0u;
            if(!(detailed>>24u))continue;
            st.wall_pixels++;
            /* Only replace when a low-res reference indicates the same
             * original wall pixel (within small palette/shading variance).
             * Preserve actor silhouettes even when that costs detail. */
            size_t source=(size_t)(ZT_R176_VIEW_Y+oy)*orig_stride+ZT_R176_VIEW_X+ox;
            if(owner && (owner[source]>=10240u || actor[owner[source]])){
                st.protected_pixels++;continue;
            }
            if((model>>24u) && diff_limit(old,model)<=48u){
                dst[x]=detailed;
                st.replaced_pixels++;
            }else st.protected_pixels++;
        }
    }
    if(stats)*stats=st;
    ret=0;
cleanup:
    free(hi);
    free(low);
    return ret;
}

int zt_r176_wall_overlay(const ZTR162WorldScene *scene,const uint32_t *original,
                          size_t orig_pixels,unsigned orig_stride,uint32_t *out,
                          size_t out_pixels,unsigned out_stride,unsigned width,
                          unsigned height,ZTR176WindowStats *stats){
    return wall_overlay(scene,original,orig_pixels,orig_stride,out,out_pixels,
                         out_stride,width,height,stats,NULL,NULL,0,0,0,0);
}
static unsigned ceil_scale(unsigned a,unsigned b,unsigned d){
    return (unsigned)(((uint64_t)a*b+d-1u)/d);
}
int zt_r208_find_view(const uint16_t owner[320*224],unsigned *vx,unsigned *vy){
    /* Each visible packed byte identifies a pair of native pixels. Vote for
     * both possible lane origins; the actual contiguous raster wins by
     * agreement across thousands of pixels, not by matching RGB values. */
    unsigned votes[145][65]={0};
    unsigned best=0,second=0,bx=0,by=0;
    if(!owner||!vx||!vy)return -1;
    for(unsigned y=0;y<224;y++)for(unsigned x=0;x<320;x++){
        unsigned off=owner[y*320u+x];if(off>=10240u)continue;
        unsigned col=(off/320u)*4u+(off&3u),row=(off%320u)/4u;
        if(y<row||y-row>144u)continue;
        for(unsigned lane=0;lane<2;lane++){
            int ox=(int)x-(int)(col*2u+lane);
            if(ox>=0&&ox<=64)votes[y-row][ox]++;
        }
    }
    for(unsigned y=0;y<=144;y++)for(unsigned x=0;x<=64;x++){
        unsigned n=votes[y][x];
        if(n>best){second=best;best=n;bx=x;by=y;}
        else if(n>second)second=n;
    }
    /* Avoid guessed placement when only a handful of aliased pattern
     * pixels are visible (menus, blanking, fully obscured views). */
    if(best<64u||best==second)return -1;
    *vx=bx;*vy=by;return 0;
}
/* The original unscrolled plane-B tile rectangle is stronger evidence
 * than visible pixels, especially when a wall/sky has transparent nibbles. */
int zt_r209_find_view(const ZTNativeMenuVDP *v,const uint16_t owner[320*224],unsigned *vx,unsigned *vy){
    if(!v||!vx||!vy)return -1;
    unsigned scroll=(v->reg[13]&0x3fu)*1024u;
    if((v->reg[12]&7u)==1u && (v->reg[16]&3u)==1u && !(v->reg[11]&7u) &&
       !v->vram[scroll+2u]&&!v->vram[scroll+3u]&&!v->vsram[2]&&!v->vsram[3]){
        unsigned base=(v->reg[4]&7u)*8192u,found=0,bx=0,by=0;
        for(unsigned y=0;y<=18u;y++)for(unsigned x=0;x<=8u;x++){
            int valid=1;
            for(unsigned j=0;j<10u&&valid;j++)for(unsigned i=0;i<32u;i++){
                unsigned a=(base+2u*((y+j)*64u+x+i))&65535u;
                unsigned t=(unsigned)v->vram[a]*256u+v->vram[a+1u];
                if((t&0x1fffu)!=1u+i*10u+j){valid=0;break;}
            }
            if(valid){found++;bx=x*8u;by=y*8u;}
        }
        if(found==1){*vx=bx;*vy=by;return 0;}
    }
    return zt_r208_find_view(owner,vx,vy);
}
int zt_r208_window_rect(unsigned fw,unsigned fh,unsigned vx,unsigned vy,
                          unsigned *x,unsigned *y,unsigned *w,unsigned *h){
    if(!fw||!fh||!x||!y||!w||!h||vx>64u||vy>144u)return -1;
    *x=ceil_scale(fw,vx,320u);*y=ceil_scale(fh,vy,224u);
    *w=ceil_scale(fw,vx+256u,320u)-*x;
    *h=ceil_scale(fh,vy+80u,224u)-*y;
    return 0;
}
int zt_r205_window_rect(unsigned fw,unsigned fh,unsigned *x,unsigned *y,
                         unsigned *w,unsigned *h){
    if(!fw||!fh||!x||!y||!w||!h)return -1;
    *x=ceil_scale(fw,ZT_R176_VIEW_X,320u);
    *y=ceil_scale(fh,ZT_R176_VIEW_Y,224u);
    *w=ceil_scale(fw,ZT_R176_VIEW_X+ZT_R176_VIEW_W,320u)-*x;
    *h=ceil_scale(fh,ZT_R176_VIEW_Y+ZT_R176_VIEW_H,224u)-*y;
    return 0;
}
int zt_r205_wall_overlay(const ZTR162WorldScene *scene,const uint32_t *original,
                         const uint16_t *owner,const uint8_t actor[10240],
                         unsigned fw,unsigned fh,uint32_t *out,size_t out_pixels,
                         unsigned out_stride,ZTR176WindowStats *stats){
    unsigned x,y,w,h;
    if(!owner||!actor||zt_r205_window_rect(fw,fh,&x,&y,&w,&h))return -1;
    return wall_overlay(scene,original,320u*224u,320u,out,out_pixels,out_stride,
                        w,h,stats,owner,actor,fw,fh,x,y);
}

/* RGB alone cannot identify the visible palette or layer. Include every
 * VDP input used by the snapshot compositor; ignore CPU port timing state. */
static uint64_t r211_hash(uint64_t h,const uint8_t *p,size_t n){
    while(n--){h^=*p++;h*=UINT64_C(1099511628211);}
    return h;
}
uint64_t zt_r211_vdp_ownership_key(const ZTNativeMenuVDP *v){
    if(!v)return 0;
    uint64_t h=UINT64_C(14695981039346656037);
    h=r211_hash(h,v->vram,sizeof v->vram);
    h=r211_hash(h,v->cram,sizeof v->cram);
    h=r211_hash(h,v->vsram,sizeof v->vsram);
    h=r211_hash(h,v->reg,sizeof v->reg);
    h=r211_hash(h,&v->sat_cache_live,1);
    if(v->sat_cache_live)h=r211_hash(h,&v->sat_cache[0][0],sizeof v->sat_cache);
    return r211_hash(h,&v->odd_field,1);
}
static uint32_t r206_color(const uint8_t *cram,unsigned index){
    unsigned c=(unsigned)cram[index*2u]*256u+cram[index*2u+1u];
    return 0xff000000u|(((c>>1)&7u)*255u/7u)<<16|(((c>>5)&7u)*255u/7u)<<8|(((c>>9)&7u)*255u/7u);
}
int zt_r211_wall_overlay_at(const ZTR206WallTrace *trace,const uint8_t raster[10240],
    const uint8_t *rom,size_t rom_len,const uint8_t cram[128],
    const uint32_t original[320*224],const uint16_t owner[320*224],
    const uint8_t protect[10240],const uint8_t *palette,unsigned fw,unsigned fh,unsigned vx,unsigned vy,uint32_t *out,
    size_t out_pixels,unsigned stride,ZTR176WindowStats *stats){
    unsigned x0,y0,w,h;ZTR176WindowStats st={0};
    uint32_t colors[64];
    if(!trace||!raster||!rom||!cram||!original||!owner||!protect||!out||
       rom_len<0x12ef26u+255u*512u||zt_r208_window_rect(fw,fh,vx,vy,&x0,&y0,&w,&h)||
       w<16u||h<16u||w>4096u||h>4096u||stride<w||stride>SIZE_MAX/h||out_pixels<(size_t)stride*h)return -1;
    for(unsigned i=0;i<64;i++)colors[i]=r206_color(cram,i);
    for(unsigned y=0;y<h;y++)memset(out+(size_t)y*stride,0,w*sizeof(*out));
    for(unsigned x=0;x<w;x++){
        unsigned ox=(unsigned)((uint64_t)(x+x0)*320u/fw)-vx, col=ox/2u;
        const ZTR206WallColumn *c=&trace->column[col];
        if(!c->valid)continue;
        /* Evaluate original fixed-point slopes at independent host samples,
         * never interpolate across a segment/occlusion boundary. */
        double q=((double)(x+x0)+0.5)*160.0/fw-(double)vx/2.0;
        double frac=q-col-0.5;
        if(frac<-.5)frac=-.5;
        if(frac>.5)frac=.5;
        double u=(double)c->u256/128.0+frac*c->u_step/128.0+1.0;
        if(u<0||u>=128)continue;
        double height=((double)c->height256+frac*c->height_step)/256.0;
        if(height<1.0||height>32767.0)continue;
        double top=40.0-height/2.0+(height*c->pitch+c->offset)/64.0;
        unsigned tx=(unsigned)u;
        for(unsigned y=0;y<h;y++){
            unsigned oy=(unsigned)((uint64_t)(y+y0)*224u/fh)-vy;
            unsigned off=80u*(col&~3u)+(col&3u)+4u*oy;
            if(!trace->wall[off])continue;
            st.wall_pixels++;
            size_t src=(size_t)(oy+vy)*320u+ox+vx;
            if(protect[off]||owner[src]!=off){st.protected_pixels++;continue;}
            double yy=((double)(y+y0)+0.5)*224.0/fh-(double)vy;
            double vv=(yy-top)*64.0/height;
            if(vv<0||vv>=64){st.protected_pixels++;continue;}
            unsigned ty=(unsigned)vv,tex=c->tex[(tx/32u)*2u+ty/32u];
            if(tex>=255u){st.protected_pixels++;continue;}
            unsigned pair=c->shade[rom[0x12ef26u+tex*512u+(tx%32u/2u)*32u+ty%32u]];
            unsigned ci=(tx&1u)?pair&15u:pair>>4;
            unsigned old=(ox&1u)?raster[off]&15u:raster[off]>>4;
            if(!ci||!old){st.protected_pixels++;continue;}
            /* Use the VDP palette index when available. Historical callers without
             * metadata retain conservative RGB matching. */
            uint32_t pixel=0;int ambiguous=0;
            for(unsigned bank=0;bank<64;bank+=16){
                if(palette && palette[src]!=bank+old)continue;
                if(colors[bank+old]!=original[src])continue;
                uint32_t candidate=colors[bank+ci];
                if(pixel&&pixel!=candidate)ambiguous=1;
                pixel=candidate;
            }
            if(!pixel||ambiguous){st.protected_pixels++;continue;}
            out[(size_t)y*stride+x]=pixel;st.replaced_pixels++;
        }
    }
    if(stats)*stats=st;
    return 0;
}

/* R212: continuous vertical wall edges within a verified projected column.
 * Extend only into the adjacent opaque native background cell; the native
 * center must be outside the center-column geometry. Foreign VDP pixels,
 * actor writes, stale scratch bytes and ambiguous palette lanes stay intact. */
int zt_r212_wall_edges(const ZTR206WallTrace *trace,const uint8_t raster[10240],
    const uint8_t *rom,size_t rom_len,const uint8_t cram[128],
    const uint32_t original[320*224],const uint16_t owner[320*224],
    const uint8_t protect[10240],const uint8_t *palette,unsigned fw,unsigned fh,unsigned vx,unsigned vy,
    uint32_t *out,size_t out_pixels,unsigned stride,unsigned *expanded){
    unsigned x0,y0,w,h,n=0;uint32_t colors[64];
    if(expanded)*expanded=0;
    if(!trace||!raster||!rom||!cram||!original||!owner||!protect||!palette||!out||
       rom_len<0x12ef26u+255u*512u||zt_r208_window_rect(fw,fh,vx,vy,&x0,&y0,&w,&h)||
       !w||!h||w>4096u||h>4096u||stride<w||stride>SIZE_MAX/h||out_pixels<(size_t)stride*h)return -1;
    for(unsigned i=0;i<64;i++)colors[i]=r206_color(cram,i);
    for(unsigned x=0;x<w;x++){
        unsigned ox=(unsigned)((uint64_t)(x+x0)*320u/fw)-vx,col=ox/2u;
        const ZTR206WallColumn *c=&trace->column[col];
        if(!c->valid)continue;
        double q=((double)(x+x0)+.5)*160.0/fw-(double)vx/2.0-col-.5;
        if(q<-.5)q=-.5;
        if(q>.5)q=.5;
        double u=(double)c->u256/128.0+q*c->u_step/128.0+1.0;
        double h0=(double)c->height256/256.0,hh=((double)c->height256+q*c->height_step)/256.0;
        if(u<0||u>=128||h0<1||h0>32767||hh<1||hh>32767)continue;
        double top0=40.0-h0/2.0+(h0*c->pitch+c->offset)/64.0;
        double top=40.0-hh/2.0+(hh*c->pitch+c->offset)/64.0;
        unsigned tx=(unsigned)u;
        for(unsigned y=0;y<h;y++){
            unsigned oy=(unsigned)((uint64_t)(y+y0)*224u/fh)-vy;
            unsigned off=80u*(col&~3u)+(col&3u)+4u*oy;
            if(trace->wall[off]||protect[off]||trace->sample[off].id)continue;
            double center=oy+.5,yy=((double)(y+y0)+.5)*224.0/fh-vy;
            unsigned adj;
            if(center<top0&&oy<79u)adj=off+4u;
            else if(center>=top0+h0&&oy>0u)adj=off-4u;
            else continue;
            if(!trace->wall[adj]||protect[adj]||trace->sample[adj].id)continue;
            double vv=(yy-top)*64.0/hh;
            if(vv<0||vv>=64)continue;
            size_t src=(size_t)(vy+oy)*320u+vx+ox;
            size_t neighbor=(size_t)(vy+(adj>off?oy+1u:oy-1u))*320u+vx+ox;
            unsigned old=(ox&1u)?raster[off]&15u:raster[off]>>4;
            unsigned prev=(ox&1u)?raster[adj]&15u:raster[adj]>>4;
            unsigned pi=palette[src],pj=palette[neighbor];
            if(!old||!prev||owner[src]!=off||owner[neighbor]!=adj||pi>=64u||pj>=64u||
               (pi&15u)!=old||(pj&15u)!=prev||(pi&48u)!=(pj&48u)||
               colors[pi]!=original[src]||colors[pj]!=original[neighbor])continue;
            unsigned ty=(unsigned)vv,tex=c->tex[(tx/32u)*2u+ty/32u];
            if(tex>=255u)continue;
            unsigned pair=c->shade[rom[0x12ef26u+tex*512u+(tx%32u/2u)*32u+ty%32u]];
            unsigned ci=(tx&1u)?pair&15u:pair>>4;
            if(!ci)continue;
            out[(size_t)y*stride+x]=colors[(pi&48u)|ci];n++;
        }
    }
    if(expanded)*expanded=n;
    return 0;
}

/* Original nearest source byte anchors the continuous sample, preserving
 * table quantization, clipping and draw order. Never extend native coverage. */
static int r212_actor_overlay(const ZTR206WallTrace *trace,const uint8_t raster[10240],
    const uint8_t *rom,size_t rom_len,const uint8_t cram[128],
    const uint32_t original[320*224],const uint16_t owner[320*224],
    const uint8_t protect[10240],const uint8_t *palette,unsigned fw,unsigned fh,unsigned vx,unsigned vy,uint32_t *out,
    size_t out_pixels,unsigned stride,unsigned *changed,int restore_background){
    unsigned x0,y0,w,h,n=0;uint32_t colors[64];
    if(changed)*changed=0;
    if(!trace||!raster||!rom||!cram||!original||!owner||!protect||!out||
       zt_r208_window_rect(fw,fh,vx,vy,&x0,&y0,&w,&h)||!h||w>4096u||h>4096u||
       stride<w||stride>SIZE_MAX/h||out_pixels<(size_t)stride*h)return -1;
    if(!trace->actor_stores||(fw<=320u&&fh<=224u))return 0;
    for(unsigned i=0;i<64;i++)colors[i]=r206_color(cram,i);
    for(unsigned y=0;y<h;y++){
        unsigned oy=(unsigned)((uint64_t)(y+y0)*224u/fh)-vy;
        double yy=((double)(y+y0)+.5)*224.0/fh-(double)vy;
        double dy=yy-oy;
        if(dy<0)dy=0;
        if(dy>=1)dy=.999999;
        for(unsigned x=0;x<w;x++){
            unsigned ox=(unsigned)((uint64_t)(x+x0)*320u/fw)-vx,col=ox/2u;
            unsigned off=80u*(col&~3u)+(col&3u)+4u*oy;
            const ZTR207ActorSample *s=&trace->sample[off];
            if(!s->id||s->id>trace->actor_count||s->id>ZT_R207_MAX_ACTORS||
               s->source>=512u||s->value!=raster[off]||(protect[off]&2u))continue;
            size_t src=(size_t)(oy+vy)*320u+ox+vx;
            if(owner[src]!=off)continue;
            unsigned old=(ox&1u)?s->value&15u:s->value>>4;
            if(!old)continue;
            const ZTR207Actor *a=&trace->actors[s->id-1u];
            if(a->w<=0||a->h<=0||a->art>=rom_len||rom_len-a->art<512u||
               s->shade>=rom_len||rom_len-s->shade<256u)continue;
            double q=((double)(x+x0)+.5)*160.0/fw-(double)vx/2.0-col;
            if(q<0)q=0;
            if(q>=1)q=.999999;
            double u0=(double)((int)col-a->x)*16.0/a->w;
            double v0=(double)((int)oy-a->y)*32.0/a->h;
            if(u0<0||u0>=16||v0<0||v0>=32)continue;
            double u=u0+q*16.0/a->w,v=v0+dy*32.0/a->h;
            if(u>=16||v>=32)continue;
            int tx=(int)(s->source/32u)+(a->flip?-1:1)*((int)u-(int)u0);
            int ty=(int)(s->source%32u)+(int)v-(int)v0;
            if(tx<0||tx>=16||ty<0||ty>=32)continue;
            unsigned raw=rom[a->art+(unsigned)tx*32u+(unsigned)ty];
            unsigned pair=raw?rom[s->shade+raw]:0u,ci=((unsigned)(u*2.0)&1u)?pair&15u:pair>>4;
            if(!ci){
                /* The original packed store overwrote both lanes. Restore an
                 * independently transparent sample only when the untouched
                 * pre-actor background was captured and is itself opaque. */
                if(!restore_background||!palette||!s->under_valid)continue;
                ci=(ox&1u)?s->under&15u:s->under>>4;
                if(!ci)continue;
            }
            uint32_t pixel=0;int ambiguous=0;
            for(unsigned bank=0;bank<64;bank+=16){
                if(palette && palette[src]!=bank+old)continue;
                if(colors[bank+old]!=original[src])continue;
                uint32_t candidate=colors[bank+ci];
                if(pixel&&pixel!=candidate)ambiguous=1;
                pixel=candidate;
            }
            if(!pixel||ambiguous)continue;
            out[(size_t)y*stride+x]=pixel;
            if(pixel!=original[src])n++;
        }
    }
    if(changed)*changed=n;
    return 0;
}

int zt_r211_actor_overlay_at(const ZTR206WallTrace *trace,const uint8_t raster[10240],
    const uint8_t *rom,size_t rom_len,const uint8_t cram[128],
    const uint32_t original[320*224],const uint16_t owner[320*224],
    const uint8_t protect[10240],const uint8_t *palette,unsigned fw,unsigned fh,unsigned vx,unsigned vy,
    uint32_t *out,size_t out_pixels,unsigned stride,unsigned *changed){
    return r212_actor_overlay(trace,raster,rom,rom_len,cram,original,owner,protect,palette,fw,fh,vx,vy,out,out_pixels,stride,changed,0);
}
int zt_r212_actor_overlay_at(const ZTR206WallTrace *trace,const uint8_t raster[10240],
    const uint8_t *rom,size_t rom_len,const uint8_t cram[128],
    const uint32_t original[320*224],const uint16_t owner[320*224],
    const uint8_t protect[10240],const uint8_t *palette,unsigned fw,unsigned fh,unsigned vx,unsigned vy,
    uint32_t *out,size_t out_pixels,unsigned stride,unsigned *changed){
    return r212_actor_overlay(trace,raster,rom,rom_len,cram,original,owner,protect,palette,fw,fh,vx,vy,out,out_pixels,stride,changed,1);
}

/* Keep the earlier API for callers that do not have palette metadata. */
int zt_r208_wall_overlay_at(const ZTR206WallTrace *t,const uint8_t r[10240],
    const uint8_t *rom,size_t n,const uint8_t cram[128],const uint32_t original[320*224],
    const uint16_t owner[320*224],const uint8_t protect[10240],unsigned fw,unsigned fh,
    unsigned vx,unsigned vy,uint32_t *out,size_t pixels,unsigned stride,ZTR176WindowStats *stats){
    return zt_r211_wall_overlay_at(t,r,rom,n,cram,original,owner,protect,NULL,fw,fh,vx,vy,out,pixels,stride,stats);
}
int zt_r208_actor_overlay_at(const ZTR206WallTrace *t,const uint8_t r[10240],
    const uint8_t *rom,size_t n,const uint8_t cram[128],const uint32_t original[320*224],
    const uint16_t owner[320*224],const uint8_t protect[10240],unsigned fw,unsigned fh,
    unsigned vx,unsigned vy,uint32_t *out,size_t pixels,unsigned stride,unsigned *changed){
    return zt_r211_actor_overlay_at(t,r,rom,n,cram,original,owner,protect,NULL,fw,fh,vx,vy,out,pixels,stride,changed);
}

/* Historical fixed-placement fixtures exercise the same compositor. */
int zt_r206_wall_overlay(const ZTR206WallTrace *t,const uint8_t r[10240],
    const uint8_t *rom,size_t n,const uint8_t cram[128],const uint32_t original[320*224],
    const uint16_t owner[320*224],const uint8_t protect[10240],unsigned fw,unsigned fh,
    uint32_t *out,size_t pixels,unsigned stride,ZTR176WindowStats *stats){
    return zt_r208_wall_overlay_at(t,r,rom,n,cram,original,owner,protect,fw,fh,32,53,out,pixels,stride,stats);
}
int zt_r207_actor_overlay(const ZTR206WallTrace *t,const uint8_t r[10240],
    const uint8_t *rom,size_t n,const uint8_t cram[128],const uint32_t original[320*224],
    const uint16_t owner[320*224],const uint8_t protect[10240],unsigned fw,unsigned fh,
    uint32_t *out,size_t pixels,unsigned stride,unsigned *changed){
    return zt_r208_actor_overlay_at(t,r,rom,n,cram,original,owner,protect,fw,fh,32,53,out,pixels,stride,changed);
}
