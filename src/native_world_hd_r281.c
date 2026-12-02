#include "native_world_hd_r281.h"
#include <png.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dirent.h>
#define LIMIT (512u*1024u*1024u)
static uint8_t *read_png(const char *path,unsigned *w,unsigned *h,size_t limit){
    png_image im={.version=PNG_IMAGE_VERSION};
    if(!png_image_begin_read_from_file(&im,path)){png_image_free(&im);return NULL;}
    if(!im.width||!im.height||im.width>limit/4u/im.height){png_image_free(&im);return NULL;}
    im.format=PNG_FORMAT_RGBA;
    uint8_t *buf=malloc(PNG_IMAGE_SIZE(im));
    if(!buf||!png_image_finish_read(&im,NULL,buf,0,NULL)){free(buf);png_image_free(&im);return NULL;}
    *w=im.width;*h=im.height;png_image_free(&im);return buf;
}
void zt_r281_free(ZTR281Pack *p){if(!p)return;for(unsigned i=0;i<p->count;i++)free(p->entries[i].pixels);p->count=0;}
static int cmp(const void *a,const void *b){unsigned x=((const ZTR281Art*)a)->id,y=((const ZTR281Art*)b)->id;return (x>y)-(x<y);}
int zt_r281_load(ZTR281Pack *p,const char *dir){
    if(!p||!dir)return -1;
    zt_r281_free(p);DIR *d=opendir(dir);if(!d)return -1;
    struct dirent *e;size_t used=0;
    while(p->count<ZT_R281_MAX_ART&&(e=readdir(d))){
        unsigned id;int end=0;char path[4096];
        if(strlen(e->d_name)!=17u||sscanf(e->d_name,"sprite_%6x.png%n",&id,&end)!=1||end!=17)continue;
        char canonical[32];snprintf(canonical,sizeof canonical,"sprite_%06x.png",id);if(strcmp(canonical,e->d_name))continue;
        int m=snprintf(path,sizeof path,"%s/reference/%s",dir,e->d_name);
        if(m<0||(size_t)m>=sizeof path)continue;
        unsigned rw,rh,w,h;uint8_t *ref=read_png(path,&rw,&rh,4096u);
        if(!ref||rw!=32u||rh!=32u){free(ref);continue;}
        m=snprintf(path,sizeof path,"%s/%s",dir,e->d_name);
        if(m<0||(size_t)m>=sizeof path){free(ref);continue;}
        uint8_t *art=read_png(path,&w,&h,LIMIT-used);
        if(!art){free(ref);continue;}
        int edited=0;
        for(unsigned y=0;y<h&&!edited;y++)for(unsigned x=0;x<w;x++){
            const uint8_t *a=art+4u*((size_t)y*w+x),*r=ref+4u*(((uint64_t)y*32u/h)*32u+(uint64_t)x*32u/w);
            if(r[3]&&a[3]&&memcmp(a,r,3)){edited=1;break;}
        }
        if(!edited){free(ref);free(art);continue;}
        ZTR281Art *slot=&p->entries[p->count++];slot->id=id;slot->w=w;slot->h=h;slot->pixels=art;memcpy(slot->ref,ref,4096u);free(ref);used+=(size_t)w*h*4u;
    }
    closedir(d);qsort(p->entries,p->count,sizeof p->entries[0],cmp);return 0;
}

