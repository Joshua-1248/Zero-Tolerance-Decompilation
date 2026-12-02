static void ref_actor(const ZTR206WallTrace *t,const uint8_t *protect,unsigned fw,unsigned fh,unsigned vx,unsigned vy,uint8_t *mask){
    unsigned x0,y0,w,h;
    if(!t||!protect||!mask||zt_r208_window_rect(fw,fh,vx,vy,&x0,&y0,&w,&h))return;
    uint8_t guard[80][128]={{0}};
    for(unsigned y=0;y<80;y++)for(unsigned c=0;c<128;c++){
        unsigned o=(80u*(c&~3u)+(c&3u)+4u*y);
        if(!protect[o]&&!t->sample[o].id&&!t->transparent[o].id&&!t->transparent_prior[o].id)continue;
        for(unsigned j=y?y-1:0;j<=y+1&&j<80;j++)for(unsigned i=c>2?c-2:0;i<=c+2&&i<128;i++)guard[j][i]=1;
    }
    for(unsigned y=0;y<h;y++){
        unsigned ny=(unsigned)((uint64_t)(y+y0)*224u/fh)-vy;if(ny>=80)continue;
        for(unsigned x=0;x<w;x++){
            unsigned nx=(unsigned)((uint64_t)(x+x0)*320u/fw)-vx;
            if(nx<256&&guard[ny][nx/2u])mask[(size_t)y*w+x]=1;
        }
    }
}
static inline void ref_vdp(const uint16_t *owner,unsigned fw,unsigned fh,unsigned vx,unsigned vy,uint8_t *mask){
    if(!owner||!mask||!fw||!fh||fw>8192u||fh>8192u||vx>64u||vy>144u)return;
    unsigned x0=(vx*fw+319u)/320u,x1=((vx+256u)*fw+319u)/320u;
    unsigned y0=(vy*fh+223u)/224u,y1=((vy+80u)*fh+223u)/224u;
    unsigned sx[8192];
    for(unsigned x=x0;x<x1;x++)sx[x-x0]=x*320u/fw;
    for(unsigned y=y0;y<y1;y++){
        const uint16_t *row=owner+(size_t)(y*224u/fh)*320u;
        uint8_t *dst=mask+(size_t)(y-y0)*(x1-x0);
        for(unsigned x=0;x<x1-x0;x++)if(row[sx[x]]==UINT16_MAX)dst[x]=1;
    }
}
