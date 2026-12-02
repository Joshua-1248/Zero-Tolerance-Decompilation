/* Real GUI overlay path, synthetic artwork, no X server required. */
#include "../src/gui_x11.c"
#include <assert.h>
#include <png.h>
static uint8_t rom[2097152];
int zt_r164_in_gameplay(const ZTR158Game *g){return g&&g->head_valid>=2;}
static unsigned off(unsigned col,unsigned row){return 80u*(col&~3u)+(col&3u)+4u*row;}
static void wait_ready(R217OverlayWorker *o){for(unsigned i=0;i<3000&&!r217_overlay_ready(o);i++){struct timespec t={0,1000000};nanosleep(&t,NULL);}assert(r217_overlay_ready(o));}
int main(void){
    ZTR147CharacterView *v=calloc(1,sizeof *v);ZTR158Game *g=calloc(1,sizeof *g);assert(v&&g);
    v->game=g;v->frame=v->window3d_raw;v->present_pose_valid=v->window3d_metadata_valid=1;v->enhancements.window_resolution_3d=1;
    v->smooth_view_cache.used=v->smooth_view_cache.actor_valid=1;v->smooth_view_cache.head_tick=1;
    g->cpu.rom=rom;g->cpu.rom_len=sizeof rom;g->head_valid=2;g->capture_render=1;g->render_snapshot[0].valid=1;g->render_snapshot[0].serial=1;
    memset(v->window3d_owner,255,sizeof v->window3d_owner);memset(v->window3d_palette,255,sizeof v->window3d_palette);
    g->vdp.reg[1]=0x40;g->vdp.reg[12]=1;g->vdp.reg[16]=1;g->vdp.reg[4]=7;
    g->vdp.reg[2]=0x30;g->vdp.reg[5]=0x6e;g->vdp.reg[13]=0x3e;
    for(unsigned j=0;j<10;j++)for(unsigned i=0;i<32;i++){unsigned a=57344+2*((5+j)*64+4+i),t=1+i*10+j;g->vdp.vram[a]=t>>8;g->vdp.vram[a+1]=t;}
    for(unsigned i=0;i<64;i++)g->vdp.cram[2*i+1]=(i&7)*2;
    ZTR206WallTrace *trace=&v->smooth_view_cache.walls;
    for(unsigned c=0;c<128;c++){
        ZTR206WallColumn *t=&trace->column[c];t->valid=1;t->height256=32*256;t->height_step=8*256;t->u256=256;
        for(unsigned i=0;i<256;i++)t->shade[i]=i;
        for(unsigned y=0;y<80;y++){unsigned o=off(c,y),wall=y>=24&&y<56,ci=wall?3:4;trace->wall[o]=wall;v->smooth_view_cache.raster[o]=ci*17;
            for(unsigned lane=0;lane<2;lane++){unsigned src=(40+y)*320+32+2*c+lane;v->window3d_owner[src]=o;v->window3d_palette[src]=ci;v->window3d_raw[src]=0xff000000u|((ci*255u/7u)<<16);}}
    }
    trace->column[0].background_flags=3;
    memset(trace->column[0].background,0x44,80);
    memcpy(g->vdp.vram+0x20,v->smooth_view_cache.raster,10240);
    memcpy(g->render_snapshot[0].raster,v->smooth_view_cache.raster,10240);
    assert(!zt_r211_vdp_frame_owner(&g->vdp,v->window3d_raw,v->window3d_owner,v->window3d_palette,320,320,224));
    assert(v->window3d_owner[64*320+32]==off(0,24));
    assert(v->window3d_palette[64*320+32]==3);
    /* Backdrop ownership comes from the real compositor, not a guessed
     * RGB match. Opaque A (even the same color) removes this permission. */
    unsigned blank=(40u*320u+32u),at=0x20u;
    uint8_t old=g->vdp.vram[at];g->vdp.vram[at]=0;
    assert(!zt_r225_vdp_frame_owner(&g->vdp,v->window3d_raw,v->window3d_owner,v->window3d_palette,v->window3d_under,320,320,224));
    assert(v->window3d_owner[blank]==ZT_R221_BACKGROUND_OWNER&&v->window3d_palette[blank]==0);
    unsigned plane_a=0xc000u+2u*(5u*64u+4u);
    g->vdp.vram[plane_a]=1;g->vdp.vram[plane_a+1]=0x90; /* tile 400 */
    g->vdp.vram[400u*32u]=0x11;
    assert(!zt_r225_vdp_frame_owner(&g->vdp,v->window3d_raw,v->window3d_owner,v->window3d_palette,v->window3d_under,320,320,224));
    assert(v->window3d_owner[blank]==UINT16_MAX);
    /* High B would occlude a low A sky/other background, but not equal
     * priority A. Verify this metadata without modifying the actual RGB. */
    unsigned plane_b=57344u+2u*(5u*64u+4u);
    uint32_t saved_rgb=v->window3d_raw[blank];
    g->vdp.vram[plane_b]|=0x80u;
    assert(!zt_r225_vdp_frame_owner(&g->vdp,v->window3d_raw,v->window3d_owner,v->window3d_palette,v->window3d_under,320,320,224));
    assert(v->window3d_owner[blank]==ZT_R221_BACKGROUND_OWNER&&v->window3d_palette[blank]==1&&v->window3d_raw[blank]==saved_rgb);
    g->vdp.vram[plane_a]|=0x80u;
    assert(!zt_r225_vdp_frame_owner(&g->vdp,v->window3d_raw,v->window3d_owner,v->window3d_palette,v->window3d_under,320,320,224));
    assert(v->window3d_owner[blank]==UINT16_MAX&&v->window3d_raw[blank]==saved_rgb);
    g->vdp.vram[plane_b]&=0x7fu;
    g->vdp.vram[plane_a]=g->vdp.vram[plane_a+1]=0;g->vdp.vram[at]=old;
    assert(!zt_r211_vdp_frame_owner(&g->vdp,v->window3d_raw,v->window3d_owner,v->window3d_palette,320,320,224));
    puts("PASS R221 actual VDP backdrop/low-priority plane-A provenance and equal-priority protection");
    /* R222 live path: a native zero lane in the middle of a wall.
     * Plane B bank 2 must be preserved independently of the backdrop. */
    unsigned tc=60,ty=30,toff=off(tc,ty),ts=(40u+ty)*320u+32u+2u*tc+1u;
    unsigned tileaddr=57344u+2u*((5u+ty/8u)*64u+4u+tc/4u);
    g->vdp.vram[tileaddr]|=0x40u;
    g->vdp.cram[34u*2u+1u]=0x64u;
    g->vdp.vram[0x20u+toff]=v->smooth_view_cache.raster[toff]=g->render_snapshot[0].raster[toff]=0x30u;
    assert(!zt_r225_vdp_frame_owner(&g->vdp,v->window3d_raw,v->window3d_owner,v->window3d_palette,v->window3d_under,320,320,224));
    assert(v->window3d_owner[ts]==(ZT_R221_BACKGROUND_OWNER|toff));
    assert(v->window3d_palette[ts]==0x80u);
    /* R225: column 1 contracts into transparent background. The actual
     * high-priority B tile covers a lower priority A sky tile. */
    trace->column[1].background_flags=3;
    memset(trace->column[1].background,0x00,80);
    unsigned sky_b=57344u+2u*(8u*64u+4u),sky_a=0xc000u+2u*(8u*64u+4u);
    g->vdp.vram[sky_b]|=0x80u;
    g->vdp.vram[sky_a]=1;g->vdp.vram[sky_a+1]=0x91; /* tile 401 */
    memset(g->vdp.vram+401u*32u,0x55,32);
    assert(!zt_r225_vdp_frame_owner(&g->vdp,v->window3d_raw,v->window3d_owner,v->window3d_palette,v->window3d_under,320,320,224));
    unsigned sky_src=64u*320u+34u;
    assert(v->window3d_owner[sky_src]==off(1,24)&&v->window3d_palette[sky_src]==3&&v->window3d_under[sky_src]==5);
    /* Independent oracle: remove B from this cell and compose normally. */
    uint8_t saved_b[2]={g->vdp.vram[sky_b],g->vdp.vram[sky_b+1]};
    g->vdp.vram[sky_b]=g->vdp.vram[sky_b+1]=0;
    static uint32_t no_b[320*224];
    assert(!zt_native_menu_vdp_frame(&g->vdp,no_b,320,320,224));
    assert(no_b[sky_src]==(0xff000000u|((5u*255u/7u)<<16)));
    g->vdp.vram[sky_b]=saved_b[0];g->vdp.vram[sky_b+1]=saved_b[1];
    /* R226: an opaque actor lane covers a transparent pre-actor B lane.
     * The same actual hidden A tile should be visible through the finer hole. */
    unsigned ac=2,ay=24,ao=off(ac,ay),asrc=(40u+ay)*320u+32u+2u*ac;
    trace->actor_count=trace->actor_stores=1;
    trace->actors[0]=(ZTR207Actor){0x30000,2,24,16,8,100,0};
    trace->sample[ao]=(ZTR207ActorSample){0x31000,1,0,0x33,0,1};
    v->smooth_view_cache.actor[ao]=1;
    for(unsigned i=0;i<256;i++)rom[0x31000+i]=(uint8_t)i;
    rom[0x30000]=0x33;rom[0x30001]=0;rom[0x30002]=0x33;rom[0x30003]=0x33;
    assert(!zt_r225_vdp_frame_owner(&g->vdp,v->window3d_raw,v->window3d_owner,v->window3d_palette,v->window3d_under,320,320,224));
    assert(v->window3d_owner[asrc]==ao&&v->window3d_under[asrc]==5);
    memset(rom+0x12ef26,0x22,512);
    const unsigned fw=1280,fh=896;unsigned x0,y0,w,h;assert(!zt_r208_window_rect(fw,fh,32,40,&x0,&y0,&w,&h));
    size_t n=(size_t)w*h;uint32_t *expect=calloc(n,4),*screen=calloc((size_t)fw*fh,4);assert(expect&&screen);
    ZTR176WindowStats st;unsigned edges,actors;
    #define A trace,v->smooth_view_cache.raster,rom,sizeof rom,g->vdp.cram,v->window3d_raw,v->window3d_owner,v->smooth_view_cache.actor,v->window3d_palette,fw,fh,32,40,expect,n,w
    assert(!zt_r211_wall_overlay_at(A,&st));
    assert(!expect[24u*4u*w+8u]); /* R224-style call: cannot reveal sky */
    assert(!zt_r225_wall_overlay_at(trace,v->smooth_view_cache.raster,rom,sizeof rom,g->vdp.cram,v->window3d_raw,v->window3d_owner,v->smooth_view_cache.actor,v->window3d_palette,v->window3d_under,fw,fh,32,40,expect,n,w,&st));
    assert(expect[24u*4u*w+8u]==no_b[sky_src]);assert(!zt_r212_wall_edges(A,&edges));assert(!zt_r212_actor_overlay_at(A,&actors));assert(st.replaced_pixels>10000);
    unsigned actor_hole=(ay*4u+1u)*w+ac*8u;
    assert(!expect[actor_hole]); /* R225-compatible actor path leaves coarse opaque pixel */
    assert(!zt_r226_actor_overlay_at(trace,v->smooth_view_cache.raster,rom,sizeof rom,g->vdp.cram,v->window3d_raw,v->window3d_owner,v->smooth_view_cache.actor,v->window3d_palette,v->window3d_under,fw,fh,32,40,expect,n,w,&actors));
    assert(expect[actor_hole]==no_b[asrc]);
    assert(expect[ay*4u*w+ac*8u]!=no_b[asrc]);
    /* Unknown hidden metadata, overlapping actor, or non-B foreground must not reveal. */
    uint8_t hu=v->window3d_under[asrc];v->window3d_under[asrc]=255;expect[actor_hole]=0;
    #define ACTOR zt_r226_actor_overlay_at(trace,v->smooth_view_cache.raster,rom,sizeof rom,g->vdp.cram,v->window3d_raw,v->window3d_owner,v->smooth_view_cache.actor,v->window3d_palette,v->window3d_under,fw,fh,32,40,expect,n,w,&actors)
    assert(!ACTOR&&expect[actor_hole]==0);v->window3d_under[asrc]=hu;
    trace->sample[ao].under_valid=0;assert(!ACTOR&&expect[actor_hole]==0);trace->sample[ao].under_valid=1;
    v->window3d_owner[asrc]=UINT16_MAX;assert(!ACTOR&&expect[actor_hole]==0);v->window3d_owner[asrc]=ao;
    assert(!ACTOR&&expect[actor_hole]==no_b[asrc]);
    #undef ACTOR
    /* R227: transparent finer actor sample above an opaque original
     * wall must reveal the independently sampled wall, not its old lane. */
    unsigned wc=3,wy=30,wo=off(wc,wy),wsrc=(40u+wy)*320u+32u+2u*wc;
    trace->actor_count=trace->actor_stores=2;
    trace->actors[1]=(ZTR207Actor){0x30000,3,30,16,8,100,0};
    trace->sample[wo]=(ZTR207ActorSample){0x31000,2,0,0x33,0x33,1};
    v->smooth_view_cache.actor[wo]=1;
    /* R242 requires a verified neighboring row before interpolating a hole.
     * Both original packed rows are opaque, source row 1 between them is not. */
    rom[0x30004]=0x33;
    trace->sample[off(ac,ay+1u)]=(ZTR207ActorSample){0x31000,1,4,0x33,0x33,1};
    trace->sample[off(wc,wy+1u)]=(ZTR207ActorSample){0x31000,2,4,0x33,0x33,1};
    v->smooth_view_cache.actor[off(ac,ay+1u)]=1;
    v->smooth_view_cache.actor[off(wc,wy+1u)]=1;
    unsigned wall_hole=(wy*4u+2u)*w+wc*8u;
    assert(v->window3d_owner[wsrc]==wo&&v->window3d_palette[wsrc]==3);
    assert(!zt_r226_actor_overlay_at(trace,v->smooth_view_cache.raster,rom,sizeof rom,g->vdp.cram,v->window3d_raw,v->window3d_owner,v->smooth_view_cache.actor,v->window3d_palette,v->window3d_under,fw,fh,32,40,expect,n,w,&actors));
    assert(expect[wall_hole]==v->window3d_raw[wsrc]);
    #define REFINE zt_r227_actor_overlay_at(trace,v->smooth_view_cache.raster,rom,sizeof rom,g->vdp.cram,v->window3d_raw,v->window3d_owner,v->smooth_view_cache.actor,v->window3d_palette,v->window3d_under,fw,fh,32,40,expect,n,w,&actors)
    assert(!REFINE&&expect[wall_hole]==(0xff000000u|((2u*255u/7u)<<16)));
    trace->sample[wo].under_valid=0;expect[wall_hole]=0;assert(!REFINE&&expect[wall_hole]==0);
    /* R243: an actual earlier actor lane differs from the wall behind it.
     * A finer hole must show that actor, not the wall or the old near actor. */
    trace->sample[wo].under_valid=2;trace->sample[wo].under=0x66;
    expect[wall_hole]=0;assert(!REFINE&&expect[wall_hole]==(0xff000000u|((6u*255u/7u)<<16)));
    trace->sample[wo].under_valid=0;expect[wall_hole]=0;assert(!REFINE&&expect[wall_hole]==0);
    trace->sample[wo].under_valid=2;v->window3d_owner[wsrc]=UINT16_MAX;
    assert(!REFINE&&expect[wall_hole]==0);v->window3d_owner[wsrc]=wo;
    trace->sample[wo].under_valid=2;trace->sample[wo].under=0x66;
    puts("PASS R243 observed prior actor lane restored through finer hole; wall and foreground guards retained");
    /* R244: earlier actor is sampled using its own verified neighboring row. */
    trace->actor_count=3;
    trace->actors[2]=trace->actors[1];
    trace->actors[1].art=0x32000;
    trace->sample[wo].id=3;
    memcpy(rom+0x32000,rom+0x30000,512);
    rom[0x32000]=0x66;rom[0x32001]=0x77;rom[0x32004]=0x66;
    unsigned below=off(wc,wy+1u);
    trace->prior[wo]=(ZTR207ActorSample){0x31000,2,0,0x66,0x33,1};
    trace->sample[below].id=3;trace->sample[below].under_valid=2;trace->sample[below].under=0x66;
    trace->prior[below]=(ZTR207ActorSample){0x31000,2,4,0x66,0x33,1};
    expect[wall_hole]=0;assert(!REFINE&&expect[wall_hole]==(0xff000000u|((7u*255u/7u)<<16)));
    rom[0x32001]=0;
    expect[wall_hole]=0;assert(!REFINE&&expect[wall_hole]==(0xff000000u|((2u*255u/7u)<<16)));
    trace->prior[wo].under_valid=0;
    expect[wall_hole]=0;assert(!REFINE&&expect[wall_hole]==(0xff000000u|((6u*255u/7u)<<16)));
    trace->prior[wo].under_valid=1;rom[0x32001]=0x77;
    v->window3d_owner[wsrc]=UINT16_MAX;expect[wall_hole]=0;
    assert(!REFINE&&expect[wall_hole]==0);v->window3d_owner[wsrc]=wo;
    puts("PASS R244 prior actor source interpolation, verified deeper background, unknown and foreground fallback");

    /* R246: a depth-approved fully transparent packed cell can expose a
     * finer opaque sample near its observed neighboring actor row. */
    unsigned ec=8,ey=10,eo=off(ec,ey),ez=off(ec,ey+1),es=(40u+ey+1u)*320u+32u+2u*ec;
    trace->actor_count=4;trace->actor_stores++;
    trace->actors[3]=(ZTR207Actor){0x33000,8,10,8,8,100,0};
    rom[0x33000]=0x44;rom[0x33002]=0x77;rom[0x33003]=0x77;rom[0x33004]=0;
    trace->sample[eo]=(ZTR207ActorSample){0x31000,4,0,0x44,0x44,1};
    trace->transparent[ez]=(ZTR207ActorSample){0x31000,4,4,0x44,0x44,1};
    v->smooth_view_cache.actor[eo]=1;
    unsigned ep=(ey+1u)*4u*w+ec*8u;
    assert(v->window3d_owner[es]==ez&&v->window3d_palette[es]==4);
    expect[ep]=0;assert(!REFINE&&expect[ep]==(0xff000000u|((7u*255u/7u)<<16)));
    assert(!expect[ep+w]); /* centerward sample remains transparent */
    v->window3d_owner[es]=UINT16_MAX;expect[ep]=0;
    assert(!REFINE&&!expect[ep]);v->window3d_owner[es]=ez;
    v->smooth_view_cache.actor[ez]=2;assert(!REFINE&&!expect[ep]);v->smooth_view_cache.actor[ez]=0;
    trace->transparent[ez].value=0x55;assert(!REFINE&&!expect[ep]);trace->transparent[ez].value=0x44;
    assert(!REFINE&&expect[ep]==(0xff000000u|((7u*255u/7u)<<16)));
    puts("PASS R246 finer edge in depth-approved skipped cell; native center, mismatched raster and foreground protected");

    /* R247: transparent front actor over an observed earlier actor store. */
    trace->sample[ez]=(ZTR207ActorSample){0x31000,1,8,0x44,0x44,1};
    v->smooth_view_cache.actor[ez]=1;
    rom[0x30008]=0x44;
    expect[ep]=0;assert(!REFINE&&expect[ep]==(0xff000000u|((7u*255u/7u)<<16)));
    assert(expect[ep+w]==(0xff000000u|((4u*255u/7u)<<16)));
    v->window3d_owner[es]=UINT16_MAX;expect[ep]=0;assert(!REFINE&&!expect[ep]);
    v->window3d_owner[es]=ez;
    v->smooth_view_cache.actor[ez]=3;assert(!REFINE&&!expect[ep]);
    v->smooth_view_cache.actor[ez]=1;
    trace->transparent[ez].id=1;assert(!REFINE&&expect[ep]!=(0xff000000u|((7u*255u/7u)<<16)));
    trace->transparent[ez].id=4;assert(!REFINE&&expect[ep]==(0xff000000u|((7u*255u/7u)<<16)));
    puts("PASS R247 later transparent actor recovers finer overlap; native underlying actor and guards preserved");

    /* R248: the neighbor supplying actor 4's texture row has itself
     * been overwritten by actor 5. The original recorded earlier sample
     * is valid even though the current destination is a skipped read. */
    trace->actor_count=5;
    trace->actors[4]=(ZTR207Actor){0x34000,8,10,8,8,100,0};
    rom[0x34000]=0x44;
    trace->prior[eo]=trace->sample[eo];
    trace->sample[eo]=(ZTR207ActorSample){0x31000,5,0,0x44,0x44,2};
    expect[ep]=0;assert(!REFINE&&expect[ep]==(0xff000000u|((7u*255u/7u)<<16)));
    assert(expect[ep+w]==(0xff000000u|((4u*255u/7u)<<16)));
    /* An unknown write or inconsistent earlier value is not a valid anchor. */
    v->smooth_view_cache.actor[eo]=3;expect[ep]=0;
    assert(!REFINE&&expect[ep]!=(0xff000000u|((7u*255u/7u)<<16)));
    v->smooth_view_cache.actor[eo]=1;trace->prior[eo].value=0x55;expect[ep]=0;
    assert(!REFINE&&expect[ep]!=(0xff000000u|((7u*255u/7u)<<16)));
    trace->prior[eo].value=0x44;trace->sample[eo].under_valid=0;expect[ep]=0;
    assert(!REFINE&&expect[ep]!=(0xff000000u|((7u*255u/7u)<<16)));
    trace->sample[eo].under_valid=2;
    puts("PASS R248 skipped actor recovers source anchor from overwritten neighboring cell; guards retained");

    /* R249: a second depth-approved skip sits over actor 4's skip.
     * The nearer skip is transparent at this subpixel, the older is not. */
    trace->transparent_prior[ez]=trace->transparent[ez];
    trace->transparent[ez]=(ZTR207ActorSample){0x31000,5,4,0x44,0x44,1};
    expect[ep]=0;assert(!REFINE&&expect[ep]==(0xff000000u|((7u*255u/7u)<<16)));
    rom[0x34003]=0x66;
    expect[ep]=0;assert(!REFINE&&expect[ep]==(0xff000000u|((6u*255u/7u)<<16)));
    rom[0x34003]=0;
    trace->transparent_prior[ez].value=0x55;expect[ep]=0;
    assert(!REFINE&&expect[ep]!=(0xff000000u|((7u*255u/7u)<<16)));
    trace->transparent_prior[ez].value=0x44;
    trace->transparent_prior[ez].id=1;expect[ep]=0;
    assert(!REFINE&&expect[ep]!=(0xff000000u|((7u*255u/7u)<<16)));
    trace->transparent_prior[ez].id=4;
    ZTR207ActorSample opaque=trace->sample[ez];
    memset(&trace->sample[ez],0,sizeof opaque);v->smooth_view_cache.actor[ez]=0;
    expect[ep]=0;assert(!REFINE&&expect[ep]==(0xff000000u|((7u*255u/7u)<<16)));
    trace->sample[ez]=opaque;v->smooth_view_cache.actor[ez]=1;
    puts("PASS R249 two skipped layers: front priority, older coverage, invalid history and background-only case");

    /* Rebuild the expected complete overlay after marking the new actor. */
    assert(!zt_r225_wall_overlay_at(trace,v->smooth_view_cache.raster,rom,sizeof rom,g->vdp.cram,v->window3d_raw,v->window3d_owner,v->smooth_view_cache.actor,v->window3d_palette,v->window3d_under,fw,fh,32,40,expect,n,w,&st));
    assert(!zt_r212_wall_edges(A,&edges));assert(!REFINE);
    #undef REFINE
    XImage im={.width=fw,.height=fh,.data=(char*)screen,.bits_per_pixel=32,.bytes_per_line=fw*4,.red_mask=0xff0000,.green_mask=0xff00,.blue_mask=0xff,.byte_order=LSBFirst};
    uint64_t start=zt_r213_monotonic_ns();zt_r176_overlay_ximage(v,&im,0,0,fw,fh);uint64_t submit=zt_r213_monotonic_ns()-start;
    assert(!v->window3d_cache_valid&&v->overlay_worker);
    /* The worker sees only its own copy even if GUI buffers are overwritten. */
    uint32_t *saved=malloc(sizeof v->window3d_raw);assert(saved);memcpy(saved,v->window3d_raw,sizeof v->window3d_raw);
    memset(v->window3d_raw,0,sizeof v->window3d_raw);wait_ready(v->overlay_worker);
    memcpy(v->window3d_raw,saved,sizeof v->window3d_raw);free(saved);
    zt_r176_overlay_ximage(v,&im,0,0,fw,fh);assert(v->window3d_cache_valid);
    for(unsigned y=0;y<h;y++)for(unsigned x=0;x<w;x++){uint32_t px=expect[y*w+x];if(!px)px=v->window3d_raw[((y+y0)*224/fh)*320+(x+x0)*320/fw];assert(screen[(y+y0)*fw+x+x0]==(px&0xffffff));}
    assert(screen[(y0+24u*4u)*fw+x0]==((4u*255u/7u)<<16));
    puts("PASS R224 actual async GUI restores opaque background at contracted wall edge");
    assert(screen[(y0+24u*4u)*fw+x0+8u]==(no_b[sky_src]&0xffffff));
    puts("PASS R225 actual async GUI reveals original hidden plane A at transparent contracted wall edge");
    assert(screen[(y0+ay*4u+2u)*fw+x0+ac*8u]==(no_b[asrc]&0xffffff));
    puts("PASS R226 actual async GUI reveals verified hidden plane A through finer actor silhouette; invalid/overlap/foreground guards");
    assert(screen[(y0+wy*4u+2u)*fw+x0+wc*8u]==((7u*255u/7u)<<16));
    puts("PASS R244 actual async GUI resamples verified earlier actor through finer silhouette; direct wall/unknown cases checked");
    assert(screen[(y0+(ey+1u)*4u)*fw+x0+ec*8u]==((7u*255u/7u)<<16));
    puts("PASS R246 actual async compositor expands verified transparent actor edge");
    unsigned highsample=(y0+ty*4u)*fw+x0+tc*8u+7u;
    assert(screen[highsample]==((2u*255u/7u)<<16|(3u*255u/7u)<<8));
    puts("PASS R222 live asynchronous compositor recovers a transparent wall interior using actual tile bank");
    /* R220: complete moving viewport survives a scene advance while a job
     * runs. Its own fallback pixels must not mix with a new native raster. */
    unsigned bg=(y0+4u)*fw+x0+4u;
    uint32_t before=screen[bg];assert(before!=0);
    v->present_pose.angle=1;zt_r176_overlay_ximage(v,&im,0,0,fw,fh);assert(v->window3d_cache_valid);
    wait_ready(v->overlay_worker);
    g->vblanks++;g->render_snapshot[0].serial=2;v->smooth_view_cache.head_tick=2;
    v->present_pose.angle=2;
    v->window3d_raw[(41u)*320+33u]=0xff123456u; /* unrelated new base pixel */
    memset(screen,0,(size_t)fw*fh*4);
    zt_r176_overlay_ximage(v,&im,0,0,fw,fh);
    assert(v->window3d_cache_valid&&v->r220_completed_key.scene==1&&v->r217_stale==0);
    assert(screen[bg]==before&&v->window3d_changed>10000u);
    wait_ready(v->overlay_worker);v->present_pose.angle=3;g->cadence_generation++;memset(screen,0,(size_t)fw*fh*4);
    zt_r176_overlay_ximage(v,&im,0,0,fw,fh);assert(!v->window3d_cache_valid&&v->r217_stale==1);
    for(size_t i=0;i<(size_t)fw*fh;i++)assert(!screen[i]);
    wait_ready(v->overlay_worker);zt_r176_overlay_ximage(v,&im,0,0,fw,fh);assert(v->window3d_cache_valid);
    /* No worker output is allowed across an age, palette or level change. */
    R217OverlayKey k=v->r220_completed_key;R217OverlayKey now=k;now.scene++;now.issued+=7;assert(!r220_overlay_compatible(&now,&k));
    now=k;now.cram[0]^=2;assert(!r220_overlay_compatible(&now,&k));
    now=k;now.level++;assert(!r220_overlay_compatible(&now,&k));
    /* R228: accepted scratch pose may be stationary for many VBlanks.
     * A new overlay job must be timestamped when submitted, not when the
     * scratch pose was first rendered. Normal DMA must not clear the cache. */
    g->render_snapshot[0].cadence_generation=g->cadence_generation;
    g->render_snapshot[0].vblank=g->vblanks;
    g->vblanks+=12;v->smooth_view_cache.r220_origin=0;
    g->vdp.dma_68k_active=1;
    v->window3d_raw[(41u)*320+33u]^=0x000100u;
    v->present_pose.angle=4;
    zt_r176_overlay_ximage(v,&im,0,0,fw,fh);
    wait_ready(v->overlay_worker);
    memset(screen,0,(size_t)fw*fh*4);
    zt_r176_overlay_ximage(v,&im,0,0,fw,fh);
    assert(v->window3d_cache_valid&&v->r220_completed_key.issued==g->vblanks);
    assert(v->window3d_changed>10000u&&screen[bg]!=0);
    for(unsigned i=0;i<4;i++){
        g->vblanks++;g->vdp.dma_68k_active=(i&1u);
        memset(screen,0,(size_t)fw*fh*4);
        zt_r176_overlay_ximage(v,&im,0,0,fw,fh);
        assert(v->window3d_cache_valid&&screen[bg]!=0);
    }
    g->vdp.dma_68k_active=0;
    /* Keep the exact cache stationary past the nominal late-frame limit,
     * then advance the pose and input image. A new job cannot complete
     * inside this call: the previous complete image must remain visible. */
    g->vblanks+=8;
    zt_r176_overlay_ximage(v,&im,0,0,fw,fh);
    assert(v->window3d_cache_valid&&v->r220_completed_key.issued==g->vblanks);
    g->vblanks++;v->present_pose.angle++;
    v->window3d_raw[(41u)*320+33u]^=0x010000u;
    memset(screen,0,(size_t)fw*fh*4);
    zt_r176_overlay_ximage(v,&im,0,0,fw,fh);
    assert(v->window3d_cache_valid&&screen[bg]!=0);
    wait_ready(v->overlay_worker);
    zt_r176_overlay_ximage(v,&im,0,0,fw,fh);
    assert(v->window3d_cache_valid&&v->r220_completed_key.pose.angle==v->present_pose.angle);
    puts("PASS R228 high-resolution viewport persists through repeated DMA, old stationary scratch pose and resumed movement");
    printf("PASS R220 live VDP ownership -> complete async viewport, late frame survives moving scene; %u independently changed pixels; transition/age/palette guards\n",v->window3d_changed);
    printf("PASS R217 async overlay: %zu exact pixels, %u wall replacements; stale scene rejected; initial submit %.3f ms; completed worker %.3f ms total\n",n,st.replaced_pixels,submit/1e6,v->r217_worker_time*1000);
    /* R229: GUI worker receives the selected live trace, not the failed
     * scratch cache. This must not be silently routed through scratch. */
    v->live_view_cache=malloc(sizeof *v->live_view_cache);assert(v->live_view_cache);
    *v->live_view_cache=v->smooth_view_cache;
    v->active_view_cache=v->live_view_cache;
    v->smooth_view_cache.used=v->smooth_view_cache.actor_valid=0;
    v->window3d_cache_valid=v->r220_attempted_valid=0;
    v->live_view_cache->head_tick=3;g->render_snapshot[0].serial=3;
    zt_r176_overlay_ximage(v,&im,0,0,fw,fh);wait_ready(v->overlay_worker);
    zt_r176_overlay_ximage(v,&im,0,0,fw,fh);
    assert(v->window3d_cache_valid&&v->r220_completed_key.scene==3&&v->window3d_changed>10000u);
    puts("PASS R229 actual GUI overlay uses selected live trace despite failed scratch cache");
    /* Identical pose/raster/scene, but a different trace origin: don't
     * skip presentation or suppress the new overlay submission. */
    v->last_present_source=2;
    assert(r232_same_present_source(v,1));
    v->smooth_view_cache=*v->live_view_cache;
    v->active_view_cache=&v->smooth_view_cache;
    assert(!r232_same_present_source(v,1));
    R217OverlayKey live_key=v->r220_completed_key,scratch_key=live_key;
    scratch_key.source=1;
    assert(!r217_key_equal(&live_key,&scratch_key));
    assert(r220_overlay_compatible(&scratch_key,&live_key));
    zt_r176_overlay_ximage(v,&im,0,0,fw,fh);
    assert(v->window3d_cache_valid&&v->r220_completed_key.source==2);
    wait_ready(v->overlay_worker);
    zt_r176_overlay_ximage(v,&im,0,0,fw,fh);
    assert(v->window3d_cache_valid&&v->r220_completed_key.source==1);
    puts("PASS R232 same-pose live-to-scratch handoff refreshes geometry without dropping the complete image");
    /* Force a transient worker failure at completion (not a successful
     * zero-sample job). Same stationary key must retry, not stay native. */
    v->window3d_cache_valid=v->r220_attempted_valid=0;
    zt_r176_overlay_ximage(v,&im,0,0,fw,fh);wait_ready(v->overlay_worker);
    pthread_mutex_lock(&v->overlay_worker->lock);
    v->overlay_worker->ok=0;
    pthread_mutex_unlock(&v->overlay_worker->lock);
    zt_r176_overlay_ximage(v,&im,0,0,fw,fh);
    assert(!v->window3d_cache_valid&&v->r232_retry_vblank==g->vblanks+4u);
    for(unsigned i=0;i<3;i++){
        g->vblanks++;
        zt_r176_overlay_ximage(v,&im,0,0,fw,fh);
        assert(!r217_overlay_ready(v->overlay_worker));
    }
    g->vblanks++;
    zt_r176_overlay_ximage(v,&im,0,0,fw,fh);wait_ready(v->overlay_worker);
    zt_r176_overlay_ximage(v,&im,0,0,fw,fh);
    assert(v->window3d_cache_valid&&v->r232_retry_vblank==0);
    puts("PASS R232 failed stationary high-resolution job retries after four VBlanks and recovers");
    /* R261: a completed nonempty result may be rejected while the trace
     * disappears and the palette is temporarily incompatible. If its
     * original input returns, it must be eligible for a fresh job. */
    v->window3d_cache_valid=v->r220_attempted_valid=0;
    zt_r176_overlay_ximage(v,&im,0,0,fw,fh);wait_ready(v->overlay_worker);
    v->smooth_view_cache.used=0;
    g->vdp.cram[0]^=2;
    zt_r176_overlay_ximage(v,&im,0,0,fw,fh);
    assert(!v->window3d_cache_valid&&!v->r220_attempted_valid);
    v->smooth_view_cache.used=1;g->vdp.cram[0]^=2;
    zt_r176_overlay_ximage(v,&im,0,0,fw,fh);wait_ready(v->overlay_worker);
    zt_r176_overlay_ximage(v,&im,0,0,fw,fh);assert(v->window3d_cache_valid);
    puts("PASS R261 rejected nonempty job can resubmit when its original input returns");
    /* Empty success is still terminal for an identical input. */
    v->window3d_cache_valid=v->r220_attempted_valid=0;
    zt_r176_overlay_ximage(v,&im,0,0,fw,fh);wait_ready(v->overlay_worker);
    pthread_mutex_lock(&v->overlay_worker->lock);
    v->overlay_worker->stats.replaced_pixels=0;v->overlay_worker->edges=v->overlay_worker->actors=0;
    pthread_mutex_unlock(&v->overlay_worker->lock);
    zt_r176_overlay_ximage(v,&im,0,0,fw,fh);
    assert(!v->window3d_cache_valid&&v->r220_attempted_valid&&!v->overlay_worker->busy);
    puts("PASS R261 empty successful jobs do not spin");
#ifndef ZT_R261_BASELINE
    v->window3d_cache_valid=1;v->last_present_valid=v->r216_sent_valid=1;v->dirty=0;
    r261_repaint(v,1);
    assert(!v->last_present_valid&&!v->r216_sent_valid&&!v->dirty&&v->window3d_cache_valid&&v->r220_attempted_valid);
    v->host_menu_open=1;r261_repaint(v,1);assert(v->dirty);
    v->host_menu_open=0;v->dirty=0;r261_repaint(v,0);assert(v->dirty);
    puts("PASS R261 gameplay repaint preserves cached 3D and requests a full upload; menu/frontend dirty path retained");
#endif
    /* R265: force a periodic band in a region not replaced by geometry,
     * then toggle the enhancement without changing scene or pose. */
    v->window3d_cache_valid=v->r220_attempted_valid=0;
    for(unsigned yy=42;yy<45;yy++)for(unsigned xx=80;xx<160;xx++){
        unsigned at=yy*320+xx;
        v->window3d_owner[at]=UINT16_MAX;
        v->window3d_raw[at]=(xx&1u)?0xffa08060u:0xff604020u;
    }
    const size_t stripe_screen=(size_t)(42u*4u)*fw+100u*4u;
    const size_t stripe_view=(size_t)(2u*4u)*w+(100u-32u)*4u;
    zt_r176_overlay_ximage(v,&im,0,0,fw,fh);wait_ready(v->overlay_worker);
    zt_r176_overlay_ximage(v,&im,0,0,fw,fh);
    assert(v->window3d_cache_valid&&v->window3d_cached_rgb[stripe_view]==0x604020u);
    v->enhancements.remove_vertical_striping=1;
    zt_r176_overlay_ximage(v,&im,0,0,fw,fh);
    assert(!v->window3d_cache_valid);wait_ready(v->overlay_worker);
    zt_r176_overlay_ximage(v,&im,0,0,fw,fh);
    assert(v->window3d_cache_valid&&v->r265_stripes>0&&v->window3d_cached_rgb[stripe_view]==0x806040u&&screen[stripe_screen]==0x806040u);
    v->enhancements.remove_vertical_striping=0;
    zt_r176_overlay_ximage(v,&im,0,0,fw,fh);assert(!v->window3d_cache_valid);wait_ready(v->overlay_worker);
    zt_r176_overlay_ximage(v,&im,0,0,fw,fh);assert(v->window3d_cache_valid&&v->r265_stripes==0&&v->window3d_cached_rgb[stripe_view]==0x604020u);
    puts("PASS R265 actual high-resolution worker and XImage stripe filter toggle, stale filter state rejected");
    /* R269: exercise source-aware opaque wall pairs in the actual worker.
     * Distinct verified original colors must be kept rather than averaged. */
    trace=&v->smooth_view_cache.walls;
    for(unsigned c=90;c<94;c++){
        ZTR206WallColumn *p=&trace->column[c];
        memset(p,0,sizeof *p);p->valid=p->shade_observed=1;p->segment=0x123;p->height256=80u*256u;
        for(unsigned i=0;i<256;i++)p->shade[i]=(uint8_t)i;
        for(unsigned y=0;y<80;y++){
            unsigned o=off(c,y);trace->wall[o]=1;v->smooth_view_cache.actor[o]=0;v->smooth_view_cache.raster[o]=0x26;
            trace->sample[o].id=trace->transparent[o].id=trace->transparent_prior[o].id=0;
            for(unsigned lane=0;lane<2;lane++){
                unsigned src=(40u+y)*320u+32u+2u*c+lane,ci=lane?6u:2u;
                v->window3d_owner[src]=(uint16_t)o;v->window3d_palette[src]=(uint8_t)ci;
                v->window3d_raw[src]=0xff000000u|((ci*255u/7u)<<16);
            }
        }
    }
    memset(rom+0x12ef26u,0x26,512);
    v->window3d_cache_valid=v->r220_attempted_valid=0;
    const size_t wall_view=161u*w+90u*8u+5u;
    zt_r176_overlay_ximage(v,&im,0,0,fw,fh);wait_ready(v->overlay_worker);
    zt_r176_overlay_ximage(v,&im,0,0,fw,fh);
    assert(v->window3d_cache_valid&&v->window3d_cached_rgb[wall_view]==((6u*255u/7u)<<16));
    v->enhancements.remove_vertical_striping=1;
    zt_r176_overlay_ximage(v,&im,0,0,fw,fh);wait_ready(v->overlay_worker);
    zt_r176_overlay_ximage(v,&im,0,0,fw,fh);
    assert(v->window3d_cache_valid&&v->window3d_cached_rgb[wall_view]==((2u*255u/7u)<<16));
    puts("PASS R269 actual worker source-aware opaque wall pair correction and option switch");
    /* R281: test worker reload and real destination pixels, independently of
       the full retail harness. The fixture uses a one-pixel edited PNG. */
    {
    char hd_dir[]="/tmp/zt_r281_worker_XXXXXX";assert(mkdtemp(hd_dir));
    char hd_refdir[256],hd_ref[256],hd_art[256];
    snprintf(hd_refdir,sizeof hd_refdir,"%s/reference",hd_dir);assert(!mkdir(hd_refdir,0700));
    snprintf(hd_ref,sizeof hd_ref,"%s/reference/sprite_030000.png",hd_dir);
    snprintf(hd_art,sizeof hd_art,"%s/sprite_030000.png",hd_dir);
    uint8_t ref_pixels[4096];for(unsigned i=0;i<1024;i++){ref_pixels[4*i]=3u*255u/7u;ref_pixels[4*i+1]=0;ref_pixels[4*i+2]=0;ref_pixels[4*i+3]=255;}
    png_image ref_im={.version=PNG_IMAGE_VERSION,.width=32,.height=32,.format=PNG_FORMAT_RGBA};
    assert(png_image_write_to_file(&ref_im,hd_ref,0,ref_pixels,0,NULL));
    uint8_t green[4]={0,255,0,255};png_image art_im={.version=PNG_IMAGE_VERSION,.width=1,.height=1,.format=PNG_FORMAT_RGBA};
    assert(png_image_write_to_file(&art_im,hd_art,0,green,0,NULL));
    unsigned wc=91,wy=40,wo=off(wc,wy),ws=(40u+wy)*320u+32u+2u*wc;
    trace->actor_count=trace->actor_stores=1;trace->actors[0]=(ZTR207Actor){0x30000,91,40,1,1,100,0};
    trace->sample[wo]=(ZTR207ActorSample){0x31000,1,0,0x33,0,1};trace->transparent[wo].id=0;
    v->smooth_view_cache.actor[wo]=1;v->smooth_view_cache.raster[wo]=0x33;
    rom[0x30000]=0x33;rom[0x31000+0x33]=0x33;
    for(unsigned l=0;l<2;l++){v->window3d_owner[ws+l]=wo;v->window3d_palette[ws+l]=3;v->window3d_raw[ws+l]=0xff000000u|((3u*255u/7u)<<16);}
    /* Restore the red-only palette entry used by the fixture. */
    g->vdp.cram[6]=0;g->vdp.cram[7]=6;
    v->enhancements.remove_vertical_striping=0;
    v->enhancements.high_resolution_hud=1;v->hd_epoch++;strcpy(v->hd_world_root,hd_dir);
    v->window3d_cache_valid=v->r220_attempted_valid=0;
    zt_r176_overlay_ximage(v,&im,0,0,fw,fh);wait_ready(v->overlay_worker);
    zt_r176_overlay_ximage(v,&im,0,0,fw,fh);
    size_t hd_view=(size_t)wy*4u*w+wc*8u,hd_screen=(size_t)(40u+wy)*4u*fw+(32u+2u*wc)*4u;
    assert(v->window3d_cache_valid&&v->window3d_cached_rgb[hd_view]==0x00ff00u&&screen[hd_screen]==0x00ff00u);
    v->enhancements.high_resolution_hud=0;v->hd_epoch++;
    zt_r176_overlay_ximage(v,&im,0,0,fw,fh);assert(!v->window3d_cache_valid);wait_ready(v->overlay_worker);
    zt_r176_overlay_ximage(v,&im,0,0,fw,fh);assert(v->window3d_cache_valid&&v->window3d_cached_rgb[hd_view]!=0x00ff00u);
    assert(!unlink(hd_art)&&!unlink(hd_ref)&&!rmdir(hd_refdir)&&!rmdir(hd_dir));
    puts("PASS R281 actual worker world sprite, 1x1 arbitrary PNG, toggle invalidates old image");
    }
    free(v->live_view_cache);
    r217_overlay_destroy(v->overlay_worker);free(v->window3d_cached_rgb);free(expect);free(screen);free(v);free(g);return 0;
}
