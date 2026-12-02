#include "native_hud_hd_r274.h"
#include <png.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>
/* Nonoverlapping native screen rectangles. Atomic regions represent live
 * state: do not combine cells from unrelated inventory/portrait variants. */
#define SLOT(n,x) {"slot" #n "_label",x,0,48,16,1},{"slot" #n "_icon",x,16,48,14,1},{"slot" #n "_value",x,30,48,10,1}
const ZTR274HudRegion zt_r274_regions[ZT_R274_COMPONENTS]={
    {"frame_top_left",0,0,32,40,0}, SLOT(1,32), SLOT(2,80),
    {"frame_top_gap1",128,0,8,40,0}, SLOT(3,136),
    {"frame_top_gap2",184,0,8,40,0}, SLOT(4,192), SLOT(5,240),
    {"frame_top_right",288,0,32,40,0},
    {"frame_left_upper",0,40,32,24,0},{"status_left",0,64,32,24,1},{"frame_left_lower",0,88,32,32,0},
    {"frame_right_upper",288,40,32,24,0},{"status_right",288,64,32,24,1},{"frame_right_lower",288,88,32,32,0},
    {"frame_world_bottom",0,120,320,8,0},
    {"radio_receiver",0,128,100,32,0},{"radio_display",0,160,100,32,0},{"radio_controls",0,192,100,32,0},
    {"automap_border_top",100,128,92,8,0},{"automap_border_left",100,136,4,80,0},{"automap_cells",104,136,80,80,0},{"automap_border_right",184,136,8,80,0},{"automap_border_bottom",100,216,92,8,0},
    {"id_card_top",192,128,128,4,0},{"id_card_left_edge",192,132,4,64,0},{"character_portrait",196,132,48,64,1},{"id_card_logo",244,132,76,12,0},{"id_card_details",244,144,76,52,1},{"id_card_signature",192,196,128,28,1}
};
#undef SLOT
static int join(char *p,size_t n,const char *dir,const char *name){int k=snprintf(p,n,"%s/%s",dir,name);return k<0||(size_t)k>=n?-1:0;}
static int variant_dir(char *p,size_t n,const char *dir,const ZTR274HudRegion *r,unsigned i){
    int k=i?snprintf(p,n,"%s/%s/state%02u",dir,r->name,i):snprintf(p,n,"%s/%s",dir,r->name);
    return k<0||(size_t)k>=n?-1:0;
}
static uint8_t *read_png(const char *file,const ZTR274HudRegion *r,unsigned *aw,unsigned *ah,int reference,size_t budget){
    png_image im={.version=PNG_IMAGE_VERSION};
    if(!png_image_begin_read_from_file(&im,file)){png_image_free(&im);return NULL;}
    if(!im.width||!im.height||im.width>budget/4/im.height||(reference&&(im.width!=r->w||im.height!=r->h))){fprintf(stderr,"HD HUD: rejected legacy %s (%ux%u)\n",file,im.width,im.height);png_image_free(&im);return NULL;}
    im.format=PNG_FORMAT_RGBA;uint8_t *p=malloc(PNG_IMAGE_SIZE(im));
    if(!p||!png_image_finish_read(&im,NULL,p,0,NULL)){free(p);png_image_free(&im);return NULL;}
    *aw=im.width;*ah=im.height;png_image_free(&im);return p;
}
static int write_png(const char *file,const uint8_t *p,unsigned w,unsigned h){
    png_image im={.version=PNG_IMAGE_VERSION,.width=w,.height=h,.format=PNG_FORMAT_RGBA};
    int ok=png_image_write_to_file(&im,file,0,p,0,NULL);png_image_free(&im);return ok?0:-1;
}
static void variant_free(ZTR274HudVariant *v){free(v->reference);free(v->art);memset(v,0,sizeof *v);}
void zt_r274_hud_free(ZTR274Hud *hud){if(!hud)return;for(unsigned i=0;i<ZT_R274_COMPONENTS;i++)for(unsigned j=0;j<ZT_R274_VARIANTS;j++)variant_free(&hud->variants[i][j]);hud->loaded=0;}
static int changed(const ZTR274HudRegion *r,const ZTR274HudVariant *v,unsigned x,unsigned y,unsigned w,unsigned h){
    unsigned aw=v->art_w,ah=v->art_h;
    for(unsigned j=(unsigned)((uint64_t)y*ah/r->h);j<(uint64_t)(y+h)*ah/r->h+(((uint64_t)(y+h)*ah)%r->h!=0);j++)for(unsigned i=(unsigned)((uint64_t)x*aw/r->w);i<(uint64_t)(x+w)*aw/r->w+(((uint64_t)(x+w)*aw)%r->w!=0);i++){
        unsigned ny=(unsigned)((uint64_t)j*r->h/ah),nx=(unsigned)((uint64_t)i*r->w/aw);
        if(ny<y)ny=y;
        if(ny>=y+h)ny=y+h-1;
        if(nx<x)nx=x;
        if(nx>=x+w)nx=x+w-1;
        const uint8_t *a=v->art+4u*((size_t)j*aw+i),*b=v->reference+4u*(ny*r->w+nx);
        if(b[3]==255&&a[3]&&memcmp(a,b,3))return 1;
    }
    return 0;
}
int zt_r274_hud_load(ZTR274Hud *hud,const char *dir){
    if(!hud||!dir)return -1;
    zt_r274_hud_free(hud);
    size_t used=0,limit=512u*1024u*1024u;char folder[4096],file[4096];
    for(unsigned i=0;i<ZT_R274_COMPONENTS;i++)for(unsigned j=0;j<ZT_R274_VARIANTS;j++){
        const ZTR274HudRegion *r=&zt_r274_regions[i];ZTR274HudVariant *v=&hud->variants[i][j];unsigned rw0,rh0;size_t refbytes=(size_t)r->w*r->h*4;
        if(refbytes>limit-used)continue;
        if(variant_dir(folder,sizeof folder,dir,r,j)||join(file,sizeof file,folder,"reference.png")||!(v->reference=read_png(file,r,&rw0,&rh0,1,refbytes)))continue;
        if(join(file,sizeof file,folder,"replacement.png")||!(v->art=read_png(file,r,&v->art_w,&v->art_h,0,limit-used-refbytes))){variant_free(v);continue;}
        size_t bytes=refbytes+(size_t)v->art_w*v->art_h*4u;
        if(bytes>limit-used||!changed(r,v,0,0,r->w,r->h)){variant_free(v);continue;}
        /* Precompute per-cell edits at load time, never scan HD artwork per frame. */
        unsigned dx=r->atomic?r->w:8,dy=r->atomic?r->h:8,cell=0;
        for(unsigned y=0;y<r->h;y+=dy)for(unsigned x=0;x<r->w;x+=dx,cell++){
            unsigned rw=r->w-x<dx?r->w-x:dx,rh=r->h-y<dy?r->h-y:dy;
            if(changed(r,v,x,y,rw,rh))v->changed_cells[cell/8]|=(uint8_t)(1u<<(cell%8));
        }
        used+=bytes;hud->loaded++;
    }
    return hud->loaded?0:-1;
}
static int world(unsigned x,unsigned y,unsigned vx,unsigned vy){return x>=vx&&x<vx+256&&y>=vy&&y<vy+80;}
int zt_r274_hud_capture(const char *dir,const uint32_t *frame,unsigned vx,unsigned vy){
    if(!dir||!frame||vx>64||vy>144||mkdir(dir,0755))return -1;
    unsigned made=0;char folder[4096],ref[4096],art[4096];int ok=0;
    for(unsigned i=0;i<ZT_R274_COMPONENTS;i++){
        const ZTR274HudRegion *r=&zt_r274_regions[i];unsigned aw=r->w*4,ah=r->h*4;
        if(variant_dir(folder,sizeof folder,dir,r,0)||join(ref,sizeof ref,folder,"reference.png")||join(art,sizeof art,folder,"replacement.png")||mkdir(folder,0755)){ok=-1;break;}made++;
        uint8_t *b=malloc((size_t)r->w*r->h*4),*a=malloc((size_t)aw*ah*4);
        if(!b||!a){free(b);free(a);ok=-1;break;}
        for(unsigned y=0;y<r->h;y++)for(unsigned x=0;x<r->w;x++){
            uint32_t rgb=frame[(r->y+y)*320+r->x+x];uint8_t *p=b+4u*(y*r->w+x);
            if(world(r->x+x,r->y+y,vx,vy))memset(p,0,4);
            else{p[0]=(uint8_t)(rgb>>16);p[1]=(uint8_t)(rgb>>8);p[2]=(uint8_t)rgb;p[3]=255;}
        }
        for(unsigned y=0;y<ah;y++)for(unsigned x=0;x<aw;x++)memcpy(a+4u*((size_t)y*aw+x),b+4u*((y/4)*r->w+x/4),4);
        if(write_png(ref,b,r->w,r->h)||write_png(art,a,aw,ah))ok=-1;
        free(b);free(a);if(ok)break;
    }
    if(ok){for(unsigned i=0;i<made;i++){if(!variant_dir(folder,sizeof folder,dir,&zt_r274_regions[i],0)){if(!join(ref,sizeof ref,folder,"reference.png"))unlink(ref);if(!join(art,sizeof art,folder,"replacement.png"))unlink(art);rmdir(folder);}}rmdir(dir);}
    return ok;
}
static int match(const ZTR274HudRegion *r,const ZTR274HudVariant *v,const uint32_t *f,unsigned x,unsigned y,unsigned w,unsigned h){
    if(!v->art)return 0;
    for(unsigned j=y;j<y+h;j++)for(unsigned i=x;i<x+w;i++){
        const uint8_t *p=v->reference+4u*(j*r->w+i);if(p[3]!=255)continue;
        uint32_t rgb=(uint32_t)p[0]<<16|(uint32_t)p[1]<<8|p[2];
        if((f[(j+r->y)*320+i+r->x]&0xffffffu)!=rgb)return 0;
    }
    return 1;
}
static unsigned ceil_at(unsigned x,unsigned w,unsigned n){return (unsigned)(((uint64_t)x*w+n-1)/n);}
static size_t draw_region(const ZTR274HudRegion *r,const ZTR274HudVariant *v,const uint32_t *f,unsigned vx,unsigned vy,unsigned x,unsigned y,unsigned rw,unsigned rh,unsigned x0,unsigned y0,unsigned w,unsigned h,ZTR274HudPixel put,void *ctx){
    size_t count=0;unsigned aw=v->art_w,ah=v->art_h;
    for(unsigned j=ceil_at(r->y+y,h,224);j<ceil_at(r->y+y+rh,h,224);j++){
        unsigned ny=(unsigned)((uint64_t)j*224/h),sy=(unsigned)(((uint64_t)j*224-(uint64_t)r->y*h)*ah/((uint64_t)h*r->h));
        for(unsigned i=ceil_at(r->x+x,w,320);i<ceil_at(r->x+x+rw,w,320);i++){
            unsigned nx=(unsigned)((uint64_t)i*320/w),sx=(unsigned)(((uint64_t)i*320-(uint64_t)r->x*w)*aw/((uint64_t)w*r->w));
            if(world(nx,ny,vx,vy)||v->reference[4u*((ny-r->y)*r->w+nx-r->x)+3]!=255)continue;
            const uint8_t *p=v->art+4u*((size_t)sy*aw+sx);unsigned a=p[3];if(!a)continue;
            uint32_t rgb=(uint32_t)p[0]<<16|(uint32_t)p[1]<<8|p[2];
            if(a<255){uint32_t bg=f[ny*320+nx],c=0;for(unsigned k=0;k<24;k+=8)c|=((((rgb>>k)&255u)*a+((bg>>k)&255u)*(255-a)+127)/255)<<k;rgb=c;}
            put(ctx,x0+i,y0+j,rgb);count++;
        }
    }
    return count;
}
size_t zt_r274_hud_draw(const ZTR274Hud *hud,const uint32_t *f,unsigned vx,unsigned vy,unsigned x0,unsigned y0,unsigned w,unsigned h,ZTR274HudPixel put,void *ctx){
    if(!hud||!hud->loaded||!f||!put||vx>64||vy>144||!w||!h||w>8192||h>8192||x0>8192-w||y0>8192-h)return 0;
    size_t count=0;
    for(unsigned i=0;i<ZT_R274_COMPONENTS;i++){
        const ZTR274HudRegion *r=&zt_r274_regions[i];unsigned step_x=r->atomic?r->w:8,step_y=r->atomic?r->h:8;
        unsigned cell=0;
        for(unsigned y=0;y<r->h;y+=step_y)for(unsigned x=0;x<r->w;x+=step_x,cell++){
            unsigned rw=r->w-x<step_x?r->w-x:step_x,rh=r->h-y<step_y?r->h-y:step_y;
            for(unsigned j=0;j<ZT_R274_VARIANTS;j++){
                const ZTR274HudVariant *v=&hud->variants[i][j];
                if(!(v->changed_cells[cell/8]&(1u<<(cell%8)))||!match(r,v,f,x,y,rw,rh))continue;
                count+=draw_region(r,v,f,vx,vy,x,y,rw,rh,x0,y0,w,h,put,ctx);break;
            }
        }
    }
    return count;
}
