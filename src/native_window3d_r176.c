#include "native_window3d_r176.h"
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include "native_crash_worker_r355.h"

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
/* R223: a continuous interval between adjacent, depth-approved samples of
 * the SAME original segment. The captured texture accumulator may differ
 * from its nominal slope by a packed texel (the original carry logic).
 * Never connect a wrapped coordinate, a different texture or an occluder.
 * Unpaired endpoints retain the historical half-column extrapolation. */
static int r223_connected(const ZTR206WallColumn *a,const ZTR206WallColumn *b){
    if(!a->valid||!b->valid||!a->segment||a->segment!=b->segment||
       a->pitch!=b->pitch||a->offset!=b->offset||memcmp(a->tex,b->tex,sizeof a->tex))return 0;
    int64_t dh=(int64_t)b->height256-a->height256-a->height_step;
    int du=(int)b->u256-a->u256-a->u_step;
    return dh>=-256&&dh<=256&&du>=-256&&du<=256;
}
static double r234_height(const ZTR206WallColumn *c){
    return c->scaler_height?(double)c->scaler_height*256.0:(double)c->height256;
}
void zt_r234_project_wall(const ZTR206WallTrace *trace,unsigned col,double q,
                         double *u,double *height,double *top){
    const ZTR206WallColumn *c=&trace->column[col];
    if(q<-.5)q=-.5;
    if(q>.5)q=.5;
    double hu=c->height_step;
    /* R236: the original scaler writes a packed pair in left-to-right
     * order, regardless of the fractional pair accumulator or its slope.
     * Anchor both visible texel centers; refine the gaps between centers
     * using only a verified connected neighbor. At a disconnected edge
     * stay inside the observed pair instead of sampling another material. */
    double base=(double)(c->u256/256u)*2.0;
    *u=base+1.0+2.0*q;
    if(q<0&&col&&r223_connected(&trace->column[col-1u],c)){
        const ZTR206WallColumn *a=&trace->column[col-1u];
        hu=r234_height(c)-r234_height(a);
        if(q<-.25){
            double left=(double)(a->u256/256u)*2.0+1.5;
            *u=base+.5+(-q-.25)*2.0*(left-(base+.5));
        }
    }else if(q>0&&col<127u&&r223_connected(c,&trace->column[col+1u])){
        const ZTR206WallColumn *b=&trace->column[col+1u];
        hu=r234_height(b)-r234_height(c);
        if(q>.25){
            double right=(double)(b->u256/256u)*2.0+.5;
            *u=base+1.5+(q-.25)*2.0*(right-(base+1.5));
        }
    }
    /* q=+.5 can be exactly 128 at the last disconnected pair. Keep
     * that endpoint inside the captured metatexture. */
    if(*u==128.0&&base==126.0)*u=127.999999;
    /* R239: both native lanes share ONE original vertical scaler.  The
     * +/- quarter-column pixel centers therefore have the same height and
     * top as the packed center. Interpolate only in the gap between the
     * observed lane centers; keep connected boundaries continuous, and
     * retain the previous half-column extrapolation at isolated edges. */
    double depth_q=q<-.25?(q+.25)*2.0:q>.25?(q-.25)*2.0:0.0;
    *height=(r234_height(c)+depth_q*hu)/256.0;
    *top=40.0-*height/2.0+(*height*c->pitch+c->offset)/64.0;
}
/* R237: map the subcolumn projection back to the captured column, then
 * interpolate actual direct-scaler row centers. Preserve the ordinary
 * table scaler and unknown boundaries. No new visibility/depth decision. */
double zt_r237_wall_v(const ZTR206WallColumn *c,double y,double height,double top){
    double v=(y-top)*64.0/height;
    double h0=r234_height(c)/256.0;
    if(c->scaler_height||h0<1.0||height<1.0)return v;
    double t0=40.0-h0/2.0+(h0*c->pitch+c->offset)/64.0;
    double row=t0+v*h0/64.0-.5;
    if(row<-.5||row>=79.5)return v;
    unsigned nearest=(unsigned)(row+.5);
    unsigned anchor=c->direct_row[nearest];
    if(!anchor)return v;
    double d=row-nearest,center=anchor-.5;
    if(d<0&&nearest&&c->direct_row[nearest-1u]&&c->direct_row[nearest-1u]<=anchor)
        return center+d*(anchor-c->direct_row[nearest-1u]);
    if(d>0&&nearest<79u&&c->direct_row[nearest+1u]>=anchor)
        return center+d*(c->direct_row[nearest+1u]-anchor);
    /* An isolated observation supports its own row only. Limit the
     * extrapolation to that source texel, not an unobserved neighbor. */
    double delta=d*64.0/h0;
    if(delta<-.499999)delta=-.499999;
    if(delta>.499999)delta=.499999;
    return center+delta;
}
/* R269: identify repeated *source* wall pairs, not similar RGB stripes.
 * Require matching segment, native source row, actual shade lookup and
 * visible palette ownership for both opaque lanes in every member. */
typedef struct { uint8_t first,end,ty,ramp_first,ramp_end; } ZTR269WallRun;
static void r269_wall_runs(const ZTR206WallTrace *trace,const uint8_t *raster,
    const uint8_t *rom,const uint32_t *colors,const uint32_t *original,
    const uint16_t *owner,const uint8_t *protect,const uint8_t *palette,
    unsigned vx,unsigned vy,ZTR269WallRun runs[80][128]){
    uint8_t connected[128]={0};
    uint32_t keys[80][128]={{0}};
    memset(runs,0,80u*128u*sizeof runs[0][0]);
    for(unsigned col=0;col<128u;col++){
        const ZTR206WallColumn *c=&trace->column[col];
        if(!c->valid||!c->shade_observed||!c->segment||c->u256/256u>=64u)continue;
        if(col&&r223_connected(&trace->column[col-1u],c)&&
           trace->column[col-1u].u256/256u==c->u256/256u&&
           !memcmp(trace->column[col-1u].shade,c->shade,sizeof c->shade))connected[col]=1;
        double h=r234_height(c)/256.0;
        if(h<1.0||h>32767.0)continue;
        double top=40.0-h/2.0+(h*c->pitch+c->offset)/64.0;
        unsigned tx=(c->u256/256u)*2u;
        for(unsigned y=0;y<80u;y++){
            unsigned o=80u*(col&~3u)+(col&3u)+4u*y;
            unsigned value=raster[o],a=value>>4,b=value&15u;
            if(!trace->wall[o]||protect[o]||trace->sample[o].id||
               trace->transparent[o].id||trace->transparent_prior[o].id||!a||!b||a==b)continue;
            size_t src=(size_t)(vy+y)*320u+vx+2u*col;
            unsigned pa=palette[src],pb=palette[src+1u];
            if(owner[src]!=o||owner[src+1u]!=o||pa>=64u||pb>=64u||
               (pa&15u)!=a||(pb&15u)!=b||(pa&48u)!=(pb&48u)||
               colors[pa]!=original[src]||colors[pb]!=original[src+1u])continue;
            double vv=zt_r237_wall_v(c,y+.5,h,top);
            if(vv<0.0||vv>=64.0)continue;
            unsigned ty=(unsigned)vv,tex=c->tex[(tx/32u)*2u+ty/32u];
            if(tex>=255u||c->shade[rom[0x12ef26u+tex*512u+(tx%32u/2u)*32u+ty%32u]]!=value)continue;
            keys[y][col]=1u+ty+64u*(value+256u*(pa>>4));
        }
    }
    for(unsigned y=0;y<80u;y++)for(unsigned first=0;first<128u;){
        unsigned end=first+1u;uint32_t key=keys[y][first];
        if(key){
            while(end<128u&&connected[end]&&keys[y][end]==key)end++;
            if(end-first>1u)for(unsigned col=first;col<end;col++)
                runs[y][col]=(ZTR269WallRun){(uint8_t)first,(uint8_t)end,(uint8_t)((key-1u)%64u),0,0};
        }
        first=end;
    }
}
/* R271: geometry defines the horizontal extent of a repeated source pair,
 * not the colors of a single raster row. A wall that slopes vertically or
 * is partially covered still has the same horizontal texture coordinate.
 * Validate each destination packed cell independently before using the run;
 * no ownership or visibility is inferred from its neighboring columns. */
