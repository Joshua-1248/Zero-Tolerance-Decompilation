/* R476 reference, renamed for differential testing. */
static uint32_t color(const uint8_t *cram,unsigned i){unsigned v=(unsigned)cram[2*i]*256u+cram[2*i+1];return 0xff000000u|(((v>>1)&7u)*255u/7u)<<16|(((v>>5)&7u)*255u/7u)<<8|(((v>>9)&7u)*255u/7u);}
static unsigned off(unsigned c,unsigned y){return 80u*(c&~3u)+(c&3u)+4u*y;}
static unsigned r476_smooth_background(const ZTR206WallTrace *t,const uint8_t *raster,const uint8_t *protect,const uint8_t *cram,const uint32_t *raw,const uint16_t *owner,const uint8_t *palette,unsigned fw,unsigned fh,unsigned vx,unsigned vy,uint32_t *out,size_t cap,unsigned stride,uint8_t *mask,int mode){
    unsigned x0,y0,w,h,n=0;
    if(!t||!raster||!protect||!cram||!raw||!owner||!palette||!out||zt_r208_window_rect(fw,fh,vx,vy,&x0,&y0,&w,&h)||!w||!h||stride<w||cap/stride<h)return 0;
    if(!t->gradient_valid)return 0;
    unsigned rgb[80][3]={{0}},coverage[80]={0};
    for(unsigned y=0;y<80;y++){
        unsigned count=0;
        for(unsigned b=0;b<2;b++)for(unsigned lane=0;lane<2;lane++){
            unsigned pair=t->gradient_tables[b*80u+y],ci=lane?pair&15u:pair>>4;
            if(!ci)continue;
            uint32_t px=color(cram,ci);
            rgb[y][0]+=(px>>16)&255u;rgb[y][1]+=(px>>8)&255u;rgb[y][2]+=px&255u;
            coverage[y]|=1u<<(2u*b+lane);count++;
        }
        if(count)for(unsigned k=0;k<3;k++)rgb[y][k]=(rgb[y][k]+count/2u)/count;
    }
    for(unsigned y=0;y<h;y++){
        unsigned ny=(unsigned)(((uint64_t)(y+y0)*224u)/fh)-vy;
        if(ny>=80u||!coverage[ny])continue;
        /* Row-center interpolation avoids vertical banding without crossing a
         * transparent-pattern transition or the floor/ceiling split. */
        double fy=((double)(y+y0)+.5)*224.0/fh-vy-.5;
        unsigned other=ny;double f=fy-ny;
        if(f<0&&ny>0&&ny%40u){other=ny-1u;f=-f;}
        else if(f>0&&ny<79u&&ny%40u!=39u)other=ny+1u;
        else f=0;
        if(coverage[other]!=coverage[ny]||f<0)f=0;
        if(f>1)f=1;
        uint32_t smooth=0;
        for(unsigned k=0;k<3;k++)smooth=(smooth<<8)|(unsigned)(rgb[ny][k]*(1-f)+rgb[other][k]*f+.5);
        for(unsigned x=0;x<w;x++){
            unsigned nx=(unsigned)(((uint64_t)(x+x0)*320u)/fw)-vx;
            if(nx>=256u)continue;
            unsigned o=off(nx/2u,ny),src=(vy+ny)*320u+vx+nx,pi=palette[src];
            unsigned bank=t->gradient_source[o];
            size_t dst=(size_t)y*stride+x;
            /* Before filling holes, nonzero pixels are projected foreground
             * except for explicitly tagged restored gradient lanes. */
            if(mode==2&&(out[dst]&0xff000000u)==ZT_R301_GRADIENT_TAG){
                if(bank&&bank<=2u&&!t->wall[o]&&coverage[ny]){
                    out[dst]=0xff000000u|smooth;if(mask)mask[(size_t)y*w+x]=1;n++;
                }else out[dst]|=0xff000000u;
                continue;
            }
            if(!bank||bank>2u||t->wall[o]||protect[o]||t->sample[o].id||(!mode&&t->transparent[o].id)||owner[src]!=o||pi>=16u||!pi||t->gradient_tables[(bank-1u)*80u+ny]!=raster[o])continue;
            unsigned ci=(nx&1u)?raster[o]&15u:raster[o]>>4;
            if(ci!=pi||color(cram,pi)!=raw[src])continue;
            if(mode==2?out[dst]!=0:(out[dst]&0xffffffu)!=(raw[src]&0xffffffu))continue;
            out[dst]=mode==2?0xff000000u|smooth:smooth;if(mask)mask[(size_t)y*w+x]=1;n++;
        }
    }
    return n;
}

