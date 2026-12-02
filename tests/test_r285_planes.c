/* R272: compare enhanced wall compositors on matching retail snapshots
 * using actual VDP ownership and lower-layer metadata. */
#include "native_world_hd_r281.h"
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
static unsigned long long matched,changes,changed_scenes,draws;
static unsigned selector,selected;
static ZTR284Walls pack,plain;
static uint32_t corrected[768*240];

static void select_parked(void){unsigned sp=game.cpu.a[7]&65535u;for(unsigned p=sp;p<65532u&&p<sp+160u;p+=2)if(game.ram[p]==0&&game.ram[p+1]==0&&game.ram[p+2]==0x0e&&game.ram[p+3]==0x10){game.ram[0x28fc]=(uint8_t)selector;selected=1;return;}}
static unsigned off(unsigned col,unsigned row){return 80u*(col&~3u)+(col&3u)+4u*row;}
static void audit281(size_t n){
    memcpy(cram,game.vdp.cram,sizeof cram);
    if(zt_r225_vdp_frame_owner(&game.vdp,rgb,owner,palette,under,320,320,224))return;
    unsigned vx,vy;
    if(zt_r209_find_view(&game.vdp,owner,&vx,&vy))return;
    matched++;
    uint64_t id;const uint8_t *a,*b;
    if(zt_r285_plane_key(&trace,&id,&a,&b))return;
    if(!pack.count){
        printf("PATTERN %016llx slot=%02x a=",(unsigned long long)id,selector);
        for(unsigned j=0;j<80;j++)printf("%02x",a[j]);
        printf(" b=");for(unsigned j=0;j<80;j++)printf("%02x",b[j]);
        printf(" cram=");for(unsigned j=0;j<128;j++)printf("%02x",cram[j]);
        unsigned banks[4]={0};for(unsigned y=0;y<80;y++)for(unsigned x=0;x<256;x++){
            unsigned o=off(x/2,y),src=(vy+y)*320+vx+x;
            if(!trace.wall[o]&&!actors[o]&&owner[src]==o&&palette[src]<64&&(palette[src]&15))banks[palette[src]>>4]++;
        }
        unsigned phase[4]={0};for(unsigned x=0;x<128;x++)if(trace.column[x].background_flags==3u)phase[(x&1u)*2u+(trace.column[x].background_base==0x6276u)]++;
        printf(" banks=%u,%u,%u,%u phase=%u,%u,%u,%u\n",banks[0],banks[1],banks[2],banks[3],phase[0],phase[1],phase[2],phase[3]);return;
    }
    for(unsigned y=0;y<240;y++)for(unsigned x=0;x<768;x++)out[y*768u+x]=rgb[(vy+y/3u)*320u+vx+x/3u]&0xffffffu;
    memcpy(corrected,out,sizeof out);
    assert(!zt_r285_plane_draw(&plain,&trace,raster,actors,cram,rgb,owner,palette,960,672,vx,vy,corrected,768u*240u,768));
    assert(!memcmp(out,corrected,sizeof out));
    unsigned d=zt_r285_plane_draw(&pack,&trace,raster,actors,cram,rgb,owner,palette,960,672,vx,vy,corrected,768u*240u,768),changed=0;
    for(unsigned y=0;y<240;y++)for(unsigned x=0;x<768;x++){
        unsigned p=y*768u+x,o=off(x/6u,y/3u),src=(vy+y/3u)*320u+vx+x/3u;
        if(out[p]!=corrected[p]){
            assert(!trace.wall[o]&&!trace.sample[o].id&&!actors[o]&&!trace.transparent[o].id&&owner[src]==o&&palette[src]<64u&&(palette[src]&15u));
            changes++;changed++;
        }
    }
    assert(changed<=d);draws+=d;changed_scenes+=!!changed;
    (void)n;
}
int main(int argc,char **argv){
    if(argc!=5)return 2;
    assert(!zt_r285_plane_load(&plain,argv[3])&&!plain.count);assert(!zt_r285_plane_load(&pack,argv[4]));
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
    for(unsigned i=0;i<3000u&&checked<30u;i++){
        st=zt_r158_game_vblank(&game,(uint8_t)(i%240u<60u?1u:i%240u<120u?4u:i%240u<180u?1u:8u),0);assert(st==ZT_R158_AT_VBLANK);
        const ZTR208RenderSnapshot *s=zt_r208_displayed_snapshot(&game);
        if(!s||s->serial==last||!s->regs_valid||!(s->ram[2]*256u+s->ram[3]))continue;
        last=s->serial;
        ZTR158Pose p={s->pose[0],s->pose[1],s->pose[2],(int16_t)s->pose[3],s->serial};
        uint8_t before[65536];memcpy(before,game.ram,sizeof before);
        assert(!zt_r206_render_view_trace(&game,&p,raster,actors,&trace));
        assert(!memcmp(before,game.ram,sizeof before));
        assert(!memcmp(raster,s->raster,sizeof raster));exact++;
        if(zt_r208_view_matches(&game))audit281(n);
        checked++;
    }
    zt_r158_game_stop(&game);
    printf("R285 slot=%02x scenes=%u exact=%u VDP_audits=%llu writes=%llu changed=%llu changed_scenes=%llu assets=%u\n",selector,checked,exact,matched,draws,changes,changed_scenes,pack.count);
    zt_r284_wall_free(&pack);zt_r284_wall_free(&plain);
    assert(checked==30&&exact==checked);
    return 0;
}
