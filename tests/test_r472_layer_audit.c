/* Compare live single-player native render snapshots to the multiplayer renderer
 * with the very same world, player pose and no additional actors. */
#define main previous_shared_tick_test
#include "test_r420_shared_tick.c"
#include "../src/native_window3d_r176.h"
#undef main
#ifdef ZT_R470_COMPOSITOR
#include "r470_compositor_extract.h"
static uint64_t compared_hd,changed_hd;static unsigned hd_frames,hd_mismatch;
static void compare_hd(const ZTR158Game*g,const ZTR158Pose*p,const ZtMpRenderView*m,unsigned mode){
 R217OverlayWorker *a=calloc(1,sizeof *a),*b=calloc(1,sizeof *b);assert(a&&b);
 unsigned vx,vy,x,y;assert(!zt_r209_find_view(&m->vdp,m->owner,&vx,&vy));
 R217OverlayKey k={.fw=mode&1?1257:1280,.fh=mode&1?879:896,.vx=vx,.vy=vy,.geometry=1,.destripe=!!(mode&2),.gradients=!!(mode&2)};
 assert(!zt_r208_window_rect(k.fw,k.fh,vx,vy,&x,&y,&k.w,&k.h));memcpy(k.cram,m->vdp.cram,sizeof k.cram);
 a->key=k;a->rom=g->cpu.rom;a->rom_len=g->cpu.rom_len;a->walls=m->walls;
 memcpy(a->raster,m->raster,sizeof a->raster);memcpy(a->protect,m->protect,sizeof a->protect);memcpy(a->raw,m->raw,sizeof a->raw);memcpy(a->base,m->base,sizeof a->base);memcpy(a->owner,m->owner,sizeof a->owner);memcpy(a->palette,m->palette,sizeof a->palette);memcpy(a->under,m->under,sizeof a->under);memcpy(a->dither_map,m->dither_map,sizeof a->dither_map);
 *b=*a;assert(!zt_r206_render_view_trace(g,p,b->raster,b->protect,&b->walls));
 r454_overlay_compose(a);r454_overlay_compose(b);assert(a->ok&&b->ok);
 size_t count=(size_t)k.w*k.h;unsigned mismatches=0;for(size_t i=0;i<count;i++)mismatches+=a->pixels[i]!=b->pixels[i];
 if(mismatches){printf("HD mismatch pose=%u,%u,%u,%d mode=%u pixels=%u\n",p->x,p->y,p->angle,p->vertical,mode,mismatches);hd_mismatch++;}
 compared_hd+=count;changed_hd+=a->changed;hd_frames++;
 free(a->pixels);free(b->pixels);free(a);free(b);
}
#endif
static unsigned diff(const uint8_t *a,const uint8_t*b,size_t n){unsigned k=0;for(size_t i=0;i<n;i++)k+=a[i]!=b[i];return k;}
int main(int argc,char**argv){assert(argc==2);uint8_t*rom=malloc(2097152);FILE*f=fopen(argv[1],"rb");assert(rom&&f&&fread(rom,1,2097152,f)==2097152);fclose(f);
unsigned long owner_diff=0,wall_owner_diff=0,non_sprite_owner_diff=0,raw_diff=0,raw_non_sprite_diff=0,total=0; unsigned cases=0, mismatches=0, pitch_cases=0, pitch_mismatches=0, turn_cases=0, turn_mismatches=0; uint32_t *ref_rgb=malloc(320*224*4); uint16_t *ref_owner=malloc(320*224*2); uint8_t *layers=malloc(320*224*2); assert(ref_rgb&&ref_owner&&layers);for(unsigned env=0;env<3;env++){
ZtMpSetup s;zt_mp_defaults(&s);s.enabled=1;s.humans=2;s.bots=0;s.level=env*16;s.deathmatch=0;memset(s.character,0,sizeof s.character);ZtMpMode*m=zt_mp_mode_start(rom,2097152,&s,0,0,100,1);assert(m);ZTR158Game*g=m->world.source;assert(!zt_r208_game_options(g,0,1));
uint64_t last=0;unsigned n=0;uint32_t *pixels=malloc(320*224*4);ZtMpRenderView *meta=calloc(1,sizeof *meta);assert(pixels&&meta);ZTR160Enhancements opt={0};opt.window_resolution_3d=1;ZtMpFrame out;
for(unsigned t=0;t<400&&n<24;t++){
 assert(zt_r158_game_vblank(g,(t/40)%2?5:9,0)==ZT_R158_AT_VBLANK);const ZTR208RenderSnapshot *snap=zt_r208_displayed_snapshot(g);if(!snap||snap->serial==last||snap->ram[0x28fc]!=s.level)continue;last=snap->serial;
 ZtMpCombatWorld w={0};ZtMpCombatMember p={0};w.ram=(uint8_t*)snap->ram;p.ram=(uint8_t*)snap->ram;p.alive=1;ZTR158Pose pose={snap->pose[0],snap->pose[1],snap->pose[2],(int16_t)snap->pose[3],snap->serial};
 uint8_t ref[10240];assert(!zt_r158_render_view_scratch(g,&pose,ref));unsigned exact=diff(ref,snap->raster,10240);int ok=zt_mp_hud_frame_roster_view(&opt,g,&w,&p,word(snap->ram,0xeb6),0,NULL,NULL,0,pixels,&out,meta,&pose);if(!ok||!meta->trace_valid){printf("reject env=%u t=%u ok=%d exact=%u\n",env,t,ok,exact);continue;}
 unsigned d=diff(ref,meta->raster,10240);assert(!zt_r225_vdp_frame_owner(&g->vdp,ref_rgb,ref_owner,layers,layers+320*224,320,320,224));unsigned vx,vy;assert(!zt_r209_find_view(&meta->vdp,meta->owner,&vx,&vy));unsigned bg=0,wall=0,bdiff=0,wdiff=0,cram=diff((uint8_t*)g->vdp.cram,(uint8_t*)meta->vdp.cram,sizeof g->vdp.cram);for(unsigned y=vy;y<vy+80;y++)for(unsigned x=vx;x<vx+256;x++){unsigned i=y*320+x;total++;raw_diff+=ref_rgb[i]!=meta->raw[i];owner_diff+=ref_owner[i]!=meta->owner[i]; if(ref_owner[i]<10240 && meta->owner[i]<10240)wall_owner_diff+=ref_owner[i]!=meta->owner[i]; if(ref_owner[i]!=UINT16_MAX && meta->owner[i]!=UINT16_MAX){raw_non_sprite_diff+=ref_rgb[i]!=meta->raw[i];non_sprite_owner_diff+=ref_owner[i]!=meta->owner[i];}if(ref_owner[i]!=meta->owner[i])continue;if(ref_owner[i]!=UINT16_MAX&&(ref_owner[i]&ZT_R221_BACKGROUND_OWNER)){bg++;bdiff+=ref_rgb[i]!=meta->raw[i];}else if(ref_owner[i]<10240){wall++;wdiff+=ref_rgb[i]!=meta->raw[i];}}printf("VDP bg=%u/%u wall=%u/%u cram=%u\n",bdiff,bg,wdiff,wall,cram);if(d||exact||bdiff||wdiff||cram)mismatches++;printf("region=%u pose=%u,%u,%u,%d native_replay_diff=%u mp_diff=%u env=%u range=%u\n",env,pose.x,pose.y,pose.angle,pose.vertical,exact,d,word(snap->ram,0xeb2),word(snap->ram,0xeb4));
 for(int v=-12;v<=12;v+=6){if(!v)continue;ZTR158Pose p2=pose;p2.vertical=v;
 uint8_t r2[10240];assert(!zt_r158_render_view_scratch(g,&p2,r2));assert(zt_mp_hud_frame_roster_view(&opt,g,&w,&p,word(snap->ram,0xeb6),0,NULL,NULL,0,pixels,&out,meta,&p2)&&meta->trace_valid);
 
#ifdef ZT_R470_COMPOSITOR
 if(n%4==0&&v==6)for(unsigned mode=0;mode<4;mode++)compare_hd(g,&p2,meta,mode);
#endif
 unsigned pd=diff(r2,meta->raster,10240);pitch_mismatches+=pd!=0;pitch_cases++;if(pd)printf("pitch region=%u v=%d diff=%u\n",env,v,pd);}

 if(n%8==0)for(unsigned angle=0;angle<512;angle+=16){ZTR158Pose p3=pose;p3.angle=angle;
  uint8_t r3[10240];assert(!zt_r158_render_view_scratch(g,&p3,r3));assert(zt_mp_hud_frame_roster_view(&opt,g,&w,&p,word(snap->ram,0xeb6),0,NULL,NULL,0,pixels,&out,meta,&p3)&&meta->trace_valid);
  unsigned td=diff(r3,meta->raster,10240);turn_mismatches+=td!=0;turn_cases++;if(td)printf("turn region=%u angle=%u diff=%u\n",env,angle,td);}
 fflush(stdout);n++;cases++;
}printf("region=%u cases=%u\n",env,n);assert(n==24);free(meta);free(pixels);zt_mp_mode_stop(m);
}printf("cases=%u differences=%u\n",cases,mismatches);printf("LAYERS total=%lu owner_diff=%lu wall_owner_diff=%lu raw_diff=%lu non_sprite_diff=%lu non_sprite_owner_diff=%lu\n",total,owner_diff,wall_owner_diff,raw_diff,raw_non_sprite_diff,non_sprite_owner_diff);printf("pitch cases=%u mismatches=%u\n",pitch_cases,pitch_mismatches);printf("turn cases=%u mismatches=%u\n",turn_cases,turn_mismatches);free(layers);free(ref_owner);free(ref_rgb);free(rom);
#ifdef ZT_R470_COMPOSITOR
 printf("HD frames=%u pixels=%llu changed=%llu mismatched_frames=%u\n",hd_frames,(unsigned long long)compared_hd,(unsigned long long)changed_hd,hd_mismatch);if(hd_mismatch||hd_frames!=72||!changed_hd)return 1;
#endif
 return non_sprite_owner_diff||raw_non_sprite_diff||mismatches||pitch_mismatches||turn_mismatches||cases!=72||pitch_cases!=288||turn_cases!=288;}