static const ZTR281Art *lookup(const ZTR281Pack *p,unsigned id){
    unsigned lo=0,hi=p->count;while(lo<hi){unsigned mid=lo+(hi-lo)/2u;if(p->entries[mid].id<id)lo=mid+1u;else hi=mid;}
    return lo<p->count&&p->entries[lo].id==id?&p->entries[lo]:NULL;
}
static uint32_t color(const uint8_t *cram,unsigned i){unsigned v=(unsigned)cram[2*i]*256u+cram[2*i+1];return 0xff000000u|(((v>>1)&7u)*255u/7u)<<16|(((v>>5)&7u)*255u/7u)<<8|(((v>>9)&7u)*255u/7u);}
static unsigned off(unsigned c,unsigned y){return 80u*(c&~3u)+(c&3u)+4u*y;}
static int same(const ZTR206WallTrace *t,const uint8_t *r,const uint8_t *pr,const ZTR207ActorSample *s,unsigned o){const ZTR207ActorSample *n=&t->sample[o];return !(pr[o]&2u)&&n->id==s->id&&n->shade==s->shade&&n->source==s->source&&n->value==s->value&&n->value==r[o]&&!t->transparent[o].id;}
static unsigned blend(unsigned art,unsigned ref,unsigned original,unsigned alpha){int v=(int)art+(int)original-(int)ref;if(v<0)v=0;if(v>255)v=255;return ((unsigned)v*alpha+original*(255u-alpha)+127u)/255u;}
static const ZTR284Wall *lookup284(const ZTR284Walls *p,uint64_t id);
static unsigned draw_actor(const ZTR281Pack *p,const ZTR284Walls *cp,const ZTR206WallTrace *t,const uint8_t *raster,const uint8_t *protect,const uint8_t *rom,size_t rom_len,const uint8_t *cram,const uint32_t *raw,const uint16_t *owner,const uint8_t *palette,unsigned fw,unsigned fh,unsigned vx,unsigned vy,uint32_t *out,size_t cap,unsigned stride){
    unsigned x0,y0,w,h,n=0;
    if(((!p||!p->count)&&(!cp||!cp->count))||!t||!raster||!protect||!rom||!cram||!raw||!owner||!palette||!out||zt_r208_window_rect(fw,fh,vx,vy,&x0,&y0,&w,&h)||!w||!h||stride<w||cap/stride<h)return 0;
    const ZTR281Art *assets[ZT_R207_MAX_ACTORS]={0};
    const ZTR284Wall *composites[ZT_R207_MAX_ACTORS]={0};
    for(unsigned i=0;i<t->actor_count&&i<ZT_R207_MAX_ACTORS;i++){
        if(p)assets[i]=lookup(p,t->actors[i].art);
        if(cp&&t->composite[i].id){const ZTR284Wall *im=lookup284(cp,t->composite[i].id);
            if(im&&im->rw==32u*t->composite[i].w&&im->rh==32u*t->composite[i].h&&t->composite[i].x<t->composite[i].w&&t->composite[i].y<t->composite[i].h)composites[i]=im;
        }
    }
    /* Visit native cells, then their exact host-pixel intervals. No replacement
       may cross a native depth/VDP-ownership boundary or an uncertain later skip. */
    for(unsigned ny=0;ny<80u;ny++)for(unsigned nx=0;nx<256u;nx++){
        unsigned col=nx/2u,lane=nx&1u,o=off(col,ny);size_t src=(size_t)(vy+ny)*320u+vx+nx;
        const ZTR207ActorSample *s=&t->sample[o];
        if(!s->id||s->id>t->actor_count||s->id>ZT_R207_MAX_ACTORS||(!assets[s->id-1]&&!composites[s->id-1])||s->source>=512u||s->value!=raster[o]||(protect[o]&2u)||t->transparent[o].id||owner[src]!=o||palette[src]>=64u)continue;
        const ZTR207Actor *a=&t->actors[s->id-1];const ZTR281Art *im=assets[s->id-1];const ZTR284Wall *cm=composites[s->id-1];
        if(a->art>=rom_len||rom_len-a->art<512u||s->shade>=rom_len||rom_len-s->shade<256u)continue;
        unsigned ci=lane?s->value&15u:s->value>>4,pi=palette[src];
        unsigned packed=rom[a->art+s->source];
        if(!packed||rom[s->shade+packed]!=s->value||!ci||(pi&15u)!=ci||color(cram,pi)!=raw[src])continue;
        unsigned tx=2u*(s->source/32u)+(a->flip?1u-lane:lane),ty=s->source%32u;
        unsigned left=col,right=col+1u,top=ny,bottom=ny+1u;
        /* Only fully opaque pairs can redistribute the two texels across a
           repeated run. Otherwise leave the lane boundaries unchanged. */
        if((s->value>>4)&&(s->value&15u)&&(packed>>4)&&(packed&15u)){
            while(left&&same(t,raster,protect,s,off(left-1u,ny)))left--;
            while(right<128u&&same(t,raster,protect,s,off(right,ny)))right++;
        }
        while(top&&same(t,raster,protect,s,off(col,top-1u)))top--;
        while(bottom<80u&&same(t,raster,protect,s,off(col,bottom)))bottom++;
        unsigned hx0=(unsigned)(((uint64_t)(vx+nx)*fw+319u)/320u)-x0,hx1=(unsigned)(((uint64_t)(vx+nx+1u)*fw+319u)/320u)-x0;
        unsigned hy0=(unsigned)(((uint64_t)(vy+ny)*fh+223u)/224u)-y0,hy1=(unsigned)(((uint64_t)(vy+ny+1u)*fh+223u)/224u)-y0;
        if(hx1>w||hy1>h)continue;
        for(unsigned y=hy0;y<hy1;y++)for(unsigned x=hx0;x<hx1;x++){
            double px=((double)(x+x0)+.5)*320.0/fw-vx,py=((double)(y+y0)+.5)*224.0/fh-vy;
            double fx=px-nx,fy=(py-top)/(bottom-top);
            if(fx<0)fx=0;
            if(fx>=1)fx=.999999;
            if(fy<0)fy=0;
            if(fy>=1)fy=.999999;
            double u=tx+(a->flip?.999999-fx:fx),v=ty+fy;
            if(right-left>1u){double q=(px/2.0-left)/(right-left);if(q<0)q=0;if(q>=1)q=.999999;u=2u*(s->source/32u)+2.0*(a->flip?.999999-q:q);}
            if(u<0||u>=32||v<0||v>=32)continue;
            unsigned ix=(unsigned)u,iy=(unsigned)v;
            const uint8_t *ref,*art;
            if(cm){
                unsigned k=s->id-1,dx=32u*t->composite[k].x,dy=32u*t->composite[k].y;
                double cu=dx+(a->flip?31.999999-u:u),cv=dy+v;
                unsigned rx=dx+(a->flip?31u-ix:ix),ry=dy+iy;
                if(cu<0)cu=0;
                unsigned ax=(unsigned)(cu*cm->w/cm->rw),ay=(unsigned)(cv*cm->h/cm->rh);
                if(rx>=cm->rw||ry>=cm->rh||ax>=cm->w||ay>=cm->h)continue;
                ref=cm->ref+4u*((size_t)ry*cm->rw+rx);art=cm->pixels+4u*((size_t)ay*cm->w+ax);
            }else{
                unsigned ax=(unsigned)(u*im->w/32.0),ay=(unsigned)(v*im->h/32.0);
                if(ax>=im->w||ay>=im->h)continue;
                ref=im->ref+4u*(iy*32u+ix);art=im->pixels+4u*((size_t)ay*im->w+ax);
            }
            if(ref[3]!=255u)continue;
            if(!art[3])continue;
            /* Apply the actual original shade-table result as an RGB delta
               relative to the reference. This preserves native lighting as
               an approximation for newly authored colors. */
            unsigned sl=a->flip?1u-(ix&1u):ix&1u;
            unsigned sc=sl?s->value&15u:s->value>>4;
            if(!sc)continue;
            uint32_t orig=color(cram,(pi&48u)|sc);
            uint32_t rgb=(blend(art[0],ref[0],(orig>>16)&255u,art[3])<<16)|(blend(art[1],ref[1],(orig>>8)&255u,art[3])<<8)|blend(art[2],ref[2],orig&255u,art[3]);
            out[(size_t)y*stride+x]=rgb;n++;
        }
    }
    return n;
}

unsigned zt_r281_draw(const ZTR281Pack *p,const ZTR206WallTrace *t,const uint8_t *raster,const uint8_t *protect,const uint8_t *rom,size_t rom_len,const uint8_t *cram,const uint32_t *raw,const uint16_t *owner,const uint8_t *palette,unsigned fw,unsigned fh,unsigned vx,unsigned vy,uint32_t *out,size_t cap,unsigned stride){return draw_actor(p,NULL,t,raster,protect,rom,rom_len,cram,raw,owner,palette,fw,fh,vx,vy,out,cap,stride);}
unsigned zt_r284_composite_draw(const ZTR284Walls *p,const ZTR206WallTrace *t,const uint8_t *raster,const uint8_t *protect,const uint8_t *rom,size_t rom_len,const uint8_t *cram,const uint32_t *raw,const uint16_t *owner,const uint8_t *palette,unsigned fw,unsigned fh,unsigned vx,unsigned vy,uint32_t *out,size_t cap,unsigned stride){return draw_actor(NULL,p,t,raster,protect,rom,rom_len,cram,raw,owner,palette,fw,fh,vx,vy,out,cap,stride);}

/* R284: complete 128x64 wall faces, identified by all eight original
 * texture indices, in original column-major 4x2 arrangement. */
