#include "native_game_r158.h"
#include "native_world_hd_r281.h"
#include "retail_rom_check.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static ZTR158Game g;static uint8_t rom[4<<20];static ZTR284Walls pack,cursorpack;
static uint32_t frame[320*224],map[320*224],rgb[320*224];
static const ZTR284Wall *e;static unsigned stage;static size_t writes;
static const unsigned ox[5]={0,96,38,64,70},oy[5]={0,90,30,78,23};
static const unsigned w=641,h=449;
static void put(void *ctx,unsigned x,unsigned y,uint32_t c){
    (void)ctx;assert(x<w&&y<h);unsigned nx=(unsigned)((uint64_t)x*320u/w),ny=(unsigned)((uint64_t)y*224u/h),i=ny*320u+nx,j;
    if(stage){assert(nx>=ox[stage]&&ny>=oy[stage]&&nx-ox[stage]<e->rw&&ny-oy[stage]<e->rh);j=(ny-oy[stage])*e->rw+nx-ox[stage];assert((frame[i]&0xffffffu)!=(frame[0]&0xffffffu));}
    else{j=map[i];assert(j!=UINT32_MAX&&rgb[i]==frame[i]);}
    assert(j<e->rw*e->rh&&e->ref[j*4u+3]);const uint8_t *r=e->ref+j*4u;
    unsigned old=frame[i]&0xffffffu,om=0,rm=0,expected=0;
    for(unsigned k=0;k<3;k++){unsigned q=(old>>(16u-8u*k))&255u;if(q>om)om=q;if(r[k]>rm)rm=r[k];}
    for(unsigned k=0;k<3;k++){int a=k==1u?0:255,q=(old>>(16u-8u*k))&255u;int z=stage&&rm&&om<rm?(a*(int)om+(int)rm/2)/(int)rm:a+q-r[k];if(z<0)z=0;if(z>255)z=255;expected=expected*256u+(unsigned)z;}
    assert(c==expected&&c!=old);writes++;
}
int main(int argc,char **argv){
    assert(argc==4);FILE*f=fopen(argv[1],"rb");assert(f);size_t n=fread(rom,1,sizeof rom,f);fclose(f);assert(zt_test_is_exact_retail_rom(rom,n));
    assert(!zt_r296_title_load(&pack,argv[2])&&pack.count==0);assert(!zt_r296_title_load(&pack,argv[3])&&pack.count==6);
    assert(pack.entries[5].id==11u);cursorpack.entries[0]=pack.entries[5];cursorpack.count=1;pack.count--;
    assert(!zt_r164_game_init_boot(&g,rom,n));int st=zt_r158_game_start(&g);size_t total[5]={0},frames[5]={0},eligible[5]={0};uint64_t lastfont=0;unsigned changes=0,corrupted=0,cursor_y_mask=0;size_t cursor_writes=0;
    for(unsigned step=0;step<2800&&st==ZT_R158_AT_VBLANK;step++){
        stage=(unsigned)zt_r165_game_intro_stage(&g);
        if(step%6u==0&&((stage>=1u&&stage<=4u)||(stage==0u&&step>=2300u))){
            unsigned id=stage?stage+5u:10u;e=NULL;for(unsigned i=0;i<pack.count;i++)if(pack.entries[i].id==id)e=&pack.entries[i];assert(e);
            assert(!zt_native_menu_vdp_frame(&g.vdp,frame,320,320,224));frames[stage]++;
            if(!stage){assert(!zt_r296_menu_font_map(&g.vdp,rom,n,map,rgb));uint64_t hsh=UINT64_C(14695981039346656037);unsigned cnt=0;for(unsigned i=0;i<320*224;i++)if(map[i]!=UINT32_MAX){unsigned j=map[i];assert(j<120u*80u&&rgb[i]==frame[i]&&e->ref[4*j+3]);const uint8_t *r=e->ref+4*j;assert((frame[i]&0xffffffu)==((unsigned)r[0]<<16|(unsigned)r[1]<<8|r[2]));hsh=(hsh^i)*UINT64_C(1099511628211);hsh=(hsh^j)*UINT64_C(1099511628211);cnt++;}assert(cnt);if(lastfont&&lastfont!=hsh)changes++;lastfont=hsh;}
            writes=0;size_t count=zt_r296_title_draw(&pack,&g.vdp,rom,n,(int)stage,frame,0,0,w,h,put,NULL);assert(count==writes);total[stage]+=count;eligible[stage]+=!!count;
            if(count&&!(corrupted&(1u<<stage))){unsigned at=stage?0u:1200u*32u;g.vdp.vram[at]^=1u;assert(!zt_r296_title_draw(&pack,&g.vdp,rom,n,(int)stage,frame,0,0,w,h,put,NULL));g.vdp.vram[at]^=1u;corrupted|=1u<<stage;}
            if(!stage){e=&cursorpack.entries[0];assert(!zt_r296_options_cursor_map(&g.vdp,rom,n,map,rgb));unsigned first=UINT32_MAX;for(unsigned i=0;i<320*224;i++)if(map[i]!=UINT32_MAX){assert(rgb[i]==frame[i]&&map[i]<128u);if(first==UINT32_MAX)first=i/320u;}assert(first!=UINT32_MAX);cursor_y_mask|=1u<<((first-52u)/16u);writes=0;assert(zt_r296_title_draw(&cursorpack,&g.vdp,rom,n,0,frame,0,0,w,h,put,NULL)==writes&&writes);cursor_writes+=writes;}
        }
        unsigned pad=step==2200?2u:step==2240?128u:((step>=2400&&step<2412)||(step>=2430&&step<2442)||(step>=2460&&step<2472))?1u:(step>=2490&&step<2502)?16u:0u;
        st=zt_r158_game_vblank(&g,(uint8_t)pad,0);
    }
    for(unsigned i=0;i<5;i++){assert(eligible[i]&&total[i]);printf("stage=%u captures=%zu active=%zu writes=%zu\n",i,frames[i],eligible[i],total[i]);}printf("observed changes=%u corrupted=%u\n",changes,corrupted);assert(changes&&corrupted==31u);printf("PASS menu layout changes=%u; corrupted sources rejected=%u\n",changes,corrupted);
    assert(cursor_y_mask&&(cursor_y_mask&(cursor_y_mask-1u))&&cursor_writes);printf("PASS cursor positions mask=%x writes=%zu\n",cursor_y_mask,cursor_writes);zt_r158_game_stop(&g);zt_r284_wall_free(&pack);zt_r284_wall_free(&cursorpack);return 0;
}
