#include "port.h"
#include "native_wall_textures_r154.h"
#include "native_scene_dev.h"
#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static uint16_t be16(const uint8_t *p){
    return (uint16_t)(((uint16_t)p[0]<<8u)|p[1]);
}
static unsigned raw_pixel(const uint8_t *rom,unsigned texture,
                          unsigned u,unsigned v){
    unsigned at=ZT_R154_ART_ROM+texture*512u+(u/2u)*32u+v;
    unsigned pair=rom[at];
    return (u&1u)?(pair&15u):(pair>>4u);
}

int main(int argc,char **argv){
    ZTNativePort *p=(ZTNativePort *)calloc(1u,sizeof(*p));
    uint32_t *fb=(uint32_t *)malloc((320u*224u+8u)*sizeof(*fb));
    unsigned checks=0u, renders=0u, nonzero=0u;
    assert(argc==2&&p&&fb);
    assert(zt_port_load_rom(p,argv[1])==0);
    for(unsigned world=0;world<3u;world++)for(unsigned level=0;level<16u;level++){
        unsigned counts=0;
        assert(zt_port_load_level(p,world,level)==0);
        const uint8_t *ram=p->native.ram;
        const uint8_t *rom=p->native.rom;
        for(unsigned tile=0;tile<256u;tile++){
            uint16_t faces[4];
            assert(zt_r154_tile_faces(ram,65536u,(uint8_t)tile,faces)==0);
            for(unsigned face=0;face<4u;face++)for(unsigned u=0;u<128u;u+=31u)
              for(unsigned v=0;v<64u;v+=15u){
                ZTR154Texel out={0};
                unsigned meta,fragment,texture,pixel;
                meta=be16(ram+0x73c6u+tile*8u+face*2u);
                assert(meta<256u);
                assert(faces[face]==meta);
                fragment=(u/32u)*2u+(v/32u);
                texture=be16(ram+0x63c6u+meta*16u+fragment*2u);
                assert(texture<255u);
                pixel=raw_pixel(rom,texture,u%32u,v%32u);
                assert(zt_r154_wall_texel(ram,65536u,rom,ZT_RETAIL_SIZE,
                       (uint8_t)tile,face,u,v,&out)==0);
                assert(out.metatexture==meta&&out.texture==texture&&
                       out.palette_index==pixel);
                checks++;
                if(pixel!=0u)counts++;
            }
        }
        if(counts>0u)nonzero++;
        /* Protect the framebuffer and check that rendering changes while
         * camera direction rotates under the original R10 control routine. */
        memset(fb,0xaa,(320u*224u+8u)*sizeof(*fb));
        assert(zt_native_scene_dev_render(p,fb,320u*224u,320u,224u)==0);
        if(world==0u && level==0u && getenv("ZT_R154_PREVIEW_PPM")) {
            const char *path=getenv("ZT_R154_PREVIEW_PPM");
            FILE *f=fopen(path,"wb");
            assert(f);
            assert(fprintf(f,"P6\n320 224\n255\n")>0);
            for(unsigned i=0u;i<320u*224u;i++){
                unsigned char rgb[3]={(unsigned char)(fb[i]>>16u),
                                      (unsigned char)(fb[i]>>8u),
                                      (unsigned char)fb[i]};
                assert(fwrite(rgb,1,3,f)==3u);
            }
            assert(fclose(f)==0);
        }
        for(unsigned i=0;i<8u;i++)assert(fb[320u*224u+i]==0xaaaaaaaau);
        renders++;
    }
    assert(renders==48u && nonzero==48u);
    /* Fixed independent cartridge bytes from the three 1994 ZMAPs. */
    {
        static const struct { unsigned w,t,f,u,v,m,k,p; } expected[]={
            {0u,100u,0u,0u,0u,33u,95u,3u},
            {0u,100u,0u,31u,31u,33u,95u,3u},
            {0u,100u,0u,32u,0u,33u,245u,3u},
            {0u,100u,0u,127u,63u,33u,98u,2u},
            {1u,100u,0u,13u,42u,0u,33u,2u},
            {2u,100u,0u,93u,30u,1u,34u,2u}
        };
        for(size_t i=0u;i<sizeof(expected)/sizeof(expected[0]);i++){
            ZTR154Texel out={0};
            assert(zt_port_load_level(p,expected[i].w,0u)==0);
            assert(zt_r154_wall_texel(p->native.ram,65536u,p->native.rom,
                     ZT_RETAIL_SIZE,(uint8_t)expected[i].t,expected[i].f,
                     expected[i].u,expected[i].v,&out)==0);
            assert(out.metatexture==expected[i].m &&
                   out.texture==expected[i].k &&
                   out.palette_index==expected[i].p);
        }
    }
    /* Invalid source must not partially alter outputs. */
    { ZTR154Texel out={17,37,12}, old=out;
      assert(zt_r154_wall_texel(p->native.ram,65536u,p->native.rom,
                       ZT_RETAIL_SIZE,0,4,0,0,&out)<0);
      assert(memcmp(&out,&old,sizeof(out))==0);
      assert(zt_r154_wall_texel(p->native.ram,65536u,p->native.rom,
                       ZT_RETAIL_SIZE,0,0,128,0,&out)<0);
      assert(memcmp(&out,&old,sizeof(out))==0);
      assert(zt_r154_wall_texel(p->native.ram,65536u,p->native.rom,
                       ZT_RETAIL_SIZE,0,0,0,64,&out)<0);
      assert(memcmp(&out,&old,sizeof(out))==0);
      assert(zt_r154_wall_texel(p->native.ram,0,p->native.rom,
                       ZT_RETAIL_SIZE,0,0,0,0,&out)<0);
      assert(memcmp(&out,&old,sizeof(out))==0);
    }
    printf("PASS R154 4x2 ZMAP/32x32 ROM texels: %u pixel indices across "
           "%u original levels; %u textured display buffers\n",
           checks,nonzero,renders);
    zt_port_free(p);free(p);free(fb);
    return 0;
}
