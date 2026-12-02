/* Retail traversal geometry probe: scratch poses, no game RAM writes. */
#include "native_window3d_r176.h"
#include "retail_rom_check.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static uint8_t rom[4u<<20],raster[10240],actors[10240],before[65536];
static ZTR158Game game;
static ZTR206WallTrace trace;
static ZTNativeMenuVDP vdp;
static uint32_t rgb[320*224],out[768*240],edges[768*240];
static uint16_t owner[320*224];
static uint8_t palette[320*224],under[320*224];
static unsigned selector,selected;
static void select_parked(void){unsigned sp=game.cpu.a[7]&65535u;for(unsigned p=sp;p<65532u&&p<sp+160u;p+=2)if(game.ram[p]==0&&game.ram[p+1]==0&&game.ram[p+2]==0x0e&&game.ram[p+3]==0x10){game.ram[0x28fc]=(uint8_t)selector;selected=1;return;}}
static unsigned word(const uint8_t*r,unsigned a){return 256u*r[a]+r[a+1];}
static unsigned tile(const uint8_t*r,unsigned base,unsigned i){return r[0x7bc6u+r[base+i]];}
static void sample(const ZTR208RenderSnapshot*s,unsigned x,unsigned y,unsigned angle,const char*where,unsigned prop){
 ZTR158Pose p={(uint16_t)(x*256u+128u),(uint16_t)(y*256u+128u),(uint16_t)angle,(int16_t)s->pose[3],s->serial};
 memcpy(before,game.ram,sizeof before);int rc=zt_r206_render_view_trace(&game,&p,raster,actors,&trace);assert(!memcmp(before,game.ram,sizeof before));
 unsigned valid=0,wall=0,act=0,grad=0,unowned=0,clip=0,matched=0,bad=0,unknown=0,covered=0,edge=0,changed=0;
 uint64_t hash=UINT64_C(14695981039346656037);
 assert(!rc);
 for(unsigned i=0;i<128;i++)valid+=!!trace.column[i].valid;
 for(unsigned i=0;i<10240;i++){
    hash=(hash^raster[i])*UINT64_C(1099511628211);wall+=!!trace.wall[i];act+=!!actors[i];grad+=!!trace.gradient_source[i];unowned+=!!raster[i]&&!trace.wall[i]&&!actors[i]&&!trace.gradient_source[i];
    if(trace.span_clip[i]){clip++;assert(!trace.wall[i]);}
    if(!trace.wall[i]||actors[i])continue;
    unsigned col=(i/320u)*4u+(i&3u),row=(i%320u)/4u;const ZTR206WallColumn*c=&trace.column[col];assert(c->valid);
    if(!c->direct_row[row]){unknown++;continue;}
    unsigned pair=c->u256/256u,ty=c->direct_row[row]-1u,tex=c->tex[(pair/16u)*2u+ty/32u];assert(tex<255u);
    unsigned value=c->shade[rom[0x12ef26u+tex*512u+(pair%16u)*32u+ty%32u]];
    if(value==raster[i])matched++;else bad++;
 }
 vdp=game.vdp;memcpy(vdp.vram+0x20u,raster,sizeof raster);
 assert(!zt_r225_vdp_frame_owner(&vdp,rgb,owner,palette,under,320,320,224));unsigned vx,vy;assert(!zt_r209_find_view(&vdp,owner,&vx,&vy));
 ZTR176WindowStats stats;assert(!zt_r272_wall_overlay_at(&trace,raster,rom,game.cpu.rom_len,vdp.cram,rgb,owner,actors,palette,under,960,672,vx,vy,out,768u*240u,768,&stats));
 memcpy(edges,out,sizeof out);assert(!zt_r212_wall_edges(&trace,raster,rom,game.cpu.rom_len,vdp.cram,rgb,owner,actors,palette,960,672,vx,vy,edges,768u*240u,768,&edge));
 for(unsigned py=0;py<240;py++)for(unsigned px=0;px<768;px++){
    unsigned o=80u*((px/6u)&~3u)+((px/6u)&3u)+4u*(py/3u),j=py*768+px;
    if(trace.span_clip[o])assert(!out[j]&&!edges[j]);
    if(out[j]){covered++;assert(trace.wall[o]&&!actors[o]);if((out[j]&0xffffffu)!=(rgb[(vy+py/3u)*320u+vx+px/3u]&0xffffffu))changed++;}
 }
 printf("slot=%02x class=%u %s x=%u y=%u angle=%u rc=%d segments=%u valid=%u wall=%u actor=%u grad=%u unowned=%u clip=%u matched=%u bad=%u unknown=%u covered=%u changed=%u edge=%u raster=%016llx\n",selector,prop,where,x,y,angle,rc,trace.segments,valid,wall,act,grad,unowned,clip,matched,bad,unknown,covered,changed,edge,(unsigned long long)hash);
}
/* Controlled loop-head camera placement, followed by original gameplay
 * ticks and the actual live capture path used by Window-Resolution 3D. */
