#include "zt_mp_view.h"
#include <stdlib.h>
#include <string.h>
static unsigned word(const uint8_t*r,unsigned a){return (unsigned)r[a]*256+r[a+1];}
static void put(uint8_t*r,unsigned a,unsigned v){r[a]=(uint8_t)(v>>8);r[a+1]=(uint8_t)v;}
static void lng(uint8_t*r,unsigned a,uint32_t v){put(r,a,v>>16);put(r,a+2,v);}
int zt_mp_native_view(const ZTR158Game *source,const ZtMpCombatWorld *world,const ZtMpCombatMember *subject,uint32_t pixels[256*80],ZtMpFrame *out){
    if(!source||!world||!world->ram||!subject||!subject->ram||!pixels||!out||source->state!=ZT_R158_AT_VBLANK||!source->head_valid||!source->cpu.rom||source->cpu.rom_len!=2097152)return 0;
    const uint8_t *r=subject->ram,*w=world->ram;unsigned floor=r[0x1029],level=r[0x28fc];ZTR158Pose pose;zt_r158_pose_from_ram(r,&pose);
    if(level>=48||floor>=16||level!=w[0x28fc]||level!=source->head_ram[0x28fc]||pose.x>=8192||pose.y>=8192||pose.angle>=512)return 0;
    const ZTNativeMenuVDP *v=&source->vdp;unsigned base=(v->reg[4]&7u)*8192u,found=0,x0=0,y0=0,scroll=(v->reg[13]&0x3fu)*1024u;
    if(!(v->reg[1]&0x40u)||(v->reg[12]&15u)!=1u||(v->reg[16]&3u)!=1u||(v->reg[11]&7u)||word(v->vram,scroll+2)||word(v->vsram,2))return 0;
    for(unsigned y=0;y<=18;y++)for(unsigned x=0;x<=8;x++){
        int ok=1;for(unsigned j=0;j<10&&ok;j++)for(unsigned i=0;i<32;i++)if((word(v->vram,(base+2*((y+j)*64+x+i))&65535u)&0x1fffu)!=1+i*10+j){ok=0;break;}
        if(ok){found++;x0=x*8;y0=y*8;}
    }
    if(found!=1)return 0;
    ZTR158Game *scratch=calloc(1,sizeof *scratch);uint32_t *rgb=malloc(320u*224u*sizeof *rgb);if(!scratch||!rgb){free(scratch);free(rgb);return 0;}
    scratch->cpu.rom=source->cpu.rom;scratch->cpu.rom_len=source->cpu.rom_len;memcpy(scratch->head_ram,w,65536);scratch->head_valid=1;
    unsigned grid=0x7cd6u+1024u*floor;lng(scratch->head_ram,0x1024,0xff0000u+grid);lng(scratch->head_ram,0xe12,0xff0000u+grid+(pose.y>>8)*32+(pose.x>>8));put(scratch->head_ram,0x1028,floor);put(scratch->head_ram,0x116e,word(r,0x116e));put(scratch->head_ram,0x1170,0);
    uint8_t raster[10240];int ok=!zt_r158_render_view_scratch(scratch,&pose,raster);
    if(ok){scratch->vdp=*v;memcpy(scratch->vdp.vram+0x20,raster,sizeof raster);
        /* Do not duplicate the source player's sprite list across viewers. */
        unsigned sat=(v->reg[5]&0x7eu)*512u;memset(scratch->vdp.vram+sat,0,8);memset(scratch->vdp.sat_cache,0,sizeof scratch->vdp.sat_cache);scratch->vdp.sat_cache_live=0;
        ok=!zt_native_menu_vdp_frame(&scratch->vdp,rgb,320,320,224);
    }
    if(ok){for(unsigned y=0;y<80;y++)memcpy(pixels+y*256,rgb+(y0+y)*320+x0,256*sizeof *pixels);*out=(ZtMpFrame){pixels,256,80,256};}
    free(scratch);free(rgb);return ok;
}
