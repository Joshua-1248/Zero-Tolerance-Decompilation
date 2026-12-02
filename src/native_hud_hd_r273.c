#include "native_hud_hd_r273.h"
#include <png.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>

static int path(char *out,size_t n,const char *dir,const char *file){
    int r=snprintf(out,n,"%s/%s",dir,file);return r<0||(size_t)r>=n?-1:0;
}
static uint8_t *read_png(const char *file,unsigned *w,unsigned *h,int ref){
    png_image im={0};im.version=PNG_IMAGE_VERSION;
    if(!png_image_begin_read_from_file(&im,file)){png_image_free(&im);return NULL;}
    if(!im.width||im.width%ZT_HUD_W||im.height%ZT_HUD_H||im.width/ZT_HUD_W!=im.height/ZT_HUD_H||
       (ref?im.width!=ZT_HUD_W:im.width<2u*ZT_HUD_W||im.width>8u*ZT_HUD_W)){
        png_image_free(&im);return NULL;
    }
    im.format=PNG_FORMAT_RGBA;
    uint8_t *p=malloc(PNG_IMAGE_SIZE(im));
    if(!p||!png_image_finish_read(&im,NULL,p,0,NULL)){free(p);png_image_free(&im);return NULL;}
    *w=im.width;*h=im.height;png_image_free(&im);return p;
}
static int write_png(const char *file,const uint8_t *p,unsigned w,unsigned h){
    png_image im={0};im.version=PNG_IMAGE_VERSION;im.width=w;im.height=h;im.format=PNG_FORMAT_RGBA;
    int ok=png_image_write_to_file(&im,file,0,p,0,NULL);png_image_free(&im);return ok?0:-1;
}
void zt_r273_hud_free(ZTR273Hud *hud){if(hud){free(hud->reference);free(hud->art);memset(hud,0,sizeof *hud);}}
int zt_r273_hud_load(ZTR273Hud *hud,const char *dir){
    char file[4096];unsigned w,h;ZTR273Hud next={0};
    if(!hud||!dir)return -1;
    if(path(file,sizeof file,dir,"reference.png")||!(next.reference=read_png(file,&w,&h,1)))goto fail;
    if(path(file,sizeof file,dir,"replacement.png")||!(next.art=read_png(file,&w,&h,0)))goto fail;
    next.scale=w/ZT_HUD_W;
    for(unsigned by=0;by<28;by++)for(unsigned bx=0;bx<40;bx++){
        int valid=1,changed=0;
        for(unsigned y=by*8;y<by*8+8;y++)for(unsigned x=bx*8;x<bx*8+8;x++)
            if(next.reference[4u*(y*ZT_HUD_W+x)+3u]!=255u)valid=0;
        if(valid)for(unsigned y=by*8*next.scale;y<(by+1)*8*next.scale&&!changed;y++)
            for(unsigned x=bx*8*next.scale;x<(bx+1)*8*next.scale;x++){
                const uint8_t *a=next.art+4u*((size_t)y*w+x);
                const uint8_t *r=next.reference+4u*((y/next.scale)*ZT_HUD_W+x/next.scale);
                if(a[3]&&memcmp(a,r,3)){changed=1;break;}
            }
        /* Unedited nearest-neighbor templates and transparent areas are free. */
        next.eligible[by*40+bx]=(uint8_t)(valid&&changed);
    }
    zt_r273_hud_free(hud);*hud=next;return 0;
fail:zt_r273_hud_free(&next);zt_r273_hud_free(hud);return -1;
}
static int world(unsigned x,unsigned y,unsigned vx,unsigned vy){return x<vx+256u&&x+8u>vx&&y<vy+80u&&y+8u>vy;}
int zt_r273_hud_capture(const char *dir,const uint32_t *frame,unsigned vx,unsigned vy){
    char ref[4096],art[4096];const unsigned s=4,w=ZT_HUD_W*s,h=ZT_HUD_H*s;
    if(!dir||!frame||vx>64u||vy>144u||path(ref,sizeof ref,dir,"reference.png")||path(art,sizeof art,dir,"replacement.png"))return -1;
    uint8_t *r=malloc(ZT_HUD_W*ZT_HUD_H*4u),*a=malloc((size_t)w*h*4u);
    if(!r||!a){free(r);free(a);return -1;}
    for(unsigned y=0;y<ZT_HUD_H;y++)for(unsigned x=0;x<ZT_HUD_W;x++){
        uint32_t p=frame[y*ZT_HUD_W+x];uint8_t *q=r+4u*(y*ZT_HUD_W+x);
        q[0]=(uint8_t)(p>>16);q[1]=(uint8_t)(p>>8);q[2]=(uint8_t)p;
        q[3]=world(x&~7u,y&~7u,vx,vy)?0u:255u;
        if(!q[3])q[0]=q[1]=q[2]=0;
    }
    for(unsigned y=0;y<h;y++)for(unsigned x=0;x<w;x++)memcpy(a+4u*((size_t)y*w+x),r+4u*((y/s)*ZT_HUD_W+x/s),4);
    int ok=-1;
    if(!mkdir(dir,0755)){
        if(!write_png(ref,r,ZT_HUD_W,ZT_HUD_H)&&!write_png(art,a,w,h))ok=0;
        else {unlink(ref);unlink(art);rmdir(dir);}
    }
    free(r);free(a);return ok;
}
static unsigned ceil_at(unsigned p,unsigned w,unsigned n){return (unsigned)(((uint64_t)p*w+n-1u)/n);}
size_t zt_r273_hud_draw(const ZTR273Hud *hud,const uint32_t *frame,unsigned vx,unsigned vy,
    unsigned x0,unsigned y0,unsigned w,unsigned h,ZTR273HudPixel put,void *ctx){
    if(!hud||!hud->reference||!hud->art||!hud->scale||!frame||!put||vx>64u||vy>144u||!w||!h||w>8192u||h>8192u||x0>8192u-w||y0>8192u-h)return 0;
    size_t count=0;unsigned aw=ZT_HUD_W*hud->scale,ah=ZT_HUD_H*hud->scale;
    for(unsigned by=0;by<28;by++)for(unsigned bx=0;bx<40;bx++){
        unsigned x=bx*8,y=by*8;
        if(!hud->eligible[by*40+bx]||world(x,y,vx,vy))continue;
        int match=1;
        for(unsigned j=y;j<y+8&&match;j++)for(unsigned i=x;i<x+8;i++){
            const uint8_t *p=hud->reference+4u*(j*ZT_HUD_W+i);
            uint32_t native=(uint32_t)p[0]<<16|(uint32_t)p[1]<<8|p[2];
            if((frame[j*ZT_HUD_W+i]&0xffffffu)!=native){match=0;break;}
        }
        if(!match)continue;
        unsigned ex=ceil_at(x+8,w,ZT_HUD_W),ey=ceil_at(y+8,h,ZT_HUD_H);
        for(unsigned j=ceil_at(y,h,ZT_HUD_H);j<ey;j++){
            unsigned sy=(unsigned)((uint64_t)j*ah/h),ny=(unsigned)((uint64_t)j*ZT_HUD_H/h);
            for(unsigned i=ceil_at(x,w,ZT_HUD_W);i<ex;i++){
                unsigned sx=(unsigned)((uint64_t)i*aw/w);const uint8_t *p=hud->art+4u*((size_t)sy*aw+sx);
                unsigned a=p[3];if(!a)continue;
                uint32_t rgb=(uint32_t)p[0]<<16|(uint32_t)p[1]<<8|p[2];
                if(a<255u){uint32_t bg=frame[ny*ZT_HUD_W+(unsigned)((uint64_t)i*ZT_HUD_W/w)],c=0;
                    for(unsigned k=0;k<24;k+=8)c|=((((rgb>>k)&255u)*a+((bg>>k)&255u)*(255u-a)+127u)/255u)<<k;
                    rgb=c;
                }
                put(ctx,x0+i,y0+j,rgb);count++;
            }
        }
    }
    return count;
}