static void r271_wall_runs(const ZTR206WallTrace *trace,const uint8_t *raster,
    const uint8_t *rom,const uint32_t *colors,const uint32_t *original,
    const uint16_t *owner,const uint8_t *protect,const uint8_t *palette,
    unsigned vx,unsigned vy,ZTR269WallRun runs[80][128],int continuous_only){
    if(!continuous_only)memset(runs,0,80u*128u*sizeof runs[0][0]);
    for(unsigned first=0;first<128u;){
        const ZTR206WallColumn *a=&trace->column[first];
        unsigned end=first+1u;
        if((continuous_only&&(!a->u_step||a->u_step< -256||a->u_step>256))||!a->valid||!a->shade_observed||!a->segment||a->u256/256u>=64u){first=end;continue;}
        while(end<128u){
            const ZTR206WallColumn *b=&trace->column[end];
            if(b->u256/256u>=64u||!b->shade_observed||!r223_connected(&trace->column[end-1u],b)||
               (continuous_only?(b->u_step!=a->u_step||(int)b->u256-(int)trace->column[end-1u].u256!=a->u_step):b->u256/256u!=a->u256/256u)||memcmp(a->shade,b->shade,sizeof a->shade))break;
            end++;
        }
        if(end-first>1u)for(unsigned col=first;col<end;col++){
            const ZTR206WallColumn *c=&trace->column[col];
            double h=r234_height(c)/256.0;
            if(h<1.0||h>32767.0)continue;
            double top=40.0-h/2.0+(h*c->pitch+c->offset)/64.0;
            unsigned tx=(c->u256/256u)*2u;
            for(unsigned y=0;y<80u;y++){
                unsigned o=80u*(col&~3u)+(col&3u)+4u*y;
                unsigned value=raster[o],hi=value>>4,lo=value&15u;
                if(!trace->wall[o]||protect[o]||trace->sample[o].id||
                   trace->transparent[o].id||trace->transparent_prior[o].id||!hi||!lo)continue;
                size_t src=(size_t)(vy+y)*320u+vx+2u*col;
                unsigned pa=palette[src],pb=palette[src+1u];
                if(owner[src]!=o||owner[src+1u]!=o||pa>=64u||pb>=64u||
                   (pa&15u)!=hi||(pb&15u)!=lo||(pa&48u)!=(pb&48u)||
                   colors[pa]!=original[src]||colors[pb]!=original[src+1u])continue;
                double vv=zt_r237_wall_v(c,y+.5,h,top);
                if(vv<0.0||vv>=64.0)continue;
                unsigned ty=(unsigned)vv,tex=c->tex[(tx/32u)*2u+ty/32u];
                if(tex>=255u||c->shade[rom[0x12ef26u+tex*512u+(tx%32u/2u)*32u+ty%32u]]!=value)continue;
                if(continuous_only){runs[y][col].ramp_first=(uint8_t)first;runs[y][col].ramp_end=(uint8_t)end;}
                else runs[y][col]=(ZTR269WallRun){(uint8_t)first,(uint8_t)end,(uint8_t)ty,0,0};
            }
        }
        first=end;
    }
}
/* R481: one immutable wall setup, disjoint destination column ranges.
 * The helper is shared by all MP viewport callers; contention falls back to
 * serial execution rather than nesting unbounded per-view worker pools. */
typedef struct {
    const ZTR206WallTrace *trace;
    const uint8_t *raster,*rom,*protect,*palette,*under;
    const uint32_t *original,*colors;
    const uint16_t *owner;
    ZTR269WallRun (*runs)[128];
    const unsigned *row_y;
    const double *sample_y;
    unsigned fw,vx,vy,x0,stride,first,end;
    int destripe;
    uint32_t *out;
    ZTR176WindowStats stats;
} R481WallJob;
static void r481_wall_range(R481WallJob *job){
    const ZTR206WallTrace *trace=job->trace;
    const uint8_t *raster=job->raster,*rom=job->rom,*protect=job->protect,*palette=job->palette,*under=job->under;
    const uint32_t *original=job->original,*colors=job->colors;
    const uint16_t *owner=job->owner;
    ZTR269WallRun (*runs)[128]=job->runs;
    const unsigned *row_y=job->row_y;
    const double *sample_y=job->sample_y;
    unsigned fw=job->fw,vx=job->vx,vy=job->vy,x0=job->x0,stride=job->stride;
    int destripe=job->destripe;
    uint32_t *out=job->out;
    ZTR176WindowStats st={0};
    for(unsigned x=job->first;x<job->end;x++){
        unsigned ox=(unsigned)((uint64_t)(x+x0)*320u/fw)-vx, col=ox/2u;
        const ZTR206WallColumn *c=&trace->column[col];
        if(!c->valid)continue;
        /* Evaluate original fixed-point slopes at independent host samples,
         * never interpolate across a segment/occlusion boundary. */
        double q=((double)(x+x0)+0.5)*160.0/fw-(double)vx/2.0;
        double frac=q-col-0.5;
        double u,height,top;
        zt_r234_project_wall(trace,col,frac,&u,&height,&top);
        if(u<0||u>=128||height<1.0||height>32767.0)continue;
        unsigned tx=(unsigned)u;
        for(unsigned oy=0;oy<80u;oy++){
            unsigned first=row_y[oy],end=row_y[oy+1u];
            if(first==end)continue;
            unsigned off=80u*(col&~3u)+(col&3u)+4u*oy;
            if(!trace->wall[off])continue;
            st.wall_pixels+=end-first;
            size_t src=(size_t)(oy+vy)*320u+ox+vx;
            if(protect[off]||owner[src]!=off){st.protected_pixels+=end-first;continue;}
            /* R480: every destination sample in this native lane shares
             * the same palette proof. No possible branch can replace a
             * zero source lane or a mismatched palette/owner. */
            unsigned old=(ox&1u)?raster[off]&15u:raster[off]>>4;
            unsigned pi=palette?palette[src]:255u;
            if(!old||(palette&&(pi>=64u||(pi&15u)!=old||colors[pi]!=original[src]))){
                st.protected_pixels+=end-first;continue;
            }
            unsigned bg=(ox&1u)?c->background[oy]&15u:c->background[oy]>>4;
            unsigned lower=under?under[src]:255u;
            int contract=palette&&c->background_flags==3u&&!trace->sample[off].id&&(bg||lower<64u);
            int reveal=palette&&lower<64u;
            /* R482: cache texel and stripe decision within a native lane.
             * Projection, lower layers and destination counters stay exact. */
            unsigned cached_ty=64u,cached_ci=16u;
            for(unsigned y=first;y<end;y++){
            double yy=sample_y[y];
            double vv=zt_r237_wall_v(c,yy,height,top);
            if(vv<0||vv>=64){
                /* R224: contract the original wall footprint using the
                 * validated opaque floor/ceiling source, not a neighboring
                 * RGB pixel. Zero reveals the independently resolved lower VDP layers. */
                if(contract){
                    out[(size_t)y*stride+x]=colors[bg?((pi&48u)|bg):lower];st.replaced_pixels++;
                }else st.protected_pixels++;
                continue;
            }
            unsigned ty=(unsigned)vv;
            if(ty!=cached_ty){
            cached_ty=ty;
            cached_ci=16u;
            unsigned tex=c->tex[(tx/32u)*2u+ty/32u];
            if(tex<255u){
            unsigned pair=c->shade[rom[0x12ef26u+tex*512u+(tx%32u/2u)*32u+ty%32u]];
            unsigned ci=(tx&1u)?pair&15u:pair>>4;
            if(destripe&&palette){
                const ZTR269WallRun *r=&runs[oy][col];
                /* Keep independently refined row/neighbor samples intact.
                 * Only the two native source lanes may be redistributed. */
                if(destripe>=2&&r->end){
                    /* Use the verified run across ALL finer source rows.
                     * Preserve independently sampled vertical detail and
                     * avoid redistributing transparent source pairs. */
                    unsigned stx=2u*(c->u256/256u);
                    unsigned stex=c->tex[(stx/32u)*2u+ty/32u];
                    if(stex<255u){
                        unsigned sp=c->shade[rom[0x12ef26u+stex*512u+(stx%32u/2u)*32u+ty%32u]];
                        if((sp>>4)&&(sp&15u))ci=2.0*(q-r->first)<r->end-r->first?sp>>4:sp&15u;
                    }
                }else if(r->end&&ty==r->ty&&tx/2u==c->u256/256u&&pair==raster[off])
                    ci=2.0*(q-r->first)<r->end-r->first?pair>>4:pair&15u;
                if(destripe==3&&r->ramp_end){
                    /* The observed fixed-point step is exact across
                     * this connected run. Sample the continuous source ramp,
                     * not independently forward-ordered packed lanes. Clamp
                     * at run endpoints to the local observed pair. */
                    double fq=frac<-.5?-.5:frac>.5?.5:frac;
                    double su=2.0*(c->u256+fq*c->u_step)/256.0;
                    double lo=2.0*(c->u256/256u),hi=lo+1.999999;
                    if((col==r->ramp_first&&frac<0)||(col+1u==r->ramp_end&&frac>0)){
                        if(su<lo)su=lo;
                        if(su>hi)su=hi;
                    }
                    if(su>=0.0&&su<128.0){
                        unsigned stx=(unsigned)su,stex=c->tex[(stx/32u)*2u+ty/32u];
                        if(stex<255u){
                            unsigned sp=c->shade[rom[0x12ef26u+stex*512u+(stx%32u/2u)*32u+ty%32u]];
                            if((sp>>4)&&(sp&15u))ci=(stx&1u)?sp&15u:sp>>4;
                        }
                    }
                }
            }
            cached_ci=ci;
            }
            }
            unsigned ci=cached_ci;
            if(ci==16u){st.protected_pixels++;continue;}
            /* R233: an independently sampled transparent texture lane must
             * reveal the same lower VDP layers as an original transparent
             * Scroll B pixel. Do not retain the opaque native wall texel.
             * Require the original palette and ownership proof, and never
             * guess a lower layer when it was not captured. */
            if(!ci){
                if(reveal){
                    out[(size_t)y*stride+x]=colors[lower];st.replaced_pixels++;
                }else st.protected_pixels++;
                continue;
            }
            /* Use the VDP palette index when available. Historical callers without
             * metadata retain conservative RGB matching. */
            uint32_t pixel=0;int ambiguous=0;
            if(palette)pixel=colors[(pi&48u)|ci];
            else for(unsigned bank=0;bank<64;bank+=16){
                if(colors[bank+old]!=original[src])continue;
                uint32_t candidate=colors[bank+ci];
                if(pixel&&pixel!=candidate)ambiguous=1;
                pixel=candidate;
            }
            if(!pixel||ambiguous){st.protected_pixels++;continue;}
            out[(size_t)y*stride+x]=pixel;st.replaced_pixels++;
            }
        }
    }
    job->stats=st;
}
/* At most one persistent additional worker for the entire process. All jobs
 * finish before stack-backed setup or viewport snapshots can be released. */