void zt_r284_wall_free(ZTR284Walls *p){if(!p)return;for(unsigned i=0;i<p->count;i++){free(p->entries[i].ref);free(p->entries[i].pixels);}p->count=0;}
static int wallcmp(const void *a,const void *b){uint64_t x=((const ZTR284Wall*)a)->id,y=((const ZTR284Wall*)b)->id;return (x>y)-(x<y);}
static int load284(ZTR284Walls *p,const char *dir,int composite){
    if(!p||!dir)return -1;
    zt_r284_wall_free(p);DIR *d=opendir(dir);if(!d)return -1;
    struct dirent *e;size_t used=0;
    while(p->count<ZT_R281_MAX_ART&&(e=readdir(d))){
        unsigned long long id;int end=0;char name[32],path[4096];
        if(composite==3){
            if(strlen(e->d_name)!=28u||sscanf(e->d_name,"scenery_%16llx.png%n",&id,&end)!=1||end!=28)continue;
            snprintf(name,sizeof name,"scenery_%016llx.png",id);
        }else if(composite==2){
            if(strlen(e->d_name)!=26u||sscanf(e->d_name,"plane_%16llx.png%n",&id,&end)!=1||end!=26)continue;
            snprintf(name,sizeof name,"plane_%016llx.png",id);
        }else if(composite){
            if(strlen(e->d_name)!=26u||sscanf(e->d_name,"composite_%12llx.png%n",&id,&end)!=1||end!=26)continue;
            snprintf(name,sizeof name,"composite_%012llx.png",id);
        }else{
            if(strlen(e->d_name)!=25u||sscanf(e->d_name,"wall_%16llx.png%n",&id,&end)!=1||end!=25)continue;
            snprintf(name,sizeof name,"wall_%016llx.png",id);
        }
        if(strcmp(name,e->d_name))continue;
        int m=snprintf(path,sizeof path,"%s/reference/%s",dir,name);if(m<0||(size_t)m>=sizeof path)continue;
        unsigned rw,rh,w,h;uint8_t *ref=read_png(path,&rw,&rh,composite==3?1024u*1024u*4u:128u*128u*4u);
        if(!ref||(composite==3?(rw<256||rw>1024||rh<128||rh>1024||(rw&(rw-1))||(rh&(rh-1))):composite==2?(rw!=256||rh!=40):composite?(!rw||!rh||rw>128||rh>128||rw%32||rh%32):(rw!=128||rh!=64))){free(ref);continue;}
        m=snprintf(path,sizeof path,"%s/%s",dir,name);if(m<0||(size_t)m>=sizeof path){free(ref);continue;}
        size_t refsize=(size_t)rw*rh*4u;
        if(used>LIMIT-refsize){free(ref);break;}
        uint8_t *art=read_png(path,&w,&h,LIMIT-used-refsize);if(!art){free(ref);continue;}
        int edited=0;
        for(unsigned y=0;y<h&&!edited;y++)for(unsigned x=0;x<w;x++){
            const uint8_t *a=art+4u*((size_t)y*w+x),*r=ref+4u*(((uint64_t)y*rh/h)*rw+(uint64_t)x*rw/w);
            if(composite==3?(a[3]!=r[3]||(a[3]&&memcmp(a,r,3))):(r[3]&&a[3]&&memcmp(a,r,3))){edited=1;break;}
        }
        if(!edited){free(ref);free(art);continue;}
        p->entries[p->count++]=(ZTR284Wall){(uint64_t)id,w,h,rw,rh,ref,art};used+=(size_t)w*h*4u+refsize;
    }
    closedir(d);qsort(p->entries,p->count,sizeof p->entries[0],wallcmp);return 0;
}
int zt_r284_wall_load(ZTR284Walls *p,const char *dir){return load284(p,dir,0);}
int zt_r284_composite_load(ZTR284Walls *p,const char *dir){return load284(p,dir,1);}
static const ZTR284Wall *lookup284(const ZTR284Walls *p,uint64_t id){
    unsigned lo=0,hi=p->count;while(lo<hi){unsigned mid=lo+(hi-lo)/2u;if(p->entries[mid].id<id)lo=mid+1u;else hi=mid;}
    return lo<p->count&&p->entries[lo].id==id?&p->entries[lo]:NULL;
}
static const ZTR284Wall *wall_lookup(const ZTR284Walls *p,const ZTR206WallColumn *c){
    uint64_t id=0;for(unsigned j=0;j<8;j++){if(c->tex[j]>=255)return NULL;id=(id<<8)|c->tex[j];}
    return lookup284(p,id);
}
unsigned zt_r284_wall_draw(const ZTR284Walls *p,const ZTR206WallTrace *t,const uint8_t *raster,const uint8_t *protect,const uint8_t *rom,size_t rom_len,const uint8_t *cram,const uint32_t *raw,const uint16_t *owner,const uint8_t *palette,unsigned fw,unsigned fh,unsigned vx,unsigned vy,uint32_t *out,size_t cap,unsigned stride){
    unsigned x0,y0,w,h,n=0;
    if(!p||!p->count||!t||!raster||!protect||!rom||rom_len<0x12ef26u+255u*512u||!cram||!raw||!owner||!palette||!out||zt_r208_window_rect(fw,fh,vx,vy,&x0,&y0,&w,&h)||!w||!h||stride<w||cap/stride<h)return 0;
    const ZTR284Wall *assets[128]={0};uint32_t colors[64];for(unsigned i=0;i<64;i++)colors[i]=color(cram,i);
    for(unsigned c=0;c<128;c++)if(t->column[c].valid)assets[c]=wall_lookup(p,&t->column[c]);
    for(unsigned x=0;x<w;x++){
        unsigned nx=(unsigned)((uint64_t)(x+x0)*320u/fw)-vx,col=nx/2u;
        if(col>=128||!assets[col])continue;
        const ZTR284Wall *im=assets[col];const ZTR206WallColumn *c=&t->column[col];
        double q=((double)(x+x0)+.5)*160.0/fw-(double)vx/2.0-col-.5,u,height,top;
        zt_r234_project_wall(t,col,q,&u,&height,&top);
        if(u<0||u>=128||height<1||height>32767)continue;
        unsigned tx=(unsigned)u,ax=(unsigned)(u*im->w/128.0);if(ax>=im->w)continue;
        for(unsigned y=0;y<h;y++){
            unsigned ny=(unsigned)((uint64_t)(y+y0)*224u/fh)-vy;if(ny>=80)continue;
            unsigned o=off(col,ny);size_t src=(size_t)(vy+ny)*320u+vx+nx;
            if(!t->wall[o]||protect[o]||t->sample[o].id||t->transparent[o].id||owner[src]!=o||palette[src]>=64)continue;
            unsigned old=(nx&1)?raster[o]&15u:raster[o]>>4,pi=palette[src];
            if(!old||(pi&15u)!=old||colors[pi]!=raw[src])continue;
            double v=zt_r237_wall_v(c,((double)(y+y0)+.5)*224.0/fh-vy,height,top);if(v<0||v>=64)continue;
            unsigned ty=(unsigned)v,ay=(unsigned)(v*im->h/64.0);if(ay>=im->h)continue;
            unsigned tex=c->tex[(tx/32u)*2u+ty/32u],packed=rom[0x12ef26u+tex*512u+(tx%32u/2u)*32u+ty%32u];
            unsigned source=(tx&1u)?packed&15u:packed>>4,shaded=c->shade[packed],ci=(tx&1u)?shaded&15u:shaded>>4;
            const uint8_t *ref=im->ref+4u*(ty*128u+tx),*art=im->pixels+4u*((size_t)ay*im->w+ax);
            if(!source||!ci||ref[3]!=255u||!art[3])continue;
            uint32_t orig=colors[(pi&48u)|ci];
            out[(size_t)y*stride+x]=(blend(art[0],ref[0],(orig>>16)&255u,art[3])<<16)|(blend(art[1],ref[1],(orig>>8)&255u,art[3])<<8)|blend(art[2],ref[2],orig&255u,art[3]);n++;
        }
    }
    return n;
}

