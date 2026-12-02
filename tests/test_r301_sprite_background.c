/* R272: compare enhanced wall compositors on matching retail snapshots
 * using actual VDP ownership and lower-layer metadata. */
#include "native_world_hd_r281.h"
#include <assert.h>
#include "native_destripe_r265.h"
#include "retail_rom_check.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static uint8_t rom[4u<<20];
static ZTR158Game game;
static ZTR206WallTrace trace;
static uint8_t raster[10240],actors[10240];
static uint32_t rgb[320*224],out[768*240];
static uint16_t owner[320*224];
static uint8_t palette[320*224],under[320*224],cram[128];
static unsigned long long matched,old_count,new_count,skipped_count,tag_count,foreground_count,guard_count,affected;
static unsigned selector,selected;
static uint32_t corrected[768*240],legacy[768*240],base[768*240],prev_overlay[768*240];
static uint8_t mask[768*240],oldmask[768*240];
static const char *preview;static unsigned best;
static void select_parked(void){unsigned sp=game.cpu.a[7]&65535u;for(unsigned p=sp;p<65532u&&p<sp+160u;p+=2)if(game.ram[p]==0&&game.ram[p+1]==0&&game.ram[p+2]==0x0e&&game.ram[p+3]==0x10){game.ram[0x28fc]=(uint8_t)selector;selected=1;return;}}
static unsigned off(unsigned col,unsigned row){return 80u*(col&~3u)+(col&3u)+4u*row;}
static void audit301(size_t n){
    memcpy(cram,game.vdp.cram,sizeof cram);
    assert(!zt_r225_vdp_frame_owner(&game.vdp,rgb,owner,palette,under,320,320,224));
    unsigned vx,vy;if(zt_r209_find_view(&game.vdp,owner,&vx,&vy))return;
    matched++;
    ZTR176WindowStats stats;unsigned dummy;
    assert(!zt_r272_wall_overlay_at(&trace,raster,rom,n,cram,rgb,owner,actors,palette,under,960,672,vx,vy,out,768u*240u,768,&stats));
    assert(!zt_r212_wall_edges(&trace,raster,rom,n,cram,rgb,owner,actors,palette,960,672,vx,vy,out,768u*240u,768,&dummy));
    memcpy(prev_overlay,out,sizeof out);
    assert(!zt_r270_actor_overlay_at(&trace,raster,rom,n,cram,rgb,owner,actors,palette,under,960,672,vx,vy,prev_overlay,768u*240u,768,&dummy));
    assert(!zt_r301_actor_overlay_at(&trace,raster,rom,n,cram,rgb,owner,actors,palette,under,960,672,vx,vy,out,768u*240u,768,&dummy,1));
    memcpy(corrected,out,sizeof out);
    memset(mask,0,sizeof mask);memset(oldmask,0,sizeof oldmask);
    for(unsigned y=0;y<240;y++)for(unsigned x=0;x<768;x++){
        unsigned p=y*768u+x,src=(vy+y/3u)*320u+vx+x/3u;
        assert((out[p]&0xffffffu)==(prev_overlay[p]&0xffffffu)&&!!out[p]==!!prev_overlay[p]);
        legacy[p]=(prev_overlay[p]?prev_overlay[p]:rgb[src])&0xffffffu;
    }
    unsigned old=zt_r290_smooth_background(&trace,raster,actors,cram,rgb,owner,palette,960,672,vx,vy,legacy,768u*240u,768,oldmask);
    unsigned now=zt_r301_smooth_background(&trace,raster,actors,cram,rgb,owner,palette,960,672,vx,vy,corrected,768u*240u,768,mask,1);
    unsigned marked=0,skips=0,tags=0;
    for(unsigned y=0;y<240;y++)for(unsigned x=0;x<768;x++){
        unsigned p=y*768u+x,o=off(x/6u,y/3u),src=(vy+y/3u)*320u+vx+x/3u,bank=trace.gradient_source[o];
        int tag=(out[p]&0xff000000u)==ZT_R301_GRADIENT_TAG;
        if(out[p]&&!tag){assert(corrected[p]==out[p]&&!mask[p]);foreground_count++;}
        if(mask[p]){
            assert(bank&&bank<=2u&&!trace.wall[o]);marked++;
            if(tag){tags++;assert(trace.sample[o].id);}
            else{assert(!out[p]&&!actors[o]&&!trace.sample[o].id&&owner[src]==o&&palette[src]<16u&&palette[src]);if(trace.transparent[o].id)skips++;}
        }else assert(corrected[p]==out[p]);
        if(!corrected[p])corrected[p]=rgb[src];
        corrected[p]&=0xffffffu;
    }
    assert(marked==now);old_count+=old;new_count+=now;skipped_count+=skips;tag_count+=tags;affected+=!!(skips+tags);
    zt_r301_actor_filter_guard(&trace,actors,960,672,vx,vy,mask);
    memcpy(base,corrected,sizeof base);zt_r288_destripe_masked(corrected,768,768,240,mask);
    for(unsigned p=0;p<768u*240u;p++)if(mask[p]){assert(base[p]==corrected[p]);guard_count++;}
    if(preview&&skips+tags>best){
        best=skips+tags;zt_r288_destripe_masked(legacy,768,768,240,oldmask);
        FILE *f=fopen(preview,"wb");assert(f);fprintf(f,"P6\n1536 240\n255\n");
        for(unsigned y=0;y<240;y++)for(unsigned k=0;k<2;k++)for(unsigned x=0;x<768;x++){
            uint32_t c=(k?corrected:legacy)[y*768+x];unsigned char b[3]={(uint8_t)(c>>16),(uint8_t)(c>>8),(uint8_t)c};assert(fwrite(b,1,3,f)==3);
        }
        assert(!fclose(f));
    }
}
int main(int argc,char **argv){
    if(argc!=3&&argc!=4)return 2;
    if(argc==4)preview=argv[3];
    selector=(unsigned)strtoul(argv[2],NULL,16);assert(selector<48u);
    FILE *f=fopen(argv[1],"rb");if(!f)return 2;
    size_t n=fread(rom,1,sizeof rom,f);assert(fgetc(f)==EOF);fclose(f);assert(zt_test_is_exact_retail_rom(rom,n));
    assert(!zt_r164_game_init_boot(&game,rom,n));game.skip_intro_parts=1;
    int st=zt_r158_game_start(&game);
    for(unsigned i=0;i<1800u&&st==ZT_R158_AT_VBLANK&&zt_r165_game_intro_stage(&game)!=5;i++)st=zt_r158_game_vblank(&game,0,0);
    for(unsigned i=0;i<40u&&st==ZT_R158_AT_VBLANK&&!zt_r164_in_gameplay(&game);i++){
        for(unsigned j=0;j<8u&&st==ZT_R158_AT_VBLANK&&!zt_r164_in_gameplay(&game);j++){select_parked();st=zt_r158_game_vblank(&game,0x80,0);}
        for(unsigned j=0;j<60u&&st==ZT_R158_AT_VBLANK&&!zt_r164_in_gameplay(&game);j++){select_parked();st=zt_r158_game_vblank(&game,0,0);}
    }
    assert(st==ZT_R158_AT_VBLANK&&zt_r164_in_gameplay(&game)&&selected&&game.ram[0x28fc]==selector);
    assert(!zt_r208_game_options(&game,0,1));
    assert(!zt_r165_game_set_options(&game,1,1,0,0,0));
    for(unsigned i=0;i<64;i++){unsigned w=((i&7u)<<1)|(((i>>3)&7u)<<5);cram[2*i]=(uint8_t)(w>>8);cram[2*i+1]=(uint8_t)w;}

    unsigned checked=0,exact=0;uint64_t last=0;
    for(unsigned i=0;i<3000u&&checked<90u;i++){
        st=zt_r158_game_vblank(&game,(uint8_t)(i%240u<60u?1u:i%240u<120u?4u:i%240u<180u?1u:8u),0);assert(st==ZT_R158_AT_VBLANK);
        const ZTR208RenderSnapshot *s=zt_r208_displayed_snapshot(&game);
        if(!s||s->serial==last||!s->regs_valid||!(s->ram[2]*256u+s->ram[3]))continue;
        last=s->serial;
        ZTR158Pose p={s->pose[0],s->pose[1],s->pose[2],(int16_t)s->pose[3],s->serial};
        uint8_t before[65536];memcpy(before,game.ram,sizeof before);
        assert(!zt_r206_render_view_trace(&game,&p,raster,actors,&trace));
        assert(!memcmp(before,game.ram,sizeof before));
        assert(!memcmp(raster,s->raster,sizeof raster));exact++;
        if(zt_r208_view_matches(&game))audit301(n);
        checked++;
    }
    zt_r158_game_stop(&game);
    printf("R301 slot=%02x scenes=%u exact=%u VDP_audits=%llu old=%llu new=%llu skipped=%llu restored=%llu foreground=%llu guarded=%llu affected=%llu\n",selector,checked,exact,matched,old_count,new_count,skipped_count,tag_count,foreground_count,guard_count,affected);
    assert(checked==90&&exact==checked);
    return 0;
}
