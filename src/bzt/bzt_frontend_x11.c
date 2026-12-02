#define _POSIX_C_SOURCE 200809L
#include "bzt_frontend_runtime.h"
#include "native_host_menu_adapter.h"
#include "native_host_timing_r156.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#ifdef ZT_HAVE_X11
#include <X11/Xlib.h>
#include <X11/Xutil.h>
#include <X11/keysym.h>
#include <time.h>
static unsigned long channel(unsigned value,unsigned long mask){if(!mask)return 0;unsigned shift=0;while(!(mask&1)){mask>>=1;shift++;}return (((unsigned long)value*mask+127)/255)<<shift;}
/* Persistent full-window staging image: never clear the visible window before
 * uploading its replacement. Letterboxing is composed offscreen. */
typedef struct { XImage *image; unsigned width,height,vw,vh; unsigned long lut[3][256]; unsigned *xmap; } BZTPresent;
static void present_free(BZTPresent *p){if(p->image)XDestroyImage(p->image);free(p->xmap);memset(p,0,sizeof *p);}
static int draw_pixels(Display*d,Window w,GC gc,const uint32_t *pixels,unsigned width,unsigned height,BZTPresent*p){
 int screen=DefaultScreen(d);
 if(!width||!height||width>8192||height>8192)return -1;
 if(!p->image||width!=p->width||height!=p->height){
  present_free(p);unsigned vw=width,vh=height;if((uint64_t)width*224>(uint64_t)height*320)vw=height*320/224;else vh=width*224/320;if(!vw||!vh)return -1;
  XImage*im=XCreateImage(d,DefaultVisual(d,screen),(unsigned)DefaultDepth(d,screen),ZPixmap,0,NULL,width,height,32,0);if(!im)return -1;
  im->data=calloc((size_t)im->bytes_per_line,height);p->image=im;p->xmap=malloc(vw*sizeof *p->xmap);if(!im->data||!p->xmap){present_free(p);return -1;}
  p->width=width;p->height=height;p->vw=vw;p->vh=vh;
  for(unsigned i=0;i<256;i++){p->lut[0][i]=channel(i,im->red_mask);p->lut[1][i]=channel(i,im->green_mask);p->lut[2][i]=channel(i,im->blue_mask);}
  for(unsigned x=0;x<vw;x++)p->xmap[x]=x*320/vw;
 }
 XImage*im=p->image;unsigned vw=p->vw,vh=p->vh,ox=(width-vw)/2,oy=(height-vh)/2;
 const uint16_t endian=1;int native_order=(*(const uint8_t*)&endian?LSBFirst:MSBFirst)==im->byte_order;
 int direct=im->bits_per_pixel==32&&native_order&&im->bytes_per_line%4==0&&im->xoffset==0;
 for(unsigned y=0;y<vh;y++){
  const uint32_t*src=pixels+(y*224/vh)*320;uint32_t*dst=direct?(uint32_t*)(void*)(im->data+(size_t)(y+oy)*im->bytes_per_line)+ox:NULL;
  if(dst&&im->red_mask==0xff0000&&im->green_mask==0xff00&&im->blue_mask==0xff){for(unsigned x=0;x<vw;x++)dst[x]=src[p->xmap[x]]&0xffffffu;}
  else for(unsigned x=0;x<vw;x++){uint32_t c=src[p->xmap[x]];unsigned long v=p->lut[0][(c>>16)&255]|p->lut[1][(c>>8)&255]|p->lut[2][c&255];if(dst)dst[x]=(uint32_t)v;else XPutPixel(im,x+ox,y+oy,v);}
 }
 XPutImage(d,w,gc,im,0,0,0,0,width,height);XFlush(d);return 0;
}
static int draw(Display*d,Window w,GC gc,BZTFrontend*f,unsigned width,unsigned height,BZTPresent*p,const ZTR160Enhancements*enh){
 uint32_t pixels[320*224];if(bzt_frontend_present_frame(f,enh,pixels))return -1;
 return draw_pixels(d,w,gc,pixels,width,height,p);
}
static uint64_t now(void){struct timespec t;clock_gettime(CLOCK_MONOTONIC,&t);return (uint64_t)t.tv_sec*1000000000u+(uint64_t)t.tv_nsec;}
int bzt_frontend_run_window(const char*path){
 Display*d=XOpenDisplay(NULL);if(!d){fprintf(stderr,"Beyond: cannot open X11 display (use --beyond-probe or --dump-menu-frame).\n");return -1;}
 BZTFrontend*f=calloc(1,sizeof *f);if(!f){XCloseDisplay(d);return -1;}int rc=bzt_frontend_open(f,path,1);if(rc){fprintf(stderr,"Beyond startup fault %d\n",f->error);goto cleanup;}
 unsigned width,height;zt_r504_window_size_load("zt_video.cfg",&width,&height);ZTR156VideoOptions opt=zt_r156_video_defaults();zt_r156_video_load("zt_video.cfg",&opt);
 int screen=DefaultScreen(d);unsigned sw=(unsigned)DisplayWidth(d,screen),sh=(unsigned)DisplayHeight(d,screen);if(width>sw)width=sw;if(height>sh)height=sh;
 Window w=XCreateSimpleWindow(d,RootWindow(d,screen),0,0,width,height,0,BlackPixel(d,screen),BlackPixel(d,screen));GC gc=XCreateGC(d,w,0,NULL);
 XStoreName(d,w,"Beyond Zero Tolerance - native main menu (development)");Atom close=XInternAtom(d,"WM_DELETE_WINDOW",False);XSetWMProtocols(d,w,&close,1);XSizeHints hints={0};hints.flags=PMinSize;hints.min_width=320;hints.min_height=224;XSetWMNormalHints(d,w,&hints);
 XSelectInput(d,w,ExposureMask|KeyPressMask|KeyReleaseMask|FocusChangeMask|StructureNotifyMask);XMapWindow(d,w);
 ZTHostMenu *host=zt_host_menu_create(d,w,gc,&f->audio,f,f->profile->revision==BZT_PROTOTYPE_3M?bzt_frontend_host_options_get:NULL,f->profile->revision==BZT_PROTOTYPE_3M?bzt_frontend_host_options_set:NULL);
 if(!host){XFreeGC(d,gc);XDestroyWindow(d,w);rc=-1;goto cleanup;}
 if(f->profile->revision==BZT_PROTOTYPE_3M){zt_host_menu_set_grant(host,bzt_frontend_grant);zt_host_menu_set_scanner(host,bzt_frontend_scanner_state,bzt_frontend_toggle_scanner);}
 BZTPresent present={0};
 unsigned char keys[256]={0};unsigned last_phase=99,last_moves=0;uint32_t last_boundary=0;int done=0,dirty=1,resized=0,release_pad=0;
 ZTR156HostClock clock;zt_r156_clock_reset(&clock,now(),&opt);
 ZTR160Enhancements enh={0};uint64_t next_game=0,pose_time=0;unsigned last_tick=0,previous_heading=0,current_heading=0;int have_pose=0,endpoint_presented=0;unsigned quick_pending=0;int quick_result=0;uint64_t quick_until=0;
 ZTR156ScenePose previous={0},current={0};BZTFrontend *snapshot=calloc(1,sizeof *snapshot),*scratch=calloc(1,sizeof *scratch);
 if(!snapshot||!scratch){free(snapshot);free(scratch);zt_host_menu_destroy(host);XFreeGC(d,gc);XDestroyWindow(d,w);rc=-1;goto cleanup;}
 uint32_t pixels[320*224];
 while(!done){while(XPending(d)){XEvent e;XNextEvent(d,&e);switch(e.type){case ClientMessage:if((Atom)e.xclient.data.l[0]==close)done=1;break;case DestroyNotify:w=0;done=1;break;case FocusOut:memset(keys,0,sizeof keys);bzt_modern_sample(&f->modern,NULL);release_pad=1;zt_host_menu_focus_lost(host);break;case Expose:dirty=1;break;case ConfigureNotify:if(width!=(unsigned)e.xconfigure.width||height!=(unsigned)e.xconfigure.height){width=(unsigned)e.xconfigure.width;height=(unsigned)e.xconfigure.height;dirty=1;resized=1;}break;
 case KeyPress:{KeySym sym=XLookupKeysym(&e.xkey,0);if(zt_host_menu_key_event(host,sym,1)){memset(keys,0,sizeof keys);release_pad=1;dirty=1;}else if(sym==XK_Escape)done=1;else if(e.xkey.keycode<256)keys[e.xkey.keycode]=1;break;}
 case KeyRelease:/* Ignore synthetic auto-repeat release/press pair. */if(XPending(d)){XEvent n;XPeekEvent(d,&n);if(n.type==KeyPress&&n.xkey.time==e.xkey.time&&n.xkey.keycode==e.xkey.keycode){XNextEvent(d,&n);break;}}{KeySym sym=XLookupKeysym(&e.xkey,0);if(zt_host_menu_key_event(host,sym,0))dirty=1;if(e.xkey.keycode<256)keys[e.xkey.keycode]=0;}break;default:break;}}
 if(done)break;
 uint64_t t=now();if(zt_r156_vblank_step(&clock,t)){if(zt_host_menu_poll(host))dirty=1;
 zt_host_menu_settings(host,&opt,&enh,&f->cheats);
 if(clock.options.presentation_hz!=opt.presentation_hz)clock.next_present_ns=t;
 clock.options=opt;
 /* Provisional bounded BZT pacing, not an original cycle timing claim. */
 unsigned period=enh.stabilize_frame_rate?4u:3u;
 if(zt_host_menu_take_return(host)){
  if(bzt_frontend_restart(f,path,1)){rc=-1;break;}
  memset(keys,0,sizeof keys);release_pad=1;have_pose=0;last_phase=99;last_tick=0;next_game=0;dirty=1;quick_pending=0;
  zt_host_menu_settings(host,&opt,&enh,&f->cheats);
 }
 unsigned quick=zt_host_menu_quick_action(host,keys);
 if(quick&&f->profile->revision==BZT_PROTOTYPE_3M)quick_pending=quick;
 /* Saving and equipment toggles wait for the next complete frame.
  * Loading replaces the frame and may recover from a suspended renderer. */
 if(quick_pending&&!zt_host_menu_open(host)&&(quick_pending==2||(f->phase!=BZT_GAME_FRAME_RENDER_WAIT&&f->phase!=BZT_GAME_FRAME_AUTOMAP_WAIT&&f->phase!=BZT_GAME_FIRST_VBLANK_WAIT))){
  quick=quick_pending;quick_pending=0;
  if(quick==3){if(!bzt_frontend_toggle_scanner(f))fprintf(stderr,"BZT scanner toggle refused.\n");dirty=1;}else{
  int result=quick==1?bzt_frontend_quicksave(f,"bzt_july_quicksave.dat"):bzt_frontend_quickload(f,"bzt_july_quicksave.dat");
  fprintf(stderr,"BZT Quick%s: %s\n",quick==1?"save":"load",result?"refused":"OK");
  quick_result=result?-(int)quick:(int)quick;quick_until=t+UINT64_C(4000000000);last_phase=99;
  if(!result&&quick==2){memset(keys,0,sizeof keys);release_pad=1;have_pose=0;last_phase=99;last_tick=0;next_game=0;dirty=1;}
  }
 }
 f->modern.responsive=zt_host_menu_responsive(host);
 ZTR160Motion motion={0};uint8_t buttons=zt_host_menu_controls(host,keys,bzt_frontend_in_gameplay(f),&motion);
 if(release_pad){if(!buttons&&!motion.forward&&!motion.lateral&&!motion.turn&&!motion.jump&&!motion.crouch&&!motion.quick_turn&&!motion.previous&&!motion.quick_kick)release_pad=0;else{buttons=0;memset(&motion,0,sizeof motion);}}
 if(zt_host_menu_open(host)){
  /* F12 pauses at a completed original frame, not in the middle of a
   * raster/DMA transaction. Finish only an already-started frame so the
   * shared grant/equipment actions can safely operate at $13E0. */
  if(f->phase==BZT_GAME_FIRST_VBLANK_WAIT||f->phase==BZT_GAME_FRAME_RENDER_WAIT||f->phase==BZT_GAME_FRAME_AUTOMAP_WAIT){
   if(bzt_frontend_step_controls(f,0,NULL)<0){rc=-1;break;}dirty=1;
  }else{bzt_modern_sample(&f->modern,NULL);if(bzt_frontend_audio_host_tick(f)){rc=-1;break;}}
 }
 else if(bzt_frontend_can_resume(f)&&clock.vblank_count<next_game){if(bzt_frontend_wait_vblank(f)){rc=-1;break;}}
 else
 if(bzt_frontend_can_resume(f)||f->phase==BZT_MENU_FADE||f->phase==BZT_MENU_READY||f->phase==BZT_MENU_CONFIG||f->phase==BZT_CHARACTER_FADE||f->phase==BZT_CHARACTER_READY||f->phase==BZT_CHARACTER_SCROLL||f->phase==BZT_CHARACTER_EXIT_FADE||f->phase==BZT_GAME_GRAPHICS_WAIT||f->phase==BZT_GAME_TRANSFER_WAIT||f->phase==BZT_GAME_PALETTE_WAIT||f->phase==BZT_GAME_FIRST_VBLANK_WAIT||f->phase==BZT_GAME_FRAME_AUTOMAP_WAIT||f->phase==BZT_GAME_FRAME_RENDER_WAIT){unsigned old=f->phase;if(bzt_frontend_can_resume(f))next_game=clock.vblank_count+period;int step=bzt_frontend_step_controls(f,buttons,&motion);if(step<0){fprintf(stderr,"Beyond menu fault %d\n",f->error);rc=-1;break;}if(old==BZT_GAME_BOUNDARY||old==BZT_GAME_FIRST_VBLANK_WAIT||old==BZT_GAME_FRAME_RENDER_WAIT||old==BZT_GAME_FRAME_AUTOMAP_WAIT||old==BZT_MENU_FADE||old==BZT_CHARACTER_FADE||old==BZT_CHARACTER_EXIT_FADE||old==BZT_GAME_PALETTE_WAIT||f->phase!=last_phase||f->moves!=last_moves)dirty=1;}
 else if(f->phase==BZT_GAME_BOUNDARY&&bzt_frontend_audio_idle(f)){rc=-1;break;}
 if(quick_result&&t>=quick_until){quick_result=0;last_phase=99;}
 if(f->phase!=last_phase||(f->phase==BZT_GAME_BOUNDARY&&f->next_pc!=last_boundary)){if(f->phase==BZT_CHARACTER_FADE||f->phase==BZT_CHARACTER_READY||f->phase==BZT_CHARACTER_SCROLL||f->phase==BZT_CHARACTER_EXIT_FADE)XStoreName(d,w,"Beyond Zero Tolerance - native character selection");else if(f->phase==BZT_GAME_BOUNDARY){if(bzt_frontend_can_resume(f))XStoreName(d,w,"Beyond Zero Tolerance - native campaign (experimental)");else{char title[128];snprintf(title,sizeof title,"Beyond Zero Tolerance - gameplay boundary $%06X (Esc to exit)",f->next_pc);XStoreName(d,w,title);fprintf(stderr,"Beyond gameplay stopped: pc=%06x ticks=%u heading=%u x=%u y=%u rays=%u\n",f->next_pc,f->gameplay_ticks,(f->ram[0xe12]<<8)|f->ram[0xe13],(f->ram[0xdfa]<<8)|f->ram[0xdfb],(f->ram[0xdfc]<<8)|f->ram[0xdfd],f->rays_returned);fflush(stderr);}}else if(f->phase==BZT_MENU_CONFIG)XStoreName(d,w,"Beyond Zero Tolerance - native Options");else if(f->phase==BZT_MENU_READY)XStoreName(d,w,"Beyond Zero Tolerance - native main menu (development)");else if(f->phase==BZT_MENU_PARENT)XStoreName(d,w,"Beyond Zero Tolerance - password/link dispatch boundary (Esc to exit)");else if(f->phase==BZT_MENU_PASSWORD)XStoreName(d,w,"Beyond Zero Tolerance - password editor boundary (Esc to exit)");else if(f->phase==BZT_MENU_SOUND_UNVERIFIED)XStoreName(d,w,"Beyond Zero Tolerance - unverified sound ID (Esc to exit)");else if(f->phase==BZT_MENU_START)XStoreName(d,w,"Beyond Zero Tolerance - Start selected (game setup not yet reconstructed; Esc to exit)");else if(f->phase==BZT_MENU_OPTIONS)XStoreName(d,w,"Beyond Zero Tolerance - Options selected (options not yet reconstructed; Esc to exit)");if(quick_result){char *base=NULL;if(XFetchName(d,w,&base)&&base){char notice[256];snprintf(notice,sizeof notice,"%.190s | %s",base,quick_result==1?"Quicksaved":quick_result==2?"Quickloaded":quick_result==-1?"Quicksave failed":"Quickload rejected");XStoreName(d,w,notice);XFree(base);}}last_phase=f->phase;last_boundary=f->next_pc;}last_moves=f->moves;
 if(bzt_frontend_can_resume(f)&&(!have_pose||last_tick!=f->gameplay_ticks)){
  ZTR156ScenePose p;unsigned h;if(bzt_frontend_pose(f,&p,&h)){
   previous=have_pose?current:p;previous_heading=have_pose?current_heading:h;current=p;current_heading=h;
   snapshot->profile=f->profile;snapshot->rom=f->rom;snapshot->size=f->size;snapshot->phase=f->phase;snapshot->next_pc=f->next_pc;snapshot->modern=f->modern;snapshot->vdp=f->vdp;memcpy(snapshot->ram,f->ram,sizeof snapshot->ram);
   pose_time=t;last_tick=f->gameplay_ticks;have_pose=1;endpoint_presented=0;dirty=1;
  }
 }
 /* F12 grants and scanner toggles can change RAM/VRAM at the same
  * completed gameplay tick. Refresh the presentation snapshot. */
 if(dirty&&have_pose&&bzt_frontend_can_resume(f)&&last_tick==f->gameplay_ticks){
  snapshot->modern=f->modern;snapshot->vdp=f->vdp;memcpy(snapshot->ram,f->ram,sizeof snapshot->ram);
 }
 if(!bzt_frontend_in_gameplay(f))have_pose=0;
 if(resized){zt_r504_video_save_size("zt_video.cfg",&opt,width,height);resized=0;}
 }
 int due=zt_r156_present_due(&clock,t);
 int smooth=have_pose&&opt.smooth_presentation&&!zt_host_menu_open(host);
 double alpha=have_pose?(double)(t-pose_time)/(ZT_R156_VBLANK_NS*(enh.stabilize_frame_rate?4u:3u)):1.0;
 if(w&&due&&(dirty||(smooth&&(!endpoint_presented||alpha<1.0)))){
  int failed;
  if(have_pose){
   if(!smooth)alpha=1.0;
   if(opt.smooth_presentation){failed=bzt_frontend_present_pose_enhanced(snapshot,scratch,&previous,previous_heading,alpha,&enh,pixels);if(!failed)failed=draw_pixels(d,w,gc,pixels,width,height,&present);}
   else failed=draw(d,w,gc,snapshot,width,height,&present,&enh);
  }else failed=draw(d,w,gc,f,width,height,&present,&enh);
  if(failed||zt_host_menu_draw(host,width,height)){rc=-1;break;}dirty=0;endpoint_presented=have_pose&&alpha>=1.0;
 }
 uint64_t budget=zt_r166_sleep_budget_ns(&clock,now(),2000000u);struct timespec delay={0,(long)(budget?budget:100000u)};nanosleep(&delay,NULL);
 }
 free(snapshot);free(scratch);present_free(&present);zt_host_menu_destroy(host);XFreeGC(d,gc);if(w)XDestroyWindow(d,w);
 const char *exit_state=f->phase==BZT_GAME_FRAME_RENDER_WAIT||f->phase==BZT_GAME_FRAME_AUTOMAP_WAIT||f->phase==BZT_GAME_FIRST_VBLANK_WAIT?"pending original VBlank (not a gameplay stop)":f->phase==BZT_GAME_BOUNDARY&&!bzt_frontend_can_resume(f)?"unsupported gameplay boundary":f->phase==BZT_MENU_FAULT?"runtime fault":"normal exit";
 fprintf(stderr,"Beyond exit state: %s\n",exit_state);
 fprintf(stderr,"Beyond native menu: frames=%u moves=%u phase=%d sound_bytes=%u Z80_fault=%d gameplay_ticks=%u next_pc=%06x\n",f->frames,f->moves,f->phase,f->commands,f->z80.fault,f->gameplay_ticks,f->next_pc);
cleanup:bzt_frontend_close(f);free(f);XCloseDisplay(d);return rc;
}
#else
int bzt_frontend_run_window(const char*path){(void)path;return -1;}
#endif