/* R285: screen-space patterns, not inferred world-space floor geometry. */
int zt_r285_plane_key(const ZTR206WallTrace *t,uint64_t *id,const uint8_t **a,const uint8_t **b){
    *a=NULL;*b=NULL;
    for(unsigned i=0;i<128;i++){
        const ZTR206WallColumn *c=&t->column[i];
        if(c->background_flags!=3u)continue;
        const uint8_t **p=c->background_base==0x6226u?a:c->background_base==0x6276u?b:NULL;
        if(!p)continue;
        if(*p&&memcmp(*p,c->background,80))return -1;
        *p=c->background;
    }
    if(!*a||!*b)return -1;
    uint64_t hash=UINT64_C(14695981039346656037);
    for(unsigned i=0;i<160;i++){hash^=i<80?(*a)[i]:(*b)[i-80];hash*=UINT64_C(1099511628211);}
    *id=hash&UINT64_C(0x7ffffffffffffffe);return 0;
}
int zt_r285_plane_load(ZTR284Walls *p,const char *dir){return load284(p,dir,2);}
unsigned zt_r288_plane_draw(const ZTR284Walls *p,const ZTR206WallTrace *t,const uint8_t *raster,const uint8_t *protect,const uint8_t *cram,const uint32_t *raw,const uint16_t *owner,const uint8_t *palette,unsigned fw,unsigned fh,unsigned vx,unsigned vy,uint32_t *out,size_t cap,unsigned stride,uint8_t *mask){
    unsigned x0,y0,w,h,n=0;uint64_t id;const uint8_t *a,*b;
    if(!p||!p->count||!t||!raster||!protect||!cram||!raw||!owner||!palette||!out||zt_r208_window_rect(fw,fh,vx,vy,&x0,&y0,&w,&h)||!w||!h||stride<w||cap/stride<h||zt_r285_plane_key(t,&id,&a,&b))return 0;
    const ZTR284Wall *im[2]={lookup284(p,id),lookup284(p,id|1u)};
    /* Pair hashes differ but these floor tables and reference images match exactly. */
    if(!im[1]){
        if(id==UINT64_C(0x7431e9e28b44a984))im[1]=lookup284(p,UINT64_C(0x7e7d329b62db9005));
        else if(id==UINT64_C(0x7e7d329b62db9004))im[1]=lookup284(p,UINT64_C(0x7431e9e28b44a985));
    }
    if(!im[0]&&!im[1])return 0;
    for(unsigned ny=0;ny<80;ny++)for(unsigned nx=0;nx<256;nx++){
        const ZTR284Wall *s=im[ny/40];if(!s)continue;
        unsigned o=off(nx/2,ny),src=(vy+ny)*320u+vx+nx,pi=palette[src];
        const ZTR206WallColumn *c=&t->column[nx/2];
        if(c->background_flags!=3u||c->background_base!=((nx/2u)&1u?0x6226u:0x6276u)||t->wall[o]||protect[o]||t->sample[o].id||t->transparent[o].id||owner[src]!=o||pi>=16u||!(pi&15u)||c->background[ny]!=raster[o])continue;
        unsigned ci=(nx&1u)?raster[o]&15u:raster[o]>>4;
        if(ci!=(pi&15u)||color(cram,pi)!=raw[src])continue;
        const uint8_t *ref=s->ref+4u*((ny%40u)*256u+nx);if(ref[3]!=255u)continue;
        unsigned hx0=(unsigned)(((uint64_t)(vx+nx)*fw+319u)/320u)-x0,hx1=(unsigned)(((uint64_t)(vx+nx+1)*fw+319u)/320u)-x0;
        unsigned hy0=(unsigned)(((uint64_t)(vy+ny)*fh+223u)/224u)-y0,hy1=(unsigned)(((uint64_t)(vy+ny+1)*fh+223u)/224u)-y0;
        if(hx1>w||hy1>h)continue;
        for(unsigned y=hy0;y<hy1;y++)for(unsigned x=hx0;x<hx1;x++){
            size_t dst=(size_t)y*stride+x;
            if((out[dst]&0xffffffu)!=(raw[src]&0xffffffu))continue;
            double u=((double)(x+x0)+.5)*320.0/fw-vx,v=((double)(y+y0)+.5)*224.0/fh-vy-40u*(ny/40u);
            if(u<0)u=0;
            if(v<0)v=0;
            unsigned ax=(unsigned)(u*s->w/256.0),ay=(unsigned)(v*s->h/40.0);
            if(ax>=s->w)ax=s->w-1;
            if(ay>=s->h)ay=s->h-1;
            const uint8_t *art=s->pixels+4u*((size_t)ay*s->w+ax);if(!art[3])continue;
            /* Plane art is the final display color, not a shaded wall texel. */
            uint32_t orig=raw[src];unsigned alpha=art[3],inv=255u-alpha;
            out[dst]=(((art[0]*alpha+((orig>>16)&255u)*inv+127u)/255u)<<16)|(((art[1]*alpha+((orig>>8)&255u)*inv+127u)/255u)<<8)|((art[2]*alpha+(orig&255u)*inv+127u)/255u);
            if(mask)mask[(size_t)y*w+x]=1;
            n++;
        }
    }
    return n;
}

unsigned zt_r285_plane_draw(const ZTR284Walls *p,const ZTR206WallTrace *t,const uint8_t *raster,const uint8_t *protect,const uint8_t *cram,const uint32_t *raw,const uint16_t *owner,const uint8_t *palette,unsigned fw,unsigned fh,unsigned vx,unsigned vy,uint32_t *out,size_t cap,unsigned stride){return zt_r288_plane_draw(p,t,raster,protect,cram,raw,owner,palette,fw,fh,vx,vy,out,cap,stride,NULL);}

