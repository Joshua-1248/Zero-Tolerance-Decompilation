/* R233: compare actual retail wall trace and VDP ownership with the
 * independent high-resolution compositor. ROM required, not bundled. */
#include "native_window3d_r176.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static uint8_t rom[4u<<20];
static ZTR158Game game;
static ZTR206WallTrace trace;
static uint8_t raster[10240],actors[10240];
static ZTNativeMenuVDP vdp;
static uint16_t owner[320*224];
static uint8_t palette[320*224],under[320*224];
static uint32_t raw[320*224],out[1024*320];
#ifdef R233_COMPARE_BASELINE
static uint32_t old[1024*320];
#define zt_r225_wall_overlay_at r232_wall_overlay_at
extern int zt_r225_wall_overlay_at(const ZTR206WallTrace *,const uint8_t *,const uint8_t *,size_t,const uint8_t *,const uint32_t *,const uint16_t *,const uint8_t *,const uint8_t *,const uint8_t *,unsigned,unsigned,unsigned,unsigned,uint32_t *,size_t,unsigned,ZTR176WindowStats *);
#undef zt_r225_wall_overlay_at
#endif
static uint32_t color(unsigned i){unsigned c=(unsigned)vdp.cram[2u*i]*256u+vdp.cram[2u*i+1u];return 0xff000000u|(((c>>1)&7u)*255u/7u)<<16|(((c>>5)&7u)*255u/7u)<<8|(((c>>9)&7u)*255u/7u);}
int main(int argc,char **argv){
    if(argc!=2)return 2;
    FILE *f=fopen(argv[1],"rb");if(!f)return 2;
    size_t n=fread(rom,1,sizeof rom,f);fclose(f);
    assert(!zt_r164_game_init_boot(&game,rom,n));game.skip_intro_parts=1;
    int st=zt_r158_game_start(&game);
    for(unsigned i=0;i<1800u&&st==ZT_R158_AT_VBLANK&&zt_r165_game_intro_stage(&game)!=5;i++)st=zt_r158_game_vblank(&game,0,0);
    for(unsigned i=0;i<40u&&st==ZT_R158_AT_VBLANK&&!zt_r164_in_gameplay(&game);i++){
        for(unsigned j=0;j<8u&&st==ZT_R158_AT_VBLANK&&!zt_r164_in_gameplay(&game);j++)st=zt_r158_game_vblank(&game,0x80,0);
        for(unsigned j=0;j<60u&&st==ZT_R158_AT_VBLANK&&!zt_r164_in_gameplay(&game);j++)st=zt_r158_game_vblank(&game,0,0);
    }
    assert(st==ZT_R158_AT_VBLANK&&zt_r164_in_gameplay(&game));
    assert(!zt_r208_game_options(&game,0,1));
    unsigned checked=0,exact=0,identity=0,shade_counts[16]={0},shade_other=0;uint64_t last=0,replaced=0,restored=0;
    for(unsigned i=0;i<240u&&checked<40u;i++){
        st=zt_r158_game_vblank(&game,(uint8_t)(i<60u?1u:i<120u?8u:i<180u?1u:4u),0);assert(st==ZT_R158_AT_VBLANK);
        const ZTR208RenderSnapshot *s=zt_r208_displayed_snapshot(&game);
        if(!s||s->serial==last||!s->regs_valid)continue;
        last=s->serial;
        unsigned sem=s->ram[2]*256u+s->ram[3];
        if(!sem)continue;
        ZTR158Pose p={s->pose[0],s->pose[1],s->pose[2],(int16_t)s->pose[3],s->serial};
        uint8_t before[65536];memcpy(before,game.ram,sizeof before);
        int rc=zt_r206_render_view_trace(&game,&p,raster,actors,&trace);
        unsigned diff=0;for(unsigned j=0;j<10240u;j++)diff+=raster[j]!=s->raster[j];
        assert(!rc&&trace.accepted>0);
        assert(!memcmp(before,game.ram,sizeof before));
        assert(sem==s->ram[2]*256u+s->ram[3]);
        vdp=game.vdp;memcpy(vdp.vram+0x20,raster,sizeof raster);
        assert(!zt_r225_vdp_frame_owner(&vdp,raw,owner,palette,under,320,320,224));
        unsigned vx,vy,x0,y0,w,h;
        if(zt_r209_find_view(&vdp,owner,&vx,&vy))continue;
        assert(!zt_r208_window_rect(1280,896,vx,vy,&x0,&y0,&w,&h));
        assert(w==1024&&h==320);
        ZTR176WindowStats stats;
        assert(!zt_r225_wall_overlay_at(&trace,raster,rom,n,vdp.cram,raw,owner,actors,palette,under,1280,896,vx,vy,out,w*h,w,&stats));
        replaced+=stats.replaced_pixels;
        for(unsigned col=0;col<128;col++){
            const ZTR206WallColumn *c=&trace.column[col];if(!c->valid)continue;
            unsigned ident=1;for(unsigned j=0;j<256;j++)if(c->shade[j]!=j){ident=0;break;}
            if(ident)identity++;
            else {
                unsigned k=0;
                for(;k<16;k++)if(!memcmp(c->shade,rom+0x3392u+256u*k,256))break;
                if(k<16)shade_counts[k]++;else shade_other++;
            }
        }
#ifdef R233_COMPARE_BASELINE
        assert(!r232_wall_overlay_at(&trace,raster,rom,n,vdp.cram,raw,owner,actors,palette,under,1280,896,vx,vy,old,w*h,w,NULL));
        for(unsigned y=0;y<h;y++)for(unsigned x=0;x<w;x++){
            unsigned o=y*w+x;if(out[o]==old[o])continue;
            unsigned src=((y+y0)/4u)*320u+(x+x0)/4u;
            assert(!old[o]&&out[o]&&under[src]<64u&&out[o]==color(under[src]));
            assert(owner[src]<10240u&&!actors[owner[src]]&&trace.wall[owner[src]]);
            restored++;
        }
#else
        (void)color;
#endif
        checked++;exact+=!diff;
    }
    zt_r158_game_stop(&game);
    assert(checked==40&&exact==checked&&replaced>0);
    unsigned shaded=0;for(unsigned k=0;k<16;k++)if(shade_counts[k]){
        printf("retail shade table $%04X: %u final columns\n",0x3392u+256u*k,shade_counts[k]);shaded+=shade_counts[k];
    }
    assert(shaded>0&&shade_other==0);
#ifdef R233_COMPARE_BASELINE
    assert(restored>0);
    printf("R233 A/B: %llu finer transparent samples restored vs R232\n",(unsigned long long)restored);
#else
    (void)restored;
#endif
    printf("PASS R233 retail scenes=%u exact_replays=%u overlay_pixels=%llu direct_columns=%u matched_shaded_columns=%u other_shade=%u\n",checked,exact,(unsigned long long)replaced,identity,shaded,shade_other);
    return 0;
}
