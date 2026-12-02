#include "native_dedither_r298.h"
#include <assert.h>
#include <png.h>
#include <stdio.h>
static uint32_t frame[320*224],map[320*224],previous[320*224];
static uint16_t layers[320*224];
static unsigned char pixels[128*96*4];
int main(void){
    static const char *names[]={"00_satoe_ishii","01_scott_haile","02_justin_wolf","03_tony_ramos","04_thomas_gjoerup"};
    unsigned total=0,old=0,protected=0,retained=0;
    for(unsigned c=0;c<5;c++){
        char path[512];snprintf(path,sizeof path,"hi_res_textures/hud/whole/reference/cards/%s.png",names[c]);
        png_image im={.version=PNG_IMAGE_VERSION};assert(png_image_begin_read_from_file(&im,path));
        assert(im.width==128&&im.height==96);im.format=PNG_FORMAT_RGBA;assert(png_image_finish_read(&im,NULL,pixels,0,NULL));png_image_free(&im);
        memset(frame,0,sizeof frame);memset(layers,0,sizeof layers);
        for(unsigned y=0;y<96;y++)for(unsigned x=0;x<128;x++){
            size_t i=(size_t)(y+128)*320u+x+192;const unsigned char *p=pixels+4u*(y*128+x);
            frame[i]=0xff000000u|((unsigned)p[0]<<16)|((unsigned)p[1]<<8)|p[2];if(p[3])layers[i]=0x200u;
        }
        size_t before=zt_r298_dither_map(frame,layers,320,224,previous);unsigned ink=0,changed=0,guarded=(unsigned)zt_r301_card_ink_guard(frame,layers);assert(guarded);
        size_t after=zt_r298_dither_map(frame,layers,320,224,map);assert(after>0&&after<=before);
        for(unsigned y=196;y<218;y++)for(unsigned x=194;x<250;x++){
            size_t i=(size_t)y*320u+x;
            if((frame[i]&0xffffffu)==0x6d2400u){ink++;changed+=previous[i]!=0;assert(!map[i]&&zt_r298_dither_sample(frame[i],frame[i],map[i])==frame[i]);}
        }
        for(unsigned y=0;y<224;y++)for(unsigned x=0;x<320;x++)if(x<194||x>=250||y<196||y>=218){
            /* The checkerboard evidence may extend by a few pixels. Keep all
               distant details and de-dithered areas unchanged. */
            if(x<190||x>=254||y<192||y>=222)assert(map[(size_t)y*320u+x]==previous[(size_t)y*320u+x]);
        }
        printf("PASS card %u: ink %u (previously reconstructed %u), guarded %u, de-dither retained %zu/%zu\n",c,ink,changed,guarded,after,before);
        total+=ink;old+=changed;protected+=guarded;retained+=(unsigned)after;
    }
    assert(total&&old&&retained);printf("PASS all five reference cards: %u original ink pixels, %u previously reconstructed, %u guard pixels, %u de-dithered pixels retained\n",total,old,protected,retained);
    memset(frame,0,sizeof frame);memset(layers,0,sizeof layers);frame[200*320+200]=0xff6d2400u;layers[200*320+200]=0x200u;
    assert(!zt_r301_card_ink_guard(frame,layers)&&layers[200*320+200]==0x200u);return 0;
}