int zt_r286_scenery_load(ZTR284Walls *p,const char *dir){return load284(p,dir,3);}
static unsigned draw286(const ZTR284Walls *p,const ZTNativeMenuVDP *v,const uint8_t *rom,size_t len,uint64_t id,const uint32_t *raw,const uint32_t *base,const uint8_t *holes,unsigned fw,unsigned fh,unsigned vx,unsigned vy,uint32_t *out,size_t cap,unsigned stride){
    if(!p||!p->count||!id||!v||!raw||!base||!holes||!out)return 0;
    const ZTR284Wall *a=lookup284(p,id);unsigned mw,mh,x0,y0,w,h;
    if(rom){mw=1024;mh=128;if(zt_r286_panorama_id(v,rom,len)!=id)return 0;}else if(zt_r286_scenery_identity(v,&mw,&mh)!=id)return 0;
    if(!a||a->rw!=mw||a->rh!=mh||zt_r208_window_rect(fw,fh,vx,vy,&x0,&y0,&w,&h)||stride<w||!h||stride>cap/h)return 0;
    uint32_t *map=malloc(2u*320u*224u*sizeof *map);if(!map)return 0;
    uint32_t *rgb=map+320u*224u;
    if(rom?zt_r286_panorama_visible(v,rom,len,id,map,rgb,320,224):zt_r286_scenery_visible(v,map,rgb,320,224)){free(map);return 0;}
    unsigned changed=0;
    for(unsigned y=0;y<h;y++)for(unsigned x=0;x<w;x++){
        size_t i=(size_t)y*stride+x;if(!holes[i])continue;
        uint64_t xx=(uint64_t)(x+x0)*320u,yy=(uint64_t)(y+y0)*224u;
        unsigned nx=(unsigned)(xx/fw),ny=(unsigned)(yy/fh);if(nx>=320||ny>=224)continue;
        size_t si=(size_t)ny*320u+nx;uint32_t c=map[si];
        if(c==UINT32_MAX||raw[si]!=rgb[si]||(out[i]&0xffffffu)!=(base[si]&0xffffffu))continue;
        unsigned rx=c%mw,ry=c/mw;const uint8_t *r=a->ref+4u*c;
        uint32_t ref=(uint32_t)r[0]<<16|(uint32_t)r[1]<<8|r[2];
        if(r[3]&&ref!=(rgb[si]&0xffffffu))continue;
        unsigned ax=(unsigned)(((uint64_t)rx*fw+xx%fw)*a->w/((uint64_t)mw*fw));
        unsigned ay=(unsigned)(((uint64_t)ry*fh+yy%fh)*a->h/((uint64_t)mh*fh));
        const uint8_t *q=a->pixels+4u*((size_t)ay*a->w+ax);if(!q[3])continue;
        uint32_t old=out[i]&0xffffffu;unsigned al=q[3],iv=255u-al;
        unsigned rr=(q[0]*al+((old>>16)&255u)*iv+127u)/255u,gg=(q[1]*al+((old>>8)&255u)*iv+127u)/255u,bb=(q[2]*al+(old&255u)*iv+127u)/255u;
        uint32_t px=rr<<16|gg<<8|bb;if(px!=old){out[i]=px;changed++;}
    }
    free(map);return changed;
}

unsigned zt_r286_scenery_draw(const ZTR284Walls *p,const ZTNativeMenuVDP *v,uint64_t id,const uint32_t *raw,const uint32_t *base,const uint8_t *holes,unsigned fw,unsigned fh,unsigned vx,unsigned vy,uint32_t *out,size_t cap,unsigned stride){return draw286(p,v,NULL,0,id,raw,base,holes,fw,fh,vx,vy,out,cap,stride);}
unsigned zt_r286_panorama_draw(const ZTR284Walls *p,const ZTNativeMenuVDP *v,const uint8_t *rom,size_t len,uint64_t id,const uint32_t *raw,const uint32_t *base,const uint8_t *holes,unsigned fw,unsigned fh,unsigned vx,unsigned vy,uint32_t *out,size_t cap,unsigned stride){return draw286(p,v,rom,len,id,raw,base,holes,fw,fh,vx,vy,out,cap,stride);}

/* R287: one complete authored title strip, never a full-screen snapshot. */
int zt_r287_title_load(ZTR284Walls *p,const char *dir){
    if(!p||!dir)return -1;
    zt_r284_wall_free(p);char path[4096];unsigned rw,rh,w,h;
    int n=snprintf(path,sizeof path,"%s/reference/title_scroll.png",dir);
    if(n<0||(size_t)n>=sizeof path)return -1;
    uint8_t *ref=read_png(path,&rw,&rh,1024u*96u*4u);
    if(!ref||rw!=1024u||rh!=96u){free(ref);return -1;}
    n=snprintf(path,sizeof path,"%s/title_scroll.png",dir);
    if(n<0||(size_t)n>=sizeof path){free(ref);return -1;}
    uint8_t *art=read_png(path,&w,&h,LIMIT-1024u*96u*4u);
    if(!art){free(ref);return -1;}
    int edited=0;
    for(unsigned y=0;y<h&&!edited;y++)for(unsigned x=0;x<w;x++){
        const uint8_t *a=art+4u*((size_t)y*w+x),*r=ref+4u*(((uint64_t)y*rh/h)*rw+(uint64_t)x*rw/w);
        if(r[3]&&a[3]&&(a[3]!=r[3]||memcmp(a,r,3))){edited=1;break;}
    }
    if(!edited){free(ref);free(art);return 0;}
    p->entries[0]=(ZTR284Wall){0x119b8eu,w,h,rw,rh,ref,art};p->count=1;return 0;
}
size_t zt_r287_title_draw(const ZTR284Walls *p,const ZTNativeMenuVDP *v,const uint8_t *rom,size_t len,const uint32_t *frame,unsigned x0,unsigned y0,unsigned w,unsigned h,void (*put)(void*,unsigned,unsigned,uint32_t),void *ctx){
    if(!p||!p->count||!frame||!w||!h||!put||w>8192u||h>8192u)return 0;
    const ZTR284Wall *e=&p->entries[0];if(e->rw!=1024u||e->rh!=96u||!e->w||!e->h||!e->ref||!e->pixels)return 0;
    uint32_t *map=malloc(2u*320u*224u*sizeof *map);if(!map)return 0;
    uint32_t *rgb=map+320u*224u;
    if(zt_r287_title_visible(v,rom,len,map,rgb)){free(map);return 0;}
    size_t count=0;
    for(unsigned y=0;y<h;y++){
        uint64_t ny=(uint64_t)y*224u;unsigned iy=(unsigned)(ny/h);
        for(unsigned x=0;x<w;x++){
            uint64_t nx=(uint64_t)x*320u;unsigned i=iy*320u+(unsigned)(nx/w),c=map[i];
            if(c==UINT32_MAX||rgb[i]!=frame[i])continue;
            const uint8_t *r=e->ref+4u*c;uint32_t old=frame[i]&0xffffffu;
            if(!r[3]||old!=((uint32_t)r[0]<<16|(uint32_t)r[1]<<8|r[2]))continue;
            unsigned sx=(unsigned)(((uint64_t)(c%1024u)*w+nx%w)*e->w/((uint64_t)w*1024u));
            unsigned sy=(unsigned)(((uint64_t)(c/1024u)*h+ny%h)*e->h/((uint64_t)h*96u));
            const uint8_t *a=e->pixels+4u*((size_t)sy*e->w+sx);unsigned alpha=a[3];if(!alpha)continue;
            uint32_t result=0;for(unsigned k=0;k<3;k++)result=(result<<8)|((a[k]*alpha+r[k]*(255u-alpha)+127u)/255u);
            if(result==old)continue;
            put(ctx,x0+x,y0+y,result);count++;
        }
    }
    free(map);return count;
}

