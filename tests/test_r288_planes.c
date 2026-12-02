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
static unsigned long long matched,changes,changed_scenes,draws;
static unsigned selector,selected;
static ZTR284Walls pack,plain;
static uint32_t corrected[768*240], before_filter[768*240];
static uint8_t mask[768*240];
static unsigned long long guarded,old_rejected,eligible;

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
    memset(mask,0,sizeof mask);
    unsigned d=zt_r288_plane_draw(&pack,&trace,raster,actors,cram,rgb,owner,palette,960,672,vx,vy,corrected,768u*240u,768,mask),changed=0;
    memcpy(before_filter,corrected,sizeof corrected);
    (void)zt_r288_destripe_masked(corrected,768,768,240,mask);
    unsigned count=0;
    for(unsigned y=0;y<240;y++)for(unsigned x=0;x<768;x++)if(mask[y*768u+x]){
        size_t k=y*768u+x;count++;assert(corrected[k]==before_filter[k]);
        const ZTR284Wall *art=&pack.entries[0];
        unsigned ax=(unsigned)(((double)x+.5)*art->w/768.0),ay=(unsigned)(((double)y+.5-120.0)*art->h/120.0);
        /* Use the same native coordinate transform as production to avoid floating tie rounding. */
        double u=((double)(x+vx*3u)+.5)*320.0/960.0-vx;
        double v=((double)(y+vy*3u)+.5)*224.0/672.0-vy-40.0;
        ax=(unsigned)(u*art->w/256.0);ay=(unsigned)(v*art->h/40.0);
        assert(ax<art->w&&ay<art->h);const uint8_t *p=art->pixels+4u*((size_t)ay*art->w+ax);assert(p[3]==255);
        assert(corrected[k]==((uint32_t)p[0]<<16|(uint32_t)p[1]<<8|p[2]));guarded++;
    }
    assert(count==d);memcpy(corrected,before_filter,sizeof corrected);
    /* Quantify the legacy gate failures when the stripe filter runs first. */
    memcpy(before_filter,out,sizeof out);zt_r265_destripe_rows(before_filter,768,768,240);
    for(unsigned k=0;k<768u*240u;k++)if(mask[k]&&out[k]!=before_filter[k])old_rejected++;
    for(unsigned y=40;y<80;y++)for(unsigned x=0;x<256;x++){
        unsigned o=off(x/2,y),src=(vy+y)*320+vx+x;
        if((id==UINT64_C(0x7431e9e28b44a984)||id==UINT64_C(0x7e7d329b62db9004))&&!trace.wall[o]&&!actors[o]&&!trace.sample[o].id&&!trace.transparent[o].id&&owner[src]==o&&palette[src]<16&&(palette[src]&15))eligible+=9;
    }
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
    assert(pack.count==0); /* freed above */
    assert(guarded&&guarded==draws);
    printf("R288 exact supplied PNG pixels=%llu legacy filter rejection=%llu eligible background=%llu\n",guarded,old_rejected,eligible);
    return 0;
}
