#include "native_world_hd_r281.h"
#include "retail_rom_check.h"
#include "native_destripe_r265.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static uint8_t rom[4u<<20],raster[10240],actors[10240],cram[128];
static ZTR158Game game; static ZTR206WallTrace trace;
static uint32_t rgb[320*224],out[768*240],before[768*240],smooth[768*240];
static uint16_t owner[320*224];static uint8_t palette[320*224],under[320*224],mask[768*240];
static unsigned off(unsigned col,unsigned row){return 80u*(col&~3u)+(col&3u)+4u*row;}
static unsigned long long writes,pixelchanges,eligible;static unsigned hit,matched;
static void audit(void){
    unsigned vx,vy;memcpy(cram,game.vdp.cram,sizeof cram);
    assert(!zt_r225_vdp_frame_owner(&game.vdp,rgb,owner,palette,under,320,320,224));
    if(zt_r209_find_view(&game.vdp,owner,&vx,&vy))return;
    matched++;
    for(unsigned y=0;y<240;y++)for(unsigned x=0;x<768;x++)before[y*768u+x]=rgb[(vy+y/3u)*320u+vx+x/3u]&0xffffffu;
    memcpy(out,before,sizeof out);memset(mask,0,sizeof mask);
    unsigned n=zt_r290_smooth_background(&trace,raster,actors,cram,rgb,owner,palette,960,672,vx,vy,out,768u*240u,768,mask);
    memcpy(smooth,out,sizeof smooth);unsigned count=0;
    (void)zt_r288_destripe_masked(out,768,768,240,mask);
    for(unsigned y=0;y<240;y++)for(unsigned x=0;x<768;x++){
        unsigned p=y*768u+x,ny=y/3u,nx=x/3u,o=off(nx/2u,ny),src=(vy+ny)*320u+vx+nx;
        unsigned ci=nx&1u?raster[o]&15u:raster[o]>>4;
        unsigned bank=trace.gradient_source[o];
        int valid=trace.gradient_valid&&bank&&bank<=2u&&!trace.wall[o]&&!actors[o]&&!trace.sample[o].id&&!trace.transparent[o].id&&owner[src]==o&&palette[src]<16u&&ci&&ci==palette[src]&&trace.gradient_tables[(bank-1u)*80u+ny]==raster[o];
        eligible+=!!valid;
        if(mask[p]){assert(valid);assert(out[p]==smooth[p]);count++;}
        if(smooth[p]!=before[p]){assert(mask[p]);pixelchanges++;}
    }
    assert(n==count);writes+=n;hit+=!!n;
}
static unsigned selector,selected;
static void select_parked(void){unsigned sp=game.cpu.a[7]&65535u;for(unsigned p=sp;p<65532u&&p<sp+160u;p+=2)if(game.ram[p]==0&&game.ram[p+1]==0&&game.ram[p+2]==0x0e&&game.ram[p+3]==0x10){game.ram[0x28fc]=(uint8_t)selector;selected=1;return;}}
int main(int argc,char **argv){
    if(argc!=2)return 2;

    selector=0;assert(selector<48u);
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

    uint64_t last=0; unsigned total=0;
    for(unsigned phase=0;phase<5;phase++){
      writes=pixelchanges=eligible=0;hit=matched=0;
      unsigned checked=0,keys=0,changed=0,exact=0; int min=32767,max=-32768;
      for(unsigned i=0;i<180;i++){
        ZTR160Motion m={.enabled=1,.forward=phase==4?32767:0,.jump=phase==1&&i<30,.crouch=phase==2};
        assert(!zt_r158_game_modern_set(&game,&m));
        st=zt_r158_game_vblank(&game,0,0); assert(st==ZT_R158_AT_VBLANK);
        const ZTR208RenderSnapshot *s=zt_r208_displayed_snapshot(&game);
        if(!s||s->serial==last||!s->regs_valid||!(s->ram[2]*256u+s->ram[3]))continue;
        last=s->serial; ZTR158Pose pose={s->pose[0],s->pose[1],s->pose[2],(int16_t)s->pose[3],s->serial};
        assert(!zt_r206_render_view_trace(&game,&pose,raster,actors,&trace)); exact+=!memcmp(raster,s->raster,sizeof raster);
        unsigned ptr=((unsigned)s->ram[0xeae]<<24)|((unsigned)s->ram[0xeaf]<<16)|((unsigned)s->ram[0xeb0]<<8)|s->ram[0xeb1];ptr&=0xffffff;
        uint64_t id=0; const uint8_t *a,*b; int key=zt_r285_plane_key(&trace,&id,&a,&b);keys+=!key;
        int diff=ptr+160<=n?memcmp(s->ram+0x6226,rom+ptr,160)!=0:-1; changed+=diff==1;
        if(pose.vertical<min)min=pose.vertical;
        if(pose.vertical>max)max=pose.vertical;
        if(zt_r208_view_matches(&game))audit();
        checked++;
      }
      assert(writes==eligible);
      printf("SUMMARY phase=%u frames=%u exact=%u keys=%u ram_changed=%u height_min=%d height_max=%d matched=%u smoothed=%u writes=%llu eligible=%llu\n",phase,checked,exact,keys,changed,min,max,matched,hit,writes,eligible); fflush(stdout);total+=checked;
    }
    zt_r158_game_stop(&game);return total?0:1;
}