static pthread_mutex_t r481_gate=PTHREAD_MUTEX_INITIALIZER;
static pthread_mutex_t r481_lock=PTHREAD_MUTEX_INITIALIZER;
static pthread_cond_t r481_cond=PTHREAD_COND_INITIALIZER;
static pthread_t r481_thread;
static R481WallJob *r481_pending;
static int r481_started,r481_unavailable,r481_stop;
static void *r481_wall_worker(void *unused){
    (void)unused;
    pthread_mutex_lock(&r481_lock);
    while(!r481_stop){
        while(!r481_pending&&!r481_stop)pthread_cond_wait(&r481_cond,&r481_lock);
        if(r481_stop)break;
        R481WallJob *job=r481_pending;
        pthread_mutex_unlock(&r481_lock);
        r481_wall_range(job);
        pthread_mutex_lock(&r481_lock);
        r481_pending=NULL;
        pthread_cond_broadcast(&r481_cond);
    }
    pthread_mutex_unlock(&r481_lock);
    return NULL;
}
static void r481_shutdown(void){
    pthread_mutex_lock(&r481_gate);
    if(r481_started){
        pthread_mutex_lock(&r481_lock);
        r481_stop=1;
        pthread_cond_broadcast(&r481_cond);
        pthread_mutex_unlock(&r481_lock);
        pthread_join(r481_thread,NULL);
        r481_started=0;
    }
    r481_unavailable=1;
    pthread_mutex_unlock(&r481_gate);
}
static int r481_acquire(void){
    if(pthread_mutex_trylock(&r481_gate))return 0;
    if(!r481_started&&!r481_unavailable){
        if(atexit(r481_shutdown)||ZT_WORKER_CREATE(&r481_thread,NULL,r481_wall_worker,NULL,ZT_CRASH_OVERLAY))r481_unavailable=1;
        else r481_started=1;
    }
    if(!r481_started){pthread_mutex_unlock(&r481_gate);return 0;}
    return 1;
}
static int r269_wall_overlay_at(const ZTR206WallTrace *trace,const uint8_t raster[10240],
    const uint8_t *rom,size_t rom_len,const uint8_t cram[128],
    const uint32_t original[320*224],const uint16_t owner[320*224],
    const uint8_t protect[10240],const uint8_t *palette,const uint8_t *under,unsigned fw,unsigned fh,unsigned vx,unsigned vy,uint32_t *out,
    size_t out_pixels,unsigned stride,ZTR176WindowStats *stats,int destripe,int parallel,int *used){
    unsigned x0,y0,w,h;
    if(used)*used=0;
    uint32_t colors[64];
    if(!trace||!raster||!rom||!cram||!original||!owner||!protect||!out||
       rom_len<0x12ef26u+255u*512u||zt_r208_window_rect(fw,fh,vx,vy,&x0,&y0,&w,&h)||
       w<16u||h<16u||w>4096u||h>4096u||stride<w||stride>SIZE_MAX/h||out_pixels<(size_t)stride*h)return -1;
    for(unsigned i=0;i<64;i++)colors[i]=r206_color(cram,i);
    ZTR269WallRun runs[80][128];
    if(destripe>=2&&palette){
        r271_wall_runs(trace,raster,rom,colors,original,owner,protect,palette,vx,vy,runs,0);
        if(destripe==3)r271_wall_runs(trace,raster,rom,colors,original,owner,protect,palette,vx,vy,runs,1);
    }
    else if(destripe&&palette)r269_wall_runs(trace,raster,rom,colors,original,owner,protect,palette,vx,vy,runs);
    for(unsigned y=0;y<h;y++)memset(out+(size_t)y*stride,0,w*sizeof(*out));
    /* Native ownership is constant over each group of scaled rows. */
    unsigned row_y[81];double sample_y[4096];
    for(unsigned oy=0;oy<=80u;oy++)row_y[oy]=ceil_scale(fh,vy+oy,224u)-y0;
    for(unsigned y=0;y<h;y++)sample_y[y]=((double)(y+y0)+.5)*224.0/fh-vy;
    R481WallJob job={.trace=trace,.raster=raster,.rom=rom,.protect=protect,.palette=palette,.under=under,
        .original=original,.colors=colors,.owner=owner,.runs=runs,.row_y=row_y,.sample_y=sample_y,
        .fw=fw,.vx=vx,.vy=vy,.x0=x0,.stride=stride,.first=0,.end=w,.destripe=destripe,.out=out};
    /* Avoid synchronization on small/split-screen targets. Align the split
     * to 16 pixels to reduce adjacent writes sharing a cache line. */
    if(parallel&&w>=128u&&(size_t)w*h>=200000u&&r481_acquire()){
        unsigned split=(w/2u)&~15u;
        R481WallJob helper=job;
        job.end=split;helper.first=split;
        pthread_mutex_lock(&r481_lock);
        r481_pending=&helper;
        pthread_cond_signal(&r481_cond);
        pthread_mutex_unlock(&r481_lock);
        r481_wall_range(&job);
        pthread_mutex_lock(&r481_lock);
        while(r481_pending)pthread_cond_wait(&r481_cond,&r481_lock);
        pthread_mutex_unlock(&r481_lock);
        job.stats.wall_pixels+=helper.stats.wall_pixels;
        job.stats.replaced_pixels+=helper.stats.replaced_pixels;
        job.stats.protected_pixels+=helper.stats.protected_pixels;
        pthread_mutex_unlock(&r481_gate);
        if(used)*used=1;
    }else r481_wall_range(&job);
    if(stats)*stats=job.stats;
    return 0;
}
int zt_r481_wall_overlay_at(const ZTR206WallTrace *trace,const uint8_t raster[10240],
    const uint8_t *rom,size_t rom_len,const uint8_t cram[128],
    const uint32_t original[320*224],const uint16_t owner[320*224],
    const uint8_t protect[10240],const uint8_t *palette,const uint8_t *under,unsigned fw,unsigned fh,unsigned vx,unsigned vy,uint32_t *out,
    size_t out_pixels,unsigned stride,ZTR176WindowStats *stats,int destripe,int parallel,int *used){
    if(destripe<0||destripe>3){if(used)*used=0;return -1;}
    return r269_wall_overlay_at(trace,raster,rom,rom_len,cram,original,owner,protect,palette,under,fw,fh,vx,vy,out,out_pixels,stride,stats,destripe,parallel,used);
}

int zt_r225_wall_overlay_at(const ZTR206WallTrace *trace,const uint8_t raster[10240],
    const uint8_t *rom,size_t rom_len,const uint8_t cram[128],
    const uint32_t original[320*224],const uint16_t owner[320*224],
    const uint8_t protect[10240],const uint8_t *palette,const uint8_t *under,unsigned fw,unsigned fh,unsigned vx,unsigned vy,uint32_t *out,
    size_t out_pixels,unsigned stride,ZTR176WindowStats *stats){
    return r269_wall_overlay_at(trace,raster,rom,rom_len,cram,original,owner,protect,palette,under,fw,fh,vx,vy,out,out_pixels,stride,stats,0,0,NULL);
}
int zt_r269_wall_overlay_at(const ZTR206WallTrace *trace,const uint8_t raster[10240],
    const uint8_t *rom,size_t rom_len,const uint8_t cram[128],
    const uint32_t original[320*224],const uint16_t owner[320*224],
    const uint8_t protect[10240],const uint8_t *palette,const uint8_t *under,unsigned fw,unsigned fh,unsigned vx,unsigned vy,uint32_t *out,
    size_t out_pixels,unsigned stride,ZTR176WindowStats *stats){
    return r269_wall_overlay_at(trace,raster,rom,rom_len,cram,original,owner,protect,palette,under,fw,fh,vx,vy,out,out_pixels,stride,stats,1,0,NULL);
}
int zt_r271_wall_overlay_at(const ZTR206WallTrace *trace,const uint8_t raster[10240],
    const uint8_t *rom,size_t rom_len,const uint8_t cram[128],
    const uint32_t original[320*224],const uint16_t owner[320*224],
    const uint8_t protect[10240],const uint8_t *palette,const uint8_t *under,unsigned fw,unsigned fh,unsigned vx,unsigned vy,uint32_t *out,
    size_t out_pixels,unsigned stride,ZTR176WindowStats *stats){
    return r269_wall_overlay_at(trace,raster,rom,rom_len,cram,original,owner,protect,palette,under,fw,fh,vx,vy,out,out_pixels,stride,stats,2,0,NULL);
}

