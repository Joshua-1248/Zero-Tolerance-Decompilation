/* Diagnostic campaign-slot sweep: during parked original character selection
 * set the original level selector at FF28FC, then run unmodified original level
 * initialization and gameplay. This is not a password or campaign traversal test. */
#include "native_game_r158.h"
#include "native_present_r158.h"
#include "retail_rom_check.h"
#include <assert.h>
#include <inttypes.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static uint8_t rom[2097152];
static ZTR158Game g;
static unsigned selector, selected;
static uint64_t hist[65],last,heads,hash;
static void observe(ZTR158Game *game){
    if(heads){uint64_t span=game->vblanks-last;hist[span<64?span:64]++;}
    else printf("first head vb=%" PRIu64 " sp=%08x return=%08x mask=%u\n",game->vblanks,game->cpu.a[7],zt_mem_rd32(&game->cpu,game->cpu.a[7]),game->cpu.imask);
    last=game->vblanks;heads++;
    hash^=game->vblanks;hash*=UINT64_C(1099511628211);
    for(unsigned i=0;i<65536;i++){hash^=game->ram[i];hash*=UINT64_C(1099511628211);}
}
static void select_parked(void){
    unsigned sp=g.cpu.a[7]&65535u;
    for(unsigned p=sp;p<65532u&&p<sp+160u;p+=2){
        if(g.ram[p]==0&&g.ram[p+1]==0&&g.ram[p+2]==0x0e&&g.ram[p+3]==0x10){g.ram[0x28fc]=(uint8_t)selector;selected=1;return;}
    }
}
static void run(int enhanced,int smooth){
    selected=0;
    assert(!zt_r164_game_init_boot(&g,rom,sizeof rom));g.skip_intro_parts=1;
    zt_r161_frame_set(&g.stability,enhanced);
    int st=zt_r158_game_start(&g);
    for(unsigned i=0;i<1800&&st==ZT_R158_AT_VBLANK&&zt_r165_game_intro_stage(&g)!=5;i++)st=zt_r158_game_vblank(&g,0,0);
    assert(zt_r165_game_intro_stage(&g)==5);
    assert(g.frame_interval_cycles==ZT_R158_NTSC_FRAME_CYCLES);
    printf("mode=%d smooth=%d title=%" PRIu64 " budget=%u\n",enhanced,smooth,g.vblanks,g.frame_interval_cycles);
    for(unsigned i=0;i<40&&st==ZT_R158_AT_VBLANK&&!zt_r164_in_gameplay(&g);i++){
        for(unsigned j=0;j<8&&st==ZT_R158_AT_VBLANK&&!zt_r164_in_gameplay(&g);j++){select_parked();st=zt_r158_game_vblank(&g,0x80,0);}
        for(unsigned j=0;j<60&&st==ZT_R158_AT_VBLANK&&!zt_r164_in_gameplay(&g);j++){select_parked();st=zt_r158_game_vblank(&g,0,0);}
    }
    assert(st==ZT_R158_AT_VBLANK&&zt_r164_in_gameplay(&g));
    printf("selector=%02x actual=%02x selected=%u\n",selector,g.ram[0x28fc],selected);fflush(stdout);
    assert(selected&&g.ram[0x28fc]==selector);
    assert(!zt_r208_game_options(&g,smooth,1));
    memset(hist,0,sizeof hist);heads=last=0;hash=UINT64_C(1469598103934665603);g.tick_hook=observe;
    uint64_t start=g.vblanks,ns=zt_r213_monotonic_ns(),maxns=0;
    uint64_t rendered=0,render_last=0,render_hist[65]={0},serial=g.render_serial;
    for(unsigned i=0;i<240;i++){
        static const uint8_t pad[]={1,1|16,8,1|16,2,4,1|16,0};
        uint64_t a=zt_r213_monotonic_ns();st=zt_r158_game_vblank(&g,pad[(i/30)%8],0);uint64_t b=zt_r213_monotonic_ns()-a;if(b>maxns)maxns=b;
        assert(st==ZT_R158_AT_VBLANK&&!g.cpu.fault&&!g.z80_faults&&g.ram[0x28fc]==selector);
        if(!enhanced)assert(g.frame_interval_cycles==ZT_R158_NTSC_FRAME_CYCLES);
        if(g.render_serial!=serial){
            const ZTR208RenderSnapshot *snap=&g.render_snapshot[g.render_slot];
            if(rendered){uint64_t span=snap->vblank-render_last;render_hist[span<64?span:64]++;}
            rendered++;render_last=snap->vblank;serial=g.render_serial;
        }
    }
    printf("mode=%d smooth=%d vblanks=%" PRIu64 " heads=%" PRIu64 " hash=%016" PRIx64 " elapsed=%.3f maxhandoff=%.3f ms histogram:",enhanced,smooth,g.vblanks-start,heads,hash,(zt_r213_monotonic_ns()-ns)/1e9,maxns/1e6);
    for(unsigned i=0;i<65;i++)if(hist[i])printf(" %u:%" PRIu64,i,hist[i]);
    puts("");fflush(stdout);
    assert(heads>20);
    printf("rendered=%" PRIu64 " render intervals:",rendered);
    for(unsigned i=0;i<65;i++)if(render_hist[i])printf(" %u:%" PRIu64,i,render_hist[i]);
    printf("; paced=%" PRIu64 " missed=%" PRIu64 " idle=%" PRIu64 "\n",g.r240_paced,g.r240_missed,g.r240_idle_vblanks);
    fflush(stdout);
    if(enhanced){
        assert(heads==60 && hist[4]==heads-1 && g.r240_missed==0);
        assert(rendered==60);
        /* Actual completion timing can be early once at startup. Never
         * relabel a timestamp or permit a slower-than-target interval. */
        assert(render_hist[4]+render_hist[3]==rendered-1 && render_hist[3]<=1);
        assert(g.frame_interval_cycles==ZT_R161_MAX_CYCLES);

    }
    zt_r158_game_stop(&g);
}
int main(int argc,char **argv){
    if(argc!=3)return 2;
    FILE*f=fopen(argv[1],"rb");if(!f)return 2;
    size_t n=fread(rom,1,sizeof rom,f);int extra=fgetc(f);fclose(f);assert(extra==EOF&&zt_test_is_exact_retail_rom(rom,n));
    selector=(unsigned)strtoul(argv[2],NULL,16);run(0,1);run(1,1);return 0;
}