/* R290: interpolate the *current*, height-transformed native gradient.
 * No static PNG, source hash, or fixed standing-height assumption. Only
 * corroborated background pixels are changed, never transparent scenery. */
static unsigned smooth_background(const ZTR206WallTrace *t,const uint8_t *raster,const uint8_t *protect,const uint8_t *cram,const uint32_t *raw,const uint16_t *owner,const uint8_t *palette,unsigned fw,unsigned fh,unsigned vx,unsigned vy,uint32_t *out,size_t cap,unsigned stride,uint8_t *mask,int mode){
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
    /* R477: source eligibility depends on native coordinates, not host scaling. */
    unsigned sx[257];
    for(unsigned x=0;x<=256;x++)sx[x]=(unsigned)(((uint64_t)(vx+x)*fw+319u)/320u)-x0;
    uint8_t eligible[256],tag_ok[256];uint32_t source_rgb[256];
    unsigned prior_ny=80u;
    for(unsigned y=0;y<h;y++){
        unsigned ny=(unsigned)(((uint64_t)(y+y0)*224u)/fh)-vy;
        if(ny>=80u||!coverage[ny])continue;
        if(ny!=prior_ny){
            for(unsigned nx=0;nx<256;nx++){
                unsigned o=off(nx/2u,ny),src=(vy+ny)*320u+vx+nx,pi=palette[src];
                unsigned bank=t->gradient_source[o];
                source_rgb[nx]=raw[src];
                tag_ok[nx]=(uint8_t)(bank&&bank<=2u&&!t->wall[o]);
                unsigned ci=(nx&1u)?raster[o]&15u:raster[o]>>4;
                eligible[nx]=(uint8_t)(tag_ok[nx]&&!protect[o]&&!t->sample[o].id&&(mode||!t->transparent[o].id)&&owner[src]==o&&pi<16u&&pi&&t->gradient_tables[(bank-1u)*80u+ny]==raster[o]&&ci==pi&&color(cram,pi)==raw[src]);
            }
            prior_ny=ny;
        }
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
        uint32_t *row=out+(size_t)y*stride;
        uint8_t *mrow=mask?mask+(size_t)y*w:NULL;
        for(unsigned nx=0;nx<256;nx++){
            if(mode!=2&&!eligible[nx])continue;
            for(unsigned x=sx[nx];x<sx[nx+1];x++){
                if(mode==2&&(row[x]&0xff000000u)==ZT_R301_GRADIENT_TAG){
                    if(!tag_ok[nx]){row[x]|=0xff000000u;continue;}
                }else{
                    if(!eligible[nx])continue;
                    if(mode==2?row[x]!=0:(row[x]&0xffffffu)!=(source_rgb[nx]&0xffffffu))continue;
                }
                row[x]=mode==2?0xff000000u|smooth:smooth;
                if(mrow)mrow[x]=1;
                n++;
            }
        }
    }
    return n;
}

unsigned zt_r290_smooth_background(const ZTR206WallTrace *t,const uint8_t *raster,const uint8_t *protect,const uint8_t *cram,const uint32_t *raw,const uint16_t *owner,const uint8_t *palette,unsigned fw,unsigned fh,unsigned vx,unsigned vy,uint32_t *out,size_t cap,unsigned stride,uint8_t *mask){
    return smooth_background(t,raster,protect,cram,raw,owner,palette,fw,fh,vx,vy,out,cap,stride,mask,0);
}
unsigned zt_r301_smooth_background(const ZTR206WallTrace *t,const uint8_t *raster,const uint8_t *protect,const uint8_t *cram,const uint32_t *raw,const uint16_t *owner,const uint8_t *palette,unsigned fw,unsigned fh,unsigned vx,unsigned vy,uint32_t *out,size_t cap,unsigned stride,uint8_t *mask,int projected){
    return smooth_background(t,raster,protect,cram,raw,owner,palette,fw,fh,vx,vy,out,cap,stride,mask,projected?2:1);
}
/* The RGB fallback filter cannot establish actor identity. Retain source
 * aware actor sampling, but guard traced actors and nearby pixels. */
void zt_r301_actor_filter_guard(const ZTR206WallTrace *t,const uint8_t *protect,unsigned fw,unsigned fh,unsigned vx,unsigned vy,uint8_t *mask){
    unsigned x0,y0,w,h;
    if(!t||!protect||!mask||zt_r208_window_rect(fw,fh,vx,vy,&x0,&y0,&w,&h))return;
    uint8_t guard[80][128]={{0}};
    for(unsigned y=0;y<80;y++)for(unsigned c=0;c<128;c++){
        unsigned o=off(c,y);
        if(!protect[o]&&!t->sample[o].id&&!t->transparent[o].id&&!t->transparent_prior[o].id)continue;
        for(unsigned j=y?y-1:0;j<=y+1&&j<80;j++)for(unsigned i=c>2?c-2:0;i<=c+2&&i<128;i++)guard[j][i]=1;
    }
    /* R478: expand protected native runs to exact half-open host spans.
     * Never overwrite unprotected mask bytes (they may contain gradient tags). */
    unsigned xe[129],ye[81];
    for(unsigned c=0;c<=128u;c++)xe[c]=(unsigned)(((uint64_t)(vx+2u*c)*fw+319u)/320u)-x0;
    for(unsigned y=0;y<=80u;y++)ye[y]=(unsigned)(((uint64_t)(vy+y)*fh+223u)/224u)-y0;
    for(unsigned ny=0;ny<80u;ny++){
        if(ye[ny]==ye[ny+1u])continue;
        unsigned c=0;
        while(c<128u){
            while(c<128u&&!guard[ny][c])c++;
            unsigned first=c;
            while(c<128u&&guard[ny][c])c++;
            if(first<c&&xe[first]<xe[c])for(unsigned y=ye[ny];y<ye[ny+1u];y++)
                memset(mask+(size_t)y*w+xe[first],1,xe[c]-xe[first]);
        }
    }
}

