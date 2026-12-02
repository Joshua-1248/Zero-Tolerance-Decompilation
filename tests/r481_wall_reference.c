/* Exact R480 wall loop, retained as independent serial oracle. */
#include "../src/native_window3d_r176.c"
int r481_reference_wall(const ZTR206WallTrace *trace,const uint8_t raster[10240],
    const uint8_t *rom,size_t rom_len,const uint8_t cram[128],
    const uint32_t original[320*224],const uint16_t owner[320*224],
    const uint8_t protect[10240],const uint8_t *palette,const uint8_t *under,unsigned fw,unsigned fh,unsigned vx,unsigned vy,uint32_t *out,
    size_t out_pixels,unsigned stride,ZTR176WindowStats *stats,int destripe){
    unsigned x0,y0,w,h;ZTR176WindowStats st={0};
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
    for(unsigned x=0;x<w;x++){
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
            unsigned ty=(unsigned)vv,tex=c->tex[(tx/32u)*2u+ty/32u];
            if(tex>=255u){st.protected_pixels++;continue;}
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
    if(stats)*stats=st;
    return 0;
}