static ZTR166ViewCache live;
static unsigned target_x,target_y,target_angle,pending;
static void place(ZTR158Game*g){
 if(!pending)return;
 WR16(&g->cpu,0xff0dec,target_x*256u+128u);WR16(&g->cpu,0xff0dee,target_y*256u+128u);WR16(&g->cpu,0xff0e04,target_angle);
 WR16(&g->cpu,0xff0e00,word(rom,0x8124u+4u*target_angle));WR16(&g->cpu,0xff0e02,word(rom,0x8126u+4u*target_angle));
 WR16(&g->cpu,0xff0df0,0);WR16(&g->cpu,0xff0df2,0);WR16(&g->cpu,0xff0e7e,0);WR16(&g->cpu,0xff0e80,0);pending=0;
}
static void live_sample(unsigned x,unsigned y,unsigned angle,const char*where){
 target_x=x;target_y=y;target_angle=angle;pending=1;game.tick_hook=place;memset(&live,0,sizeof live);
 for(unsigned i=0;i<300u;i++){
    assert(zt_r158_game_vblank(&game,0,0)==ZT_R158_AT_VBLANK&&!game.cpu.fault);
    if(pending||!zt_r229_live_cache(&game,&live))continue;
    const ZTR208RenderSnapshot*s=zt_r208_displayed_snapshot(&game);
    if(!s||s->serial!=live.head_tick||live.pose.x/256u!=x||live.pose.y/256u!=y||live.pose.angle!=angle)continue;
    ZTR158Pose p=live.pose;assert(!zt_r206_render_view_trace(&game,&p,raster,actors,&trace));
    assert(!memcmp(s->raster,raster,sizeof raster)&&!memcmp(live.raster,raster,sizeof raster));
    assert(!memcmp(live.walls.wall,trace.wall,sizeof trace.wall)&&!memcmp(live.walls.span_clip,trace.span_clip,sizeof trace.span_clip));
    unsigned cols=0,walls=0,clips=0;for(unsigned j=0;j<128u;j++)cols+=!!live.walls.column[j].valid;
    for(unsigned j=0;j<10240u;j++){walls+=!!live.walls.wall[j];clips+=!!live.walls.span_clip[j];}
    printf("LIVE slot=%02x %s x=%u y=%u angle=%u cols=%u wall=%u clip=%u original raster exact\n",selector,where,x,y,angle,cols,walls,clips);
    assert(cols>100u&&walls);game.tick_hook=NULL;return;
 }
 fprintf(stderr,"No matched live sample slot=%02x x=%u y=%u angle=%u pending=%u\n",selector,x,y,angle,pending);assert(0);
}
int main(int argc,char**argv){assert(argc==3||argc==4);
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
    const ZTR208RenderSnapshot*s=NULL;
    for(unsigned i=0;i<300&&!s;i++){assert(zt_r158_game_vblank(&game,0,0)==ZT_R158_AT_VBLANK);s=zt_r208_displayed_snapshot(&game);if(s&&!s->regs_valid)s=NULL;}assert(s);
    unsigned base=word(s->ram,0x1026);assert(base<=64512);unsigned seen=0;
    for(unsigned i=33;i<991;i++){unsigned prop=tile(s->ram,base,i),x=i%32,y=i/32;if(x==0||x==31||prop<80||prop>90)continue;printf("TARGET x=%u y=%u type=%u neighbors=%u,%u,%u,%u\n",x,y,prop,tile(s->ram,base,i-1),tile(s->ram,base,i+1),tile(s->ram,base,i-32),tile(s->ram,base,i+32));seen++;for(unsigned a=0;a<512;a+=128)sample(s,x,y,a,"inside",prop);int delta[]={-1,1,-32,32};for(unsigned j=0;j<4;j++){unsigned pos=(unsigned)((int)i+delta[j]);unsigned q=tile(s->ram,base,pos);if(q>=80&&q<=90)continue;if(rom[0xe23eu+q]!=0u&&q!=6u&&q!=7u)continue;int dx=(int)x-(int)(pos%32),dy=(int)y-(int)(pos/32);unsigned angle=0;for(;angle<512;angle++)if((int16_t)word(rom,0x8124+4*angle)==dx*256&&(int16_t)word(rom,0x8126+4*angle)==dy*256)break;assert(angle<512);sample(s,pos%32,pos/32,angle,"outside",prop);}}
    printf("traversal_cells=%u\n",seen);
    if(argc==4){
      uint8_t map[1024];for(unsigned i=0;i<1024;i++)map[i]=(uint8_t)tile(s->ram,base,i);
      unsigned inner=0,outer=0,oa=0;int delta[]={-1,1,-32,32};
      for(unsigned i=33;i<991;i++){unsigned prop=map[i],x=i%32,y=i/32;if(x==0||x==31||prop<80||prop>90)continue;
        if(!inner&&prop!=80&&prop!=84&&prop!=88)inner=i;
        if(!outer&&(prop==80||prop==84||prop==88))for(unsigned j=0;j<4;j++){
          unsigned pos=(unsigned)((int)i+delta[j]),q=map[pos];if(q>=80&&q<=90)continue;if(rom[0xe23eu+q]!=0u&&q!=6u&&q!=7u)continue;
          int dx=(int)x-(int)(pos%32),dy=(int)y-(int)(pos/32);for(oa=0;oa<512;oa++)if((int16_t)word(rom,0x8124+4*oa)==dx*256&&(int16_t)word(rom,0x8126+4*oa)==dy*256)break;
          assert(oa<512);outer=pos;break;
        }
      }
      assert(inner&&outer);live_sample(inner%32,inner/32,selector>=32u?0u:256u,"inside");live_sample(outer%32,outer/32,oa,"outside");
    }
    zt_r158_game_stop(&game);return 0;}
