#include "native_enhancements_r160.h"
#include "native_destripe_r265.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

void zt_r160_enhancements_defaults(ZTR160Enhancements *e){
    if(e)memset(e,0,sizeof(*e));
}
int zt_r160_enhancements_load(ZTR160Enhancements *e,const char *path){
    char buf[96];FILE *f;
    if(!e||!path)return -1;
    f=fopen(path,"r");if(!f)return -1;
    while(fgets(buf,sizeof buf,f)){
        int value;
        if(sscanf(buf,"stabilize_frame_rate=%d",&value)==1 &&
           (value==0||value==1))e->stabilize_frame_rate=value;
        if(sscanf(buf,"window_resolution_3d=%d",&value)==1 &&
           (value==0||value==1))e->window_resolution_3d=value;
        if(sscanf(buf,"remove_vertical_striping=%d",&value)==1 &&
           (value==0||value==1))e->remove_vertical_striping=value;
        if(sscanf(buf,"smooth_gradients=%d",&value)==1 &&
           (value==0||value==1))e->smooth_gradients=value;
        if(sscanf(buf,"disable_player_knockback=%d",&value)==1 &&
           (value==0||value==1))e->disable_player_knockback=value;
        if(sscanf(buf,"skip_intro_parts=%d",&value)==1 &&
           (value==0||value==1))e->skip_intro_parts=value;
        if(sscanf(buf,"remove_checkerboarding=%d",&value)==1 && (value==0||value==1))e->remove_checkerboarding=value;
        if(sscanf(buf,"smooth_automap=%d",&value)==1 && (value==0||value==1))e->smooth_automap=value;
        if(sscanf(buf,"responsive_movement=%d",&value)==1 && (value==0||value==1))e->responsive_movement=value;
        if(sscanf(buf,"extended_inventory=%d",&value)==1 && (value==0||value==1))e->extended_inventory=value;
        if(sscanf(buf,"quick_kick=%d",&value)==1 && (value==0||value==1))e->quick_kick=value;
        if(sscanf(buf,"high_resolution_hud=%d",&value)==1 &&
           (value==0||value==1))e->high_resolution_hud=value;
        if(sscanf(buf,"high_resolution_textures=%d",&value)==1 && value>=0 && value<=127){
            e->hd_texture_mask=(unsigned)value&ZT_HD_ALL;e->hd_texture_mask_set=1;
        }
    }
    fclose(f);return 0;
}
int zt_r160_enhancements_save(const ZTR160Enhancements *e,const char *path){
    FILE *f;
    if(!e||!path)return -1;
    f=fopen(path,"w");if(!f)return -1;
    if(fprintf(f,"# R161 native gameplay pacing and presentation enhancements\nstabilize_frame_rate=%d\nwindow_resolution_3d=%d\nremove_vertical_striping=%d\nsmooth_gradients=%d\ndisable_player_knockback=%d\nskip_intro_parts=%d\nhigh_resolution_hud=%d\nhigh_resolution_textures=%u\nquick_kick=%d\nremove_checkerboarding=%d\nextended_inventory=%d\nresponsive_movement=%d\nsmooth_automap=%d\n",
       !!e->stabilize_frame_rate,!!e->window_resolution_3d,!!e->remove_vertical_striping,!!e->smooth_gradients,!!e->disable_player_knockback,!!e->skip_intro_parts,zt_r288_hd_mask(e)==ZT_HD_ALL,zt_r288_hd_mask(e),!!e->quick_kick,!!e->remove_checkerboarding,!!e->extended_inventory,!!e->responsive_movement,!!e->smooth_automap)<0){fclose(f);return -1;}
    return fclose(f)==0?0:-1;
}
static unsigned diff(uint32_t a,uint32_t b){
    unsigned d=0;
    for(unsigned s=0;s<=16;s+=8){
        int x=(int)((a>>s)&255u)-(int)((b>>s)&255u);
        d+=(unsigned)(x<0?-x:x);
    }
    return d;
}
static uint32_t blend(uint32_t a,uint32_t b,unsigned wa,unsigned wb){
    uint32_t c=0;
    for(unsigned s=0;s<=16;s+=8){
        unsigned v=(((a>>s)&255u)*wa+((b>>s)&255u)*wb)/(wa+wb);
        c|=v<<s;
    }
    return c;
}
void zt_r160_enhance_view(const ZTR160Enhancements *e,
                         uint32_t *rgb,unsigned stride,unsigned width,unsigned height){
    if(!e||!rgb||width<288u||height<140u||stride<width)return;
    if(e->remove_vertical_striping)
        (void)zt_r265_destripe_rows(rgb+53u*(size_t)stride+32u,stride,256u,80u);
    if(e->smooth_gradients){
        /* Edge-aware row transition: retain silhouette/texture edges and
         * only interpolate nearby palette shades across horizontal bands. */
        for(unsigned y=54;y<132;y++){
            uint32_t *row=rgb+(size_t)y*stride;
            for(unsigned x=33;x<287;x++){
                uint32_t old=row[x],upper=rgb[(size_t)(y-1)*stride+x],
                         lower=rgb[(size_t)(y+1)*stride+x];
                if(diff(old,upper)<78u && diff(old,lower)<78u){
                    uint32_t middle=blend(upper,lower,1,1);
                    row[x]=blend(old,middle,3,1);
                }
            }
        }
    }
}
