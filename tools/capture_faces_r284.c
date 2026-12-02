/* R281: record distinct original art addresses and captured palette metadata. */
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
static uint32_t rgb[320*224];
static uint16_t owner[320*224];
static uint8_t palette[320*224],under[320*224],cram[128];
static unsigned long long matched;
static unsigned selector,selected;
static int extended;


static void select_parked(void){unsigned sp=game.cpu.a[7]&65535u;for(unsigned p=sp;p<65532u&&p<sp+160u;p+=2)if(game.ram[p]==0&&game.ram[p+1]==0&&game.ram[p+2]==0x0e&&game.ram[p+3]==0x10){game.ram[0x28fc]=(uint8_t)selector;selected=1;return;}}
static unsigned off(unsigned col,unsigned row){return 80u*(col&~3u)+(col&3u)+4u*row;}
static void audit281(size_t n){
    memcpy(cram,game.vdp.cram,sizeof cram);
    if(zt_r225_vdp_frame_owner(&game.vdp,rgb,owner,palette,under,320,320,224))return;
    unsigned vx,vy;
    if(zt_r209_find_view(&game.vdp,owner,&vx,&vy))return;
    matched++;
    static uint64_t seen_face[4096]; static unsigned nf;
    for(unsigned y=0;y<80;y++)for(unsigned x=0;x<256;x++){
        unsigned o=off(x/2,y),src=(vy+y)*320+vx+x;
        const ZTR206WallColumn *c=&trace.column[x/2];
        if(!c->valid||!trace.wall[o]||actors[o]||owner[src]!=o||palette[src]>=64||!(palette[src]&15))continue;
        uint64_t key=0; unsigned j; for(j=0;j<8;j++){if(c->tex[j]>=255)break;key=(key<<8)|c->tex[j];} if(j!=8)continue;
        for(j=0;j<nf&&seen_face[j]!=key;j++){} if(j<nf||nf==4096)continue;seen_face[nf++]=key;
        printf("FACE %016llx bank=%u cram=",(unsigned long long)key,palette[src]>>4);
        for(j=0;j<128;j++)printf("%02x",cram[j]);
        puts("");
    }

    static unsigned seen[4096], count;
    for(unsigned y=0;y<80;y++)for(unsigned x=0;x<256;x++){
        unsigned o=off(x/2,y),src=(vy+y)*320+vx+x;
        const ZTR207ActorSample *s=&trace.sample[o];
        if(!s->id||s->id>trace.actor_count||owner[src]!=o||palette[src]>=64||!(palette[src]&15))continue;
        const ZTR207Actor *a=&trace.actors[s->id-1];
        unsigned key=a->art; unsigned k=0;while(k<count&&seen[k]!=key)k++;
        if(k<count||count>=4096)continue;
        seen[count++]=key;
        printf("ART %06x shade=%06x bank=%u flip=%u geom=%d,%d,%d,%d cram=",key,s->shade,palette[src]>>4,a->flip,a->x,a->y,a->w,a->h);
        for(unsigned i=0;i<128;i++)printf("%02x",cram[i]);
        puts("");
    }
    (void)n;

}
int main(int argc,char **argv){
    if(argc!=3&&argc!=4)return 2;
    extended=argc==4;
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
    if(extended)assert(!zt_r165_game_set_options(&game,1,1,0,0,0));
    for(unsigned i=0;i<64;i++){unsigned w=((i&7u)<<1)|(((i>>3)&7u)<<5);cram[2*i]=(uint8_t)(w>>8);cram[2*i+1]=(uint8_t)w;}

    unsigned checked=0,exact=0;uint64_t last=0;
    unsigned target=extended?90u:30u;
    for(unsigned i=0;i<3000u&&checked<target;i++){
        st=zt_r158_game_vblank(&game,(uint8_t)(extended?(i%240u<60u?1u:i%240u<120u?4u:i%240u<180u?1u:8u):(i<40u?1u:i<80u?8u:i<120u?1u:4u)),0);assert(st==ZT_R158_AT_VBLANK);
        const ZTR208RenderSnapshot *s=zt_r208_displayed_snapshot(&game);
        if(!s||s->serial==last||!s->regs_valid||!(s->ram[2]*256u+s->ram[3]))continue;
        last=s->serial;
        if(!checked){
            const uint8_t *r=s->ram;
            unsigned address=((unsigned)r[0x1024]<<24)|((unsigned)r[0x1025]<<16)|((unsigned)r[0x1026]<<8)|r[0x1027];
            if(address>=0xff0000u&&address<=0xfffc00u){
                unsigned tiles[256]={0};for(unsigned j=0;j<1024;j++)tiles[r[(address&65535u)+j]]=1;
                for(unsigned j=0;j<256;j++)if(tiles[j])for(unsigned face=0;face<4;face++){
                    unsigned at=0x73c6u+j*8u+face*2u,meta=r[at]*256u+r[at+1];if(meta>=256)continue;
                    uint64_t id=0;unsigned k;for(k=0;k<8;k++){at=0x63c6u+meta*16u+k*2u;unsigned tex=r[at]*256u+r[at+1];if(tex>=255)break;id=(id<<8)|tex;}
                    if(k==8){printf("TABLE %016llx tile=%u face=%u meta=%u bank=0 cram=",(unsigned long long)id,j,face,meta);for(k=0;k<128;k++)printf("%02x",game.vdp.cram[k]);puts("");}
                }
            }
        }
        ZTR158Pose p={s->pose[0],s->pose[1],s->pose[2],(int16_t)s->pose[3],s->serial};
        uint8_t before[65536];memcpy(before,game.ram,sizeof before);
        assert(!zt_r206_render_view_trace(&game,&p,raster,actors,&trace));
        assert(!memcmp(before,game.ram,sizeof before));
        assert(!memcmp(raster,s->raster,sizeof raster));exact++;
        if(zt_r208_view_matches(&game))audit281(n);
        checked++;
    }
    zt_r158_game_stop(&game);
    printf("R281 capture slot=%02x scenes=%u exact=%u VDP_audits=%llu\n",selector,checked,exact,matched);
    assert(checked==target&&exact==checked);
    return 0;
}