static const char *const r295_names[5]={"soldier_lighting","soldier","menu_cursor","menu_start","menu_options"};
static const unsigned r295_w[5]={56,56,16,40,56},r295_h[5]={104,104,8,16,16};
int zt_r295_title_load(ZTR284Walls *p,const char *dir){
    int status=zt_r287_title_load(p,dir);if(!p||!dir)return -1;
    size_t used=0;for(unsigned i=0;i<p->count;i++)used+=4u*((size_t)p->entries[i].w*p->entries[i].h+(size_t)p->entries[i].rw*p->entries[i].rh);
    for(unsigned i=0;i<5;i++){
        char path[4096];unsigned rw,rh,w,h;size_t refsize=4u*r295_w[i]*r295_h[i];
        if(used>LIMIT-refsize)break;
        int n=snprintf(path,sizeof path,"%s/reference/%s.png",dir,r295_names[i]);if(n<0||(size_t)n>=sizeof path)continue;
        uint8_t *ref=read_png(path,&rw,&rh,refsize);if(!ref||rw!=r295_w[i]||rh!=r295_h[i]){free(ref);continue;}
        n=snprintf(path,sizeof path,"%s/%s.png",dir,r295_names[i]);if(n<0||(size_t)n>=sizeof path){free(ref);continue;}
        uint8_t *art=read_png(path,&w,&h,LIMIT-used-refsize);if(!art){free(ref);continue;}
        int edited=0;for(unsigned y=0;y<h&&!edited;y++)for(unsigned x=0;x<w;x++){
            const uint8_t *a=art+4u*((size_t)y*w+x),*r=ref+4u*(((uint64_t)y*rh/h)*rw+(uint64_t)x*rw/w);
            if(r[3]&&a[3]&&(a[3]!=r[3]||memcmp(a,r,3))){edited=1;break;}
        }
        if(!edited){free(ref);free(art);continue;}
        p->entries[p->count++]=(ZTR284Wall){i+1u,w,h,rw,rh,ref,art};used+=refsize+(size_t)w*h*4u;status=0;
    }
    return status;
}
size_t zt_r295_title_draw(const ZTR284Walls *p,const ZTNativeMenuVDP *v,const uint8_t *rom,size_t len,const uint32_t *frame,unsigned x0,unsigned y0,unsigned w,unsigned h,void (*put)(void*,unsigned,unsigned,uint32_t),void *ctx){
    if(!p||!p->count||!frame||!w||!h||!put||w>8192u||h>8192u)return 0;
    size_t count=p->entries[0].id==0x119b8eu?zt_r287_title_draw(p,v,rom,len,frame,x0,y0,w,h,put,ctx):0;
    const ZTR284Wall *assets[6]={0};unsigned active=0;
    for(unsigned i=0;i<p->count;i++){const ZTR284Wall *e=&p->entries[i];if(e->id>=1&&e->id<=5&&e->rw==r295_w[e->id-1]&&e->rh==r295_h[e->id-1]&&e->ref&&e->pixels&&e->w&&e->h){assets[e->id]=e;active++;}}
    if(!active)return count;
    uint32_t *map=malloc(2u*320u*224u*sizeof *map);if(!map)return count;uint32_t *rgb=map+320u*224u;
    if(zt_r295_title_objects(v,rom,len,map,rgb)){free(map);return count;}
    for(unsigned y=0;y<h;y++)for(unsigned x=0;x<w;x++){
        uint64_t ny=(uint64_t)y*224u,nx=(uint64_t)x*320u;unsigned i=(unsigned)(ny/h)*320u+(unsigned)(nx/w),c=map[i],id=c>>16;
        if(id<1u||id>5u||!assets[id]||rgb[i]!=frame[i])continue;
        const ZTR284Wall *e=assets[id];c&=65535u;if(c>=e->rw*e->rh)continue;
        const uint8_t *r=e->ref+4u*c;unsigned old=frame[i]&0xffffffu;if(!r[3])continue;
        if(id!=1u&&old!=((uint32_t)r[0]<<16|(uint32_t)r[1]<<8|r[2]))continue;
        unsigned sx=(unsigned)(((uint64_t)(c%e->rw)*w+nx%w)*e->w/((uint64_t)w*e->rw));
        unsigned sy=(unsigned)(((uint64_t)(c/e->rw)*h+ny%h)*e->h/((uint64_t)h*e->rh));
        const uint8_t *a=e->pixels+4u*((size_t)sy*e->w+sx);if(!a[3])continue;
        unsigned result=0;
        /* Animated lighting: preserve the original palette's changing RGB
         * contribution by applying a bounded per-channel reference delta. */
        for(unsigned k=0;k<3;k++){unsigned orig=(old>>(16u-8u*k))&255u;result=(result<<8)|blend(a[k],r[k],orig,a[3]);}
        if(result!=old){put(ctx,x0+x,y0+y,result);count++;}
    }
    free(map);return count;
}

