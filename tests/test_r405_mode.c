#define _POSIX_C_SOURCE 200809L
#include "native_window3d_r176.h"
#include "../src/multiplayer/zt_mp_mode.c"
#include <assert.h>
int main(int argc,char **argv){
 assert(argc==2);uint8_t *rom=malloc(2097152);FILE*f=fopen(argv[1],"rb");assert(rom&&f&&fread(rom,1,2097152,f)==2097152);fclose(f);
 ZtMpSetup setup;zt_mp_defaults(&setup);setup.enabled=1;setup.humans=2;setup.bots=0;setup.deathmatch=1;setup.level=16;setup.score_limit=0;setup.time_limit=0;setup.character[0]=0;setup.character[1]=4;
 ZtMpMode*m=zt_mp_mode_start(rom,2097152,&setup,1,0,100,1);assert(m);ZTR160Enhancements e={0};e.quick_kick=1;e.smooth_automap=1;e.window_resolution_3d=1;e.remove_vertical_striping=1;e.smooth_gradients=1;e.remove_checkerboarding=1;zt_mp_mode_options(m,&e,100,1);
 ZtMpCommand cmd[36]={0};for(unsigned n=1;n<=240;n++){assert(zt_mp_mode_vblank(m,cmd)==1);assert(m->session.ticks==n/4);}assert(m->session.ticks==60);printf("PASS 240 VBlanks -> 60 shared gameplay ticks; audio active=%d commands=%llu\n",m->audio_on,(unsigned long long)m->audio.commands);
 ZtMpCombatWorld*w=m->session.worlds[16].context;ZtMpCombatMember*a=m->session.actors[0],*b=m->session.actors[1];unsigned grid=GRID+1024*a->ram[0x1029],cell=0;
 for(unsigned j=33;j<991;j++)if(j%32>0&&j%32<31&&!w->ram[0x7bc6+w->ram[grid+j]]&&!w->ram[0x7bc6+w->ram[grid+j-32]]){cell=j;break;}
 assert(cell);
 put(a->ram,0xdec,cell%32*256+128);put(a->ram,0xdee,cell/32*256+128);put(b->ram,0xdec,word(a->ram,0xdec));put(b->ram,0xdee,word(a->ram,0xdee)-64);put(a->ram,0xe04,0);put(a->ram,0xe00,word(rom,0x8124));put(a->ram,0xe02,word(rom,0x8126));put(a->ram,0xe7e,0);put(a->ram,0xe1a,0);put(a->ram,0xdf0,0);put(a->ram,0xdf2,0);put(b->ram,0xdf0,0);put(b->ram,0xdf2,0);put(b->ram,0xde4,100);
 /* Isolate kick from retail enemy attack during this controlled live-mode test. */
 for(unsigned i=0;i<w->life.snapshot.count;i++){unsigned s=w->life.snapshot.order[i];w->ram[0x11e8+s*76+31]=100;}assert(zt_mp_pool_refresh(w->ram,&w->life));
 unsigned hp=word(b->ram,0xde4);cmd[0].flags=ZT_MP_CMD_KICK;assert(zt_mp_mode_vblank(m,cmd)==1);cmd[0].flags=0;for(unsigned n=0;n<3;n++)assert(zt_mp_mode_vblank(m,cmd)==1);assert(m->world.kick_phase[0]==1);for(unsigned n=0;n<4;n++)assert(zt_mp_mode_vblank(m,cmd)==1);assert(m->world.kick_phase[0]==2);printf("integrated kick hit=%u peer=%u health=%u->%u\n",w->result.kicks[0].hit,w->result.kicks[0].peer,hp,word(b->ram,0xde4));assert(w->result.kicks[0].hit&&w->result.kicks[0].peer==1&&word(b->ram,0xde4)<hp);
 const uint32_t*px;unsigned width,height;assert(zt_mp_mode_frame(m,&px,&width,&height));const ZtMpRenderView*v=zt_mp_mode_view(m,0),*v2=zt_mp_mode_view(m,1);assert(v&&v2&&v->map_valid&&v2->map_valid&&v->kick_phase==2);assert(v->map_cells==10&&v2->map_cells==10);for(unsigned n=0;n<5;n++)zt_mp_mode_zoom_change(m,0,-1);assert(zt_mp_mode_frame(m,&px,&width,&height));assert(v->map_cells==32&&v2->map_cells==10);assert(v->subject==0&&v2->subject==1);
 ZtMpRenderView *base=calloc(1,sizeof *base),*armed_view=calloc(1,sizeof *armed_view);uint32_t *bp=malloc(320*224*4),*ap=malloc(320*224*4);assert(base&&armed_view&&bp&&ap);ZtMpFrame tmp;
 /* Generate a live native weapon event for the held weapon. */
 ZtMpCombatMember roster[36]={0};roster[0]=*a;roster[1]=*b;ZtMpWeaponEvent weapon={0};
 assert(zt_mp_weapon_step(w->ram,&w->life,a,0,3,roster,1,0,0,rom,2097152,&weapon)==1);printf("weapon kind=%u sprites=%u\n",weapon.sprite_kind,weapon.sprite_count);assert(weapon.sprite_count);
 assert(zt_mp_hud_frame_roster_view(&e,m->world.templates[0],w,a,0,0,NULL,NULL,0,bp,&tmp,base,NULL));assert(zt_mp_hud_frame_roster_view(&e,m->world.templates[0],w,a,0,0,&weapon,NULL,0,ap,&tmp,armed_view,NULL));
 unsigned vx,vy,changed=0;assert(!zt_r209_find_view(&base->vdp,base->owner,&vx,&vy));for(unsigned y=0;y<224;y++)for(unsigned x=0;x<320;x++){unsigned i=y*320+x;if(base->raw[i]!=armed_view->raw[i]){assert(x>=vx&&x<vx+256&&y>=vy&&y<vy+80);changed++;}}printf("weapon clipped to %u,%u 256x80, changed pixels=%u\n",vx,vy,changed);assert(changed);free(base);free(armed_view);free(bp);free(ap);
puts("PASS independent HUD radar and zoom, Quick Kick routed through live mode");zt_mp_mode_stop(m);free(rom);return 0;
}
