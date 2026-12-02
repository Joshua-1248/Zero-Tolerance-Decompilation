/* R494: compare caller-owned VDP scratch with unchanged R493 object. */
#include "native_game_r158.h"
#include "native_present_r158.h"
#include "../new/multiplayer/zt_mp_boot.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
extern int r493_old_zt_r286_present_owned(const ZTR158Game *,const ZTR158Pose *,ZTR166ViewCache *,uint32_t *,size_t,unsigned,unsigned,int,uint16_t *,uint8_t *,uint8_t *,ZTNativeMenuVDP *);
static ZTR158Game g;
static ZTR166ViewCache a,b;
static ZTNativeMenuVDP old_v,new_v,live;
static uint8_t rom[2097152];
#define N (324u*224u)
static uint32_t rgb[2][N];static uint16_t own[2][N];static uint8_t pal[2][N],under[2][N];
static unsigned cases,changed,used;
static uint64_t elapsed[2];static unsigned samples;
static void compare(const ZTR158Pose *pose,int mode,int snapshot,int expect_used){
    live=g.vdp;b=a;
    memset(rgb,0xa5,sizeof rgb);memset(own,0xa5,sizeof own);memset(pal,0xa5,sizeof pal);memset(under,0xa5,sizeof under);
    memset(&old_v,0x77,sizeof old_v);memset(&new_v,0x77,sizeof new_v);
    assert(!r493_old_zt_r286_present_owned(&g,pose,&a,rgb[0],324,320,224,0,mode?own[0]:NULL,mode?pal[0]:NULL,mode==2?under[0]:NULL,snapshot?&old_v:NULL));
    assert(!zt_r286_present_owned(&g,pose,&b,rgb[1],324,320,224,0,mode?own[1]:NULL,mode?pal[1]:NULL,mode==2?under[1]:NULL,snapshot?&new_v:NULL));
    assert(!memcmp(rgb[0],rgb[1],sizeof rgb[0])&&!memcmp(own[0],own[1],sizeof own[0])&&!memcmp(pal[0],pal[1],sizeof pal[0])&&!memcmp(under[0],under[1],sizeof under[0]));
    assert(!memcmp(&g.vdp,&live,sizeof live));assert(a.used==b.used&&a.used==expect_used&&a.scratch_status==b.scratch_status);
    if(snapshot){assert(!memcmp(&old_v,&new_v,sizeof old_v));changed+=memcmp(&live,&new_v,sizeof live)!=0;}
    used+=a.used!=0;cases++;
}
static void matrix(const ZTR158Pose *p,int used_cache){for(int m=0;m<3;m++)for(int s=0;s<2;s++)compare(p,m,s,used_cache);}
static void bench(const ZTR158Pose *p){
    for(unsigned round=0;round<8;round++)for(unsigned pass=0;pass<2;pass++){
        unsigned old=(round+pass)&1u;uint64_t t=zt_r213_monotonic_ns();
        for(unsigned j=0;j<40;j++){
            int rc=old?r493_old_zt_r286_present_owned(&g,p,&a,rgb[0],324,320,224,0,own[0],pal[0],under[0],&old_v):zt_r286_present_owned(&g,p,&b,rgb[1],324,320,224,0,own[1],pal[1],under[1],&new_v);
            assert(!rc);
        }
        elapsed[old]+=zt_r213_monotonic_ns()-t;
    }
    samples+=320;
}
int main(int argc,char **argv){assert(argc==2);FILE *f=fopen(argv[1],"rb");assert(f&&fread(rom,1,sizeof rom,f)==sizeof rom);fclose(f);
    for(unsigned region=0;region<3;region++){
        assert(zt_mp_boot_match(&g,rom,sizeof rom,region*16,0));
        g.capture_render=0;g.smooth_enabled=0;g.map_valid=0;g.r311_inventory_display=0;
        assert(!g.vdp.dma_68k_active&&!g.vdp.dma_fill_active&&!g.vdp.dma_copy_active);
        memset(&a,0,sizeof a);matrix(NULL,0);
        assert(zt_r209_map_layout(&g.vdp));g.smooth_enabled=1;g.map_valid=1;g.map_level=g.ram[0x28fc];
        for(unsigned i=0;i<100;i++)g.map_tiles[i]=0xe347u+(i%17u);
        matrix(NULL,0);
        /* Completed raster fixture: controlled change, not a new render. */
        assert(g.head_valid>=2);memcpy(g.head_ram+0x3926,g.vdp.vram+0x20,10240);
        zt_r158_pose_from_ram(g.head_ram,&a.pose);a.valid=1;a.r220_late=1;memcpy(a.raster,g.vdp.vram+0x20,10240);a.raster[19]^=0x11;
        matrix(&a.pose,1);bench(&a.pose);
        g.r311_inventory_display=3;for(unsigned i=0;i<5;i++){g.r312_inventory_kind[i]=8+i;g.r312_inventory_amount[i]=0x0400;}
        matrix(&a.pose,1);matrix(NULL,0);g.r311_inventory_display=0;
        g.vdp.dma_68k_active=1;matrix(&a.pose,0);
        g.capture_render=1;g.render_slot=0;memset(&g.render_snapshot[0],0,sizeof g.render_snapshot[0]);
        ZTR208RenderSnapshot *s=&g.render_snapshot[0];s->valid=1;s->serial=1;s->vblank=g.vblanks;s->cadence_generation=g.cadence_generation;memcpy(s->ram,g.ram,sizeof s->ram);memcpy(s->raster,g.vdp.vram+0x20,sizeof s->raster);
        a.r220_independent=1;assert(zt_r220_source_snapshot(&g));matrix(&a.pose,1);
        g.vdp.dma_68k_active=0;g.capture_render=0;g.smooth_enabled=0;g.map_valid=0;zt_r158_game_stop(&g);
        printf("PASS region %u: exact, map, cached raster, inventory, DMA fallback and private DMA\n",region);fflush(stdout);
    }
    assert(changed&&used);printf("PASS %u comparisons, %u modified snapshots, %u cache-used cases, exact RGB/owner/palette/under and VDP parity; live VDP unchanged\n",cases,changed,used);
    printf("VDP snapshot sizeof=%zu; %u compositor calls per path: R493 %.4f ms R494 %.4f ms (not gameplay FPS)\n",sizeof live,samples,elapsed[1]/1e6/samples,elapsed[0]/1e6/samples);return 0;
}