/* R296: whole logo objects, plus the source-identified menu font atlas. */
static const char *const r296_names[6]={"sega_logo","copyright","accolade_logo","technopop_logo","menu_font","options_cursor"};
static const unsigned r296_w[6]={128,246,197,170,120,16},r296_h[6]={44,168,29,164,80,8};
static const unsigned r296_x[4]={96,38,64,70},r296_y[4]={90,30,78,23};
static const uint64_t r296_ids[4][3]={
 {UINT64_C(0xfddb7de36db4f7ff),0,0},
 {UINT64_C(0x50223eb85bea9cc5),0,0},
 {UINT64_C(0xb53a8892844896f3),UINT64_C(0x5aaaf80e8e7b3335),UINT64_C(0x9705c5824a3f6b78)},
 {UINT64_C(0x3b4fb3af147a6891),0,0}
};
int zt_r296_title_load(ZTR284Walls *p,const char *dir){
    int status=zt_r295_title_load(p,dir);if(!p||!dir)return -1;
    size_t used=0;for(unsigned i=0;i<p->count;i++)used+=4u*((size_t)p->entries[i].w*p->entries[i].h+(size_t)p->entries[i].rw*p->entries[i].rh);
    for(unsigned i=0;i<6;i++){
        char path[4096];unsigned rw,rh,w,h;size_t refsize=4u*r296_w[i]*r296_h[i];
        if(used>LIMIT-refsize)break;
        int n=snprintf(path,sizeof path,"%s/reference/%s.png",dir,r296_names[i]);if(n<0||(size_t)n>=sizeof path)continue;
        uint8_t *ref=read_png(path,&rw,&rh,refsize);if(!ref||rw!=r296_w[i]||rh!=r296_h[i]){free(ref);continue;}
        n=snprintf(path,sizeof path,"%s/%s.png",dir,r296_names[i]);if(n<0||(size_t)n>=sizeof path){free(ref);continue;}
        uint8_t *art=read_png(path,&w,&h,LIMIT-used-refsize);if(!art){free(ref);continue;}
        int edited=0;for(unsigned y=0;y<h&&!edited;y++)for(unsigned x=0;x<w;x++){
            const uint8_t *a=art+4u*((size_t)y*w+x),*r=ref+4u*(((uint64_t)y*rh/h)*rw+(uint64_t)x*rw/w);
            if(r[3]&&a[3]&&(a[3]!=r[3]||memcmp(a,r,3))){edited=1;break;}
        }
        if(!edited){free(ref);free(art);continue;}
        p->entries[p->count++]=(ZTR284Wall){i+6u,w,h,rw,rh,ref,art};used+=refsize+(size_t)w*h*4u;status=0;
    }
    return status;
}
static size_t r296_draw_base(const ZTR284Walls *p,const ZTNativeMenuVDP *v,const uint8_t *rom,size_t len,int stage,const uint32_t *frame,unsigned x0,unsigned y0,unsigned w,unsigned h,void (*put)(void*,unsigned,unsigned,uint32_t),void *ctx){
    if(!p||!p->count||!v||!frame||!w||!h||!put||w>8192u||h>8192u)return 0;
    if(stage==5)return zt_r295_title_draw(p,v,rom,len,frame,x0,y0,w,h,put,ctx);
    if(stage<0||stage>4)return 0;
    unsigned k=stage?(unsigned)stage-1u:4u;
    const ZTR284Wall *e=NULL;
    for(unsigned i=0;i<p->count;i++)if(p->entries[i].id==k+6u){e=&p->entries[i];break;}
    if(!e||e->rw!=r296_w[k]||e->rh!=r296_h[k]||!e->ref||!e->pixels||!e->w||!e->h)return 0;
    uint32_t *map=NULL,*rgb=NULL;
    if(stage){
        uint64_t id=zt_r296_intro_identity(v);if(!id||(id!=r296_ids[k][0]&&id!=r296_ids[k][1]&&id!=r296_ids[k][2]))return 0;
        /* Reject a partial, altered or blank logo as a whole. No replacement
         * during the earlier animated geometry or disappearance phase. */
        unsigned bg=frame[0]&0xffffffu;
        for(unsigned y=0;y<224u;y++)for(unsigned x=0;x<320u;x++){
            unsigned ix=x-r296_x[k],iy=y-r296_y[k];int opaque=ix<e->rw&&iy<e->rh&&e->ref[4u*(iy*e->rw+ix)+3];
            if((int)((frame[y*320u+x]&0xffffffu)!=bg)!=!!opaque)return 0;
        }
    }else{
        map=malloc(2u*320u*224u*sizeof *map);if(!map)return 0;rgb=map+320u*224u;
        if(zt_r296_menu_font_map(v,rom,len,map,rgb)){free(map);return 0;}
    }
    size_t count=0;
    for(unsigned y=0;y<h;y++)for(unsigned x=0;x<w;x++){
        uint64_t ny=(uint64_t)y*224u,nx=(uint64_t)x*320u;unsigned ix=(unsigned)(nx/w),iy=(unsigned)(ny/h),i=iy*320u+ix,c;
        if(stage){ix-=r296_x[k];iy-=r296_y[k];if(ix>=e->rw||iy>=e->rh)continue;c=iy*e->rw+ix;}
        else{c=map[i];if(c==UINT32_MAX||rgb[i]!=frame[i])continue;}
        if(c>=e->rw*e->rh)continue;
        const uint8_t *r=e->ref+4u*c;unsigned old=frame[i]&0xffffffu;if(!r[3])continue;
        if(!stage&&old!=((uint32_t)r[0]<<16|(uint32_t)r[1]<<8|r[2]))continue;
        unsigned sx=(unsigned)(((uint64_t)(c%e->rw)*w+nx%w)*e->w/((uint64_t)w*e->rw)),sy=(unsigned)(((uint64_t)(c/e->rw)*h+ny%h)*e->h/((uint64_t)h*e->rh));
        const uint8_t *a=e->pixels+4u*((size_t)sy*e->w+sx);if(!a[3])continue;
        unsigned result=0;
        /* Retain palette-driven brightness/fades. RGB delta approximates
         * the original color animation; exact replacement at reference colors. */
        unsigned origmax=0,refmax=0;
        for(unsigned t=0;t<3;t++){unsigned orig=(old>>(16u-8u*t))&255u;if(orig>origmax)origmax=orig;if(r[t]>refmax)refmax=r[t];}
        for(unsigned t=0;t<3;t++){
            unsigned orig=(old>>(16u-8u*t))&255u;int z;
            if(stage&&refmax&&origmax<refmax)z=(int)((a[t]*origmax+refmax/2u)/refmax);
            else z=(int)a[t]+(int)orig-r[t];
            if(z<0)z=0;
            if(z>255)z=255;
            result=(result<<8)|(((unsigned)z*a[3]+orig*(255u-a[3])+127u)/255u);
        }
        if(result!=old){put(ctx,x0+x,y0+y,result);count++;}
    }
    free(map);return count;
}
size_t zt_r296_title_draw(const ZTR284Walls *p,const ZTNativeMenuVDP *v,const uint8_t *rom,size_t len,int stage,const uint32_t *frame,unsigned x0,unsigned y0,unsigned w,unsigned h,void (*put)(void*,unsigned,unsigned,uint32_t),void *ctx){
    size_t count=r296_draw_base(p,v,rom,len,stage,frame,x0,y0,w,h,put,ctx);
    if(stage||!p||!p->count||!v||!frame||!w||!h||!put||w>8192u||h>8192u)return count;
    const ZTR284Wall *e=NULL;for(unsigned i=0;i<p->count;i++)if(p->entries[i].id==11u){e=&p->entries[i];break;}
    if(!e||e->rw!=16u||e->rh!=8u||!e->ref||!e->pixels||!e->w||!e->h)return count;
    uint32_t *map=malloc(2u*320u*224u*sizeof *map);if(!map)return count;uint32_t *rgb=map+320u*224u;
    if(zt_r296_options_cursor_map(v,rom,len,map,rgb)){free(map);return count;}
    for(unsigned y=0;y<h;y++)for(unsigned x=0;x<w;x++){
        uint64_t ny=(uint64_t)y*224u,nx=(uint64_t)x*320u;unsigned i=(unsigned)(ny/h)*320u+(unsigned)(nx/w),c=map[i];if(c>=128u||rgb[i]!=frame[i])continue;
        const uint8_t *r=e->ref+4u*c;unsigned old=frame[i]&0xffffffu;if(!r[3]||old!=((uint32_t)r[0]<<16|(uint32_t)r[1]<<8|r[2]))continue;
        unsigned sx=(unsigned)(((uint64_t)(c%16u)*w+nx%w)*e->w/((uint64_t)w*16u)),sy=(unsigned)(((uint64_t)(c/16u)*h+ny%h)*e->h/((uint64_t)h*8u));
        const uint8_t *a=e->pixels+4u*((size_t)sy*e->w+sx);if(!a[3])continue;
        unsigned result=0;for(unsigned k=0;k<3;k++)result=(result<<8)|((a[k]*a[3]+r[k]*(255u-a[3])+127u)/255u);
        if(result!=old){put(ctx,x0+x,y0+y,result);count++;}
    }
    free(map);return count;
}