int zt_r272_wall_overlay_at(const ZTR206WallTrace *trace,const uint8_t raster[10240],
    const uint8_t *rom,size_t rom_len,const uint8_t cram[128],
    const uint32_t original[320*224],const uint16_t owner[320*224],
    const uint8_t protect[10240],const uint8_t *palette,const uint8_t *under,unsigned fw,unsigned fh,unsigned vx,unsigned vy,uint32_t *out,
    size_t out_pixels,unsigned stride,ZTR176WindowStats *stats){
    return r269_wall_overlay_at(trace,raster,rom,rom_len,cram,original,owner,protect,palette,under,fw,fh,vx,vy,out,out_pixels,stride,stats,3,0,NULL);
}

int zt_r211_wall_overlay_at(const ZTR206WallTrace *trace,const uint8_t raster[10240],
    const uint8_t *rom,size_t rom_len,const uint8_t cram[128],
    const uint32_t original[320*224],const uint16_t owner[320*224],
    const uint8_t protect[10240],const uint8_t *palette,unsigned fw,unsigned fh,unsigned vx,unsigned vy,uint32_t *out,
    size_t out_pixels,unsigned stride,ZTR176WindowStats *stats){
    return zt_r225_wall_overlay_at(trace,raster,rom,rom_len,cram,original,owner,protect,palette,NULL,fw,fh,vx,vy,out,out_pixels,stride,stats);
}

/* R212/R222: continuous vertical wall edges and transparent lanes inside
 * verified original wall columns. Native ownership checks are evaluated once
 * per texel; projection and texture lookup remain per host sample. */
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
    /* Eligibility is a native-texel property, not a host-pixel property.
     * Determine it once, then independently evaluate geometry/texture at
     * each host sample. Most interior opaque wall texels need no edge pass. */
    uint8_t rows[256][80],banks[256][80],count[256]={0};
    unsigned row_y[81];
    double sample_y[4096];
    for(unsigned oy=0;oy<=80u;oy++)row_y[oy]=ceil_scale(fh,vy+oy,224u)-y0;
    for(unsigned y=0;y<h;y++)sample_y[y]=((double)(y+y0)+.5)*224.0/fh-vy;
    for(unsigned ox=0;ox<256u;ox++){
        unsigned col=ox/2u;
        const ZTR206WallColumn *c=&trace->column[col];
        double h0=r234_height(c)/256.0;
        if(!c->valid||h0<1||h0>32767)continue;
        double top0=40.0-h0/2.0+(h0*c->pitch+c->offset)/64.0;
        double u,hl,hr,tl,tr;
        zt_r234_project_wall(trace,col,-.5,&u,&hl,&tl);
        zt_r234_project_wall(trace,col,.5,&u,&hr,&tr);
        double min_top=tl<tr?tl:tr,max_bottom=tl+hl>tr+hr?tl+hl:tr+hr;
        if(top0<min_top)min_top=top0;
        if(top0+h0>max_bottom)max_bottom=top0+h0;
        unsigned first=80u,last=0;
        for(unsigned oy=0;oy<80u;oy++){
            unsigned off=80u*(col&~3u)+(col&3u)+4u*oy;
            if(trace->wall[off]){if(first==80u)first=oy;last=oy;}
        }
        if(first==80u)continue;
        for(unsigned oy=0;oy<80u;oy++){
            unsigned off=80u*(col&~3u)+(col&3u)+4u*oy;
            /* Preserve the actual original traversal opening/occluder. */
            if(trace->span_clip[off]||protect[off]||trace->sample[off].id)continue;
            unsigned old=(ox&1u)?raster[off]&15u:raster[off]>>4;
            size_t src=(size_t)(vy+oy)*320u+vx+ox;
            unsigned pi=palette[src],bank;
            if(trace->wall[off]){
                /* A zero lane in a depth-approved wall byte can become
                 * opaque after finer texture sampling. */
                if(old||owner[src]!=(ZT_R221_BACKGROUND_OWNER|off)||
                   colors[pi&63u]!=original[src])continue;
                bank=(pi>>6u)*16u;
            }else{
                double center=oy+.5;
                unsigned boundary;
                /* A steep projected edge may traverse several native rows.
                 * Use the nearest actual wall boundary, not an arbitrarily
                 * adjacent floor/sky row. Every candidate still needs its
                 * own VDP ownership proof and matching palette. */
                if(oy<first&&center<top0&&(double)(oy+1u)+112.0/fh>min_top)boundary=first;
                else if(oy>last&&center>=top0+h0&&(double)oy<max_bottom)boundary=last;
                else continue;
                unsigned adj=80u*(col&~3u)+(col&3u)+4u*boundary;
                if(!trace->wall[adj]||protect[adj]||trace->sample[adj].id)continue;
                size_t neighbor=(size_t)(vy+boundary)*320u+vx+ox;
                unsigned prev=(ox&1u)?raster[adj]&15u:raster[adj]>>4,pj=palette[neighbor];
                if(!prev||owner[neighbor]!=adj||pj>=64u||(pj&15u)!=prev||colors[pj]!=original[neighbor])continue;
                if(!old){
                    if(owner[src]!=(ZT_R221_BACKGROUND_OWNER|off)||colors[pi&63u]!=original[src])continue;
                    bank=(pi>>6u)*16u;
                }else{
                    if(owner[src]!=off||pi>=64u||(pi&15u)!=old||(pi&48u)!=(pj&48u)||colors[pi]!=original[src])continue;
                    bank=pj&48u;
                }
            }
            unsigned k=count[ox]++;
            rows[ox][k]=(uint8_t)oy;banks[ox][k]=(uint8_t)bank;
        }
    }
    for(unsigned x=0;x<w;x++){
        unsigned ox=(unsigned)((uint64_t)(x+x0)*320u/fw)-vx,col=ox/2u;
        if(!count[ox])continue;
        const ZTR206WallColumn *c=&trace->column[col];
        double q=((double)(x+x0)+.5)*160.0/fw-(double)vx/2.0-col-.5;
        double u,hh,top;
        zt_r234_project_wall(trace,col,q,&u,&hh,&top);
        if(u<0||u>=128||hh<1||hh>32767)continue;
        unsigned tx=(unsigned)u;
        for(unsigned k=0;k<count[ox];k++){
            unsigned oy=rows[ox][k],bank=banks[ox][k];
            for(unsigned y=row_y[oy];y<row_y[oy+1u];y++){
                double vv=zt_r237_wall_v(c,sample_y[y],hh,top);
                if(vv<0||vv>=64)continue;
                unsigned ty=(unsigned)vv,tex=c->tex[(tx/32u)*2u+ty/32u];
                if(tex>=255u)continue;
                unsigned pair=c->shade[rom[0x12ef26u+tex*512u+(tx%32u/2u)*32u+ty%32u]];
                unsigned ci=(tx&1u)?pair&15u:pair>>4;
                if(ci){out[(size_t)y*stride+x]=colors[bank|ci];n++;}
            }
        }
    }
    if(expanded)*expanded=n;
    return 0;
}

/* R242: interpolate source texel centers, not independently rounded
 * projection offsets. Each original packed actor write supplies two ordered
 * lanes and a row. A neighbor is usable only if it belongs to the same
 * depth-approved actor and shade table and still matches the raster. */
/* A skipped source read may sit above a verified earlier actor, but never
 * above an unknown write, a later actor, or a mismatched raster. */
static const ZTR207ActorSample *r247_transparent(const ZTR206WallTrace *trace,
    const uint8_t raster[10240],const uint8_t protect[10240],unsigned o){
    const ZTR207ActorSample *z=&trace->transparent[o],*n=&trace->sample[o];
    if(!z->id||z->id>trace->actor_count||z->id>ZT_R207_MAX_ACTORS||
       z->source>=512u||z->value!=raster[o]||(protect[o]&2u))return NULL;
    if(n->id){
        if(n->id>=z->id||n->value!=raster[o])return NULL;
    }else if(protect[o])return NULL;
    return z;
}
/* Earlier skipped reads are eligible only beneath a validated later skip,
 * above the same last opaque actor, and with the same untouched raster. */
