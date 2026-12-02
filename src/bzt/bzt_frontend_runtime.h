#ifndef BZT_FRONTEND_RUNTIME_H
#define BZT_FRONTEND_RUNTIME_H
#include "bzt_frontend_menu.h"
#include "native_host_timing_r156.h"
#include "native_cheats_r165.h"
#include "native_enhancements_r160.h"
#include "bzt_map.h"
#include "bzt_renderer_setup.h"
#include "bzt_automap_draw_r533.h"
#include "native_menu_vdp.h"
#include "native_z80_r164.h"
#include "native_audio_r164.h"
#include "bzt_modern_r549.h"
/* Host-driven July frontend through character confirmation. Intro,
 * password success/editor, linked-player and gameplay entry are bounded. */
typedef enum { BZT_MENU_FADE=0, BZT_MENU_READY, BZT_MENU_START, BZT_MENU_OPTIONS, BZT_MENU_FAULT, BZT_MENU_CONFIG, BZT_MENU_PASSWORD, BZT_MENU_SOUND_UNVERIFIED, BZT_MENU_PARENT, BZT_CHARACTER_FADE, BZT_CHARACTER_READY, BZT_CHARACTER_SCROLL, BZT_CHARACTER_EXIT_FADE, BZT_GAME_BOUNDARY, BZT_GAME_GRAPHICS_WAIT, BZT_GAME_TRANSFER_WAIT, BZT_GAME_PALETTE_WAIT, BZT_GAME_FIRST_VBLANK_WAIT, BZT_GAME_FRAME_AUTOMAP_WAIT, BZT_GAME_FRAME_RENDER_WAIT } BZTMenuPhase;
typedef struct {
 const BZTProfile *profile; uint8_t *rom; size_t size;
 uint8_t ram[65536], zram[8192], io[16]; ZTNativeMenuVDP vdp; ZTZ80 z80; ZTAudio audio;
 ZTBus bus; BZTFade fade; BZTMenuPhase phase;
 unsigned frames,audio_ticks,hv_reads,unknown_io,selection,moves,commands;
 uint32_t next_pc;
 unsigned rays_returned;
 BZTAutomapDraw automap_draw;
 unsigned scroll_left; int scroll_delta,rotation_column;
 unsigned gameplay_ticks;
 BZTModernInput modern;
 ZTR165Cheats cheats;
 BZTRaySeed first_ray, ray_cursor, suspended_ray;
 BZTRayTrace suspended_trace;
 BZTRayTrace ray_trace;
 BZTWallSpan wall_span;
 BZTMap campaign_map; BZTFloorState campaign_floor;
 uint16_t sr,game_wait_frame; uint8_t held,reset,previous,release_gate,audio_ready;
 int error;
} BZTFrontend;
int bzt_frontend_open(BZTFrontend *,const char *path,int output_audio);
void bzt_frontend_close(BZTFrontend *);
int bzt_frontend_audio_idle(BZTFrontend *);
int bzt_frontend_wait_vblank(BZTFrontend *);
int bzt_frontend_grant(void *,unsigned);
int bzt_frontend_player_damage(BZTFrontend *,unsigned,int16_t,int16_t,int);
unsigned bzt_frontend_scanner_state(void *);
int bzt_frontend_toggle_scanner(void *);
int bzt_frontend_quicksave(BZTFrontend *,const char *);
int bzt_frontend_quickload(BZTFrontend *,const char *);
int bzt_frontend_restart(BZTFrontend *,const char *,int);
int bzt_frontend_pose(const BZTFrontend *,ZTR156ScenePose *,unsigned *);
/* Shared native VDP presentation filters. Return 0 on success; never write RAM/VDP. */
int bzt_frontend_present_frame(const BZTFrontend *,const ZTR160Enhancements *,uint32_t pixels[320*224]);
int bzt_frontend_present_pose_enhanced(const BZTFrontend *,BZTFrontend *,const ZTR156ScenePose *,unsigned,double,const ZTR160Enhancements *,uint32_t pixels[320*224]);
int bzt_frontend_present_pose(const BZTFrontend *,BZTFrontend *scratch,const ZTR156ScenePose *,unsigned previous_heading,double alpha,uint32_t pixels[320*224]);
int bzt_frontend_audio_host_tick(BZTFrontend *);
unsigned bzt_frontend_host_options_get(void *);
int bzt_frontend_host_options_set(void *,unsigned);
int bzt_frontend_step(BZTFrontend *,uint8_t buttons);
int bzt_frontend_step_controls(BZTFrontend *,uint8_t buttons,const ZTR160Motion *);
int bzt_frontend_in_gameplay(const BZTFrontend *);
int bzt_frontend_can_resume(const BZTFrontend *);
unsigned bzt_frontend_kick_overlay(const BZTFrontend *,uint32_t pixels[320*224]);
int bzt_frontend_run_window(const char *path);
int bzt_frontend_dump(const char *path,const char *ppm);
#endif
