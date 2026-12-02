/* R242: compare production actor compositor at native pixel centers against
 * original retail packed actor writes. Ownership is a diagnostic fixture. */
#include "native_window3d_r176.h"
#include <assert.h>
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
static unsigned long long count,correct,mirrored,foreign,skipped,expanded;
static unsigned off(unsigned col,unsigned row){return 80u*(col&~3u)+(col&3u)+4u*row;}
static uint32_t color(unsigned i){unsigned w=(unsigned)cram[i*2u]*256u+cram[i*2u+1u];return 0xff000000u|(((w>>1)&7u)*255u/7u)<<16|(((w>>5)&7u)*255u/7u)<<8|(((w>>9)&7u)*255u/7u);}
static void audit(size_t n){
    memset(owner,255,sizeof owner);memset(palette,255,sizeof palette);memset(under,255,sizeof under);memset(out,0,sizeof out);
    for(unsigned y=0;y<80;y++)for(unsigned x=0;x<256;x++){
        unsigned o=off(x/2,y),src=(53+y)*320u+32+x;
        const ZTR207ActorSample *s=&trace.sample[o];
        unsigned ci=(x&1u)?raster[o]&15u:raster[o]>>4;
        if(!s->id&&trace.transparent[o].id&&!actors[o]){
            const ZTR207ActorSample *z=&trace.transparent[o];
            assert(z->id<=trace.actor_count&&z->value==raster[o]&&z->source<512u);
            assert(!rom[trace.actors[z->id-1u].art+z->source]);
            rgb[src]=color(ci);palette[src]=(uint8_t)ci;
            owner[src]=(uint16_t)(ci?o:(ZT_R221_BACKGROUND_OWNER|o));
            continue;
        }
        if(!s->id||s->value!=raster[o]||(actors[o]&2u))continue;
        if(!ci)continue;
        rgb[src]=color(ci);palette[src]=(uint8_t)ci;owner[src]=(uint16_t)o;
        if((x+y)%23u==0u)owner[src]=UINT16_MAX;
    }
    unsigned changed=0;
    assert(!zt_r227_actor_overlay_at(&trace,raster,rom,n,cram,rgb,owner,actors,palette,under,960,672,32,53,out,768u*240u,768,&changed));
    for(unsigned y=0;y<80;y++)for(unsigned x=0;x<256;x++){
        unsigned o=off(x/2,y),src=(53+y)*320u+32+x;
        const ZTR207ActorSample *s=&trace.sample[o];
        if(!s->id&&trace.transparent[o].id&&!actors[o]){
            if(owner[src]!=UINT16_MAX){
                assert(!out[(y*3u+1u)*768u+x*3u+1u]);skipped++;
                for(unsigned dy=0;dy<3;dy++)for(unsigned dx=0;dx<3;dx++)
                    if(out[(y*3u+dy)*768u+x*3u+dx])expanded++;
            }
            continue;
        }
        if(!s->id||s->value!=raster[o]||(actors[o]&2u))continue;
        unsigned ci=(x&1u)?raster[o]&15u:raster[o]>>4;
        if(!ci)continue;
        uint32_t got=out[(y*3u+1u)*768u+x*3u+1u];
        if(owner[src]==UINT16_MAX){assert(!got);foreign++;continue;}
        count++;correct+=got==rgb[src];mirrored+=trace.actors[s->id-1].flip!=0;
    }
}
static void synthetic_mirrored(void){
    memset(&trace,0,sizeof trace);memset(actors,0,sizeof actors);memset(raster,0,sizeof raster);
    const unsigned art=0x30000u,shade=0x31000u;
    uint8_t backup[768];memcpy(backup,rom+art,512);memcpy(backup+512,rom+shade,256);
    for(unsigned i=0;i<256;i++)rom[shade+i]=(uint8_t)((i<<4)|(i>>4));
    for(unsigned x=0;x<16;x++)for(unsigned y=0;y<32;y++)rom[art+x*32u+y]=(uint8_t)(((x+y)%15u+1u)*16u+((x+y+7u)%15u+1u));
    trace.actor_count=1;trace.actors[0]=(ZTR207Actor){art,50,15,7,9,100,1};
    for(unsigned c=50;c<57;c++)for(unsigned y=15;y<24;y++){
        unsigned o=off(c,y),source=(15u-2u*(c-50u))*32u+3u*(y-15u),v=rom[shade+rom[art+source]];
        trace.sample[o]=(ZTR207ActorSample){shade,1,(uint16_t)source,(uint8_t)v,0,0};raster[o]=(uint8_t)v;actors[o]=1;trace.actor_stores++;
    }
    audit(sizeof rom);assert(count>100&&mirrored==count&&foreign>0&&correct==count);
    printf("PASS R242 synthetic mirrored actor: %llu/%llu native centers; %llu foreground guards\n",correct,count,foreign);
    memcpy(rom+art,backup,512);memcpy(rom+shade,backup+512,256);count=correct=mirrored=foreign=0;
}
int main(int argc,char **argv){
    if(argc<2||argc>3)return 2;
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
    for(unsigned i=0;i<64;i++){unsigned w=((i&7u)<<1)|(((i>>3)&7u)<<5);cram[2*i]=(uint8_t)(w>>8);cram[2*i+1]=(uint8_t)w;}
    if(argc==2)synthetic_mirrored();
    unsigned checked=0,exact=0;uint64_t last=0;
    for(unsigned i=0;i<1000u&&checked<100u;i++){
        st=zt_r158_game_vblank(&game,(uint8_t)(i<240u?1u:i<360u?8u:i<480u?1u:4u),0);assert(st==ZT_R158_AT_VBLANK);
        const ZTR208RenderSnapshot *s=zt_r208_displayed_snapshot(&game);
        if(!s||s->serial==last||!s->regs_valid||!(s->ram[2]*256u+s->ram[3]))continue;
        last=s->serial;
        ZTR158Pose p={s->pose[0],s->pose[1],s->pose[2],(int16_t)s->pose[3],s->serial};
        uint8_t before[65536];memcpy(before,game.ram,sizeof before);
        assert(!zt_r206_render_view_trace(&game,&p,raster,actors,&trace));
        assert(!memcmp(before,game.ram,sizeof before));
        assert(!memcmp(raster,s->raster,sizeof raster));exact++;
        if(trace.actor_stores)audit(n);
        checked++;
    }
    zt_r158_game_stop(&game);
    printf("R242 retail scenes=%u exact=%u opaque actor native centers=%llu exact=%llu mirrored=%llu protected=%llu\n",checked,exact,count,correct,mirrored,foreign);
    printf("R246 depth-approved skipped native centers=%llu; expanded host samples=%llu\n",skipped,expanded);
    assert(checked==100&&exact==checked&&count>0&&foreign>0);
    if(argc==2)assert(skipped>0);
    if(argc==2)assert(correct==count);else assert(correct<count);
    return 0;
}