static const ZTR207ActorSample *r249_transparent_prior(const ZTR206WallTrace *trace,
    const uint8_t raster[10240],const ZTR207ActorSample *latest,unsigned o){
    const ZTR207ActorSample *p=&trace->transparent_prior[o],*n=&trace->sample[o];
    if(!latest||!p->id||p->id>=latest->id||p->source>=512u||
       p->value!=raster[o]||(n->id&&p->id<=n->id))return NULL;
    return p;
}
/* R259: a deeper opaque record is usable only through a verified
 * chain of original raster overwrites. */
static const ZTR207ActorSample *r259_deep(const ZTR206WallTrace *trace,unsigned o,
    const ZTR207ActorSample *n,const ZTR207ActorSample *p){
    const ZTR207ActorSample *d=&trace->prior_deep[o];
    if(n->under_valid!=2u||!p->id||p->id>=n->id||p->value!=n->under||p->under_valid!=2u||
       !d->id||d->id>=p->id||d->id>trace->actor_count||d->id>ZT_R207_MAX_ACTORS||
       d->value!=p->under||d->source>=512u)return NULL;
    return d;
}
static const ZTR207ActorSample *r242_actor_neighbor(const ZTR206WallTrace *trace,
    const uint8_t raster[10240],const uint8_t protect[10240],
    const ZTR207ActorSample *s,int col,int row){
    if(col<0||col>=128||row<0||row>=80)return NULL;
    unsigned o=80u*((unsigned)col&~3u)+((unsigned)col&3u)+4u*(unsigned)row;
    const ZTR207ActorSample *n=&trace->sample[o];
    if(protect[o]&2u)return NULL;
    const ZTR207ActorSample *z=r247_transparent(trace,raster,protect,o);
    if(z&&z->id==s->id&&z->shade==s->shade)return z;
    const ZTR207ActorSample *zp=r249_transparent_prior(trace,raster,z,o);
    if(zp&&zp->id==s->id&&zp->shade==s->shade)return zp;
    if(!n->id)return NULL;
    if(n->value!=raster[o])return NULL;
    if(n->id==s->id&&n->shade==s->shade&&n->source<512u)return n;
    /* R248: an actor's own neighboring anchor can be hidden by a later
     * actor, regardless of whether the current sample is visible, skipped,
     * or a restored prior layer. This only informs texture interpolation;
     * the destination's original ownership and draw order still apply. */
    if(n->under_valid==2u&&n->id>s->id&&n->id<=trace->actor_count&&n->id<=ZT_R207_MAX_ACTORS){
        const ZTR207ActorSample *p=&trace->prior[o];
        if(p->id==s->id&&p->shade==s->shade&&p->source<512u&&p->value==n->under)return p;
        const ZTR207ActorSample *d=r259_deep(trace,o,n,p);
        if(d&&d->id==s->id&&d->shade==s->shade)return d;
    }
    return NULL;
}
static unsigned r242_actor_u(const ZTR207ActorSample *s,const ZTR207Actor *a,unsigned lane){
    unsigned pair=s->source/32u;
    return 2u*(a->flip?15u-pair:pair)+lane;
}
/* R251: trace and neighbors are immutable during an overlay. Cache
 * source-center differences per native row, column, layer and lane. */
typedef struct { int8_t du[2],dv[2]; uint8_t valid,ty,repeat_first,repeat_end; unsigned row_stamp; } ZTR251ActorAnchor;
/* R268: shared per-native-row run endpoints. The current opaque trace
 * is immutable, so both lanes and all columns in a verified run can
 * reuse the same endpoints. end==0 is the uninitialized sentinel. */
typedef struct { uint8_t first,end; } ZTR268RepeatRun;
/* R270: partial-pair relocation is allowed only across a complete run
 * of depth-approved current stores whose two VDP lanes are independently
 * proven. Restrict this to simple background (no earlier actors/wall). */
