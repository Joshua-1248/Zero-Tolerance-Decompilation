/* R242: compare production actor compositor at native pixel centers against
 * original retail packed actor writes. Ownership is a diagnostic fixture. */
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
static unsigned long long count,correct,mirrored,foreign,skipped,expanded,overlap,double_skips;
static unsigned selector,selected;
static uint32_t corrected[768*240];
static unsigned long long corrected_pixels,eligible_pixels,affected_scenes;
static void select_parked(void){unsigned sp=game.cpu.a[7]&65535u;for(unsigned p=sp;p<65532u&&p<sp+160u;p+=2)if(game.ram[p]==0&&game.ram[p+1]==0&&game.ram[p+2]==0x0e&&game.ram[p+3]==0x10){game.ram[0x28fc]=(uint8_t)selector;selected=1;return;}}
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
    for(unsigned o=0;o<10240u;o++){
        const ZTR207ActorSample *z=&trace.transparent[o],*p=&trace.transparent_prior[o];
        if(!p->id||!z->id||z->value!=raster[o]||(actors[o]&2u))continue;
        assert(p->id<z->id&&z->id<=trace.actor_count&&p->value==z->value&&p->source<512u);
        assert(!rom[trace.actors[p->id-1u].art+p->source]);
        assert(!trace.sample[o].id||p->id>trace.sample[o].id);
        double_skips++;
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
        const ZTR207ActorSample *z=&trace.transparent[o];
        if(z->id){assert(z->id>s->id&&z->id<=trace.actor_count&&z->value==raster[o]&&z->source<512u);assert(!rom[trace.actors[z->id-1u].art+z->source]);overlap++;}
    }
    memset(corrected,0,sizeof corrected);
    assert(!zt_r267_actor_overlay_at(&trace,raster,rom,n,cram,rgb,owner,actors,palette,under,960,672,32,53,corrected,768u*240u,768,&changed));
    unsigned diff=0;
    for(unsigned y=0;y<240;y++)for(unsigned x=0;x<768;x++){
        unsigned src=(53+y/3u)*320u+32+x/3u,o=off(x/6u,y/3u);
        const ZTR207ActorSample *a=&trace.sample[o];
        unsigned p=y*768u+x;
        if(owner[src]==o&&a->id&&(a->value>>4)&&(a->value&15u))eligible_pixels++;
        if(corrected[p]==out[p])continue;
        assert(owner[src]==o&&a->id&&!(actors[o]&2u)&&(a->value>>4)&&(a->value&15u));
        assert(corrected[p]);diff++;
    }
    corrected_pixels+=diff;affected_scenes+=diff!=0;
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
    memcpy(rom+art,backup,512);memcpy(rom+shade,backup+512,256);count=correct=mirrored=foreign=0;corrected_pixels=eligible_pixels=affected_scenes=0;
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
    synthetic_mirrored();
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
        if(trace.actor_stores)audit(n);
        checked++;
    }
    zt_r158_game_stop(&game);
    printf("R247 slot=%02x scenes=%u exact=%u opaque=%llu correct=%llu mirrored=%llu protected=%llu skipped=%llu expanded=%llu overlap=%llu double_skips=%llu\n",selector,checked,exact,count,correct,mirrored,foreign,skipped,expanded,overlap,double_skips);
    printf("R267 slot=%02x changed=%llu eligible=%llu affected_scenes=%llu\n",selector,corrected_pixels,eligible_pixels,affected_scenes);
    assert(checked==30&&exact==checked&&correct==count);
    return 0;
}
