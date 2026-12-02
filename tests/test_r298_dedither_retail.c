#include "native_game_r158.h"
#include "native_dedither_world_r298.h"
#include "native_window3d_r176.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
static ZTR158Game g;
static uint8_t rom[2097152];
static uint32_t frame[320*224],map[320*224],after[320*224];
static uint16_t layer[320*224],owner[320*224];
static uint8_t palette[320*224],under[320*224],raster[10240],actors[10240];
static ZTR206WallTrace trace;
static void step(unsigned b){assert(zt_r158_game_vblank(&g,(uint8_t)b,0)==ZT_R158_AT_VBLANK&&!g.cpu.fault);}
static int roster(void){if(g.irq_pc>=0xc63f4&&g.irq_pc<0xc650c)return 1;unsigned sp=g.cpu.a[7]&65535;for(unsigned a=sp;a<65532&&a<sp+160;a+=2){unsigned v=(uint32_t)g.ram[a]<<24|(uint32_t)g.ram[a+1]<<16|(uint32_t)g.ram[a+2]<<8|g.ram[a+3];if(v>=0xc63f4&&v<0xc650c)return 1;}return 0;}
int main(int argc,char **argv){assert(argc==2);FILE *f=fopen(argv[1],"rb");assert(f&&fread(rom,1,sizeof rom,f)==sizeof rom);fclose(f);
    assert(!zt_r164_game_init_boot(&g,rom,sizeof rom));g.skip_intro_parts=1;assert(zt_r158_game_start(&g)==ZT_R158_AT_VBLANK);
    for(int i=0;i<1800&&zt_r165_game_intro_stage(&g)!=5;i++){step(0);}
    assert(zt_r165_game_intro_stage(&g)==5);
    for(int i=0;i<2600&&!roster();i++){if(zt_r164_in_gameplay(&g))break;step(i%68<8?128:0);}assert(roster());for(int i=0;i<30;i++)step(0);
    for(int i=0;i<2600&&!zt_r164_in_gameplay(&g);i++){step(i%68<8?128:0);}
    assert(zt_r164_in_gameplay(&g));
    assert(!zt_r208_game_options(&g,0,1));
    size_t total=0,world=0,ui=0,sprites=0,source_wall=0,source_actor=0;unsigned frames=0;uint64_t hash=UINT64_C(14695981039346656037);
    for(unsigned i=0;i<240;i++){
        step(i<60?0:i<120?4:i<180?1:0);if(i%4)continue;
        assert(!zt_native_menu_vdp_frame(&g.vdp,frame,320,320,224));if(zt_r298_dither_layers(&g.vdp,layer))continue;
        size_t n=zt_r298_dither_map(frame,layer,320,224,map);
        const ZTR208RenderSnapshot *snap=zt_r208_displayed_snapshot(&g);
        if(snap&&snap->regs_valid&&zt_r208_view_matches(&g)){
            ZTR158Pose pose={snap->pose[0],snap->pose[1],snap->pose[2],(int16_t)snap->pose[3],snap->serial};
            assert(!zt_r206_render_view_trace(&g,&pose,raster,actors,&trace));assert(!memcmp(raster,snap->raster,sizeof raster));
            assert(!zt_r225_vdp_frame_owner(&g.vdp,after,owner,palette,under,320,320,224));assert(!memcmp(after,frame,sizeof frame));
            unsigned vx,vy;size_t nw=0,na=0;
            if(!zt_r209_find_view(&g.vdp,owner,&vx,&vy))n+=zt_r298_world_dither_map(&trace,raster,actors,rom,sizeof rom,g.vdp.cram,frame,owner,palette,vx,vy,map,&nw,&na);
            source_wall+=nw;source_actor+=na;
        }
        total+=n;frames++;
        for(size_t p=0;p<320u*224u;p++){
            after[p]=zt_r298_dither_sample(frame[p],frame[p],map[p]);
            if(map[p]){assert(layer[p]);if(layer[p]>=0x400)sprites++;else if((layer[p]&0xff00)==0x100)world++;else ui++;}
            else assert(after[p]==frame[p]);
            hash=(hash^after[p])*UINT64_C(1099511628211);
        }
        assert(!zt_native_menu_vdp_frame(&g.vdp,after,320,320,224));assert(!memcmp(after,frame,sizeof frame));
    }
    assert(frames==60&&total>0);printf("PASS %u retail frames, %zu reconstructed pixels (raster %zu, planes %zu, SAT sprites %zu), unchanged original compositor, hash %016llx\n",frames,total,world,ui,sprites,(unsigned long long)hash);
    printf("Source art reconstruction: walls %zu actors %zu\n",source_wall,source_actor);zt_r158_game_stop(&g);return 0;
}