static void r270_partial_runs(ZTR268RepeatRun runs[128],const ZTR206WallTrace *trace,
    const uint8_t *raster,const uint8_t *protect,const uint8_t *rom,size_t rom_len,
    const uint32_t *original,const uint16_t *owner,const uint8_t *palette,
    const uint8_t *under,const uint32_t colors[64],unsigned row,unsigned vx,unsigned vy){
    if(!palette||!under)return;
    const ZTR207ActorSample *last=NULL;
    unsigned first=0,last_bank=64u;
    for(unsigned col=0;col<=128u;col++){
        const ZTR207ActorSample *cur=NULL;
        unsigned bank=64u;
        if(col<128u){
            unsigned o=80u*(col&~3u)+(col&3u)+4u*row;
            const ZTR207ActorSample *a=&trace->sample[o];
            unsigned hi=a->value>>4,lo=a->value&15u;
            if((!hi!=!lo)&&a->id&&a->id<=trace->actor_count&&a->id<=ZT_R207_MAX_ACTORS&&
               a->source<512u&&a->value==raster[o]&&protect[o]==1u&&
               a->under_valid==1u&&!a->under&&!trace->wall[o]&&!trace->prior[o].id&&
               !trace->transparent[o].id&&!trace->transparent_prior[o].id){
                const ZTR207Actor *act=&trace->actors[a->id-1u];
                if(act->w>0&&act->h>0&&act->art<rom_len&&rom_len-act->art>=512u&&
                   a->shade<rom_len&&rom_len-a->shade>=256u&&rom[act->art+a->source]&&
                   rom[a->shade+rom[act->art+a->source]]==a->value){
                    size_t p=(size_t)(vy+row)*320u+vx+2u*col;
                    size_t op=p+(hi?0u:1u),tp=p+(hi?1u:0u);
                    unsigned pi=palette[op],ti=palette[tp];
                    if(owner[op]==o&&owner[tp]==(ZT_R221_BACKGROUND_OWNER|o)&&
                       pi<64u&&(pi&15u)==(hi?hi:lo)&&colors[pi]==original[op]&&
                       under[op]<64u&&under[tp]<64u&&(ti&63u)==under[tp]&&
                       colors[under[tp]]==original[tp]&&(pi&48u)==(ti>>6u)*16u){
                        cur=a;bank=pi&48u;
                    }
                }
            }
        }
        if(last&&(!cur||cur->id!=last->id||cur->source!=last->source||cur->shade!=last->shade||
                  cur->value!=last->value||bank!=last_bank)){
            if(col-first>1u)for(unsigned c=first;c<col;c++)runs[c]=(ZTR268RepeatRun){(uint8_t)first,(uint8_t)col};
            last=NULL;
        }
        if(!last&&cur){first=col;last=cur;last_bank=bank;}
    }
}
static unsigned r242_actor_sample(const ZTR206WallTrace *trace,const uint8_t raster[10240],
    const uint8_t protect[10240],const ZTR207ActorSample *s,const ZTR207Actor *a,
    unsigned col,unsigned row,unsigned lane,double q,double dy,const uint8_t *rom,
    ZTR251ActorAnchor *cache,uint8_t *horizontal,unsigned row_stamp,ZTR268RepeatRun *runs){
    if(!cache->valid){
        double u=r242_actor_u(s,a,lane)+.5,v=s->source%32u+.5;
        unsigned vertical_known=0,vertical_same_pair=0,horizontal_known=0;
        for(unsigned k=0;k<2;k++){
            int dir=k?1:-1,nx=(int)(col*2u+lane)+dir;
            cache->du[k]=cache->dv[k]=0;
            if(nx>=0&&nx<256){
                const ZTR207ActorSample *n=r242_actor_neighbor(trace,raster,protect,s,nx/2,(int)row);
                /* R258: an observed cross-axis discontinuity is not a
                 * missing edge. Do not extrapolate across it. */
                if(n)horizontal_known|=1u<<k;
                /* R256: separable axes require a common source row. */
                if(n&&n->source%32u==s->source%32u){
                    unsigned nu=r242_actor_u(n,a,(unsigned)nx&1u);
                    unsigned su=r242_actor_u(s,a,lane);
                    /* R257: packed source pairs must progress in display
                     * order. Repeated pairs are legitimate magnification;
                     * never bridge a reversed pair or infer a folded edge. */
                    if(k?nu/2u>=su/2u:nu/2u<=su/2u){
                        cache->du[k]=(int8_t)(nu+.5-u);
                    }
                }
            }
            const ZTR207ActorSample *n=r242_actor_neighbor(trace,raster,protect,s,(int)col,(int)row+dir);
            /* An observed different pair also blocks one-sided extrapolation. */
            if(n)vertical_known|=1u<<k;
            /* A different packed pair is not a vertical anchor. */
            if(n&&n->source/32u==s->source/32u){
                int step=(int)(n->source%32u)-(int)(s->source%32u);
                if(k?step>=0:step<=0){
                    cache->dv[k]=(int8_t)(n->source%32u+.5-v);
                    vertical_same_pair|=1u<<k;
                }
            }
        }
        /* R255: when the outer lane has no neighboring packed column,
         * infer its edge step from the opposite cross-pair boundary.
         * The same-pair lane alone only proves a unit step. Require the
         * opposite pair to have the same source row and a monotonic step
         * in display order (also valid for mirrored sprites). */
        if(!lane&&!(horizontal_known&1u)){
            const ZTR207ActorSample *n=r242_actor_neighbor(trace,raster,protect,s,(int)col+1,(int)row);
            if(n&&n->source%32u==s->source%32u){
                int step=(int)r242_actor_u(n,a,0)-(int)r242_actor_u(s,a,1);
                if(step>0)cache->du[0]=(int8_t)-step;
            }
        }else if(lane&&!(horizontal_known&2u)){
            const ZTR207ActorSample *n=r242_actor_neighbor(trace,raster,protect,s,(int)col-1,(int)row);
            if(n&&n->source%32u==s->source%32u){
                int step=(int)r242_actor_u(s,a,0)-(int)r242_actor_u(n,a,1);
                if(step>0)cache->du[1]=(int8_t)step;
            }
        }
        /* R254: one-sided vertical slope inside a verified sprite cell.
         * A missing neighbor is not a zero slope. Use the opposite observed
         * monotonic source step, but never expand into an unobserved cell. */
        if(vertical_known==1u&&vertical_same_pair==1u&&cache->dv[0]<0)cache->dv[1]=-cache->dv[0];
        if(vertical_known==2u&&vertical_same_pair==2u&&cache->dv[1]>0)cache->dv[0]=-cache->dv[1];
        /* R267: the legacy packed scaler repeats BOTH lanes at every
         * output column during magnification (AB AB AB). For the optional
         * source-aware destripe mode, consolidate an observed run into two
         * contiguous texel intervals. Only current, fully opaque writes of
         * the same actor/source/shade are eligible. No inferred coverage. */
        if(runs&&(s->value>>4)&&(s->value&15u)&&(s->value>>4)!=(s->value&15u)&&
           rom[s->shade+rom[a->art+s->source]]==s->value){
            unsigned first=col,end=col+1u;
            if(runs[col].end){first=runs[col].first;end=runs[col].end;}
            else{
                for(unsigned dir=0;dir<2;dir++){
                    int c=(int)col+(dir?1:-1);
                    while(c>=0&&c<128){
                        unsigned o=80u*((unsigned)c&~3u)+((unsigned)c&3u)+4u*row;
                        const ZTR207ActorSample *n=&trace->sample[o];
                        if((protect[o]&2u)||n->id!=s->id||n->source!=s->source||
                           n->shade!=s->shade||n->value!=s->value||n->value!=raster[o])break;
                        if(dir)end=(unsigned)c+1u;else first=(unsigned)c;
                        c+=dir?1:-1;
                    }
                }
                for(unsigned c=first;c<end;c++)runs[c]=(ZTR268RepeatRun){(uint8_t)first,(uint8_t)end};
            }
            if(end-first>1u){cache->repeat_first=(uint8_t)first;cache->repeat_end=(uint8_t)end;}
        }else if(runs&&runs[col].end&&(!((s->value>>4))!=!(s->value&15u))){
            cache->repeat_first=runs[col].first;cache->repeat_end=runs[col].end;
        }
        cache->valid=1;
    }
    /* R253: separable sampling. The horizontal coordinate is fixed for
     * a host x and native row; the vertical coordinate for a native lane
     * and host y. Layer identity is fixed by the immutable cell cache. */
    if(!*horizontal){
        double u=r242_actor_u(s,a,lane)+.5,dx=2.0*q-(lane+.5);
        if(dx<-.5)dx=-.5;
        if(dx>.5)dx=.5;
        u+=cache->du[dx<0?0u:1u]*(dx<0?-dx:dx);
        if(u<0.0)u=0.0;
        if(u>=32.0)u=31.0;
        *horizontal=(uint8_t)((unsigned)u+1u);
    }
    if(cache->row_stamp!=row_stamp){
        double v=s->source%32u+.5,dz=dy-.5;
        v+=cache->dv[dz<0?0u:1u]*(dz<0?-dz:dz);
        /* A one-sided estimate can cross the actual 32-row texture edge.
         * Keep the native anchor's boundary texel, never read another pair. */
        if(v<0.0)v=0.0;
        if(v>=32.0)v=31.0;
        cache->ty=(uint8_t)(unsigned)v;
        cache->row_stamp=row_stamp;
    }
    unsigned tx=*horizontal-1u,ty=cache->ty,pair=tx/2u;
    if(a->flip)pair=15u-pair;
    /* Use the original packed pair at the refined vertical row. If the
     * finer row is transparent in either lane, keep the established
     * silhouette path rather than relocating transparent coverage. */
    if(cache->repeat_end){
        unsigned rp=rom[a->art+(s->source/32u)*32u+ty];
        unsigned rv=rp?rom[s->shade+rp]:0u;
        if(((s->value>>4)&&(s->value&15u)&&(rv>>4)&&(rv&15u))||
           ((!(s->value>>4)!=!(s->value&15u))&&ty==s->source%32u&&rv==s->value)){
            double pos=(double)col+q;
            return pos<.5*(cache->repeat_first+cache->repeat_end)?rv>>4:rv&15u;
        }
    }
    unsigned raw=rom[a->art+pair*32u+ty],packed=raw?rom[s->shade+raw]:0u;
    return (tx&1u)?packed&15u:packed>>4;
}

/* R252: immutable provenance and ROM bounds are checked once per native lane. */
typedef struct {
    const ZTR207ActorSample *s,*layers[2];
    const ZTR207Actor *a,*layer_actor[2];
    unsigned old,transparent_bank;
    uint8_t initialized,valid,skipped;
} ZTR252ActorCell;
static void r252_actor_cell(ZTR252ActorCell *cell,const ZTR206WallTrace *trace,
    const uint8_t raster[10240],const uint8_t protect[10240],const uint8_t *rom,size_t rom_len,
    const uint32_t *original,const uint16_t *owner,const uint8_t *palette,const uint32_t colors[64],
    unsigned off,unsigned lane,size_t src,int restore_background,int refine_wall){
    cell->initialized=1;
    const ZTR207ActorSample *s=&trace->sample[off];
    int skipped=0;
    const ZTR207ActorSample *z=refine_wall?r247_transparent(trace,raster,protect,off):NULL;
    if(z&&!s->id){s=z;skipped=1;}
    if(!s->id||s->id>trace->actor_count||s->id>ZT_R207_MAX_ACTORS||
       s->source>=512u||s->value!=raster[off]||(protect[off]&2u))return;
    unsigned old=(lane)?s->value&15u:s->value>>4;
    unsigned transparent_bank=64u;
    if(old){if(owner[src]!=off)return;}
    else {
        /* The packed actor store was depth-approved. Use the actual
         * transparent tile's bank only if B would win composition. */
        if(!restore_background||!palette||owner[src]!=(ZT_R221_BACKGROUND_OWNER|off))return;
        unsigned pi=palette[src];
        if(colors[pi&63u]!=original[src])return;
        transparent_bank=(pi>>6u)*16u;
    }
    const ZTR207Actor *a=&trace->actors[s->id-1u];
    if(a->w<=0||a->h<=0||a->art>=rom_len||rom_len-a->art<512u||
       s->shade>=rom_len||rom_len-s->shade<256u)return;
    if(skipped&&rom[a->art+s->source])return;
    cell->s=s;cell->a=a;cell->old=old;cell->transparent_bank=transparent_bank;cell->skipped=skipped;cell->valid=1;
    const ZTR207ActorSample *layers[2]={z,r249_transparent_prior(trace,raster,z,off)};
    for(unsigned k=0;z&&k<2;k++){
        const ZTR207ActorSample *zs=layers[k];
        if(!zs)continue;
        const ZTR207Actor *za=&trace->actors[zs->id-1u];
        if(za->w<=0||za->h<=0||za->art>=rom_len||rom_len-za->art<512u||
           zs->shade>=rom_len||rom_len-zs->shade<256u||rom[za->art+zs->source])break;
        cell->layers[k]=zs;cell->layer_actor[k]=za;
    }
}

/* R260: a zero pre-actor lane is a valid wall observation, not proof
 * that every finer sample is transparent. Verify its exact native center
 * before allowing a newly exposed wall texel. */
static int r260_zero_wall_center(const ZTR206WallTrace *trace,const uint8_t *rom,
    unsigned col,unsigned row,unsigned lane){
    const ZTR206WallColumn *wc=&trace->column[col];
    double u,h,t;
    zt_r234_project_wall(trace,col,lane?.25:-.25,&u,&h,&t);
    if(!(u>=0&&u<128&&h>=1&&h<=32767))return 0;
    double v=zt_r237_wall_v(wc,row+.5,h,t);
    if(!(v>=0&&v<64))return 0;
    unsigned tx=(unsigned)u,ty=(unsigned)v;
    unsigned tex=wc->tex[(tx/32u)*2u+ty/32u];
    if(tex>=255u)return 0;
    unsigned packed=wc->shade[rom[0x12ef26u+tex*512u+(tx%32u/2u)*32u+ty%32u]];
    return ((tx&1u)?packed&15u:packed>>4)==0u;
}

