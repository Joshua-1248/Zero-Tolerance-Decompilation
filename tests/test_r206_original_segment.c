/* Exercise the UNCHANGED generated C $CCB6 path using synthetic data.
 * The test-only object exports the normally static routine via objcopy;
 * no production generated file or retail ROM is modified or distributed. */
#include "native_window3d_r176.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
extern void f_00CCB6(ZTCpu *c);
static uint8_t rom[2097152],raster[10240],actor[10240];
static ZTR206WallTrace walls;
static int short_wall, exact_height, force_table;
static void longword(uint8_t *p,unsigned at,unsigned v){p[at]=(uint8_t)(v>>24);p[at+1]=(uint8_t)(v>>16);p[at+2]=(uint8_t)(v>>8);p[at+3]=(uint8_t)v;}
int zt_r164_in_gameplay(const ZTR158Game *g){return g&&g->head_valid>=2;}
void zt_r158_game_00B9A6(ZTCpu *c){
    c->a[2]=0xff2000u;c->a[3]=0xff2020u;
    WR16(c,0xff200cu,short_wall?6:exact_height?80:96);WR16(c,0xff200eu,63);
    WR16(c,0xff202cu,short_wall?6:exact_height?80:102);WR16(c,0xff202eu,65);
    WR32(c,0xff0e70u,0xff63c6u);WR16(c,0xff0e5cu,0);WR16(c,0xff0e5eu,255);
    WR32(c,0xff0eaau,force_table?0x4436u:0x4392u);WR32(c,0xff0ea6u,0x4292u);
    f_00CCB6(c);
}
int main(void){
    ZTR158Game *g=calloc(1,sizeof(*g));assert(g);ZTR158Pose pose={0};
    g->cpu.rom=rom;g->cpu.rom_len=sizeof rom;
    for(unsigned i=0;i<8;i++){g->head_ram[0x63c6u+2u*i+1u]=(uint8_t)(i+1u);memset(rom+0x12ef26u+512u*(i+1u),0x11u*(i+1u),512);}
    int result=zt_r206_render_view_trace(g,&pose,raster,actor,&walls);
    printf("$CCB6 result=%d segments=%u accepted=%u\n",result,walls.segments,walls.accepted);
    assert(!result);assert(walls.segments==1 && walls.accepted==3);
    for(unsigned x=63;x<=65;x++){
        const ZTR206WallColumn *v=&walls.column[x];
        assert(v->valid && v->height256>=96*256 && v->height256<102*256);
        assert(v->scaler_height==0);
        assert(v->tex[0]==1 && v->tex[7]==8);
        unsigned group=(v->u256/256u)/16u;
        printf("column %u: height=%u u256=%u group=%u\n",x,v->height256,v->u256,group);
        for(unsigned y=0;y<80;y++){
            unsigned off=80u*(x&~3u)+(x&3u)+4u*y;
            assert(walls.wall[off]);assert(!actor[off]);
            assert(raster[off]==0x11u*(1u+group*2u+(y>=40u)));
        }
    }
    /* Real table-dispatched six-row scaler: $4910 reads three rows from
     * each texture, and uses the original $4766..$48A6 floor copy table. */
    short_wall=1;
    for(unsigned i=0;i<160;i++)g->head_ram[0x6226u+i]=(uint8_t)(0x11u*(1u+i%14u));
    longword(rom,0x4392u+12u,0x4910u);
    longword(rom,0x4392u+12u+328u,0x4812u);
    for(unsigned i=0;i<256;i++)rom[0x4292u+i]=(uint8_t)(i^0x11u);
    result=zt_r206_render_view_trace(g,&pose,raster,actor,&walls);
    printf("$CCB6 short wall result=%d segments=%u accepted=%u\n",result,walls.segments,walls.accepted);
    assert(!result && walls.accepted==3);
    for(unsigned x=63;x<=65;x++){
        const ZTR206WallColumn *v=&walls.column[x];
        assert(v->valid && v->height256==6u*256u && v->shade[0x33]==0x22);
        assert(v->scaler_height==6);
        assert(v->background_flags==3u);
        assert(v->background_base==0x6226u||v->background_base==0x6276u);
        assert(!memcmp(v->background,g->head_ram+v->background_base,80));
        unsigned group=(v->u256/256u)/16u;
        for(unsigned y=0;y<80;y++){
            unsigned off=80u*(x&~3u)+(x&3u)+4u*y;
            assert(walls.wall[off]==(y>=37u&&y<43u));
            if(y>=37u&&y<43u)assert(raster[off]==(0x11u*(1u+group*2u+(y>=40u))^0x11u));
            else assert(raster[off]==v->background[y]);
        }
    }
    /* Synthetic dispatch at the threshold: the generated comparison
     * selects its table at exactly 80. Point that fixture entry at a known
     * shaded scaler; observing the real store must override any height guess.
     * This is not a claim about the retail ROM's 80-row table entry. */
    short_wall=0;exact_height=1;
    longword(rom,0x4392u+160u,0x4910u);
    longword(rom,0x4392u+160u+328u,0x4812u);
    assert(!zt_r206_render_view_trace(g,&pose,raster,actor,&walls));
    for(unsigned x=63;x<=65;x++){
        const ZTR206WallColumn *v=&walls.column[x];
        assert(v->valid&&v->height256==80u*256u&&v->shade_observed);
        assert(v->scaler_height==0);
        assert(v->shade[0x33]==0x22);
    }
    /* Force a synthetic unshaded dispatch-table entry to select the
     * original shaded six-row routine. This demonstrates why observing
     * the actual store beats classifying the nominal table address. */
    short_wall=1;force_table=1;
    longword(rom,0x4436u+12u,0x4910u);
    longword(rom,0x4436u+12u+328u,0x4812u);
    assert(!zt_r206_render_view_trace(g,&pose,raster,actor,&walls));
    for(unsigned x=63;x<=65;x++)assert(walls.column[x].valid&&walls.column[x].shade_observed&&walls.column[x].shade[0x33]==0x22);
    puts("PASS R230 observed original shade-table stores override projected-height and nominal-dispatch inference");
    free(g);puts("PASS R206 actual generated $CCB6 close/short-wall trace, shaded scaler and original raster parity");return 0;
}
