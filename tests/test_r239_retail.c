/* R239: validate original table and direct scaler row addressing against
 * retail raster writes. ROM required, not bundled. */
#include "native_window3d_r176.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static uint8_t rom[4u<<20];
static ZTR158Game game;
static ZTR206WallTrace trace;
static uint8_t raster[10240],actors[10240];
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
    unsigned lanes=0,lane_rows=0,lane_colors=0; unsigned checked=0,exact=0,near=0,pitched=0,old=0,good=0,match=0,unknown=0,bad=0,centered=0,centered_exact=0,centered_unknown=0;uint64_t last=0;
    for(unsigned i=0;i<600u&&checked<60u;i++){
        st=zt_r158_game_vblank(&game,(uint8_t)(i<240u?1u:i<360u?8u:i<480u?1u:4u),0);assert(st==ZT_R158_AT_VBLANK);
        const ZTR208RenderSnapshot *s=zt_r208_displayed_snapshot(&game);
        if(!s||s->serial==last||!s->regs_valid||!(s->ram[2]*256u+s->ram[3]))continue;
        last=s->serial;
        ZTR158Pose p={s->pose[0],s->pose[1],s->pose[2],(int16_t)s->pose[3],s->serial};
        for(unsigned variant=0;variant<3;variant++){
            p.vertical=variant==0?(int16_t)s->pose[3]:variant==1?16:-16;
            uint8_t before[65536];memcpy(before,game.ram,sizeof before);
            assert(!zt_r206_render_view_trace(&game,&p,raster,actors,&trace));
            assert(!memcmp(before,game.ram,sizeof before));
            if(!variant){assert(!memcmp(raster,s->raster,sizeof raster));exact++;}
            for(unsigned col=0;col<128;col++){
                const ZTR206WallColumn *c=&trace.column[col];if(!c->valid)continue;
                double u,h,t;zt_r234_project_wall(&trace,col,0,&u,&h,&t);
                unsigned pair=c->u256/256u;
                for(unsigned y=0;y<80;y++){
                    unsigned o=80u*(col&~3u)+(col&3u)+4u*y;
                    if(!trace.wall[o]||actors[o])continue;
                    if(c->direct_row[y])for(unsigned lane=0;lane<2;lane++){
                        double lu,lh,lt;zt_r234_project_wall(&trace,col,lane?.25:-.25,&lu,&lh,&lt);
                        lanes++;
                        if(lu<0||lu>=128||lh<1)continue;
                        double lv=zt_r237_wall_v(c,y+.5,lh,lt);
                        if(lv<0||lv>=64)continue;
                        unsigned tx=(unsigned)lu,ty=(unsigned)lv;
                        lane_rows+=ty==c->direct_row[y]-1u&&tx==pair*2u+lane;
                        unsigned tex=c->tex[(tx/32u)*2u+ty/32u];if(tex>=255u)continue;
                        unsigned packed=c->shade[rom[0x12ef26u+tex*512u+(tx%32u/2u)*32u+ty%32u]];
                        lane_colors+=(lane?packed&15u:packed>>4)==(lane?raster[o]&15u:raster[o]>>4);
                    }
                    if(c->scaler_height){
                        centered++;
                        if(!c->direct_row[y]){centered_unknown++;continue;}
                        unsigned row=c->direct_row[y]-1u;
                        double v=zt_r237_wall_v(c,y+.5,h,t);
                        unsigned tex=c->tex[(pair/16u)*2u+row/32u];assert(tex<255u);
                        unsigned expected=c->shade[rom[0x12ef26u+tex*512u+(pair%16u)*32u+row%32u]];
                        centered_exact+=v>=0&&v<64&&(unsigned)v==row&&expected==raster[o];
                        continue;
                    }
                    if(!c->direct_row[y]){unknown++;continue;}
                    unsigned row=c->direct_row[y]-1u;
                    unsigned tex=c->tex[(pair/16u)*2u+row/32u];assert(tex<255u);
                    unsigned expected=c->shade[rom[0x12ef26u+tex*512u+(pair%16u)*32u+row%32u]];
                    bad+=expected!=raster[o];
                    double v=(y+.5-t)*64/h,r=zt_r237_wall_v(c,y+.5,h,t);
                    old+=v>=0&&v<64&&(unsigned)v==row;
                    good+=r>=0&&r<64&&(unsigned)r==row;
                    if(r>=0&&r<64){unsigned ty=(unsigned)r,tt=c->tex[(pair/16u)*2u+ty/32u];if(tt<255)match+=c->shade[rom[0x12ef26u+tt*512u+(pair%16u)*32u+ty%32u]]==raster[o];}
                    if(c->pitch||c->offset)pitched++;else near++;
                }
            }
        }
        checked++;
    }
    zt_r158_game_stop(&game);
    printf("R238 scenes=%u exact=%u near=%u pitched=%u old=%u anchored=%u palette=%u bad=%u unknown=%u centered=%u centered_exact=%u centered_unknown=%u\n",checked,exact,near,pitched,old,good,match,bad,unknown,centered,centered_exact,centered_unknown);
    assert(checked==60&&exact==checked&&unknown==0&&near+pitched>0&&!bad&&good==near+pitched&&match==good);
    printf("R239 native lane centers=%u exact source=%u exact palette=%u\n",lanes,lane_rows,lane_colors);
    assert(lanes>0&&lane_rows==lanes&&lane_colors==lanes);
    assert(old<good);
    assert(centered_unknown==0&&centered_exact==centered);
    return 0;
}
