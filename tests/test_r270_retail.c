/* R270: compare enhanced actor compositors on matching retail snapshots
 * using actual VDP ownership and lower-layer metadata. */
#include "native_window3d_r176.h"
#include <assert.h>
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
static unsigned long long matched,candidates,changes;
static unsigned selector,selected;
static uint32_t corrected[768*240];

static void select_parked(void){unsigned sp=game.cpu.a[7]&65535u;for(unsigned p=sp;p<65532u&&p<sp+160u;p+=2)if(game.ram[p]==0&&game.ram[p+1]==0&&game.ram[p+2]==0x0e&&game.ram[p+3]==0x10){game.ram[0x28fc]=(uint8_t)selector;selected=1;return;}}
static unsigned off(unsigned col,unsigned row){return 80u*(col&~3u)+(col&3u)+4u*row;}
static uint32_t color(unsigned i){unsigned w=(unsigned)cram[i*2u]*256u+cram[i*2u+1u];return 0xff000000u|(((w>>1)&7u)*255u/7u)<<16|(((w>>5)&7u)*255u/7u)<<8|(((w>>9)&7u)*255u/7u);}
static void audit270(size_t n){
    memcpy(cram,game.vdp.cram,sizeof cram);
    if(zt_r225_vdp_frame_owner(&game.vdp,rgb,owner,palette,under,320,320,224))return;
    unsigned vx,vy;
    if(zt_r209_find_view(&game.vdp,owner,&vx,&vy))return;
    matched++;
    memset(out,0,sizeof out);memset(corrected,0,sizeof corrected);
    unsigned changed;
    assert(!zt_r267_actor_overlay_at(&trace,raster,rom,n,cram,rgb,owner,actors,palette,under,960,672,vx,vy,out,768u*240u,768,&changed));
    assert(!zt_r270_actor_overlay_at(&trace,raster,rom,n,cram,rgb,owner,actors,palette,under,960,672,vx,vy,corrected,768u*240u,768,&changed));
    for(unsigned y=0;y<80;y++)for(unsigned x=0;x<256;x++){
        unsigned o=off(x/2,y),src=(vy+y)*320u+vx+x;const ZTR207ActorSample *a=&trace.sample[o];
        unsigned hi=a->value>>4,lo=a->value&15u,ci=(x&1u)?lo:hi;
        if(a->id&&(!hi!=!lo)&&a->under_valid==1u&&!a->under&&
           !trace.wall[o]&&actors[o]==1u&&owner[src]==(ci?o:(ZT_R221_BACKGROUND_OWNER|o)))candidates++;
        for(unsigned dy=0;dy<3;dy++)for(unsigned dx=0;dx<3;dx++){
            unsigned p=(y*3u+dy)*768u+x*3u+dx;
            if(out[p]==corrected[p])continue;
            assert(a->id&&(!hi!=!lo)&&a->under_valid==1u&&!a->under&&!trace.wall[o]&&actors[o]==1u);
            assert(owner[src]==(ci?o:(ZT_R221_BACKGROUND_OWNER|o))&&under[src]<64u);
            unsigned bank=ci?(palette[src]&48u):(palette[src]>>6u)*16u;
            assert(!corrected[p]||corrected[p]==color(bank|(hi?hi:lo))||corrected[p]==color(under[src]));
            changes++;
        }
    }
}
int main(int argc,char **argv){
    if(argc!=3)return 2;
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
    for(unsigned i=0;i<64;i++){unsigned w=((i&7u)<<1)|(((i>>3)&7u)<<5);cram[2*i]=(uint8_t)(w>>8);cram[2*i+1]=(uint8_t)w;}

    unsigned checked=0,exact=0;uint64_t last=0;
    for(unsigned i=0;i<1000u&&checked<30u;i++){
        st=zt_r158_game_vblank(&game,(uint8_t)(i<40u?1u:i<80u?8u:i<120u?1u:4u),0);assert(st==ZT_R158_AT_VBLANK);
        const ZTR208RenderSnapshot *s=zt_r208_displayed_snapshot(&game);
        if(!s||s->serial==last||!s->regs_valid||!(s->ram[2]*256u+s->ram[3]))continue;
        last=s->serial;
        ZTR158Pose p={s->pose[0],s->pose[1],s->pose[2],(int16_t)s->pose[3],s->serial};
        uint8_t before[65536];memcpy(before,game.ram,sizeof before);
        assert(!zt_r206_render_view_trace(&game,&p,raster,actors,&trace));
        assert(!memcmp(before,game.ram,sizeof before));
        assert(!memcmp(raster,s->raster,sizeof raster));exact++;
        if(trace.actor_stores&&zt_r208_view_matches(&game))audit270(n);
        checked++;
    }
    zt_r158_game_stop(&game);
    printf("R270 slot=%02x scenes=%u exact=%u VDP_audits=%llu candidate_cells=%llu changed=%llu\n",selector,checked,exact,matched,candidates,changes);
    assert(checked==30&&exact==checked);
    return 0;
}
