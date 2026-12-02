#include "native_game_r158.h"
#include "native_world_hd_r281.h"
#include "retail_rom_check.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static ZTR158Game game;static uint8_t rom[4u<<20];
static uint32_t coords[320*224],rgb[320*224],raw[320*224],out[768*240];
static uint8_t holes[768*240],ref[1024*1024*4];static uint16_t owner[320*224];static uint8_t palette[320*224],under[320*224];
static ZTR284Walls pack;static unsigned selector,selected;
static void select_parked(void){unsigned sp=game.cpu.a[7]&65535u;for(unsigned p=sp;p<65532u&&p<sp+160u;p+=2)if(game.ram[p]==0&&game.ram[p+1]==0&&game.ram[p+2]==0x0e&&game.ram[p+3]==0x10){game.ram[0x28fc]=(uint8_t)selector;selected=1;return;}}
int main(int argc,char **argv){assert(argc==4);selector=strtoul(argv[2],NULL,16);assert(selector<48);FILE *f=fopen(argv[1],"rb");assert(f);size_t n=fread(rom,1,sizeof rom,f);assert(fgetc(f)==EOF);fclose(f);assert(zt_test_is_exact_retail_rom(rom,n));
    assert(!zt_r164_game_init_boot(&game,rom,n));game.skip_intro_parts=1;int st=zt_r158_game_start(&game);
    for(unsigned i=0;i<1800u&&st==ZT_R158_AT_VBLANK&&zt_r165_game_intro_stage(&game)!=5;i++)st=zt_r158_game_vblank(&game,0,0);
    for(unsigned i=0;i<40u&&st==ZT_R158_AT_VBLANK&&!zt_r164_in_gameplay(&game);i++){
        for(unsigned j=0;j<8u&&st==ZT_R158_AT_VBLANK&&!zt_r164_in_gameplay(&game);j++){select_parked();st=zt_r158_game_vblank(&game,0x80,0);}
        for(unsigned j=0;j<60u&&st==ZT_R158_AT_VBLANK&&!zt_r164_in_gameplay(&game);j++){select_parked();st=zt_r158_game_vblank(&game,0,0);}}
    assert(st==ZT_R158_AT_VBLANK&&zt_r164_in_gameplay(&game)&&selected&&game.ram[0x28fc]==selector);assert(!zt_r165_game_set_options(&game,1,1,0,0,0));
    unsigned scenes=0;unsigned long long eligible=0,writes=0,raweligible=0;uint64_t last_id=0;
    for(unsigned step=0;step<240;step++){
        assert(zt_r158_game_vblank(&game,step%120<80?4u:8u,0)==ZT_R158_AT_VBLANK);
        if(step%12)continue;
        uint64_t id=zt_r286_panorama_id(&game.vdp,rom,n);if(!id)continue;
        assert(!zt_r225_vdp_frame_owner(&game.vdp,raw,owner,palette,under,320,320,224));unsigned vx,vy;if(zt_r209_find_view(&game.vdp,owner,&vx,&vy))continue;
        assert(!zt_r286_scenery_visible(&game.vdp,coords,rgb,320,224));
        for(unsigned y=vy;y<vy+80;y++)for(unsigned x=vx;x<vx+256;x++)raweligible+=coords[y*320+x]!=UINT32_MAX;
        assert(!zt_r286_panorama_visible(&game.vdp,rom,n,id,coords,rgb,320,224));
        unsigned gfx=id==0x153106u?0x14f046u:0x154406u;
        for(unsigned y=0;y<128;y++)for(unsigned x=0;x<1024;x++){
            unsigned off=(unsigned)id+2u*(y/8u*128u+x/8u),t=rom[off]*256u+rom[off+1],tx=t&0x800?7u-(x&7):x&7,ty=t&0x1000?7u-(y&7):y&7;
            unsigned at=gfx+((t&2047u)-321u)*32u+ty*4u+tx/2u,ci=tx&1?rom[at]&15u:rom[at]>>4;
            unsigned pal=((t>>9)&48u)|ci,c=game.vdp.cram[2u*pal]*256u+game.vdp.cram[2u*pal+1u];size_t j=(size_t)y*1024+x;
            ref[4*j]=((c>>1)&7u)*255u/7u;ref[4*j+1]=((c>>5)&7u)*255u/7u;ref[4*j+2]=((c>>9)&7u)*255u/7u;ref[4*j+3]=ci?255:0;
        }
        unsigned vis=0;for(unsigned y=vy;y<vy+80;y++)for(unsigned x=vx;x<vx+256;x++){unsigned i=y*320+x;if(coords[i]!=UINT32_MAX){assert(rgb[i]==raw[i]&&coords[i]<1024u*128u);unsigned j=coords[i];assert(!ref[4*j+3]||((uint32_t)ref[4*j]<<16|ref[4*j+1]<<8|ref[4*j+2])==(raw[i]&0xffffff));vis++;}}
        if(!vis)continue;
        if(last_id!=id){char path[4096];snprintf(path,sizeof path,"%s/panorama_%016llx.cram",argv[3],(unsigned long long)id);f=fopen(path,"wb");assert(f&&fwrite(game.vdp.cram,1,128,f)==128);fclose(f);last_id=id;}
        uint8_t pixel[4]={255,0,255,255};pack.count=1;pack.entries[0]=(ZTR284Wall){id,1,1,1024,128,ref,pixel};
        for(unsigned y=0;y<240;y++)for(unsigned x=0;x<768;x++){unsigned i=y*768+x;out[i]=raw[(vy+y/3)*320+vx+x/3]&0xffffff;holes[i]=1;}
        unsigned d=zt_r286_panorama_draw(&pack,&game.vdp,rom,n,id,raw,raw,holes,960,672,vx,vy,out,768*240,768),changed=0;
        for(unsigned y=0;y<240;y++)for(unsigned x=0;x<768;x++){unsigned i=y*768+x,j=(vy+y/3)*320+vx+x/3;if(out[i]!=(raw[j]&0xffffff)){assert(coords[j]!=UINT32_MAX&&out[i]==0xff00ff);changed++;}}
        assert(d==changed);writes+=d;eligible+=vis;scenes++;
    }
    printf("PASS slot=%02x scenes=%u native_eligible=%llu source_verified=%llu replacement_writes=%llu\n",selector,scenes,raweligible,eligible,writes);zt_r158_game_stop(&game);return 0;
}