/* Original nearest source byte anchors the continuous sample, preserving
 * table quantization, clipping and draw order. R222 may recover a transparent
 * lane inside a depth-approved packed store, not an unobserved actor byte. */
static int r212_actor_overlay(const ZTR206WallTrace *trace,const uint8_t raster[10240],
    const uint8_t *rom,size_t rom_len,const uint8_t cram[128],
    const uint32_t original[320*224],const uint16_t owner[320*224],
    const uint8_t protect[10240],const uint8_t *palette,const uint8_t *under,unsigned fw,unsigned fh,unsigned vx,unsigned vy,uint32_t *out,
    size_t out_pixels,unsigned stride,unsigned *changed,int restore_background,int refine_wall,int tag_gradient){
    unsigned x0,y0,w,h,n=0;uint32_t colors[64];
    if(changed)*changed=0;
    if(!trace||!raster||!rom||!cram||!original||!owner||!protect||!out||
       zt_r208_window_rect(fw,fh,vx,vy,&x0,&y0,&w,&h)||!h||w>4096u||h>4096u||
       stride<w||stride>SIZE_MAX/h||out_pixels<(size_t)stride*h)return -1;
    if(!trace->actor_count||(!trace->actor_stores&&!refine_wall)||(fw<=320u&&fh<=224u))return 0;
    /* R250: only visit native row spans containing observed actor samples.
     * Retain the existing per-pixel ownership, shade and depth checks. A
     * skipped-only trace can be useful even if no opaque actor was stored. */
    unsigned char occupied[80][128]={{0}};
    unsigned mincol=128u,maxcol=0,minrow=80u,maxrow=0;
    for(unsigned group=0;group<32u;group++)for(unsigned row=0;row<80u;row++)
        for(unsigned lane=0;lane<4u;lane++){
            unsigned col=group*4u+lane,off=group*320u+row*4u+lane;
            if(trace->sample[off].id||(refine_wall&&trace->transparent[off].id)){
                occupied[row][col]=1;
                if(col<mincol)mincol=col;
                if(col>maxcol)maxcol=col;
                if(row<minrow)minrow=row;
                if(row>maxrow)maxrow=row;
            }
        }
    if(mincol>maxcol)return 0;
    for(unsigned i=0;i<64;i++)colors[i]=r206_color(cram,i);
    unsigned xs[4096],offs[4096],edge[129];double subx[4096];
    unsigned xscan=0;
    for(unsigned col=0;col<=128u;col++){
        while(xscan<w && ((uint64_t)(xscan+x0)*320u/fw)-vx<2u*col)xscan++;
        edge[col]=xscan;
    }
    for(unsigned x=edge[mincol];x<edge[maxcol+1u];x++){
        unsigned ox=(unsigned)((uint64_t)(x+x0)*320u/fw)-vx,col=ox/2u;
        xs[x]=ox;offs[x]=80u*(col&~3u)+(col&3u);
        double q=((double)(x+x0)+.5)*160.0/fw-(double)vx/2.0-col;
        subx[x]=q<0?0:q>=1?.999999:q;
    }
    /* Compress occupied columns into half-open host spans once per native
     * row. At most 64 disjoint spans can exist in 128 columns. */
    struct {unsigned first,last;} spans[80][64];
    unsigned span_count[80]={0};
    for(unsigned row=minrow;row<=maxrow;row++){
        unsigned col=mincol;
        while(col<=maxcol){
            while(col<=maxcol&&!occupied[row][col])col++;
            unsigned first=col;
            while(col<=maxcol&&occupied[row][col])col++;
            if(first<col&&edge[first]<edge[col]){
                unsigned i=span_count[row]++;
                spans[row][i].first=edge[first];spans[row][i].last=edge[col];
            }
        }
    }
    ZTR251ActorAnchor anchors[128][5][2];
    ZTR268RepeatRun runs[128];
    ZTR252ActorCell cells[256];
    uint8_t horizontal[4096][5];
    unsigned anchor_row=80u;
    for(unsigned y=0;y<h;y++){
        unsigned oy=(unsigned)((uint64_t)(y+y0)*224u/fh)-vy;
        if(oy<minrow||oy>maxrow||!span_count[oy])continue;
        if(anchor_row!=oy){
            if(refine_wall){memset(anchors,0,sizeof anchors);memset(horizontal,0,(size_t)w*sizeof horizontal[0]);}
            if(refine_wall>=2)memset(runs,0,sizeof runs);
            if(refine_wall==3)r270_partial_runs(runs,trace,raster,protect,rom,rom_len,original,owner,palette,under,colors,oy,vx,vy);
            memset(cells,0,sizeof cells);anchor_row=oy;
        }
        double yy=((double)(y+y0)+.5)*224.0/fh-(double)vy;
        double dy=yy-oy;
        if(dy<0)dy=0;
        if(dy>=1)dy=.999999;
        for(unsigned i=0;i<span_count[oy];i++)for(unsigned x=spans[oy][i].first;x<spans[oy][i].last;x++){
            unsigned ox=xs[x],col=ox/2u;
            unsigned off=offs[x]+4u*oy;
            size_t src=(size_t)(oy+vy)*320u+ox+vx;
            ZTR252ActorCell *cell=&cells[ox];
            if(!cell->initialized)r252_actor_cell(cell,trace,raster,protect,rom,rom_len,
                original,owner,palette,colors,off,ox&1u,src,restore_background,refine_wall);
            if(!cell->valid)continue;
            const ZTR207ActorSample *s=cell->s;
            const ZTR207Actor *a=cell->a;
            unsigned old=cell->old,transparent_bank=cell->transparent_bank;
            int skipped=cell->skipped;
            double q=subx[x];
            unsigned ci;
            int restored_gradient=0;
            int covered=0;
            for(unsigned k=0;k<2;k++){
                const ZTR207ActorSample *zs=cell->layers[k];
                if(!zs)continue;
                const ZTR207Actor *za=cell->layer_actor[k];
                unsigned zc=r242_actor_sample(trace,raster,protect,zs,za,col,oy,ox&1u,q,dy,rom,&anchors[col][1u+k][ox&1u],&horizontal[x][1u+k],y+1u,0);
                if(!zc)continue;
                unsigned pi=palette?palette[src]:255u;
                unsigned bank=old?(pi&48u):transparent_bank;
                if(bank<64u&&(!old||(pi<64u&&(pi&15u)==old&&colors[pi]==original[src]))){
                    uint32_t pixel=colors[bank|zc];
                    out[(size_t)y*stride+x]=pixel;
                    if(pixel!=original[src])n++;
                    covered=1;break;
                }
            }
            if(covered||skipped)continue;
            if(refine_wall){
                ci=r242_actor_sample(trace,raster,protect,s,a,col,oy,ox&1u,q,dy,rom,&anchors[col][0][ox&1u],&horizontal[x][0],y+1u,refine_wall>=2&&!skipped?runs:NULL);
            }else{
                /* Historical comparison path for the earlier overlay APIs. */
                double u0=(double)((int)col-a->x)*16.0/a->w;
                double v0=(double)((int)oy-a->y)*32.0/a->h;
                if(u0<0||u0>=16||v0<0||v0>=32)continue;
                double u=u0+q*16.0/a->w,v=v0+dy*32.0/a->h;
                if(u>=16||v>=32)continue;
                int tx=(int)(s->source/32u)+(a->flip?-1:1)*((int)u-(int)u0);
                int ty=(int)(s->source%32u)+(int)v-(int)v0;
                if(tx<0||tx>=16||ty<0||ty>=32)continue;
                unsigned raw=rom[a->art+(unsigned)tx*32u+(unsigned)ty];
                unsigned pair=raw?rom[s->shade+raw]:0u;
                ci=((unsigned)(u*2.0)&1u)?pair&15u:pair>>4;
            }
            if(!ci){
                /* A skipped zero read never owned the original background.
                 * Leave the independently composed wall/background intact. */
                if(skipped)continue;
                /* Restore a verified pre-actor lane. A zero lane reveals
                 * the VDP layer beneath B, not palette color zero. */
                if(!old||!restore_background||!palette||
                   (s->under_valid!=1u&&!(refine_wall&&s->under_valid==2u)))continue;
                unsigned background_valid=s->under_valid,background_pair=s->under;
                ci=(ox&1u)?s->under&15u:s->under>>4;
                /* R244: resample the verified previous actor using its own
                 * source anchors, including adjacent overwritten stores. If
                 * its finer sample is transparent, expose only a proven
                 * pre-actor background; otherwise keep the native fallback. */
                if(refine_wall&&s->under_valid==2u){
                    const ZTR207ActorSample *p=&trace->prior[off];
                    if(p->id&&p->id<s->id&&p->id<=trace->actor_count&&p->id<=ZT_R207_MAX_ACTORS&&
                       p->value==s->under&&p->source<512u&&p->shade<rom_len&&rom_len-p->shade>=256u){
                        const ZTR207Actor *pa=&trace->actors[p->id-1u];
                        if(pa->w>0&&pa->h>0&&pa->art<rom_len&&rom_len-pa->art>=512u){
                            unsigned pc=r242_actor_sample(trace,raster,protect,p,pa,col,oy,ox&1u,q,dy,rom,&anchors[col][3][ox&1u],&horizontal[x][3],y+1u,0);
                            if(pc)ci=pc;
                            else if(p->under_valid==1u){
                                background_valid=1u; background_pair=p->under;
                                ci=(ox&1u)?p->under&15u:p->under>>4;
                            }else{
                                const ZTR207ActorSample *d=r259_deep(trace,off,s,p);
                                if(d&&d->shade<rom_len&&rom_len-d->shade>=256u){
                                    const ZTR207Actor *da=&trace->actors[d->id-1u];
                                    if(da->w>0&&da->h>0&&da->art<rom_len&&rom_len-da->art>=512u){
                                        unsigned dc=r242_actor_sample(trace,raster,protect,d,da,col,oy,ox&1u,q,dy,rom,&anchors[col][4][ox&1u],&horizontal[x][4],y+1u,0);
                                        if(dc)ci=dc;
                                        else if(d->under_valid==1u){
                                            background_valid=1u; background_pair=d->under;
                                            ci=(ox&1u)?d->under&15u:d->under>>4;
                                        }else ci=(ox&1u)?d->value&15u:d->value>>4;
                                    }
                                }
                            }
                        }
                    }
                }
                /* R227: a verified pre-actor opaque wall is not a flat
                 * native texel. Sample the SAME original projected wall at
                 * this host pixel. No new depth decision is invented: the
                 * original actor store already passed the wall-depth test,
                 * and background provenance excludes earlier actor writes. */
                /* R243: an observed earlier actor is not a wall. Restore
                 * its verified native lane, never substitute wall art. */
                if(refine_wall&&background_valid==1u&&trace->wall[off]&&trace->column[col].valid&&
                   rom_len>=0x12ef26u+255u*512u&&
                   (ci||r260_zero_wall_center(trace,rom,col,oy,ox&1u))){
                    const ZTR206WallColumn *wc=&trace->column[col];
                    double wu,wh,wt;
                    zt_r234_project_wall(trace,col,q-.5,&wu,&wh,&wt);
                    if(wu>=0&&wu<128&&wh>=1&&wh<=32767){
                        double wv=zt_r237_wall_v(wc,yy,wh,wt);
                        if(wv>=0&&wv<64){
                            unsigned txw=(unsigned)wu,tyw=(unsigned)wv;
                            unsigned tex=wc->tex[(txw/32u)*2u+tyw/32u];
                            if(tex<255u){
                                unsigned p=wc->shade[rom[0x12ef26u+tex*512u+(txw%32u/2u)*32u+tyw%32u]];
                                ci=(txw&1u)?p&15u:p>>4;
                            }
                        }else if(wc->background_flags==3u){
                            ci=(ox&1u)?wc->background[oy]&15u:wc->background[oy]>>4;
                        }
                    }
                }
                /* Tag only an explicitly restored, verified gradient lane. */
                unsigned bank=trace->gradient_source[off];
                restored_gradient=tag_gradient&&background_valid==1u&&!trace->wall[off]&&
                    trace->gradient_valid&&bank>=1u&&bank<=2u&&palette[src]<16u&&ci&&
                    background_pair==trace->gradient_tables[(bank-1u)*80u+oy]&&
                    ci==((ox&1u)?background_pair&15u:background_pair>>4);
                if(!ci){
                    unsigned pi=palette[src];
                    if(!under||under[src]>=64u||pi>=64u||(pi&15u)!=old||colors[pi]!=original[src])continue;
                    uint32_t pixel=colors[under[src]];
                    out[(size_t)y*stride+x]=pixel;
                    if(pixel!=original[src])n++;
                    continue;
                }
            }
            uint32_t pixel=0;int ambiguous=0;
            if(transparent_bank<64u)pixel=colors[transparent_bank|ci];
            else if(palette){
                unsigned pi=palette[src];
                if(pi<64u&&(pi&15u)==old&&colors[pi]==original[src])pixel=colors[(pi&48u)|ci];
            }else for(unsigned bank=0;bank<64;bank+=16){
                if(colors[bank+old]!=original[src])continue;
                uint32_t candidate=colors[bank+ci];
                if(pixel&&pixel!=candidate)ambiguous=1;
                pixel=candidate;
            }
            if(!pixel||ambiguous)continue;
            out[(size_t)y*stride+x]=restored_gradient?((pixel&0xffffffu)|ZT_R301_GRADIENT_TAG):pixel;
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
    return r212_actor_overlay(trace,raster,rom,rom_len,cram,original,owner,protect,palette,NULL,fw,fh,vx,vy,out,out_pixels,stride,changed,0,0,0);
}
int zt_r212_actor_overlay_at(const ZTR206WallTrace *trace,const uint8_t raster[10240],
    const uint8_t *rom,size_t rom_len,const uint8_t cram[128],
    const uint32_t original[320*224],const uint16_t owner[320*224],
    const uint8_t protect[10240],const uint8_t *palette,unsigned fw,unsigned fh,unsigned vx,unsigned vy,
    uint32_t *out,size_t out_pixels,unsigned stride,unsigned *changed){
    return r212_actor_overlay(trace,raster,rom,rom_len,cram,original,owner,protect,palette,NULL,fw,fh,vx,vy,out,out_pixels,stride,changed,1,0,0);
}

int zt_r226_actor_overlay_at(const ZTR206WallTrace *trace,const uint8_t raster[10240],
    const uint8_t *rom,size_t rom_len,const uint8_t cram[128],
    const uint32_t original[320*224],const uint16_t owner[320*224],
    const uint8_t protect[10240],const uint8_t *palette,const uint8_t *under,unsigned fw,unsigned fh,unsigned vx,unsigned vy,
    uint32_t *out,size_t out_pixels,unsigned stride,unsigned *changed){
    return r212_actor_overlay(trace,raster,rom,rom_len,cram,original,owner,protect,palette,under,fw,fh,vx,vy,out,out_pixels,stride,changed,1,0,0);
}

int zt_r227_actor_overlay_at(const ZTR206WallTrace *trace,const uint8_t raster[10240],
    const uint8_t *rom,size_t rom_len,const uint8_t cram[128],
    const uint32_t original[320*224],const uint16_t owner[320*224],
    const uint8_t protect[10240],const uint8_t *palette,const uint8_t *under,unsigned fw,unsigned fh,unsigned vx,unsigned vy,
    uint32_t *out,size_t out_pixels,unsigned stride,unsigned *changed){
    return r212_actor_overlay(trace,raster,rom,rom_len,cram,original,owner,protect,palette,under,fw,fh,vx,vy,out,out_pixels,stride,changed,1,1,0);
}

int zt_r267_actor_overlay_at(const ZTR206WallTrace *trace,const uint8_t raster[10240],
    const uint8_t *rom,size_t rom_len,const uint8_t cram[128],
    const uint32_t original[320*224],const uint16_t owner[320*224],
    const uint8_t protect[10240],const uint8_t *palette,const uint8_t *under,unsigned fw,unsigned fh,unsigned vx,unsigned vy,
    uint32_t *out,size_t out_pixels,unsigned stride,unsigned *changed){
    return r212_actor_overlay(trace,raster,rom,rom_len,cram,original,owner,protect,palette,under,fw,fh,vx,vy,out,out_pixels,stride,changed,1,2,0);
}

int zt_r270_actor_overlay_at(const ZTR206WallTrace *trace,const uint8_t raster[10240],
    const uint8_t *rom,size_t rom_len,const uint8_t cram[128],
    const uint32_t original[320*224],const uint16_t owner[320*224],
    const uint8_t protect[10240],const uint8_t *palette,const uint8_t *under,unsigned fw,unsigned fh,unsigned vx,unsigned vy,
    uint32_t *out,size_t out_pixels,unsigned stride,unsigned *changed){
    return r212_actor_overlay(trace,raster,rom,rom_len,cram,original,owner,protect,palette,under,fw,fh,vx,vy,out,out_pixels,stride,changed,1,3,0);
}

int zt_r301_actor_overlay_at(const ZTR206WallTrace *trace,const uint8_t raster[10240],
    const uint8_t *rom,size_t rom_len,const uint8_t cram[128],
    const uint32_t original[320*224],const uint16_t owner[320*224],
    const uint8_t protect[10240],const uint8_t *palette,const uint8_t *under,unsigned fw,unsigned fh,unsigned vx,unsigned vy,
    uint32_t *out,size_t out_pixels,unsigned stride,unsigned *changed,int destripe){
    return r212_actor_overlay(trace,raster,rom,rom_len,cram,original,owner,protect,palette,under,fw,fh,vx,vy,out,out_pixels,stride,changed,1,destripe?3:1,1);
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
