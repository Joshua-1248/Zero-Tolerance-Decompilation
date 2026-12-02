/* R236: compare actual retail wall trace and VDP ownership with the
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
/* R235: compare actual scene contents across optimization profiles, not
 * only the aggregate match counters. FNV-1a is a diagnostic fingerprint. */
static uint64_t fingerprint(uint64_t hash,const void *data,size_t size){
    const unsigned char *p=data;
    while(size--){hash^=*p++;hash*=UINT64_C(1099511628211);}
    return hash;
}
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
    unsigned lanes=0,lane_match=0,coord_match=0; unsigned total[2]={0},match[2][4]={{0}}; unsigned checked=0,exact=0,identity=0,shade_counts[16]={0},shade_other=0;uint64_t last=0,replaced=0;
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
        if(getenv("ZT_R235_FINGERPRINT")){
            uint64_t rh=fingerprint(UINT64_C(14695981039346656037),raster,sizeof raster);
            uint64_t oh=fingerprint(UINT64_C(14695981039346656037),out,(size_t)w*h*sizeof(*out));
            printf("R235 scene %u: raster=%016llx overlay=%016llx\n",checked,(unsigned long long)rh,(unsigned long long)oh);
        }
        for(unsigned col=0;col<128;col++){
            const ZTR206WallColumn *c=&trace.column[col];if(!c->valid)continue;
            unsigned ident=1;for(unsigned j=0;j<256;j++)if(c->shade[j]!=j){ident=0;break;}
            if(ident)identity++;
            for(unsigned y=0;y<80;y++){
                unsigned o=80u*(col&~3u)+(col&3u)+4u*y;
                if(!trace.wall[o]||actors[o])continue;
                unsigned tx=(c->u256/256u)*2u;
                double u,projected,top_unused;zt_r234_project_wall(&trace,col,0,&u,&projected,&top_unused);
                double hh[4]={c->height256/256.0,(double)(c->height256/256u),(double)((c->height256/256u)&~1u),projected};
                total[ident]++;
                double vv0=(y+.5-top_unused)*64/projected;
                if(vv0>=0&&vv0<64){
                    unsigned ty=(unsigned)vv0;
                    for(unsigned lane=0;lane<2;lane++){
                        double uu,hh0,tt0;
                        zt_r234_project_wall(&trace,col,lane?.25:-.25,&uu,&hh0,&tt0);
                        lanes++;
                        if(uu<0||uu>=128)continue;
                        unsigned ux=(unsigned)uu;
                        coord_match+=ux==tx+lane;
                        unsigned tex=c->tex[(ux/32u)*2u+ty/32u];if(tex>=255)continue;
                        unsigned pair=c->shade[rom[0x12ef26u+tex*512u+(ux%32u/2u)*32u+ty%32u]];
                        lane_match+=((ux&1u)?pair&15u:pair>>4)==(lane?raster[o]&15u:raster[o]>>4);
                    }
                }
                for(unsigned k=0;k<4;k++){
                    if(hh[k]<1)continue;
                    double top=40-hh[k]/2+(hh[k]*c->pitch+c->offset)/64.0;
                    double vv=(y+.5-top)*64/hh[k];
                    if(vv<0||vv>=64)continue;
                    unsigned ty=(unsigned)vv,tex=c->tex[(tx/32u)*2u+ty/32u];
                    if(tex>=255)continue;
                    unsigned pair=c->shade[rom[0x12ef26u+tex*512u+(tx%32u/2u)*32u+ty%32u]];
                    match[ident][k]+=pair==raster[o];
                }
            }
            if(ident){}
            else {
                unsigned k=0;
                for(;k<16;k++)if(!memcmp(c->shade,rom+0x3392u+256u*k,256))break;
                if(k<16)shade_counts[k]++;else shade_other++;
            }
        }
        checked++;exact+=!diff;
    }
    zt_r158_game_stop(&game); for(unsigned i=0;i<2;i++)printf("AUDIT direct=%u total=%u continuous=%u integer=%u even=%u observed=%u\n",i,total[i],match[i][0],match[i][1],match[i][2],match[i][3]);
    assert(match[0][3]==total[0]&&match[1][3]==total[1]);
    assert(match[0][3]+match[1][3]>match[0][0]+match[1][0]);
    assert(checked==40&&exact==checked&&replaced>0);
    unsigned shaded=0;for(unsigned k=0;k<16;k++)if(shade_counts[k]){
        printf("retail shade table $%04X: %u final columns\n",0x3392u+256u*k,shade_counts[k]);shaded+=shade_counts[k];
    }
    assert(shaded>0&&shade_other==0);
    printf("R236 horizontal audit lanes=%u coordinate_matches=%u palette_matches=%u\n",lanes,coord_match,lane_match);
    if(getenv("ZT_R236_REQUIRE_EXACT"))assert(lanes&&coord_match==lanes&&lane_match==lanes);
    printf("PASS R234 retail scenes=%u exact_replays=%u overlay_pixels=%llu direct_columns=%u matched_shaded_columns=%u other_shade=%u\n",checked,exact,(unsigned long long)replaced,identity,shaded,shade_other);
    return 0;
}
