#define _POSIX_C_SOURCE 200809L
#include "native_crash_worker_r355.h"
#include "native_quick_kick_r291.h"
#include <limits.h>
#include "port.h"
#include "native_raster_present.h"
#include "native_play_input.h"
#include "native_scene_dev.h"
#include "native_game_r158.h"
#include "native_items_r367.h"
#include "../new/multiplayer/zt_multiplayer.h"
#ifdef ZT_R393_LAUNCH
#include "../new/multiplayer/zt_mp_launch.h"
#ifdef ZT_R401_IN_PROCESS
#include "../new/multiplayer/zt_mp_mode.h"
#include "../new/multiplayer/zt_mp_live_audio.h"
#include "../new/multiplayer/zt_mp_pad.h"
#include "../new/multiplayer/zt_mp_turn_input.h"
#endif
#endif
#ifdef ZT_R324_QUICKSAVE
#include "native_quicksave_r320.h"
#endif
#ifdef ZT_R321_CRASH
#include "native_crash_r321.h"
#endif
#if defined(ZT_R401_IN_PROCESS)
#define ZT_NATIVE_REVISION "R542"
#elif defined(ZT_R313_RELEASE)
#define ZT_NATIVE_REVISION "R371"
#elif defined(ZT_R312_CANDIDATE)
#define ZT_NATIVE_REVISION "R312 experimental"
#elif defined(ZT_R311_CANDIDATE)
#define ZT_NATIVE_REVISION "R311 experimental"
#else
#define ZT_NATIVE_REVISION "R301"
#endif
#include "native_present_r158.h"
#include "native_host_timing_r156.h"
#include "native_new_game_roster_r150.h"
#include "native_host_gamepad_r151.h"
#include "native_window_scale_r159.h"
#include "native_controls_r159.h"
#include "native_automap_smooth_r352.h"
#include "native_enhancements_r160.h"
#include "native_preferences_r319.h"
#include "native_hud_hd_r274.h"
#include "native_hud_assets_r275.h"
#include "native_destripe_r265.h"
#include "native_dedither_world_r298.h"
#include "native_dedither_flash_r491.h"
#include "native_hud_flash_r492.h"
#include "native_window3d_r176.h"
#include "native_world_hd_r281.h"
#include "native_original_startup.h"
#include "native_original_intro_r148.h"
#include "native_original_vblank.h"
#include "native_original_vdp_setup_r143.h"
#include "native_original_palette_r145.h"
#include "boot_stage2.h"
#include <stdio.h>
#ifdef ZT_HAVE_X11
#include <X11/Xlib.h>
#include "native_host_menu_adapter.h"
#include <X11/keysym.h>
#include "../new/multiplayer/zt_mp_spy_x11.h"
#include <string.h>
#include <time.h>
#include <stdlib.h>
#include <X11/Xutil.h>
#include <X11/XKBlib.h>
#include <unistd.h>
#include <sys/stat.h>
#if defined(__SSE2__)
#include <emmintrin.h>
#endif

/* R341: ICCCM close requests must be WM_PROTOCOLS, format 32, and
 * addressed to this window. A synthetic DestroyNotify is not proof that
 * the server destroyed our window. Keep actual server notifications. */
static int r341_close_request(const XEvent *ev,Window w,Atom protocols,Atom del){
    return ev->type==ClientMessage&&w!=None&&protocols!=None&&del!=None&&
           ev->xclient.window==w&&ev->xclient.message_type==protocols&&
           ev->xclient.format==32&&(Atom)ev->xclient.data.l[0]==del;
}
static int r341_destroyed(const XEvent *ev,Window w){
    return ev->type==DestroyNotify&&w!=None&&!ev->xdestroywindow.send_event&&
           ev->xdestroywindow.window==w;
}

/* R264: XPutPixel accepts a visual-native pixel, not RGB888. TrueColor
 * channel masks may be RGB565, BGR, or 10-bit channels. Scale each channel
 * with rounding; keep the historical fallback for indexed visuals. */
static unsigned long r264_channel(unsigned c,unsigned long mask){
    if(!mask)return 0;
    unsigned long low=mask&(~mask+1ul),max=mask/low;
    return (unsigned long)(((uint64_t)c*max+127u)/255u)*low & mask;
}
static unsigned long r264_rgb_pixel(uint32_t rgb,unsigned long r,unsigned long g,unsigned long b){
    if((r==0xff0000ul&&g==0xff00ul&&b==0xfful)||!(r&&g&&b))return rgb&0xffffffu;
    return r264_channel((rgb>>16)&255u,r)|r264_channel((rgb>>8)&255u,g)|r264_channel(rgb&255u,b);
}
typedef struct { unsigned long r[256],g[256],b[256]; } R264RgbMap;
static void r264_rgb_map(R264RgbMap *m,const XImage *im){
    unsigned long r=im->red_mask,g=im->green_mask,b=im->blue_mask;
    if(!(r&&g&&b)){r=0xff0000ul;g=0xff00ul;b=0xfful;}
    for(unsigned i=0;i<256;i++){
        m->r[i]=r264_channel(i,r);m->g[i]=r264_channel(i,g);m->b[i]=r264_channel(i,b);
    }
}
static unsigned long r264_mapped_pixel(const R264RgbMap *m,uint32_t rgb){
    return m->r[(rgb>>16)&255u]|m->g[(rgb>>8)&255u]|m->b[rgb&255u];
}
static void r264_copy_scaled2(XImage *im,const uint32_t *frame,unsigned w,unsigned h){
    R264RgbMap map;r264_rgb_map(&map,im);
    for(unsigned y=0;y<h;y++)for(unsigned x=0;x<w;x++){
        unsigned long c=r264_mapped_pixel(&map,frame[(size_t)y*w+x]);
        XPutPixel(im,(int)(2u*x),(int)(2u*y),c);
        XPutPixel(im,(int)(2u*x+1u),(int)(2u*y),c);
        XPutPixel(im,(int)(2u*x),(int)(2u*y+1u),c);
        XPutPixel(im,(int)(2u*x+1u),(int)(2u*y+1u),c);
    }
}

/* Development-only original-map tile inspector. Color mapping is diagnostic,
 * not a claim about the game's Genesis VDP colors or first-person renderer. */
int zt_port_gui(const ZTNativePort *p) {
    Display *d = XOpenDisplay(NULL);
    Window w;
    GC gc;
    int screen, open = 1;
    Atom wm_delete,wm_protocols;
    if (!d) {
        fprintf(stderr, "X11 display not available; use --dump-grid\n");
        return -1;
    }
    screen = DefaultScreen(d);
    w = XCreateSimpleWindow(d, RootWindow(d, screen), 0, 0,
                            550u, 605u, 1u,
                            BlackPixel(d, screen), WhitePixel(d, screen));
    if (!w) { XCloseDisplay(d); return -1; }
    XStoreName(d, w, "Zero Tolerance - RE5 Native Map Inspector (NOT gameplay)");
    wm_delete = XInternAtom(d, "WM_DELETE_WINDOW", False);
    wm_protocols = XInternAtom(d,"WM_PROTOCOLS",False);
    if (wm_delete != None) XSetWMProtocols(d, w, &wm_delete, 1);
    XSelectInput(d, w, ExposureMask | KeyPressMask | StructureNotifyMask);
    XMapWindow(d, w);
    gc = XCreateGC(d, w, 0, NULL);
    while (open) {
        XEvent ev;
        XNextEvent(d, &ev);
        if (ev.type == KeyPress) {
            KeySym sym = XLookupKeysym(&ev.xkey, 0);
            if (sym == XK_Escape || sym == XK_q) open = 0;
        } else if (r341_destroyed(&ev,w)) {
            w = 0; /* Already destroyed: do not destroy it again. */
            open = 0;
        } else if (r341_close_request(&ev,w,wm_protocols,wm_delete)) {
            open = 0;
        }
        else if (ev.type == Expose && ev.xexpose.count == 0) {
            char text[128];
            XSetForeground(d, gc, BlackPixel(d, screen));
            (void)snprintf(text, sizeof(text), "RE5 native C map preview - world=%u level=%u",
                           (unsigned)p->level.environment, (unsigned)p->level.level);
            XDrawString(d, w, gc, 12, 20, text, (int)strlen(text));
            for (unsigned y = 0; y < 32u; ++y) for (unsigned x = 0; x < 32u; ++x) {
                unsigned tile = p->map[y*32u+x];
                unsigned prop = p->properties[tile];
                /* VISUAL DEBUG CODE ONLY: grayscale property classes, not art */
                unsigned gray = prop == 0u ? 248u : prop == 0x77u ? 140u : 50u + (prop % 120u);
                unsigned long color = ((unsigned long)gray << 16) | ((unsigned long)gray << 8) | gray;
                XSetForeground(d, gc, color);
                XFillRectangle(d, w, gc, 12 + (int)x*16, 32 + (int)y*16, 15u, 15u);
            }
            XSetForeground(d, gc, 0x0000ffu);
            {
                unsigned tx = p->spawn.tile_index % 32u;
                unsigned ty = p->spawn.tile_index / 32u;
                XDrawRectangle(d, w, gc, 12 + (int)tx*16,
                               32 + (int)ty*16, 15u, 15u);
            }
            XSetForeground(d, gc, BlackPixel(d, screen));
            XDrawString(d, w, gc, 12, 566,
                        "Diagnostic view only. Real 3D renderer/HUD/audio pending.",
                        (int)strlen("Diagnostic view only. Real 3D renderer/HUD/audio pending."));
            XDrawString(d, w, gc, 12, 586, "Esc/Q: close", 12);
        }
    }
    XFreeGC(d, gc);
    if (w) XDestroyWindow(d, w);
    XCloseDisplay(d);
    return 0;
}

/* R136 interactive test harness. Every live movement tick calls the original
 * reconstructed R10/R11/R12 C slice, not host-only movement physics. The map
 * and grayscale raster are DEBUG views, not the cartridge's 3D/VDP graphics. */
static uint16_t zt_gui_word(const uint8_t *ram, unsigned off) {
    return (uint16_t)(((unsigned)ram[off] << 8u) | ram[off + 1u]);
}
static double zt_gui_now(void) {
    struct timespec t;
    if (clock_gettime(CLOCK_MONOTONIC, &t) != 0) return 0.0;
    return (double)t.tv_sec + (double)t.tv_nsec / 1000000000.0;
}
static uint32_t zt_gui_buttons(const unsigned char keys[256], Display *display) {
    uint32_t b = 0;
    for (unsigned i = 8u; i < 256u; ++i) {
        KeySym s;
        if (!keys[i]) continue;
        s = XkbKeycodeToKeysym(display, (KeyCode)i, 0, 0);
        switch (s) {
        case XK_w: case XK_W: case XK_Up: b |= ZT_KEY_FORWARD; break;
        case XK_s: case XK_S: case XK_Down: b |= ZT_KEY_BACKWARD; break;
        case XK_a: case XK_A: case XK_Left: b |= ZT_KEY_LEFT; break;
        case XK_d: case XK_D: case XK_Right: b |= ZT_KEY_RIGHT; break;
        case XK_Shift_L: case XK_Shift_R: b |= ZT_KEY_MODIFIER; break;
        case XK_space: b |= ZT_KEY_JUMP; break;
        default: break;
        }
    }
    return b;
}
static void zt_gui_paint_map(Display *d, Pixmap back, GC gc,
                             const ZTNativePort *p) {
    for (unsigned y = 0; y < 32u; ++y) for (unsigned x = 0; x < 32u; ++x) {
        unsigned tile = p->map[y * 32u + x];
        unsigned prop = p->properties[tile];
        unsigned shade = prop == 0u ? 238u : prop == 0x77u ? 130u :
                         (50u + prop % 120u);
        unsigned long rgb = ((unsigned long)shade << 16u) |
                            ((unsigned long)shade << 8u) | shade;
        XSetForeground(d, gc, rgb);
        XFillRectangle(d, back, gc, (int)x * 16, (int)y * 16, 16u, 16u);
    }
}
static void zt_gui_render_live(Display *d, Window w, Pixmap mapback,
                               GC gc, XImage *image, const ZTNativePort *p,
                               unsigned ticks, uint8_t buttons, int last_result) {
    uint16_t x = zt_gui_word(p->native.ram, 0x0DECu);
    uint16_t y = zt_gui_word(p->native.ram, 0x0DEEu);
    int32_t vx = (int16_t)zt_gui_word(p->native.ram, 0x0E00u);
    int32_t vy = (int16_t)zt_gui_word(p->native.ram, 0x0E02u);
    char line[256];
    int px = 20 + ((int)x * 16) / 256;
    int py = 64 + ((int)y * 16) / 256;
    int32_t avx = vx >= 0 ? vx : -vx;
    int32_t avy = vy >= 0 ? vy : -vy;
    int32_t scale = avx > avy ? avx : avy;
    uint8_t pixels[ZT_R59_DEBUG_PIXELS];
    XSetForeground(d, gc, WhitePixel(d, DefaultScreen(d)));
    XFillRectangle(d, w, gc, 0, 0, 1090u, 660u);
    XSetForeground(d, gc, BlackPixel(d, DefaultScreen(d)));
    (void)snprintf(line, sizeof(line),
          "R136 original motion test | world=%u level=%u | R10/R11/R12 @ 60 Hz",
          (unsigned)p->level.environment, (unsigned)p->level.level);
    XDrawString(d, w, gc, 20, 24, line, (int)strlen(line));
    { const char *t="Original tile map (diagnostic, not Genesis graphics)";
      XDrawString(d,w,gc,20,46,t,(int)strlen(t)); }
    XCopyArea(d, mapback, w, gc, 0, 0, 512u, 512u, 20, 64);
    XSetForeground(d, gc, 0x0a52ffu);
    XFillArc(d, w, gc, px-5, py-5, 11u, 11u, 0, 360*64);
    if (scale > 0) {
        int dx = (int)((vx * 14) / scale);
        int dy = (int)((vy * 14) / scale);
        XDrawLine(d, w, gc, px, py, px+dx, py+dy);
    }
    XSetForeground(d, gc, BlackPixel(d, DefaultScreen(d)));
    { const char *t="Raw original R59 framebuffer bytes (grayscale DEBUG ONLY)";
      XDrawString(d,w,gc,553,46,t,(int)strlen(t)); }
    if (zt_r59_unpack_debug(p->native.ram, sizeof(p->native.ram),
                            pixels, sizeof(pixels)) == 0) {
        for (unsigned sy=0;sy<80u;++sy) for (unsigned sx=0;sx<128u;++sx) {
            unsigned long v = pixels[sy*128u+sx];
            unsigned long color = (v << 16u) | (v << 8u) | v;
            for (unsigned yy=0;yy<4u;++yy) for(unsigned xx=0;xx<4u;++xx)
                XPutPixel(image, (int)(sx*4u+xx), (int)(sy*4u+yy), color);
        }
        XPutImage(d, w, gc, image, 0, 0, 553, 64, 512u, 320u);
    }
    XSetForeground(d, gc, BlackPixel(d, DefaultScreen(d)));
    {const char *t="Scene/HUD/palette synthesis NOT implemented";
      XDrawString(d,w,gc,553,415,t,(int)strlen(t));}
    {const char *t="Blank buffer expected until original renderer is connected.";
      XDrawString(d,w,gc,553,437,t,(int)strlen(t));}
    (void)snprintf(line,sizeof(line),
             "tick=%u  pos=(%04X,%04X)  heading=%u  buttons=%02X",
             ticks,(unsigned)x,(unsigned)y,
             (unsigned)zt_gui_word(p->native.ram,0x0E04u), (unsigned)buttons);
    XDrawString(d,w,gc,20,596,line,(int)strlen(line));
    (void)snprintf(line,sizeof(line),
             "R10-R12 last result: %d  (negative means rejected/paused)",last_result);
    XDrawString(d,w,gc,20,620,line,(int)strlen(line));
    {const char *t="WASD/arrows: move/turn | Shift+A/D: strafe | Space: jump | Esc/Q: exit";
      XDrawString(d,w,gc,20,645,t,(int)strlen(t));}
    XFlush(d);
}
int zt_port_play(ZTNativePort *p) {
    Display *d;
    Window w=0;
    Pixmap mapback=0;
    GC gc=0;
    XImage *image=NULL;
    Atom wm_delete,wm_protocols;
    unsigned char keys[256]={0};
    uint8_t previous=0u, current=0u;
    unsigned ticks=0u;
    int open=1, active=1, error=0, last=0;
    int screen;
    double next, draw;
    if (!p || !p->native.rom || p->level.bytes_copied != 22800u) return -1;
    d=XOpenDisplay(NULL);
    if (!d) {fprintf(stderr,"X11 unavailable for --play\n");return -1;}
    screen=DefaultScreen(d);
    w=XCreateSimpleWindow(d,RootWindow(d,screen),0,0,1090u,660u,1u,
                          BlackPixel(d,screen), WhitePixel(d,screen));
    if (!w) {XCloseDisplay(d);return -1;}
    XStoreName(d,w,"Zero Tolerance R136 - native movement/raster diagnostics (NOT PLAYABLE)");
    wm_delete=XInternAtom(d,"WM_DELETE_WINDOW",False);
    wm_protocols=XInternAtom(d,"WM_PROTOCOLS",False);
    if (wm_delete != None) XSetWMProtocols(d,w,&wm_delete,1);
    XSelectInput(d,w,ExposureMask|KeyPressMask|KeyReleaseMask|
                    StructureNotifyMask|FocusChangeMask);
    gc=XCreateGC(d,w,0,NULL);
    mapback=XCreatePixmap(d,w,512u,512u,(unsigned)DefaultDepth(d,screen));
    image=XCreateImage(d,DefaultVisual(d,screen),(unsigned)DefaultDepth(d,screen),
                       ZPixmap,0,NULL,512u,320u,32,0);
    if (!gc || !mapback || !image || image->bits_per_pixel > 32) {
        if(image) XDestroyImage(image);
        if(mapback)XFreePixmap(d,mapback);
        if(gc)XFreeGC(d,gc);
        XDestroyWindow(d,w);XCloseDisplay(d);return -1;
    }
    image->data=(char *)calloc((size_t)image->bytes_per_line,320u);
    if(!image->data){XDestroyImage(image);XFreePixmap(d,mapback);
       XFreeGC(d,gc);XDestroyWindow(d,w);XCloseDisplay(d);return -1;}
    zt_gui_paint_map(d,mapback,gc,p);
    XMapWindow(d,w);
    next=zt_gui_now();draw=next;
    while(open) {
        while (XPending(d)) {
            XEvent ev;
            XNextEvent(d,&ev);
            if (r341_destroyed(&ev,w)) {w=0;open=0;break;}
            if(r341_close_request(&ev,w,wm_protocols,wm_delete)){open=0;break;}
            if(ev.type==FocusOut){memset(keys,0,sizeof(keys));continue;}
            if(ev.type==KeyPress || ev.type==KeyRelease){
                unsigned code=ev.xkey.keycode;
                KeySym sym=XLookupKeysym(&ev.xkey,0);
                if(ev.type==KeyPress && (sym==XK_Escape || sym==XK_q)){
                    open=0;break;
                }
                if(ev.type==KeyRelease && XPending(d)){
                    XEvent peek;
                    XPeekEvent(d,&peek);
                    if(peek.type==KeyPress && peek.xkey.time==ev.xkey.time &&
                       peek.xkey.keycode==ev.xkey.keycode)continue;
                }
                if(code<256u) keys[code]=(unsigned char)(ev.type==KeyPress);
            }
        }
        if(!open)break;
        {
            double now=zt_gui_now();
            unsigned loops=0u;
            while(active && now>=next && loops<4u){
                uint32_t keymask=zt_gui_buttons(keys,d);
                current=zt_native_play_buttons(keymask);
                last=zt_port_step_player_slice(p,current,previous);
                if(last<0){error=last;active=0;break;}
                previous=current;
                ++ticks;++loops;next+=1.0/60.0;
            }
            if(now-next>0.10)next=now+1.0/60.0;
            if(now>=draw){
                zt_gui_render_live(d,w,mapback,gc,image,p,ticks,current,
                                   error?error:last);
                draw=now+1.0/20.0;
            }
        }
        {
            struct timespec delay={0, 4000000L};
            (void)nanosleep(&delay,NULL);
        }
    }
    XDestroyImage(image);
    XFreePixmap(d,mapback);
    XFreeGC(d,gc);
    if(w)XDestroyWindow(d,w);
    XCloseDisplay(d);
    return error ? -1 : 0;
}

/* Host image presenter for authentic ROM-derived VDP memory. This is a
 * snapshot of an incomplete original menu, not an interactive substitute. */
int zt_port_menu_preview(const ZTNativePort *port) {
    Display *d;
    Window w=0;
    GC gc=0;
    XImage *im=NULL;
    uint32_t *frame=NULL;
    int screen,open=1;
    Atom wm_delete,wm_protocols;
    if(!port)return -1;
    frame=malloc(320u*224u*sizeof(*frame));
    if(!frame)return -1;
    if(zt_native_menu_vdp_frame(&port->native.menu_vdp,frame,320u,320u,224u)!=0){
        free(frame);return -1;
    }
    d=XOpenDisplay(NULL);
    if(!d){fprintf(stderr,"X11 display unavailable for ROM-derived VDP preview\n");
        free(frame);return -1;}
    screen=DefaultScreen(d);
    w=XCreateSimpleWindow(d,RootWindow(d,screen),0,0,640u,448u,1u,
                          BlackPixel(d,screen),WhitePixel(d,screen));
    if(!w){free(frame);XCloseDisplay(d);return -1;}
    XStoreName(d,w,"Zero Tolerance - original ROM menu VDP snapshot (INCOMPLETE)");
    wm_delete=XInternAtom(d,"WM_DELETE_WINDOW",False);
    wm_protocols=XInternAtom(d,"WM_PROTOCOLS",False);
    if(wm_delete!=None)XSetWMProtocols(d,w,&wm_delete,1);
    XSelectInput(d,w,ExposureMask|KeyPressMask|StructureNotifyMask);
    gc=XCreateGC(d,w,0,NULL);
    im=XCreateImage(d,DefaultVisual(d,screen),(unsigned)DefaultDepth(d,screen),
                     ZPixmap,0,NULL,640u,448u,32,0);
    if(!gc||!im||im->bits_per_pixel>32){
        if(im)XDestroyImage(im);
        if(gc)XFreeGC(d,gc);
        XDestroyWindow(d,w);XCloseDisplay(d);free(frame);return -1;
    }
    im->data=calloc((size_t)im->bytes_per_line,448u);
    if(!im->data){XDestroyImage(im);XFreeGC(d,gc);
        XDestroyWindow(d,w);XCloseDisplay(d);free(frame);return -1;}
    r264_copy_scaled2(im,frame,320u,224u);
    XMapWindow(d,w);
    while(open){
        XEvent ev;
        XNextEvent(d,&ev);
        if(r341_destroyed(&ev,w)){w=0;open=0;}
        else if(r341_close_request(&ev,w,wm_protocols,wm_delete))open=0;
        else if(ev.type==KeyPress){
            KeySym sym=XLookupKeysym(&ev.xkey,0);
            if(sym==XK_Escape||sym==XK_q)open=0;
        }else if(ev.type==Expose&&ev.xexpose.count==0)
            XPutImage(d,w,gc,im,0,0,0,0,640u,448u);
    }
    XDestroyImage(im);XFreeGC(d,gc);
    if(w)XDestroyWindow(d,w);
    XCloseDisplay(d);free(frame);
    return 0;
}


/* Optional interactive ROM-derived CHARACTER SELECTION development viewer.
 * The VDP image/scroll/sprites come from the recovered Genesis routines.
 * This is NOT the original cartridge's power-on title/main menu. */
/* R217: independent CPU-only overlay job. X11 and live game RAM stay GUI-owned. */
typedef struct {
    uint64_t scene,texture,ownership,generation,issued,scenery_id;
    unsigned level,smooth,source,destripe,gradients,geometry,hd_world,hd_epoch,dedither; /* R232: live trace and scratch replay are distinct */
    ZTR158Pose pose;
    unsigned fw,fh,vx,vy,w,h;
    uint8_t cram[128];
} R217OverlayKey;
typedef struct {
    pthread_t thread;
    pthread_mutex_t lock;
    pthread_cond_t cond;
    int stop,busy,ready,ok,threaded;
    int wall_parallel,wall_helper_used;
    R217OverlayKey key;
    const uint8_t *rom;size_t rom_len;
    ZTR206WallTrace walls;
    uint8_t raster[10240],protect[10240],palette[320*224],under[320*224];
    uint16_t owner[320*224];uint32_t raw[320*224],base[320*224],dither_map[320*224];
    uint32_t *pixels;size_t capacity;
    ZTR176WindowStats stats;
    unsigned edges,actors,changed,destriped,world_pixels,gradient_pixels,dither_pixels;
    double elapsed;
    ZTR281Pack world_hd;ZTR284Walls wall_hd,composite_hd,scenery_hd;ZTNativeMenuVDP scenery_vdp;unsigned world_epoch,world_loaded;char world_root[4096];
} R217OverlayWorker;
static int r217_key_equal(const R217OverlayKey *a,const R217OverlayKey *b){
    return a->scenery_id==b->scenery_id&&a->scene==b->scene&&a->texture==b->texture&&a->ownership==b->ownership&&a->generation==b->generation&&a->level==b->level&&a->smooth==b->smooth&&a->source==b->source&&a->destripe==b->destripe&&a->gradients==b->gradients&&a->geometry==b->geometry&&a->hd_world==b->hd_world&&a->hd_epoch==b->hd_epoch&&a->dedither==b->dedither&&
       a->pose.x==b->pose.x&&a->pose.y==b->pose.y&&a->pose.angle==b->pose.angle&&a->pose.vertical==b->pose.vertical&&
       a->fw==b->fw&&a->fh==b->fh&&a->vx==b->vx&&a->vy==b->vy&&a->w==b->w&&a->h==b->h&&
       !memcmp(a->cram,b->cram,sizeof a->cram);
}
/* The completed image contains its own original pixels for every hole in
 * the enhancement. Never paste a stale sparse overlay onto a newer view. */
static int r220_overlay_compatible(const R217OverlayKey *now,const R217OverlayKey *done){
    if(r217_key_equal(now,done))return 1;
    if(now->scenery_id!=done->scenery_id||now->generation!=done->generation||now->level!=done->level||now->smooth!=done->smooth||now->destripe!=done->destripe||now->gradients!=done->gradients||now->geometry!=done->geometry||now->hd_world!=done->hd_world||now->hd_epoch!=done->hd_epoch||now->dedither!=done->dedither||
       now->fw!=done->fw||now->fh!=done->fh||now->vx!=done->vx||now->vy!=done->vy||
       now->w!=done->w||now->h!=done->h||now->scene<done->scene||
       now->issued<done->issued||now->issued-done->issued>6u||memcmp(now->cram,done->cram,sizeof now->cram))return 0;
    ZTR158Pose ignored;
    return !zt_r158_pose_lerp(&done->pose,&now->pose,0.5,&ignored);
}
static int r288_world_sibling(char *path,size_t cap,const char *root,const char *name){
    const char *slash=strrchr(root,'/');int n;
    if(slash)n=snprintf(path,cap,"%.*s/%s",(int)(slash-root),root,name);
    else n=snprintf(path,cap,"%s",name);
    return n>0&&(size_t)n<cap;
}
/* R480: expand the two native source rows only when sy changes.  The
 * sparse overlay itself is independently sampled at every output pixel.
 * Preserve the full tagged-pixel comparison before stripping alpha. */
static unsigned r480_fill_overlay(uint32_t *pixels,const uint32_t *raw,const uint32_t *base,
    unsigned fw,unsigned fh,unsigned x0,unsigned y0,unsigned w,unsigned h){
    unsigned changed=0,sx[4096];
    for(unsigned x=0;x<w;x++)sx[x]=(unsigned)((uint64_t)(x+x0)*320u/fw);
#if defined(__SSE2__)
    uint32_t rawrow[4096],baserow[4096];unsigned last=UINT_MAX;
    const __m128i zero=_mm_setzero_si128(),rgb=_mm_set1_epi32(0xffffff);
    __m128i counts=zero;
    for(unsigned y=0;y<h;y++){
        unsigned sy=(unsigned)((uint64_t)(y+y0)*224u/fh);
        const uint32_t *r=raw+sy*320u,*b=base+sy*320u;
        if(sy!=last){for(unsigned x=0;x<w;x++){rawrow[x]=r[sx[x]];baserow[x]=b[sx[x]];}last=sy;}
        uint32_t *to=pixels+(size_t)y*w;unsigned x=0;
        for(;x+4u<=w;x+=4u){
            __m128i p=_mm_loadu_si128((const __m128i *)(const void *)(to+x));
            __m128i rr=_mm_loadu_si128((const __m128i *)(const void *)(rawrow+x));
            __m128i bb=_mm_loadu_si128((const __m128i *)(const void *)(baserow+x));
            __m128i empty=_mm_cmpeq_epi32(p,zero);
            __m128i same=_mm_cmpeq_epi32(p,rr);
            counts=_mm_sub_epi32(counts,_mm_andnot_si128(_mm_or_si128(empty,same),_mm_set1_epi32(-1)));
            __m128i result=_mm_or_si128(_mm_andnot_si128(empty,p),_mm_and_si128(empty,bb));
            _mm_storeu_si128((__m128i *)(void *)(to+x),_mm_and_si128(result,rgb));
        }
        for(;x<w;x++){uint32_t p=to[x];changed+=p&&p!=rawrow[x];to[x]=(p?p:baserow[x])&0xffffffu;}
    }
    uint32_t lanes[4];_mm_storeu_si128((__m128i *)(void *)lanes,counts);
    for(unsigned i=0;i<4;i++)changed+=lanes[i];
#else
    for(unsigned y=0;y<h;y++){
        unsigned sy=(unsigned)((uint64_t)(y+y0)*224u/fh);
        for(unsigned x=0;x<w;x++){size_t off=(size_t)y*w+x,src=sy*320u+sx[x];uint32_t p=pixels[off];
            changed+=p&&p!=raw[src];pixels[off]=(p?p:base[src])&0xffffffu;}
    }
#endif
    return changed;
}
/* Same compositor for the asynchronous SP worker and pose-locked MP. */
static void r454_overlay_compose(R217OverlayWorker *o){
    uint64_t start=zt_r213_monotonic_ns();
    const R217OverlayKey *k=&o->key;
    size_t need=(size_t)k->w*k->h;
    o->wall_helper_used=0;o->ok=0;o->edges=o->actors=o->changed=o->destriped=o->world_pixels=o->gradient_pixels=o->dither_pixels=0;memset(&o->stats,0,sizeof o->stats);
    if(need>o->capacity){uint32_t *p=realloc(o->pixels,need*sizeof *p);if(p){o->pixels=p;o->capacity=need;}}
    if(need<=o->capacity){
        if(k->geometry){
            o->ok=zt_r481_wall_overlay_at(&o->walls,o->raster,o->rom,o->rom_len,k->cram,o->raw,o->owner,o->protect,o->palette,o->under,k->fw,k->fh,k->vx,k->vy,o->pixels,need,k->w,&o->stats,k->destripe?3:0,o->wall_parallel,&o->wall_helper_used)==0;
            if(o->ok)o->ok=zt_r212_wall_edges(&o->walls,o->raster,o->rom,o->rom_len,k->cram,o->raw,o->owner,o->protect,o->palette,k->fw,k->fh,k->vx,k->vy,o->pixels,need,k->w,&o->edges)==0;
            if(o->ok&&k->gradients)o->ok=zt_r301_actor_overlay_at(&o->walls,o->raster,o->rom,o->rom_len,k->cram,o->raw,o->owner,o->protect,o->palette,o->under,k->fw,k->fh,k->vx,k->vy,o->pixels,need,k->w,&o->actors,k->destripe)==0;
            else if(o->ok)o->ok=(k->destripe?zt_r270_actor_overlay_at:zt_r227_actor_overlay_at)(&o->walls,o->raster,o->rom,o->rom_len,k->cram,o->raw,o->owner,o->protect,o->palette,o->under,k->fw,k->fh,k->vx,k->vy,o->pixels,need,k->w,&o->actors)==0;
        }else{memset(o->pixels,0,need*sizeof *o->pixels);o->ok=1;}
        if(o->ok){unsigned x0,y0,w,h;
            if(!zt_r208_window_rect(k->fw,k->fh,k->vx,k->vy,&x0,&y0,&w,&h)&&w==k->w&&h==k->h){
                uint8_t *holes=NULL,*gradient_mask=NULL;
                if(k->hd_world&&(!o->world_loaded||o->world_epoch!=k->hd_epoch)){
                    char path[4096];
                    zt_r281_free(&o->world_hd);zt_r284_wall_free(&o->wall_hd);zt_r284_wall_free(&o->composite_hd);zt_r284_wall_free(&o->scenery_hd);
                    if(k->hd_world&ZT_HD_SPRITES){zt_r281_load(&o->world_hd,o->world_root);if(r288_world_sibling(path,sizeof path,o->world_root,"composites"))zt_r284_composite_load(&o->composite_hd,path);}
                    if((k->hd_world&ZT_HD_WALLS)&&r288_world_sibling(path,sizeof path,o->world_root,"walls"))zt_r284_wall_load(&o->wall_hd,path);
                    if((k->hd_world&ZT_HD_SCENERY)&&r288_world_sibling(path,sizeof path,o->world_root,"scenery"))zt_r286_scenery_load(&o->scenery_hd,path);
                    o->world_loaded=1;o->world_epoch=k->hd_epoch;
                    fprintf(stderr,"R284 composite sprites: %u edited assets\nR284 wall faces: %u edited assets\nR281 world sprites: %u edited assets\nR286 scenery: %u edited assets\n",o->composite_hd.count,o->wall_hd.count,o->world_hd.count,o->scenery_hd.count);
                }
                if((k->hd_world&ZT_HD_SCENERY)&&k->scenery_id&&o->scenery_hd.count)holes=malloc(need);
                if(k->destripe)gradient_mask=calloc(need,1);
                if(k->gradients)o->gradient_pixels=zt_r301_smooth_background(&o->walls,o->raster,o->protect,k->cram,o->raw,o->owner,o->palette,k->fw,k->fh,k->vx,k->vy,o->pixels,need,k->w,gradient_mask,1);
                if(gradient_mask){
                    zt_r301_actor_filter_guard(&o->walls,o->protect,k->fw,k->fh,k->vx,k->vy,gradient_mask);
                    zt_r473_vdp_filter_guard(o->owner,k->fw,k->fh,k->vx,k->vy,gradient_mask);
                }
                if(!holes)o->changed=r480_fill_overlay(o->pixels,o->raw,o->base,k->fw,k->fh,x0,y0,w,h);
                else{
                unsigned sx[4096];for(unsigned x=0;x<w;x++)sx[x]=(unsigned)((uint64_t)(x+x0)*320u/k->fw);
                for(unsigned y=0;y<h;y++){unsigned sy=(unsigned)((uint64_t)(y+y0)*224u/k->fh);
                    for(unsigned x=0;x<w;x++){size_t off=(size_t)y*w+x,src=sy*320u+sx[x];uint32_t px=o->pixels[off];
                        if(holes)holes[off]=(uint8_t)!px;
                        if(px&&px!=o->raw[src])o->changed++;
                        o->pixels[off]=(px?px:o->base[src])&0xffffffu;}}
                }
                if(k->destripe&&gradient_mask)o->destriped=zt_r288_destripe_masked(o->pixels,w,w,h,gradient_mask);
                free(gradient_mask);
                /* Apply only to still-native colors, after gradient and stripe
                 * enhancements and before independent replacement artwork. */
                if(k->dedither)o->dither_pixels=zt_r478_dither_scaled(o->pixels,o->raw,o->dither_map,k->fw,k->fh,k->vx,k->vy);
                if(k->hd_world&ZT_HD_SPRITES){
                    o->world_pixels=zt_r281_draw(&o->world_hd,&o->walls,o->raster,o->protect,o->rom,o->rom_len,k->cram,o->raw,o->owner,o->palette,k->fw,k->fh,k->vx,k->vy,o->pixels,need,k->w);
                    o->world_pixels+=zt_r284_composite_draw(&o->composite_hd,&o->walls,o->raster,o->protect,o->rom,o->rom_len,k->cram,o->raw,o->owner,o->palette,k->fw,k->fh,k->vx,k->vy,o->pixels,need,k->w);
                    o->actors+=o->world_pixels;
                }
                if(k->hd_world&ZT_HD_WALLS)o->world_pixels+=zt_r284_wall_draw(&o->wall_hd,&o->walls,o->raster,o->protect,o->rom,o->rom_len,k->cram,o->raw,o->owner,o->palette,k->fw,k->fh,k->vx,k->vy,o->pixels,need,k->w);
                if(holes)o->world_pixels+=zt_r286_panorama_draw(&o->scenery_hd,&o->scenery_vdp,o->rom,o->rom_len,k->scenery_id,o->raw,o->base,holes,k->fw,k->fh,k->vx,k->vy,o->pixels,need,k->w);
                free(holes);
            }else o->ok=0;
        }
    }
    o->elapsed=(double)(zt_r213_monotonic_ns()-start)/1e9;
}
static void *r217_overlay_main(void *arg){
    R217OverlayWorker *o=arg;
    pthread_mutex_lock(&o->lock);
    for(;;){
        while(!o->stop&&!o->busy)pthread_cond_wait(&o->cond,&o->lock);
        if(o->stop)break;
        pthread_mutex_unlock(&o->lock);
        r454_overlay_compose(o);
        pthread_mutex_lock(&o->lock);o->busy=0;o->ready=1;pthread_cond_broadcast(&o->cond);
    }
    pthread_mutex_unlock(&o->lock);return NULL;
}
static R217OverlayWorker *r217_overlay_create(void){
    R217OverlayWorker *o=calloc(1,sizeof *o);if(!o)return NULL;
    if(pthread_mutex_init(&o->lock,NULL)){free(o);return NULL;}
    if(pthread_cond_init(&o->cond,NULL)){pthread_mutex_destroy(&o->lock);free(o);return NULL;}
    if(ZT_WORKER_CREATE(&o->thread,NULL,r217_overlay_main,o,ZT_CRASH_OVERLAY)){pthread_cond_destroy(&o->cond);pthread_mutex_destroy(&o->lock);free(o);return NULL;}
    o->threaded=1;return o;
}
static void r469_overlay_free_storage(R217OverlayWorker *o){
    if(!o)return;
    free(o->pixels);zt_r281_free(&o->world_hd);zt_r284_wall_free(&o->wall_hd);zt_r284_wall_free(&o->composite_hd);zt_r284_wall_free(&o->scenery_hd);free(o);
}
static void r217_overlay_destroy(R217OverlayWorker *o){
    if(!o)return;
    pthread_mutex_lock(&o->lock);o->stop=1;pthread_cond_signal(&o->cond);pthread_mutex_unlock(&o->lock);
    pthread_join(o->thread,NULL);pthread_cond_destroy(&o->cond);pthread_mutex_destroy(&o->lock);r469_overlay_free_storage(o);
}
/* R479: one outstanding job per private MP viewer; publish only after join.
 * Worker creation failure retains the synchronous path. No X11 calls here. */
#ifdef ZT_R401_IN_PROCESS
static void r479_mp_submit(R217OverlayWorker *o,int parallel){
    if(parallel&&o->threaded){
        pthread_mutex_lock(&o->lock);o->ready=0;o->busy=1;pthread_cond_signal(&o->cond);pthread_mutex_unlock(&o->lock);
    }else{r454_overlay_compose(o);o->ready=1;}
}
static void r479_mp_wait(R217OverlayWorker *o){
    if(!o||!o->threaded)return;
    pthread_mutex_lock(&o->lock);while(o->busy)pthread_cond_wait(&o->cond,&o->lock);pthread_mutex_unlock(&o->lock);
}
#endif
static int r217_overlay_ready(R217OverlayWorker *o){
    if(!o||pthread_mutex_trylock(&o->lock))return 0;
    int ready=o->ready;pthread_mutex_unlock(&o->lock);return ready;
}
typedef struct {
    Display *display;
    Window window;
    GC gc;
    XImage *image;
    XImage *window_image;
    uint32_t *r216_sent;
    size_t r216_sent_pixels;
    unsigned r216_sent_w,r216_sent_h;
    int r216_sent_valid;
    uint64_t r216_upload_pixels,r216_full_pixels,r216_upload_skips;
    Pixmap overlay_canvas;
    unsigned window_width, window_height;
    unsigned r504_saved_width,r504_saved_height;
    ZTNativePort *port;
    uint32_t *frame;
    int open;
    int dirty;
    Atom wm_delete,wm_protocols;
    ZTHostGamepadR151 joy;
    int host_menu_open, host_menu_row, host_menu_capture;
    ZtMpSetup multiplayer;
#ifdef ZT_R401_IN_PROCESS
    ZtMpMode *match;
    ZTHostGamepadR151 match_pads[4];
    R217OverlayWorker *match_overlay[4];
    unsigned match_hd_report[4];
    int match_capture_ready,match_capture_down;
    /* Opt-in CPU-side measurements; no simulation/presentation policy change. */
    int match_profile;
    unsigned match_prof_frames[2],match_prof_ticks,match_prof_misses;
    uint64_t match_prof_native[2],match_prof_present[2],match_prof_compose[2],match_prof_sim,match_prof_this_compose;
    unsigned match_quick[4],match_previous[4],match_analog[4],match_kick[4];
    unsigned match_equipment_key[4][4],match_equipment_pad[4][4];
    ZTR159Controls match_controls[4];
    unsigned match_zoom[4], match_zoom_in[4];
    int match_menu_open, match_menu_row, match_menu_page, match_return;
    int match_device,match_release;
    unsigned match_edit_player,match_cheat_player;
    int match_cheat_result;
    int match_pain_sounds[4];
#endif
    int mp_from_frontend,mp_f2_down;
    int r328_return_requested,r328_wait_pad_release,r328_return_failed;
    unsigned quick_pad_down[2];
    unsigned zoom_pad_down[2];
    unsigned equipment_pad_down[4];
    int map_zoom,map_zoom_valid;
    ZTR345MapClock map_clock;
    uint32_t map_zoom_pixels[ZT_R352_SIDE*ZT_R352_SIDE];
    ZTR352Follow map_follow;
    ZTR352Point map_follow_pos;
    ZTR352Markers map_follow_markers;
    int map_follow_visible;
    int quick_notice; double quick_notice_until;
    int host_menu_f12_down;
    int host_menu_page,host_menu_column;
    ZTR159Controls controls;
    ZTR160Enhancements enhancements;
    int player_pain_sounds;
    ZTR274Hud hd_hud;
    ZTR275Hud whole_hud;
    ZTR284Walls title_hd; int title_loaded; size_t title_samples;
    ZTNativeMenuVDP scenery_vdp;uint64_t scenery_id;
    int hud_loaded,hud_capture,hud_view_valid; unsigned hd_epoch;char hd_world_root[4096];
    unsigned hud_vx,hud_vy;
    size_t hud_samples;
    ZTR165Cheats cheats;
    uint8_t host_menu_previous;
    ZTR156VideoOptions video;
    ZTR156HostClock host_clock;
    ZTR215Worker *scratch_worker;
    ZTR166ViewCache *live_view_cache,*active_view_cache;
    uint64_t r229_title_last;
    R217OverlayWorker *overlay_worker;
    double r217_worker_time;
    unsigned r217_completed,r217_stale;
    ZTR166ViewCache smooth_view_cache; /* R166: original-loop keyed scratch view */
    ZTR158Pose present_pose; /* R176: match high-resolution walls to last visual pose */
    int present_pose_valid;
    uint32_t *window3d_cached_rgb;
    uint32_t *r265_unfiltered_base;
    unsigned r265_stripes,r281_world_pixels,r290_gradient_pixels;
    size_t window3d_cache_pixels;
    unsigned window3d_w,window3d_h,window3d_origin_x,window3d_origin_y;
    R217OverlayKey r220_completed_key,r220_attempted_key;
    int r220_attempted_valid;
    uint64_t r232_retry_vblank;
    uint32_t window3d_raw[320u*224u];
    uint32_t r298_display[320u*224u],r298_map[320u*224u];
    uint16_t r298_layers[320u*224u];
    size_t r298_count;
    uint16_t window3d_owner[320u*224u];
    uint8_t window3d_palette[320u*224u],window3d_under[320u*224u];
    int window3d_metadata_valid;
    uint64_t last_present_vblank,last_present_texture,last_present_scene,last_present_render_texture;
    int last_present_valid,last_present_high,last_present_use;
    unsigned last_present_source;
    ZTR158Pose last_present_pose;
#ifdef ZT_R312_CANDIDATE
    unsigned last_inventory_display;
    uint16_t last_inventory_kind[5],last_inventory_amount[5];
#endif
    double profile_render_time,profile_game_time,profile_game_max,profile_render_max;
    double r214_compose_time,r214_scale_time,r214_overlay_time,r214_upload_time;
    unsigned r214_catchup_frames,r214_rephases;
    uint64_t profile_last_ticks,profile_last_vblanks,profile_last_steps,profile_last_wait,profile_last_wait_calls;
    uint32_t profile_last_dma;
    unsigned profile_render_count,profile_game_count,profile_skipped;
    uint64_t window3d_profile_last;
    unsigned window3d_drawn,window3d_candidates,window3d_changed,window3d_edges,window3d_actors,window3d_columns;
    const char *window3d_status;
    int window3d_cache_valid;
    ZTR156ScenePose scene_previous,scene_current;
    int game_menu_paused;
    ZTR158Game *game;           /* R158: original play routine, native */
    int audio_volume, audio_muted; /* R164 host audio (F12) */
    /* A temporary frontend can use this very same host menu without
     * pretending it has a fully initialized retail gameplay object. */
    int dev_host_adapter;
    ZTAudio *dev_host_audio;
    void *dev_host_context;
    ZTHostMenuGetOptions dev_host_get_options;
    ZTHostMenuSetOptions dev_host_set_options;
    ZTHostMenuGrant dev_host_grant;
    unsigned dev_quick_down[3];
    unsigned (*dev_scanner_state)(void *);
    int (*dev_scanner_toggle)(void *);
    int dev_grant_result;
} ZTR147CharacterView;
#ifdef ZT_R321_CRASH
/* Record Xlib's fatal paths before delegating to its existing handlers. */
static XErrorHandler r339_previous_xerror;
static XIOErrorHandler r339_previous_xio;
static int r339_xerror(Display *d,XErrorEvent *e){
    zt_crash_event("x11_protocol_error");
    fprintf(stderr,"X11 protocol error: code=%u request=%u minor=%u resource=0x%lx serial=%lu\n",
            e->error_code,e->request_code,e->minor_code,e->resourceid,e->serial);
    return r339_previous_xerror(d,e);
}
static int r339_xio(Display *d){
    zt_crash_event("x11_io_error");
    return r339_previous_xio(d);
}
static void r321_sample(const ZTR147CharacterView *v){
    const ZTR158Game *g=v->game;
    unsigned flags=(g->r311_inventory_display?1u:0u)|
        (v->enhancements.responsive_movement?2u:0u)|
        (v->video.smooth_presentation?4u:0u)|
        (v->enhancements.window_resolution_3d?8u:0u)|
        (v->player_pain_sounds?16u:0u)|
        (g->r311_inventory_requested?32u:0u)|(g->stability.enabled?64u:0u)|
        (zt_r164_in_gameplay(g)?128u:0u);
    ZTCrashFrame frame={0};
    frame.vblank=(unsigned)g->vblanks;frame.level=g->ram[0x28FCu];frame.pc=g->cpu.last_pc;
    frame.irq_pc=g->irq_pc;frame.ticks=(unsigned)g->ticks;frame.state=(unsigned)g->state;
    frame.cheats=(g->cheats.infinite_health?1u:0u)|(g->cheats.infinite_ammo?2u:0u)|
        (g->cheats.invincibility?4u:0u)|(g->cheats.no_clip?8u:0u)|(g->disable_player_knockback?16u:0u);
    frame.settings=flags;
    frame.pose_xy=((unsigned)g->ram[0x0DEC]<<24)|((unsigned)g->ram[0x0DED]<<16)|((unsigned)g->ram[0x0DEE]<<8)|g->ram[0x0DEF];
    frame.pose_av=((unsigned)g->ram[0x0E04]<<24)|((unsigned)g->ram[0x0E05]<<16)|((unsigned)g->ram[0x0E1A]<<8)|g->ram[0x0E1B];
    frame.health=((unsigned)g->ram[0x0DE4]<<8)|g->ram[0x0DE5];
    frame.input=g->pad_buttons[0]|((unsigned)g->pad_buttons[1]<<8);
    frame.move=((unsigned)(uint16_t)g->modern_motion.forward<<16)|(uint16_t)g->modern_motion.lateral;
    frame.turn_flags=((unsigned)(uint16_t)g->modern_motion.turn<<16)|(g->modern_motion.jump?1u:0u)|
        (g->modern_motion.crouch?2u:0u)|(g->modern_motion.enabled?4u:0u)|(g->modern_motion.previous?8u:0u)|
        (g->modern_motion.quick_turn?16u:0u)|(g->modern_motion.quick_kick?32u:0u);
    frame.selected=g->r311_inventory_display;
    for(unsigned i=0;i<5;++i){frame.kind[i]=g->r312_inventory_kind[i];frame.amount[i]=g->r312_inventory_amount[i];}
    frame.fault_pc=g->cpu.fault_pc;frame.fault_info=g->cpu.fault_info;
    zt_crash_frame(&frame);
    zt_crash_sample(v->host_menu_open?5u:3u,g->cpu.last_pc,(uint32_t)g->vblanks,g->ram[0x28FCu],flags);
}
static void r321_report(const ZTR158Game *g,int state,const char *reason){
    FILE *f=zt_crash_runtime_open(reason,state,g->cpu.fault_pc,g->cpu.fault_info);
    if(f){
        if(state==ZT_R158_FAULTED)(void)zt_r321_game_fault_details(g,f);
        if(fclose(f)!=0)fprintf(stderr,"Crash report write failed\n");
    }
}
#endif


/* Exposing an unchanged gameplay window invalidates the X11 upload, not
 * the verified 3D image or outstanding rendering request. Menu/legacy
 * frontend repaints still use the existing dirty path. */
static void r261_repaint(ZTR147CharacterView *v,int gameplay){
    v->r216_sent_valid=0;
#ifdef ZT_R401_IN_PROCESS
    if(v->match){v->dirty=1;return;}
#endif
    if(gameplay&&!v->host_menu_open)v->last_present_valid=0;
    else v->dirty=1;
}

/* Separate F12 PC-host overlay. Unlike the original Genesis menu, no ROM RAM
 * or VDP state is altered by host UI. Original controls remain the default. */
#define ZT_HOST_CONTROLS_FILE "zt_controls.cfg"
#define ZT_HOST_MODERN_FILE "zt_modern_controls.cfg"
#define ZT_HOST_VIDEO_FILE "zt_video.cfg"
#define ZT_HOST_ENHANCEMENTS_FILE "zt_enhancements.cfg"
#define ZT_HOST_AUDIO_FILE "zt_audio.cfg"
#define ZT_HOST_CHEATS_FILE "zt_cheats.cfg"
#define ZT_HOST_PREFERENCES_FILE "zt_preferences.cfg"
static void zt_host_config_load(ZTR147CharacterView *v){
    (void)zt_mp_load(&v->multiplayer,ZT_MP_CFG);
    zt_host_pad_init(&v->joy);
    v->video=zt_r156_video_defaults();
    (void)zt_r156_video_load(ZT_HOST_VIDEO_FILE,&v->video);
    (void)zt_host_pad_load(&v->joy,ZT_HOST_CONTROLS_FILE);
    (void)zt_host_pad_scan(&v->joy);
    zt_r159_controls_defaults(&v->controls);
    v->player_pain_sounds=zt_r319_preferences_load(ZT_HOST_PREFERENCES_FILE);
    zt_r160_enhancements_defaults(&v->enhancements);
    (void)zt_r160_enhancements_load(&v->enhancements,ZT_HOST_ENHANCEMENTS_FILE);
    zt_r165_cheats_defaults(&v->cheats);
    (void)zt_r165_cheats_load(&v->cheats,ZT_HOST_CHEATS_FILE);
    (void)zt_r159_controls_load(&v->controls,ZT_HOST_MODERN_FILE);
}
/* Only restore the outer client, not the native render image. MP can read
 * actual geometry before ConfigureNotify, so track persistence separately. */
static void r504_window_start_size(ZTR147CharacterView *v){
    unsigned w,h;
    if(zt_r504_window_size_load(ZT_HOST_VIDEO_FILE,&w,&h)==0){
        v->r504_saved_width=w;v->r504_saved_height=h;
    }
    int screen=DefaultScreen(v->display);
    unsigned sw=(unsigned)DisplayWidth(v->display,screen),sh=(unsigned)DisplayHeight(v->display,screen);
    v->window_width=sw&&w>sw?sw:w;
    v->window_height=sh&&h>sh?sh:h;
}
static void r504_window_record_size(ZTR147CharacterView *v,unsigned w,unsigned h){
    if(w==v->r504_saved_width&&h==v->r504_saved_height)return;
    if(zt_r504_video_save_size(ZT_HOST_VIDEO_FILE,&v->video,w,h)==0){
        v->r504_saved_width=w;v->r504_saved_height=h;
    }
}
#ifdef ZT_R401_IN_PROCESS
#define ZT_HOST_MENU_ROWS 22
#else
#define ZT_HOST_MENU_ROWS 21
#endif
#define ZT_HOST_MODERN_BINDINGS (ZT_R159_ACTIONS - 2)
#define ZT_HOST_MODERN_ROWS (ZT_HOST_MODERN_BINDINGS + 5)
static unsigned r342_modern_action(int row){return (unsigned)row < ZT_R159_QUICKSAVE ? (unsigned)row : (unsigned)row + 2u;}
static const char *const r288_hd_names[]={"HUD and inventory","First-person weapon sprites","World sprites (enemies and objects)","Wall textures","Background scenery","Title, logos and menu font"};
static const unsigned r290_hd_bits[]={ZT_HD_HUD,ZT_HD_WEAPONS,ZT_HD_SPRITES,ZT_HD_WALLS,ZT_HD_SCENERY,ZT_HD_TITLE};
#ifdef ZT_R367_ITEMS
static const unsigned r367_weapons[]={2,7,8,10,11,12,13,14};
static const unsigned r367_items[]={1,3,4,5,6,9};
static const unsigned r367_equipment[]={6,9,1};
static const char *const r367_names[]={"", "Bio-Scanner", "Mine", "Bulletproof Vest", "Fire Extinguisher", "Fireproof Suit", "Flashlight", "Hand Grenade", "Handgun", "Night Vision Goggles", "Laser-Aimed Gun", "Rocket Launcher", "Shotgun", "Flamethrower", "Pulse Laser"};
static int r367_enhancement_row(void){
#ifdef ZT_R311_CANDIDATE
 return 13;
#else
 return 12;
#endif
}
static void r367_submit(ZTR147CharacterView*v,unsigned op,unsigned kind){
 if(!v->game||zt_r367_request(v->game,op,kind))fprintf(stderr,"R367: action unavailable; enter active gameplay or finish queued action.\n");
 else {v->host_menu_open=0;v->last_present_valid=0;}
}
#endif
/* Host-only frontend extension; ROM title/options rendering stays intact. */
static int r370_frontend(const ZTR147CharacterView *v){
    const ZTR158Game *g=v->game;
    if(!v->multiplayer.enabled||!g||!g->boot_mode||g->head_valid||g->state!=ZT_R158_AT_VBLANK)return 0;
    /* Original options font and cursor VRAM identity, same signature as R296. */
    if(g->cpu.rom_len>=0x125116u+4800u&&(g->vdp.reg[1]&64u)&&(g->vdp.reg[12]&1u)&&!(g->vdp.reg[12]&8u)&&
       !memcmp(g->vdp.vram+1200u*32u,g->cpu.rom+0x125116u,4800u)&&
       !memcmp(g->vdp.vram+1198u*32u,g->cpu.rom+0x10cb7cu,64u))return 2;
    return 0;
}
static void r370_save(ZTR147CharacterView*v){if(!zt_mp_save(&v->multiplayer,ZT_MP_CFG))fprintf(stderr,"Could not save multiplayer settings.\n");}
static void r370_back(ZTR147CharacterView*v){
    if(v->host_menu_page==14){v->host_menu_page=11;v->host_menu_row=(int)zt_mp_rows(&v->multiplayer,11)-3;v->host_menu_capture=0;}
    else if(v->host_menu_page==12||v->host_menu_page==13){v->host_menu_row=v->host_menu_page==12?4:3;v->host_menu_page=11;}
    else {v->host_menu_page=2;v->host_menu_row=0;
#ifdef ZT_R367_ITEMS
        v->host_menu_row=r367_enhancement_row()+2;
#endif
        if(v->mp_from_frontend){v->host_menu_open=0;v->host_menu_page=0;v->host_menu_row=0;}v->mp_from_frontend=0;}
    v->dirty=1;
}
/* Select a live participant in the existing host controls editor. */
static unsigned r404_edit_player(const ZTR147CharacterView *v){
#ifdef ZT_R401_IN_PROCESS
    if(v->match&&(v->host_menu_page==0||v->host_menu_page==1||v->host_menu_page==5||v->host_menu_page==6)&&v->match_edit_player<v->multiplayer.humans)return v->match_edit_player;
#endif
    (void)v;return 0;
}
static const ZTR159Controls *r404_edit_const(const ZTR147CharacterView *v){
#ifdef ZT_R401_IN_PROCESS
    unsigned i=r404_edit_player(v);if(i)return &v->match_controls[i];
#endif
    return &v->controls;
}
static ZTR159Controls *r404_edit(ZTR147CharacterView *v){return (ZTR159Controls *)r404_edit_const(v);}
static void r404_save(ZTR147CharacterView *v){
    unsigned i=r404_edit_player(v);char path[64];
    if(i)snprintf(path,sizeof path,"zt_player%u_controls.cfg",i+1);
    else snprintf(path,sizeof path,"%s",ZT_HOST_MODERN_FILE);
    if(zt_r159_controls_save(r404_edit(v),path))fprintf(stderr,"Cannot save controls: %s\n",path);
}
static const ZTHostGamepadR151 *r406_edit_pad_const(const ZTR147CharacterView *v){
#ifdef ZT_R401_IN_PROCESS
    unsigned i=r404_edit_player(v);if(i)return &v->match_pads[i];
#endif
    return &v->joy;
}
static ZTHostGamepadR151 *r404_edit_pad(ZTR147CharacterView *v){return (ZTHostGamepadR151 *)r406_edit_pad_const(v);}
/* Never assign a connected device to two local participants. */
static int r406_scan_pad(ZTR147CharacterView *v,int cycle){
    ZTHostGamepadR151 *pad=r404_edit_pad(v);
#ifdef ZT_R401_IN_PROCESS
    if(v->match){
        if(!pad->enabled)return 0;
        unsigned selected=r404_edit_player(v);char old[64];snprintf(old,sizeof old,"%s",pad->path);
        int start=0;if(cycle&&sscanf(old,"/dev/input/js%d",&start)==1)start=(start+1)%16;
        if(!cycle&&old[0]){for(unsigned i=0;i<v->multiplayer.humans;i++){const ZTHostGamepadR151 *other=i?&v->match_pads[i]:&v->joy;if(i!=selected&&other->enabled&&!strcmp(old,other->path))return 0;}return zt_host_pad_scan(pad);}
        zt_host_pad_close(pad);
        for(int n=0;n<16;n++){
            snprintf(pad->path,sizeof pad->path,"/dev/input/js%d",(start+n)%16);int used=0;
            for(unsigned i=0;i<v->multiplayer.humans;i++){const ZTHostGamepadR151 *other=i?&v->match_pads[i]:&v->joy;if(i!=selected&&other->enabled&&!strcmp(pad->path,other->path))used=1;}
            if(!used&&zt_host_pad_scan(pad))return 1;
        }
        snprintf(pad->path,sizeof pad->path,"%s",old);return 0;
    }
#endif
    return cycle?zt_host_pad_cycle(pad,1):zt_host_pad_scan(pad);
}
static void r406_pad_save(ZTR147CharacterView *v){
    unsigned i=r404_edit_player(v);char path[64];
    if(i)snprintf(path,sizeof path,"zt_player%u_gamepad.cfg",i+1);else snprintf(path,sizeof path,"%s",ZT_HOST_CONTROLS_FILE);
    if(zt_host_pad_save(r404_edit_pad(v),path))fprintf(stderr,"Cannot save gamepad: %s\n",path);
}
static int r406_pain(const ZTR147CharacterView *v){
#ifdef ZT_R401_IN_PROCESS
    unsigned i=r404_edit_player(v);if(i)return v->match_pain_sounds[i];
#endif
    return v->player_pain_sounds;
}
static void r406_toggle_pain(ZTR147CharacterView *v){
    unsigned i=r404_edit_player(v);char path[64];int on=!r406_pain(v);
    if(i){
#ifdef ZT_R401_IN_PROCESS
        v->match_pain_sounds[i]=on;
#endif
        snprintf(path,sizeof path,"zt_player%u_preferences.cfg",i+1);
    }else{v->player_pain_sounds=on;if(v->game)(void)zt_r319_preferences_set(v->game,on);snprintf(path,sizeof path,"%s",ZT_HOST_PREFERENCES_FILE);}
    if(zt_r319_preferences_save(path,on))fprintf(stderr,"Could not save player preferences.\n");
}
static int zt_r159_menu_rows(const ZTR147CharacterView *v){
#ifdef ZT_R401_IN_PROCESS
    if(v->match&&v->host_menu_page==1)return ZT_HOST_MODERN_ROWS+2;
#endif
    if(v->host_menu_page==15)return 3;
    if(v->host_menu_page==14)return 9;
    if(v->host_menu_page>=11&&v->host_menu_page<=13)return (int)zt_mp_rows(&v->multiplayer,(unsigned)v->host_menu_page);
#ifdef ZT_R367_ITEMS
    if(v->host_menu_page==2)return r367_enhancement_row()+4;
    if(v->host_menu_page==3)return v->match?10:9;
    if(v->host_menu_page==8)return v->dev_host_grant?4:9;
    if(v->host_menu_page==9)return v->dev_host_grant?3:7;
    if(v->host_menu_page==10)return v->dev_scanner_toggle?2:4;
#endif
    return v->host_menu_page==1?ZT_HOST_MODERN_ROWS:
           v->host_menu_page==2?
#ifdef ZT_R311_CANDIDATE
           14:
#else
           13:
#endif
           v->host_menu_page==3?6:v->host_menu_page==4?9:v->host_menu_page==5?3:v->host_menu_page==6?3:v->host_menu_page==7?2:ZT_HOST_MENU_ROWS;
}
/* R164 host audio settings (presentation only: never touch game RAM). */
/* Apply only while the native game is parked. Host UI is never allowed
 * to write reconstructed RAM asynchronously from X11 events. */
static void zt_r165_sync_game_options(ZTR147CharacterView *v){
    if(v->game){
        (void)zt_r315_movement_set(v->game,v->enhancements.responsive_movement);
        (void)zt_r319_preferences_set(v->game,v->player_pain_sounds);
        (void)zt_r245_set_noclip(v->game,v->cheats.no_clip);
        (void)zt_r165_game_set_options(v->game,
         v->cheats.infinite_health,v->cheats.infinite_ammo,
         v->cheats.invincibility,v->enhancements.disable_player_knockback,
         v->enhancements.skip_intro_parts);
#ifdef ZT_R367_ITEMS
        pthread_mutex_lock(&v->game->lock);
        if(v->game->state==ZT_R158_AT_VBLANK)v->game->cheats.infinite_items=!!v->cheats.infinite_items;
        pthread_mutex_unlock(&v->game->lock);
#endif
    }
}
static void zt_r164_audio_apply(ZTR147CharacterView *v){
    FILE *f;
    if(v->game){v->game->audio.volume=v->audio_volume;v->game->audio.muted=v->audio_muted;}
    if(v->dev_host_audio){v->dev_host_audio->volume=v->audio_volume;v->dev_host_audio->muted=v->audio_muted;}
    f=fopen(ZT_HOST_AUDIO_FILE,"w");
    if(f){fprintf(f,"volume=%d\nmuted=%d\n",v->audio_volume,v->audio_muted);fclose(f);}
}
static void zt_host_audio_load(ZTR147CharacterView *v){
    FILE *f=fopen(ZT_HOST_AUDIO_FILE,"r");
    char line[64];
    v->audio_volume=100;v->audio_muted=0;
    if(f){
        while(fgets(line,sizeof line,f)){
            int x;
            if(sscanf(line,"volume=%d",&x)==1&&x>=0&&x<=100)v->audio_volume=x;
            else if(sscanf(line,"muted=%d",&x)==1)v->audio_muted=x!=0;
        }
        fclose(f);
    }
}
static void zt_r164_audio_attach(ZTR147CharacterView *v,ZTR158Game *g){
    zt_host_audio_load(v);
    g->audio.volume=v->audio_volume;g->audio.muted=v->audio_muted;
    if(getenv("ZT_NO_AUDIO"))return;
    if(zt_audio_open_device(&g->audio))fprintf(stderr,"R164: audio output 48 kHz stereo via ALSA.\n");
    else fprintf(stderr,"R164: no ALSA audio device available; continuing without sound output.\n");
}
static void r264_set_menu_color(ZTR147CharacterView *v,uint32_t rgb){
    XSetForeground(v->display,v->gc,r264_rgb_pixel(rgb,v->image->red_mask,v->image->green_mask,v->image->blue_mask));
}
#ifdef ZT_R401_IN_PROCESS
static unsigned r515_audio_options(const ZTR147CharacterView *v){if(v->dev_host_adapter)return v->dev_host_get_options?v->dev_host_get_options(v->dev_host_context):0;return v->match?zt_mp_mode_audio_options_get(v->match):zt_mp_audio_options_get(v->game);}
#endif
/* Only expose actions whose effects reach the live development frontend.
 * Keep the same rows, menu selection logic and draw routine as retail. */
static int zt_host_dev_row_available(const ZTR147CharacterView *v,int row){
    if(!v->dev_host_adapter)return 1;
    if(v->host_menu_page==15)return row==2||v->dev_host_set_options!=NULL;
    /* Host-only settings are shared; do not execute the retail map or match
     * backend with prototype RAM/ROM. Level selection requires a ROM profile. */
#ifdef ZT_R367_ITEMS
    if(v->host_menu_page==2)return (v->dev_host_set_options&&(row==0||row==2||row==8||row==9||row==r367_enhancement_row()-2))||(v->dev_scanner_toggle&&row==r367_enhancement_row())||row>=r367_enhancement_row()+1;
    if(v->host_menu_page==3)return row==8||(v->dev_host_set_options&&(row==1||row==3||row==5))||(v->dev_host_grant&&(row==6||row==7));
    if(v->host_menu_page==8||v->host_menu_page==9)return v->dev_host_grant!=NULL;
    if(v->host_menu_page==10)return v->dev_scanner_toggle!=NULL;
#endif
    if(v->host_menu_page==1)return (v->dev_scanner_toggle&&row<ZT_HOST_MODERN_BINDINGS&&r342_modern_action(row)==ZT_R159_TOGGLE_BIO_SCANNER)||row<=(v->dev_host_set_options?ZT_R159_QUICK_KICK:ZT_R159_PREVIOUS)||row>=ZT_HOST_MODERN_BINDINGS;
    if(v->host_menu_page==11)return row!=1&&(unsigned)row!=zt_mp_rows(&v->multiplayer,11)-2;
    if(v->host_menu_page>=12&&v->host_menu_page<=14)return 1;
    if(v->host_menu_page==5||v->host_menu_page==6||v->host_menu_page==7)return 1;
    if(v->host_menu_page!=0)return 0;
    return row!=15||v->dev_host_set_options!=NULL;
}
static void zt_r151_overlay(ZTR147CharacterView *v) {
    char text[192];
    Drawable dest=v->overlay_canvas;
    if(!v->host_menu_open)return;
    r264_set_menu_color(v,0x101820ul);
    XFillRectangle(v->display,dest,v->gc,28,12,584u,444u);
    r264_set_menu_color(v,0xe8eeeeul);
    {const char *title=v->host_menu_page==1 ?
       "F12 / Modern keyboard + gamepad bindings" :
       v->host_menu_page==2 ? "F12 / Enhancements" :
       v->host_menu_page==3 ? "F12 / Cheats" :
       v->host_menu_page==4 ? "F12 / Enhancements / High-Resolution Textures" :
       v->host_menu_page==5 ? "F12 / Preferences" :
       v->host_menu_page==6 ? "F12 / Quicksave and Quickload bindings" :
       v->host_menu_page==7 ? "F12 / Return to Main Menu" :
       v->host_menu_page==8 ? "F12 / Cheats / Give Weapon" :
       v->host_menu_page==9 ? "F12 / Cheats / Give Item" :
       v->host_menu_page==10 ? "F12 / Enhancements / Toggle Equipment" :
       v->host_menu_page==11 ? "Multiplayer Options" :
       v->host_menu_page==12 ? "Multiplayer Options / Bots" :
       v->host_menu_page==13 ? "Multiplayer Options / Player Characters" :
       v->host_menu_page==14 ? "Multiplayer Options / Spycam Bindings" :
       v->host_menu_page==15 ? "F12 / Options" :
       "F12 / Host Controls and Video";
     XDrawString(v->display,dest,v->gc,48,38,title,(int)strlen(title));}
    if(v->host_menu_page==14)
        (void)snprintf(text,sizeof(text),"%s",v->host_menu_column?"Gamepad | Pad tokens per player":"Keyboard | Bound arrows override match movement");
    else if(v->host_menu_page>=11&&v->host_menu_page<=13)
        #ifdef ZT_R393_LAUNCH
        (void)snprintf(text,sizeof(text),"Native multiplayer (experimental)");
#else
        (void)snprintf(text,sizeof(text),"Setup only - native multiplayer gameplay not connected");
#endif
    else if(v->host_menu_page==1){
        (void)snprintf(text,sizeof(text),"Player %u | Edit: %s (Tab switches)",
                     r404_edit_player(v)+1,v->host_menu_column?"Gamepad":"Keyboard");
    }else if(v->host_menu_page==2)
        (void)snprintf(text,sizeof(text),"Optional gameplay and presentation enhancements");
    else if(v->host_menu_page==4)
        (void)snprintf(text,sizeof(text),"Independent PNG packs; world textures use high-res 3D");
    else if(v->host_menu_page==6)
        (void)snprintf(text,sizeof(text),"Both control schemes | Tab switches keyboard/gamepad");
    else if(v->host_menu_page==5)
        (void)snprintf(text,sizeof(text),"Player %u | Personal preferences%s",r404_edit_player(v)+1,
#ifdef ZT_R401_IN_PROCESS
                       v->match?" | PgUp/PgDn: player":""
#else
                       ""
#endif
                       );
    else if(v->host_menu_page==7)
        (void)snprintf(text,sizeof(text),"Unsaved progress will be lost. Existing quicksave is kept.");
    else if(v->r328_return_failed && !v->host_menu_page)
        (void)snprintf(text,sizeof(text),"Return failed; current game retained.");
    else if(v->match&&(v->host_menu_page==3||v->host_menu_page==8||v->host_menu_page==9))
        snprintf(text,sizeof text,"Cheat target: %s %u | PgUp/PgDn | %s",v->match_cheat_player<v->multiplayer.humans?"Player":"Bot",v->match_cheat_player<v->multiplayer.humans?v->match_cheat_player+1:v->match_cheat_player-v->multiplayer.humans+1,v->match_cheat_result==1?"Applied":v->match_cheat_result==-1?"Refused":"Session only");
    else if(v->host_menu_page==3)
        (void)snprintf(text,sizeof(text),"Gameplay cheats (independent, default Off)%s",v->game&&v->game->r367_result==ZT_R367_REFUSED?" | Last grant refused":"");
    else if(v->host_menu_page==8||v->host_menu_page==9)
        (void)snprintf(text,sizeof(text),"Full original quantity | Original inventory requires a free slot%s",v->dev_grant_result<0?" | Refused":"");
    else if(v->host_menu_page==10)
        (void)snprintf(text,sizeof(text),"Owned equipment only | Off preserves remaining charge");
    else (void)snprintf(text,sizeof(text),"Player %u | Device: %.65s",r404_edit_player(v)+1,
                   r406_edit_pad_const(v)->fd>=0?r406_edit_pad_const(v)->name:"No Linux joystick detected");
    XDrawString(v->display,dest,v->gc,48,60,text,(int)strlen(text));
    /* The Modern menu now has 25 rows; keep its selection in the 21-row viewport. */
    int first=0,last=zt_r159_menu_rows(v);
    if((v->host_menu_page==0||v->host_menu_page==1)&&last>21){
        first=v->host_menu_row>20?v->host_menu_row-20:0;last=first+21;
        if(last>zt_r159_menu_rows(v))last=zt_r159_menu_rows(v);
    }
    if(v->host_menu_page>=11&&last>19){first=v->host_menu_row>18?v->host_menu_row-18:0;last=first+19;}
    for(int row=first;row<last;row++){
        char name[96]={0};
        int y=82+(row-first)*(v->host_menu_page==1?17:v->host_menu_page?19:17);
#ifdef ZT_R401_IN_PROCESS
        if(v->host_menu_page==15){
            unsigned flags=r515_audio_options(v);
            if(row<2)snprintf(text,sizeof text,"%s: %s",row==0?"Music":"Voice",v->dev_host_adapter&&!v->dev_host_get_options?"Unavailable":flags&(1u<<row)?"On":"Off");
            else snprintf(text,sizeof text,"Back");
        }else
#endif
        if(v->host_menu_page==14){
            if(row==8)snprintf(text,sizeof text,"Back");
            else {unsigned player=(unsigned)row/2u,a=(unsigned)row%2u;char padname[64];
                const char *key=XKeysymToString((KeySym)v->multiplayer.spy_key[player][a]);
                zt_host_pad_binding_name(zt_mp_spy_pad(&v->multiplayer,player,a),padname,sizeof padname);
                snprintf(text,sizeof text,"P%u %-20s %c%-13.13s %c%-16.16s",player+1,zt_mp_spy_action_name(a),v->host_menu_column?' ':'>',key?key:"Unbound",v->host_menu_column?'>':' ',padname);
            }
        }else if(v->host_menu_page>=11&&v->host_menu_page<=13){zt_mp_label(&v->multiplayer,(unsigned)v->host_menu_page,(unsigned)row,text,sizeof text);
#ifdef ZT_R393_LAUNCH
        if(v->host_menu_page==11&&(unsigned)row==zt_mp_rows(&v->multiplayer,11)-2)snprintf(text,sizeof text,"Start Multiplayer");
        if(v->dev_host_adapter&&v->host_menu_page==11&&row==1)snprintf(text,sizeof text,"Level Select: prototype map profile required");
#endif
        }
        else if(v->host_menu_page==1){
            if(row<ZT_HOST_MODERN_BINDINGS){
                const char *kn=r404_edit_const(v)->key[r342_modern_action(row)]?
                   XKeysymToString((KeySym)r404_edit_const(v)->key[r342_modern_action(row)]):NULL;
                char padname[64];
                (void)zt_host_pad_binding_name(r404_edit_const(v)->pad[r342_modern_action(row)],padname,sizeof padname);
                (void)snprintf(text,sizeof(text),"%-19s %c%-14.14s %c%-17.17s",
                   zt_r159_action_name(r342_modern_action(row)),
                   v->host_menu_column==0?'>':' ',kn?kn:"Unbound",
                   v->host_menu_column==1?'>':' ',padname);
            }else if(row==ZT_HOST_MODERN_BINDINGS)(void)snprintf(text,sizeof(text),"Left stick: strafe axis X = %d",
                                     r404_edit_const(v)->move_x_axis);
            else if(row==ZT_HOST_MODERN_BINDINGS+1)(void)snprintf(text,sizeof(text),"Left stick: move axis Y = %d",
                                     r404_edit_const(v)->move_y_axis);
            else if(row==ZT_HOST_MODERN_BINDINGS+2)(void)snprintf(text,sizeof(text),"Right stick: turn axis X = %d",
                                     r404_edit_const(v)->look_x_axis);
            else if(row==ZT_HOST_MODERN_BINDINGS+3)(void)snprintf(text,sizeof(text),"Analog dead zone: %d%%",
                                     r404_edit_const(v)->deadzone_percent);
            
#ifdef ZT_R401_IN_PROCESS
            else if(v->match&&row==ZT_HOST_MODERN_BINDINGS+4)snprintf(text,sizeof text,"Edit player: %u (Enter cycles)",r404_edit_player(v)+1);
            else if(v->match&&row==ZT_HOST_MODERN_BINDINGS+5)snprintf(text,sizeof text,"Player control scheme: %s",r404_edit_const(v)->scheme==ZT_R159_MODERN?"Modern":"Original");
#endif
            else (void)snprintf(text,sizeof(text),"Back to host settings");
        }else if(v->host_menu_page==2){
            if(row==0)(void)snprintf(text,sizeof(text),"Stabilize Frame Rate (locked 15 game Hz): %s",
#ifdef ZT_R401_IN_PROCESS
                       v->match?"Match locked":
#endif
                       v->enhancements.stabilize_frame_rate?"On":"Off");
            else if(row==1)(void)snprintf(text,sizeof(text),"Window-Resolution 3D (experimental): %s",
                           v->enhancements.window_resolution_3d?"On":(zt_r288_hd_mask(&v->enhancements)&ZT_HD_WORLD)?"Auto (HD world)":"Off");
            else if(row==2)(void)snprintf(text,sizeof(text),"Remove Vertical Striping (3D): %s",
                           v->enhancements.remove_vertical_striping?"On":"Off");
            else if(row==3)(void)snprintf(text,sizeof(text),"Smooth Floor/Ceiling Gradients: %s",
                           v->enhancements.smooth_gradients?"On":"Off");
            else if(row==4)(void)snprintf(text,sizeof(text),"Disable Player Knockback: %s",
                           v->enhancements.disable_player_knockback?"On":"Off");
            else if(row==5)(void)snprintf(text,sizeof(text),"Skip Startup Intro (next launch): %s",
                           v->enhancements.skip_intro_parts?"On":"Off");
            else if(row==6)(void)snprintf(text,sizeof(text),"High-Resolution Textures...");
            else if(row==7)(void)snprintf(text,sizeof(text),"Capture HUD components (close menu to capture)");
            else if(row==8)(void)snprintf(text,sizeof(text),"Quick Kick (Modern Controls): %s",v->enhancements.quick_kick?"On":"Off");
            else if(row==9)(void)snprintf(text,sizeof(text),"Remove Checkerboarding: %s",v->enhancements.remove_checkerboarding?"On":"Off");
#ifdef ZT_R311_CANDIDATE
            else if(row==10)(void)snprintf(text,sizeof(text),"Extended Inventory: %s (next launch %s)",v->game&&v->game->r311_inventory_requested?"On":"Off",v->enhancements.extended_inventory?"On":"Off");
#endif
#ifdef ZT_R311_CANDIDATE
            else if(row==11)
#else
            else if(row==10)
#endif
                (void)snprintf(text,sizeof(text),"Responsive Movement: %s",v->enhancements.responsive_movement?"On":"Off");
#ifdef ZT_R311_CANDIDATE
            else if(row==12)
#else
            else if(row==11)
#endif
                (void)snprintf(text,sizeof(text),"Smooth Automap: %s",v->enhancements.smooth_automap?"On":"Off");
#ifdef ZT_R367_ITEMS
            else if(row==r367_enhancement_row())(void)snprintf(text,sizeof(text),"Toggle Equipment...");
            else if(row==r367_enhancement_row()+1)(void)snprintf(text,sizeof(text),"Extended Main Menu / Multiplayer: %s",v->multiplayer.enabled?"On":"Off");
            else if(row==r367_enhancement_row()+2)(void)snprintf(text,sizeof(text),"Multiplayer Options...%s",v->multiplayer.enabled?"":" (enable above)");
#endif
            else (void)snprintf(text,sizeof(text),"Back to Host Controls and Video");
        }else if(v->host_menu_page==4){
            unsigned mask=zt_r288_hd_mask(&v->enhancements);
            if(row<6)(void)snprintf(text,sizeof text,"%s: %s",r288_hd_names[row],mask&r290_hd_bits[row]?"On":"Off");
            else if(row==6)(void)snprintf(text,sizeof text,"%s all categories",mask==ZT_HD_ALL?"Disable":"Enable");
            else if(row==7)(void)snprintf(text,sizeof text,"Reload replacement textures");
            else (void)snprintf(text,sizeof text,"Back to Enhancements");
        }else if(v->host_menu_page==5){
            if(row==0)(void)snprintf(text,sizeof(text),"Player Pain Sounds: %s",r406_pain(v)?"On":"Off");
            else if(row==1)(void)snprintf(text,sizeof(text),"Quicksave / Quickload bindings...");
            else (void)snprintf(text,sizeof(text),"Back to Host Controls and Video");
        }else if(v->host_menu_page==6){
            if(row<2){unsigned a=ZT_R159_QUICKSAVE+(unsigned)row;
                const char *kn=r404_edit_const(v)->key[a]?XKeysymToString((KeySym)r404_edit_const(v)->key[a]):NULL;
                char padname[64];(void)zt_host_pad_binding_name(r404_edit_const(v)->pad[a],padname,sizeof padname);
                (void)snprintf(text,sizeof(text),"%-19s %c%-14.14s %c%-17.17s",zt_r159_action_name(a),v->host_menu_column==0?'>':' ',kn?kn:"Unbound",v->host_menu_column==1?'>':' ',padname);
            }else (void)snprintf(text,sizeof(text),"Back to Preferences");
        }else if(v->host_menu_page==7){
            (void)snprintf(text,sizeof(text),"%s",row==0?"Cancel":"Return to Main Menu");
        }else if(v->host_menu_page==3){
            if(v->match){unsigned mask=zt_mp_mode_cheats(v->match,v->match_cheat_player);static const unsigned bits[]={ZT_MP_CHEAT_HEALTH,ZT_MP_CHEAT_AMMO,ZT_MP_CHEAT_INVINCIBLE,ZT_MP_CHEAT_NOCLIP,0,ZT_MP_CHEAT_ITEMS};static const char*names[]={"Infinite Health","Infinite Ammo","Invincibility","No-Clipping","","Infinite Item Usage"};
                if(row<6&&row!=4)snprintf(text,sizeof text,"%s: %s",names[row],mask&bits[row]?"On":"Off");
                else if(row==4)snprintf(text,sizeof text,"Kill All Enemies (target's current floor)");
                else if(row==6)snprintf(text,sizeof text,"Give Weapon...");
                else if(row==7)snprintf(text,sizeof text,"Give Item...");
                else if(row==8)snprintf(text,sizeof text,"Select player/bot (Enter cycles)");
                else snprintf(text,sizeof text,"Back to Host Controls and Video");
            }else if(row==0)(void)snprintf(text,sizeof(text),"Infinite Health: %s",v->cheats.infinite_health?"On":"Off");
            else if(row==1)(void)snprintf(text,sizeof(text),"Infinite Ammo: %s",v->cheats.infinite_ammo?"On":"Off");
            else if(row==2)(void)snprintf(text,sizeof(text),"Invincibility: %s",v->cheats.invincibility?"On":"Off");
            else if(row==3)(void)snprintf(text,sizeof(text),"No-Clipping: %s",v->cheats.no_clip?"On":"Off");
            else if(row==4){
                if(v->game&&zt_r164_in_gameplay(v->game)&&v->game->r245_kill_status==1&&!v->game->r245_kill_pending)
                    (void)snprintf(text,sizeof(text),"Kill All Enemies (current level): last %u cleared",v->game->r245_kill_active+v->game->r245_kill_dormant);
                else (void)snprintf(text,sizeof(text),"Kill All Enemies (current level): %s",
                    !v->game||!zt_r164_in_gameplay(v->game)?"Unavailable":v->game->r245_kill_pending?"Queued":v->game->r245_kill_status==2?"Not applied - retry":"Enter to activate");
            }
#ifdef ZT_R367_ITEMS
            else if(row==5)(void)snprintf(text,sizeof(text),"Infinite Item Usage: %s",v->cheats.infinite_items?"On":"Off");
            else if(row==6)(void)snprintf(text,sizeof(text),"%s",v->game&&v->game->r311_inventory_requested?"Give All Weapons":"Give Weapon...");
            else if(row==7)(void)snprintf(text,sizeof(text),"Give Item...");
#endif
            else (void)snprintf(text,sizeof(text),"Back to Host Controls and Video");
#ifdef ZT_R367_ITEMS
        }else if(v->host_menu_page>=8&&v->host_menu_page<=10){
            unsigned count=v->host_menu_page==8?(v->dev_host_grant?3u:8u):v->host_menu_page==9?(v->dev_host_grant?2u:6u):(v->dev_scanner_toggle?1u:3u);
            if((unsigned)row>=count)(void)snprintf(text,sizeof text,"Back");
            else if(v->host_menu_page==8&&v->dev_host_grant){static const char*names[]={"Mine","BULIGUN","Shotgun"};snprintf(text,sizeof text,"Give %s",names[row]);}
            else if(v->host_menu_page==9&&v->dev_host_grant){snprintf(text,sizeof text,"Give %s",row==0?"Bio-Scanner":"Bulletproof Vest");}
            else if(v->host_menu_page==10&&v->dev_scanner_toggle){unsigned state=v->dev_scanner_state(v->dev_host_context);snprintf(text,sizeof text,"Bio-Scanner: %s",state==2?"On":state==1?"Off":"Not owned");}
            else {unsigned k=v->host_menu_page==8?r367_weapons[row]:v->host_menu_page==9?r367_items[row]:r367_equipment[row];
                if(v->host_menu_page==10)(void)snprintf(text,sizeof text,"%s: %s",r367_names[k],!v->game||!(v->game->r367_owned&(1u<<k))?"Not owned":v->game->r367_active&(1u<<k)?"On":"Off");
                else (void)snprintf(text,sizeof text,"Give %s",r367_names[k]);}
#endif
        }else{
            if(row==0)(void)snprintf(text,sizeof(text),"Control Scheme: %s",
                         r404_edit_const(v)->scheme==ZT_R159_ORIGINAL?
                         "Original Sega Genesis Controls":"Modern");
            else if(row==1)(void)snprintf(text,sizeof(text),"Configure player controls...");
            else if(row==2)(void)snprintf(text,sizeof(text),"Gamepad enabled: %s",
                                     r406_edit_pad_const(v)->enabled?"Yes":"No");
            else if(row>=3&&row<=10){
                (void)zt_host_pad_binding_name(r406_edit_pad_const(v)->binding[row-3],name,sizeof(name));
                (void)snprintf(text,sizeof(text),"%-28s %s",
                           zt_host_pad_action_name((unsigned)(row-3)),name);
            }else if(row==11)(void)snprintf(text,sizeof(text),"Select next gamepad device");
            else if(row==12)(void)snprintf(text,sizeof(text),"Rescan joystick devices");
            else if(row==13)(void)snprintf(text,sizeof(text),"Smooth Presentation: %s",
                             v->video.smooth_presentation?"On":"Off");
            else if(row==14)(void)snprintf(text,sizeof(text),"PC Presentation Rate: %u Hz",
                             v->video.presentation_hz);
            else if(row==15)(void)snprintf(text,sizeof(text),"Cheats...");
            else if(row==16)(void)snprintf(text,sizeof(text),"Enhancements...");
            else if(row==17)(void)snprintf(text,sizeof(text),"Audio volume: %s%d%% (%s)",
                             v->audio_muted?"Muted ":"",v->audio_volume,
                             v->dev_host_audio?(v->dev_host_audio->device_ok?"ALSA output":"no audio device"):!v->game?"no game":v->game->audio.device_ok?"ALSA output":"no audio device");
            else if(row==18)(void)snprintf(text,sizeof(text),"Preferences...");
            else if(row==19)(void)snprintf(text,sizeof(text),"Return to Main Menu...");
#ifdef ZT_R401_IN_PROCESS
            else if(row==20)(void)snprintf(text,sizeof(text),"Options...");
#endif
            else (void)snprintf(text,sizeof(text),"Close host settings");
        }
        if(!zt_host_dev_row_available(v,row)){
            size_t n=strlen(text);snprintf(text+n,sizeof(text)-n," [not integrated]");
        }
        r264_set_menu_color(v,row==v->host_menu_row?0xf8d968ul:!zt_host_dev_row_available(v,row)?0x87949aul:0xe8eeeeul);
        if(row==v->host_menu_row)XDrawString(v->display,dest,v->gc,36,y,">",1);
        XDrawString(v->display,dest,v->gc,54,y,text,(int)strlen(text));
    }
    r264_set_menu_color(v,0xb0d6e4ul);
    {const char *help=v->host_menu_capture==2?
       "Press a key (Esc cancels)" : v->host_menu_capture==1?
       "Move axis / press button (Esc cancels)" : (v->host_menu_page==1||v->host_menu_page==6||v->host_menu_page==14)?
       "Up/Down select | Tab: Keyboard/Pad | Enter bind | Del clear | Esc back":
       (v->host_menu_page==2 || v->host_menu_page==3 || v->host_menu_page==4 || v->host_menu_page==5 || v->host_menu_page==7)?
       "Up/Down select | Enter change | Esc back":
       "Arrows: select/change | Enter: choose | PgUp/PgDn: player | F12/Esc: close";
     XDrawString(v->display,dest,v->gc,38,449,help,(int)strlen(help));}
}
#ifdef ZT_R401_IN_PROCESS
static void r216_upload(ZTR147CharacterView *,XImage *,unsigned,unsigned);
static void r403_load_hd(ZTR147CharacterView *,unsigned);
typedef struct {R217OverlayWorker *o;unsigned x,y,w,h;} R479MpOverlay;
static R479MpOverlay r479_mp_prepare(ZTR147CharacterView *,unsigned,const ZTR159Viewport *,const ZtMpRenderView *);
static void r403_mp_draw_view(ZTR147CharacterView *,XImage *,unsigned,const ZTR159Viewport *,const ZtMpRenderView *,const R479MpOverlay *);
static int r401_mp_present(void *user,const uint32_t *rgb,unsigned sw,unsigned sh,unsigned humans){
    ZTR147CharacterView *v=user;XWindowAttributes wa;
    if(!v->open||!v->window||!XGetWindowAttributes(v->display,v->window,&wa))return 0;
    unsigned ww=(unsigned)wa.width,wh=(unsigned)wa.height;
    if(!ww||!wh||ww>8192||wh>8192)return 0;
    v->window_width=ww;v->window_height=wh;
    if(!v->window_image||(unsigned)v->window_image->width!=ww||(unsigned)v->window_image->height!=wh){
        if(v->window_image)XDestroyImage(v->window_image);
        v->window_image=XCreateImage(v->display,wa.visual,(unsigned)wa.depth,ZPixmap,0,NULL,ww,wh,32,0);
        if(!v->window_image)return 0;
        v->window_image->data=calloc(wh,(size_t)v->window_image->bytes_per_line);
        if(!v->window_image->data){XDestroyImage(v->window_image);v->window_image=NULL;return 0;}
        v->r216_sent_valid=0;
    }
    XImage *im=v->window_image;memset(im->data,0,(size_t)im->bytes_per_line*wh);
    R264RgbMap map;r264_rgb_map(&map,im);
    const uint32_t endian=1;int fast=im->bits_per_pixel==32&&im->xoffset==0&&im->red_mask==0xff0000ul&&im->green_mask==0xff00ul&&im->blue_mask==0xfful&&im->byte_order==(*(const uint8_t*)(const void*)&endian?LSBFirst:MSBFirst)&&im->bytes_per_line%4==0;
    if(!v->host_menu_open)r403_load_hd(v,zt_r288_hd_mask(&v->enhancements));
    R479MpOverlay jobs[4]={0};
    if(humans>4)return 0;
    /* Validate every layout before starting a job. Each view owns its
     * snapshot and output; only the GUI draws to the shared XImage. */
    ZtMpRect srcs[4],dsts[4];ZTR159Viewport fits[4];
    for(unsigned i=0;i<humans;i++){
        if(!zt_mp_rect(humans,i,sw,sh,&srcs[i])||!zt_mp_rect(humans,i,ww,wh,&dsts[i])||zt_r159_viewport(dsts[i].w,dsts[i].h,&fits[i]))return 0;
    }
    if(!v->host_menu_open&&!zt_mp_mode_cutscene(v->match)){
        uint64_t begin=v->match_profile?zt_r213_monotonic_ns():0;
        /* Start secondary views first; the main thread composes view 0. */
        for(unsigned i=humans;i-->0;)jobs[i]=r479_mp_prepare(v,i,&fits[i],zt_mp_mode_view(v->match,i));
        for(unsigned i=0;i<humans;i++)r479_mp_wait(jobs[i].o);
        if(v->match_profile&&v->match_prof_misses)v->match_prof_this_compose=zt_r213_monotonic_ns()-begin;
    }
    for(unsigned i=0;i<humans;i++){
        ZtMpRect src=srcs[i],dst=dsts[i];ZTR159Viewport fit=fits[i];
        if(fast){if(zt_r216_scale_frame(rgb+(size_t)src.y*sw+src.x,sw,(uint32_t *)(void *)im->data+(size_t)dst.y*(im->bytes_per_line/4)+dst.x,im->bytes_per_line/4,dst.w,dst.h,&fit))return 0;}
        else for(unsigned y=0;y<fit.height;y++)for(unsigned x=0;x<fit.width;x++){
            uint32_t c=rgb[(size_t)(src.y+y*src.h/fit.height)*sw+src.x+x*src.w/fit.width];
            XPutPixel(im,(int)(dst.x+fit.x+x),(int)(dst.y+fit.y+y),r264_mapped_pixel(&map,c));
        }
        if(!v->host_menu_open&&!zt_mp_mode_cutscene(v->match)){fit.x+=dst.x;fit.y+=dst.y;r403_mp_draw_view(v,im,i,&fit,zt_mp_mode_view(v->match,i),&jobs[i]);}
    }
    if(v->host_menu_open&&v->overlay_canvas){
        r264_set_menu_color(v,0x101820ul);XFillRectangle(v->display,v->overlay_canvas,v->gc,0,0,640,448);
        zt_r151_overlay(v);
        XImage *overlay=XGetImage(v->display,v->overlay_canvas,0,0,640,448,AllPlanes,ZPixmap);
        ZTR159Viewport fit;
        if(!overlay||zt_r159_viewport(ww,wh,&fit)){if(overlay)XDestroyImage(overlay);return 0;}
        memset(im->data,0,(size_t)im->bytes_per_line*wh);
        for(unsigned y=0;y<fit.height;y++)for(unsigned x=0;x<fit.width;x++)
            XPutPixel(im,(int)(fit.x+x),(int)(fit.y+y),XGetPixel(overlay,(int)(x*640u/fit.width),(int)(y*448u/fit.height)));
        XDestroyImage(overlay);
    }
    /* Opt-in diagnostic bypass of the dirty-rectangle upload. */
    if(getenv("ZT_MP_FULL_UPLOAD"))v->r216_sent_valid=0;
    r216_upload(v,im,ww,wh);XFlush(v->display);v->dirty=0;
    v->match_capture_ready=!v->host_menu_open&&!zt_mp_mode_cutscene(v->match);return 1;
}
/* R471: capture the last submitted frame, not a newly simulated frame.
 * Enabled only by ZT_MP_RENDER_CAPTURE; no automatic capture or upload. */
static unsigned char r471_channel(unsigned long pixel,unsigned long mask){
    if(!mask)return 0;
    unsigned long low=mask&(~mask+1ul),max=mask/low;
    return (unsigned char)(((uint64_t)((pixel&mask)/low)*255u+max/2)/max);
}
static int r471_ppm(const char *dir,const char *name,const uint32_t *rgb,const XImage *im,unsigned w,unsigned h){
    char path[512];int n=snprintf(path,sizeof path,"%s/%s",dir,name);if(n<0||(size_t)n>=sizeof path)return 0;
    FILE*f=fopen(path,"wb");if(!f)return 0;
    unsigned char *row=malloc((size_t)w*3u);int ok=row&&fprintf(f,"P6\n%u %u\n255\n",w,h)>0;
    for(unsigned y=0;ok&&y<h;y++){
        for(unsigned x=0;x<w;x++){
            if(rgb){uint32_t c=rgb[(size_t)y*w+x];row[3*x]=(unsigned char)(c>>16);row[3*x+1]=(unsigned char)(c>>8);row[3*x+2]=(unsigned char)c;}
            else{unsigned long c=XGetPixel((XImage*)im,(int)x,(int)y);row[3*x]=r471_channel(c,im->red_mask);row[3*x+1]=r471_channel(c,im->green_mask);row[3*x+2]=r471_channel(c,im->blue_mask);}
        }
        ok=fwrite(row,3,w,f)==w;
    }
    free(row);if(fclose(f))ok=0;return ok;
}
static int r471_blob(const char *dir,const char *name,const void *data,size_t size){
    char path[512];int n=snprintf(path,sizeof path,"%s/%s",dir,name);if(n<0||(size_t)n>=sizeof path)return 0;
    FILE*f=fopen(path,"wb");if(!f)return 0;int ok=fwrite(data,1,size,f)==size;if(fclose(f))ok=0;return ok;
}
static int r471_xerror;
static int r471_xerror_handler(Display *d,XErrorEvent *ev){(void)d;r471_xerror=ev->error_code;return 0;}
static XImage *r471_server_image(ZTR147CharacterView *v,const XImage *im){
    XWindowAttributes a;if(!XGetWindowAttributes(v->display,v->window,&a)||a.map_state!=IsViewable||a.width!=im->width||a.height!=im->height)return NULL;
    /* The GUI owns the X connection. A window partly outside the screen
     * can reject GetImage; keep the diagnostic optional and nonfatal. */
    XSync(v->display,False);r471_xerror=0;
    XErrorHandler previous=XSetErrorHandler(r471_xerror_handler);
    XImage *readback=XGetImage(v->display,v->window,0,0,(unsigned)im->width,(unsigned)im->height,AllPlanes,ZPixmap);
    XSync(v->display,False);XSetErrorHandler(previous);
    if(r471_xerror){if(readback)XDestroyImage(readback);return NULL;}
    return readback;
}
static void r471_mp_capture(ZTR147CharacterView *v){
    if(!v->match_capture_ready||v->host_menu_open||!v->window_image||!v->match)return;
    const uint32_t *rgb;unsigned w,h;
    if(!zt_mp_mode_last_frame(v->match,&rgb,&w,&h))return;
    char dir[]="zt_mp_render_capture.XXXXXX";if(!mkdtemp(dir)){perror("MP capture directory");return;}
    XImage *im=v->window_image;
    int ok=r471_ppm(dir,"submitted.ppm",NULL,im,(unsigned)im->width,(unsigned)im->height);
    ok&=r471_ppm(dir,"native-composite.ppm",rgb,NULL,w,h);
    char path[512];snprintf(path,sizeof path,"%s/info.txt",dir);FILE*f=fopen(path,"w");
    if(f)fprintf(f,"revision=R479\nwindow=%dx%d\nnative=%ux%u\nhumans=%u\nsmooth=%d\nwindow3d=%d\nstriping=%d\ngradients=%d\ndedither=%d\nhd_mask=%u\nfull_upload=%d\n",im->width,im->height,w,h,v->multiplayer.humans,v->video.smooth_presentation,v->enhancements.window_resolution_3d,v->enhancements.remove_vertical_striping,v->enhancements.smooth_gradients,v->enhancements.remove_checkerboarding,zt_r288_hd_mask(&v->enhancements),!!getenv("ZT_MP_FULL_UPLOAD"));else ok=0;
    if(f){const uint16_t endian=1;fprintf(f,"capture_format=2\ntrace_bytes=%zu\nword_order=%s\n",sizeof(ZTR206WallTrace),*(const uint8_t*)&endian?"little":"big");}
    XImage *readback=r471_server_image(v,im);
    if(readback){
        ok&=r471_ppm(dir,"server.ppm",NULL,readback,(unsigned)im->width,(unsigned)im->height);
        uint64_t differences=0;unsigned long mask=im->red_mask|im->green_mask|im->blue_mask;
        if(!mask)mask=0xfffffful;
        for(int y=0;y<im->height;y++)for(int x=0;x<im->width;x++)differences+=((XGetPixel(im,x,y)^XGetPixel(readback,x,y))&mask)!=0;
        if(f)fprintf(f,"server_readback=available\nserver_pixel_differences=%llu\n",(unsigned long long)differences);
        XDestroyImage(readback);
    }else if(f)fprintf(f,"server_readback=unavailable\n");
    for(unsigned i=0;i<v->multiplayer.humans;i++){
        const ZtMpRenderView*m=zt_mp_mode_view(v->match,i);if(!m){ok=0;continue;}
        char name[64];snprintf(name,sizeof name,"viewer%u-raw.ppm",i);ok&=r471_ppm(dir,name,m->raw,NULL,320,224);
        snprintf(name,sizeof name,"viewer%u-raster.bin",i);ok&=r471_blob(dir,name,m->raster,sizeof m->raster);
        snprintf(name,sizeof name,"viewer%u-cram.bin",i);ok&=r471_blob(dir,name,m->vdp.cram,sizeof m->vdp.cram);
        snprintf(name,sizeof name,"viewer%u-vdp-reg.bin",i);ok&=r471_blob(dir,name,m->vdp.reg,sizeof m->vdp.reg);
        /* Replay inputs are private copies of the scene that was actually
         * rendered, not the latest world after another simulation tick. */
        snprintf(name,sizeof name,"viewer%u-scene-ram.bin",i);ok&=r471_blob(dir,name,m->scene_ram,sizeof m->scene_ram);
        snprintf(name,sizeof name,"viewer%u-vram.bin",i);ok&=r471_blob(dir,name,m->vdp.vram,sizeof m->vdp.vram);
        snprintf(name,sizeof name,"viewer%u-vsram.bin",i);ok&=r471_blob(dir,name,m->vdp.vsram,sizeof m->vdp.vsram);
        snprintf(name,sizeof name,"viewer%u-sat-cache.bin",i);ok&=r471_blob(dir,name,m->vdp.sat_cache,sizeof m->vdp.sat_cache);
        snprintf(name,sizeof name,"viewer%u-sat-live.bin",i);ok&=r471_blob(dir,name,&m->vdp.sat_cache_live,1);
        snprintf(name,sizeof name,"viewer%u-base.ppm",i);ok&=r471_ppm(dir,name,m->base,NULL,320,224);
        snprintf(name,sizeof name,"viewer%u-dither.bin",i);ok&=r471_blob(dir,name,m->dither_map,sizeof m->dither_map);
        snprintf(name,sizeof name,"viewer%u-owner.bin",i);ok&=r471_blob(dir,name,m->owner,sizeof m->owner);
        snprintf(name,sizeof name,"viewer%u-palette.bin",i);ok&=r471_blob(dir,name,m->palette,sizeof m->palette);
        snprintf(name,sizeof name,"viewer%u-under.bin",i);ok&=r471_blob(dir,name,m->under,sizeof m->under);
        if(m->trace_valid){
            snprintf(name,sizeof name,"viewer%u-protect.bin",i);ok&=r471_blob(dir,name,m->protect,sizeof m->protect);
            snprintf(name,sizeof name,"viewer%u-walls.bin",i);ok&=r471_blob(dir,name,&m->walls,sizeof m->walls);
        }
        if(f)fprintf(f,"viewer=%u subject=%u level=%u floor=%u tick=%llu pose=%u,%u,%u,%d traced=%u\n",i,m->subject,m->level,m->floor,(unsigned long long)m->tick,m->pose.x,m->pose.y,m->pose.angle,m->pose.vertical,m->trace_valid);
    }
    if(f&&fclose(f))ok=0;
    fprintf(stderr,"MP RENDER CAPTURE %s %s\n",ok?"OK":"PARTIAL",dir);
}
static void r475_mp_profile_report(ZTR147CharacterView *v){
    if(!v->match_profile)return;
    for(unsigned i=0;i<2;i++)if(v->match_prof_frames[i]){
        double n=v->match_prof_frames[i];
        fprintf(stderr,"MP PROFILE %ux%u smooth=%d geometry=%d bucket=%s frames=%u native_ms=%.3f present_ms=%.3f compose_batch_ms=%.3f\n",
            v->window_width,v->window_height,v->video.smooth_presentation,!!zt_r290_geometry(&v->enhancements),i?"recompose":"no_recompose",v->match_prof_frames[i],
            v->match_prof_native[i]/n/1e6,v->match_prof_present[i]/n/1e6,v->match_prof_compose[i]/n/1e6);
    }
    if(v->match_prof_ticks)fprintf(stderr,"MP PROFILE vblanks=%u sim_audio_input_ms=%.3f\n",v->match_prof_ticks,v->match_prof_sim/(double)v->match_prof_ticks/1e6);
    memset(v->match_prof_frames,0,sizeof v->match_prof_frames);memset(v->match_prof_native,0,sizeof v->match_prof_native);
    memset(v->match_prof_present,0,sizeof v->match_prof_present);memset(v->match_prof_compose,0,sizeof v->match_prof_compose);
    v->match_prof_sim=0;v->match_prof_ticks=0;
}
static void r402_match_end(ZTR147CharacterView *v){
    if(!v->match)return;
    r475_mp_profile_report(v);
    v->match_capture_ready=v->match_capture_down=0;
    for(unsigned i=0;i<4;i++){if(v->match_overlay[i]&&v->match_overlay[i]->threaded)r217_overlay_destroy(v->match_overlay[i]);else r469_overlay_free_storage(v->match_overlay[i]);v->match_overlay[i]=NULL;v->match_hd_report[i]=0;}
    zt_mp_mode_stop(v->match);v->match=NULL;
    for(unsigned i=1;i<4;i++)zt_host_pad_close(&v->match_pads[i]);
    v->host_menu_open=v->match_menu_open;v->host_menu_page=v->match_menu_page;v->host_menu_row=v->match_menu_row;v->host_menu_capture=0;v->match_return=0;
    if(v->match_device&&v->game&&!zt_audio_open_device(&v->game->audio))fprintf(stderr,"Could not restore audio output.\n");
    v->match_device=0;v->host_menu_f12_down=0;v->mp_f2_down=0;v->host_menu_previous=0;v->game_menu_paused=1;
    v->r216_sent_valid=0;v->dirty=1;
    if(v->window)XStoreName(v->display,v->window,"Zero Tolerance - original game (native " ZT_NATIVE_REVISION ")");
    zt_r156_clock_reset(&v->host_clock,(uint64_t)(zt_gui_now()*1000000000.0),&v->video);
}
static void r401_multiplayer_mode(ZTR147CharacterView *v){
    if(v->match||!v->game||v->game->state!=ZT_R158_AT_VBLANK||!v->port||!v->window)return;
    ZtMpSetup setup=v->multiplayer;zt_mp_validate(&setup);
    if(!setup.enabled||setup.humans+setup.bots<2)return;
    r370_save(v);
    v->match_device=v->game->audio_ready&&v->game->audio.device_ok;
    if(v->match_device)zt_audio_close_device(&v->game->audio);
    v->match=zt_mp_mode_start(v->port->native.rom,v->port->native.rom_len,&setup,v->enhancements.extended_inventory,v->match_device,v->audio_volume,v->audio_muted);
    if(!v->match){if(v->match_device)zt_audio_open_device(&v->game->audio);v->match_device=0;v->dirty=1;return;}
    v->match_profile=getenv("ZT_MP_PROFILE")!=NULL;
    v->match_menu_open=v->host_menu_open;v->match_menu_page=v->host_menu_page;v->match_menu_row=v->host_menu_row;
    v->host_menu_open=0;v->host_menu_page=0;v->host_menu_row=0;v->host_menu_capture=0;
    v->match_return=0;v->match_edit_player=0;v->match_cheat_player=0;v->match_cheat_result=0;
    memset(v->match_equipment_key,0,sizeof v->match_equipment_key);memset(v->match_equipment_pad,0,sizeof v->match_equipment_pad);
    for(unsigned i=0;i<4;i++){zt_host_pad_init(&v->match_pads[i]);v->match_zoom[i]=v->match_zoom_in[i]=0;v->match_quick[i]=v->match_previous[i]=v->match_analog[i]=v->match_kick[i]=0;v->match_controls[i]=v->controls;v->match_pain_sounds[i]=v->player_pain_sounds;}
    /* Player 1 uses the live host profile; additional users can override
     * the same control-file format independently. */
    for(unsigned i=1;i<setup.humans;i++){
        static const unsigned long keys[3][6]={{XK_Up,XK_Down,XK_Left,XK_Right,XK_Return,XK_Shift_R},{XK_i,XK_k,XK_j,XK_l,XK_o,XK_u},{XK_KP_8,XK_KP_2,XK_KP_4,XK_KP_6,XK_KP_Enter,XK_KP_Add}};
        static const unsigned actions[]={ZT_R159_FORWARD,ZT_R159_BACKWARD,ZT_R159_TURN_LEFT,ZT_R159_TURN_RIGHT,ZT_R159_FIRE,ZT_R159_NEXT};
        ZTR159Controls *c=&v->match_controls[i];memset(c->key,0,sizeof c->key);
        for(unsigned j=0;j<6;j++)c->key[actions[j]]=keys[i-1][j];
        char path[64];snprintf(path,sizeof path,"zt_player%u_controls.cfg",i+1);if(!access(path,F_OK))(void)zt_r159_controls_load(c,path);
        snprintf(path,sizeof path,"zt_player%u_preferences.cfg",i+1);v->match_pain_sounds[i]=zt_r319_preferences_load(path);
    }
    for(unsigned i=1;i<setup.humans;i++){
        ZTHostGamepadR151 *pad=&v->match_pads[i];char config[64];snprintf(config,sizeof config,"zt_player%u_gamepad.cfg",i+1);(void)zt_host_pad_load(pad,config);if(!pad->enabled)continue;char saved[64];snprintf(saved,sizeof saved,"%s",pad->path);char name[32];snprintf(name,sizeof name,"ZT_MP_PAD%u",i+1);const char *requested=getenv(name);if(!requested&&saved[0])requested=saved;
        for(unsigned j=0;j<16;j++){
            if(requested&&j)break;
            if(requested)snprintf(pad->path,sizeof pad->path,"%s",requested);else snprintf(pad->path,sizeof pad->path,"/dev/input/js%u",j);
            int used=!strcmp(pad->path,v->joy.path);
            for(unsigned k=1;k<i;k++)if(!strcmp(pad->path,v->match_pads[k].path))used=1;
            if(!used&&zt_host_pad_scan(pad))break;
        }
        if(pad->fd<0){if(requested){int used=v->joy.enabled&&!strcmp(requested,v->joy.path);for(unsigned k=1;k<i;k++)if(v->match_pads[k].enabled&&!strcmp(requested,v->match_pads[k].path))used=1;if(used)pad->path[0]=0;else snprintf(pad->path,sizeof pad->path,"%s",requested);}else pad->path[0]=0;}
    }
    v->match_release=1;v->r216_sent_valid=0;v->dirty=1;
    XStoreName(v->display,v->window,"Zero Tolerance - Multiplayer (native " ZT_NATIVE_REVISION ")");XFlush(v->display);
    zt_r156_clock_reset(&v->host_clock,(uint64_t)(zt_gui_now()*1000000000.0),&v->video);
}
static int r402_key(ZTR147CharacterView *v,const unsigned char *keys,KeySym sym){KeyCode c=XKeysymToKeycode(v->display,sym);return c&&keys[c];}
static uint8_t zt_r147_character_keys(const unsigned char [256],Display *);
static void zt_r151_host_menu_poll(ZTR147CharacterView *);
static void r403_sample_command(ZTR147CharacterView *v,const unsigned char *keys,unsigned i,ZtMpCommand *cmd){
    ZTHostGamepadR151 *pad=i?&v->match_pads[i]:&v->joy;
    const ZTR159Controls *controls=i?&v->match_controls[i]:&v->controls;
    unsigned char held[ZT_R159_ACTIONS]={0};
    for(unsigned a=0;a<ZT_R159_ACTIONS;a++)if(controls->key[a])held[a]=r402_key(v,keys,controls->key[a]);
    if(controls->scheme==ZT_R159_ORIGINAL){
        if(zt_mp_mode_next_is_tick(v->match))v->match_analog[i]=0;
        cmd->pad=zt_host_pad_bits(pad)&0x7f;
        /* Match input is profile-driven even in Original mode. Avoid the
         * fixed arrow/Enter aliases that also belong to Player 2. */
        static const unsigned actions[]={ZT_R159_FORWARD,ZT_R159_BACKWARD,ZT_R159_TURN_LEFT,ZT_R159_TURN_RIGHT,ZT_R159_FIRE,ZT_R159_NEXT};
        for(unsigned j=0;j<6;j++)if(held[actions[j]])cmd->pad|=1u<<j;
        if(held[ZT_R159_JUMP])cmd->pad|=0x41;else if(held[ZT_R159_CROUCH])cmd->pad|=0x42;
        return;
    }
    ZTR160Motion motion;uint8_t bits=0;zt_r160_modern_sample(controls,held,pad,&motion,&bits);
    cmd->pad=(bits&0x30)|0x80;cmd->forward=motion.forward;cmd->lateral=motion.lateral;cmd->turn=motion.turn;
    if(motion.jump)cmd->pad|=0x41;else if(motion.crouch)cmd->pad|=0x42;
    if(motion.quick_turn&&!v->match_quick[i])cmd->flags|=ZT_MP_CMD_QUICK_TURN;
    if(motion.previous&&!v->match_previous[i])cmd->flags|=ZT_MP_CMD_PREVIOUS;
    if(v->enhancements.quick_kick&&motion.quick_kick&&!v->match_kick[i])cmd->flags|=ZT_MP_CMD_KICK;
    v->match_kick[i]=!!motion.quick_kick;
    cmd->flags|=zt_mp_turn_input(&v->match_analog[i],&motion,zt_mp_mode_next_is_tick(v->match));
    v->match_quick[i]=!!motion.quick_turn;v->match_previous[i]=!!motion.previous;
}
static void r402_match_frame(ZTR147CharacterView *v,const unsigned char *keys){
    uint64_t now=(uint64_t)(zt_gui_now()*1000000000.0);
    v->host_clock.options=v->video;
    if(zt_r156_vblank_step(&v->host_clock,now)){
        uint64_t prof_start=v->match_profile?zt_r213_monotonic_ns():0;
        zt_host_pad_poll(&v->joy);
        for(unsigned i=1;i<v->multiplayer.humans;i++)if(v->match_pads[i].path[0])zt_host_pad_poll(&v->match_pads[i]);
        zt_r151_host_menu_poll(v);
        if(v->match_return){r402_match_end(v);return;}
        zt_mp_mode_options(v->match,&v->enhancements,v->audio_volume,v->audio_muted);
        uint64_t pain_mask=(!v->player_pain_sounds)?1u:0u;for(unsigned i=1;i<v->multiplayer.humans;i++)if(!v->match_pain_sounds[i])pain_mask|=UINT64_C(1)<<i;
        zt_mp_mode_pain_preferences(v->match,pain_mask);
        if(v->host_menu_open){v->match_release=1;zt_mp_mode_pause(v->match);}
        else {
            ZtMpCommand cmd[36]={0};
            unsigned char gameplay_keys[256];
            zt_mp_spy_gameplay_keys(v->display,&v->multiplayer,keys,gameplay_keys);
            if(v->match_release&&!r402_key(v,keys,XK_Return)&&!zt_host_pad_bits(&v->joy))v->match_release=0;
            for(unsigned i=0;i<v->multiplayer.humans;i++){
                ZTHostGamepadR151 *pad=i?&v->match_pads[i]:&v->joy;
                if(!v->match_release)r403_sample_command(v,gameplay_keys,i,&cmd[i]);
                else if(v->match_analog[i]&&(i?v->match_controls[i].scheme:v->controls.scheme)==ZT_R159_MODERN){
                    cmd[i].pad=0x80;cmd[i].flags=ZT_MP_CMD_DIRECT_YAW;
                }
                unsigned z=r402_key(v,keys,XK_F5+i),zi=0,sk=0,sp=0;
                const ZTR159Controls *c=i?&v->match_controls[i]:&v->controls;
                if(c->scheme==ZT_R159_MODERN){
                    for(unsigned j=0;j<4;j++){
                        unsigned a=ZT_R159_TOGGLE_FLASHLIGHT+j;int token=c->pad[a];KeySym key=c->key[a];
                        int key_ok=key&&key!=XK_F12&&key!=XK_Escape,pad_ok=token!=-1;
                        for(unsigned k=0;k<ZT_R159_ACTIONS;k++)if(k!=a){if(c->key[k]==key)key_ok=0;if(c->pad[k]==token)pad_ok=0;}
                        if(token<=-2){int axis=(-token-2)/2;if(axis==c->move_x_axis||axis==c->move_y_axis||axis==c->look_x_axis)pad_ok=0;}
                        unsigned down=key_ok&&r402_key(v,gameplay_keys,key);
                        unsigned edge=(down&&!v->match_equipment_key[i][j])|zt_r368_pad_edge(pad,pad_ok?token:-1,&v->match_equipment_pad[i][j]);
                        v->match_equipment_key[i][j]=down;
                        if(edge&&!v->match_release)cmd[i].flags|=(uint16_t)(4096u<<j);
                    }
                    z|=r402_key(v,gameplay_keys,c->key[ZT_R159_ZOOM_OUT])||zt_host_pad_binding_down(c->pad[ZT_R159_ZOOM_OUT],pad);zi=r402_key(v,gameplay_keys,c->key[ZT_R159_ZOOM_IN])||zt_host_pad_binding_down(c->pad[ZT_R159_ZOOM_IN],pad);}
                if(!v->match_release){if(z&&!v->match_zoom[i])zt_mp_mode_zoom_change(v->match,i,-1);if(zi&&!v->match_zoom_in[i])zt_mp_mode_zoom_change(v->match,i,1);}
                v->match_zoom[i]=z;v->match_zoom_in[i]=zi;
                for(unsigned a=0;a<2;a++){if(r402_key(v,keys,v->multiplayer.spy_key[i][a]))sk|=1u<<a;if(zt_host_pad_binding_down(zt_mp_spy_pad(&v->multiplayer,i,a),pad))sp|=1u<<a;}
                zt_mp_mode_spy(v->match,i,sk,sp,!v->match_release);
            }
            if(zt_mp_mode_cutscene(v->match)){
                if(r402_key(v,keys,XK_Return))cmd[0].pad|=16u;
                for(unsigned i=0;i<v->multiplayer.humans;i++)if(zt_host_pad_bits(i?&v->match_pads[i]:&v->joy)&128u)cmd[i].pad|=16u;
            }else for(unsigned i=0;i<v->multiplayer.humans;i++)if(zt_mp_mode_private_successor(v->match,i)||zt_mp_mode_dm_choice(v->match,i)){
                /* Start is routed only to its own roster. Enter is the
                 * primary keyboard's acknowledgement, not a broadcast. */
                if((i==0&&r402_key(v,keys,XK_Return))||(zt_host_pad_bits(i?&v->match_pads[i]:&v->joy)&128u))cmd[i].pad|=16u;
            }
            int result=zt_mp_mode_vblank(v->match,cmd);
            if(result<=0){if(result<0)fprintf(stderr,"Multiplayer native tick rejected.\n");r402_match_end(v);return;}
        }
        if(v->match_profile){v->match_prof_sim+=zt_r213_monotonic_ns()-prof_start;v->match_prof_ticks++;}
    }
    now=(uint64_t)(zt_gui_now()*1000000000.0);
    if(v->dirty||zt_r156_present_due(&v->host_clock,now)){
        const uint32_t *frame;unsigned w,h;
        zt_mp_mode_interpolate(v->match,v->video.smooth_presentation,zt_mp_mode_alpha(v->match,zt_r166_vblank_phase(&v->host_clock,now)));
        uint64_t start=v->match_profile?zt_r213_monotonic_ns():0;
        if(!zt_mp_mode_frame(v->match,&frame,&w,&h)){fprintf(stderr,"Multiplayer frame rejected.\n");r402_match_end(v);return;}
        uint64_t native_done=v->match_profile?zt_r213_monotonic_ns():0;
        v->match_prof_misses=0;v->match_prof_this_compose=0;
        if(!r401_mp_present(v,frame,w,h,zt_mp_mode_cutscene(v->match)?1:v->multiplayer.humans)){fprintf(stderr,"Multiplayer frame rejected.\n");r402_match_end(v);return;}
        if(v->match_profile){unsigned b=v->match_prof_misses!=0;v->match_prof_frames[b]++;
            v->match_prof_native[b]+=native_done-start;v->match_prof_present[b]+=zt_r213_monotonic_ns()-native_done;v->match_prof_compose[b]+=v->match_prof_this_compose;
            if(v->match_prof_frames[0]+v->match_prof_frames[1]>=120u)r475_mp_profile_report(v);
        }
    }
}

#endif
static void zt_r151_host_menu_select(ZTR147CharacterView *v) {
    if(!zt_host_dev_row_available(v,v->host_menu_row))return;
#ifdef ZT_R401_IN_PROCESS
    if(v->host_menu_page==15){
        if(v->host_menu_row>=2){v->host_menu_page=0;v->host_menu_row=20;}
        else {unsigned flags=r515_audio_options(v)^(1u<<v->host_menu_row);
            int ok=v->dev_host_set_options?v->dev_host_set_options(v->dev_host_context,flags):v->match?zt_mp_mode_audio_options_set(v->match,flags):zt_mp_audio_options_set(v->game,flags);
            if(!ok)fprintf(stderr,"R515 audio option unavailable at current native boundary\n");}
        v->dirty=1;return;
    }
    if(!v->host_menu_page&&v->host_menu_row==20){v->host_menu_page=15;v->host_menu_row=0;v->dirty=1;return;}

    if(v->match){
        if(v->host_menu_page==3){unsigned row=(unsigned)v->host_menu_row,i=v->match_cheat_player;static const unsigned bits[]={ZT_MP_CHEAT_HEALTH,ZT_MP_CHEAT_AMMO,ZT_MP_CHEAT_INVINCIBLE,ZT_MP_CHEAT_NOCLIP,0,ZT_MP_CHEAT_ITEMS};
            if(row<6&&row!=4)v->match_cheat_result=zt_mp_mode_cheat_toggle(v->match,i,bits[row])?1:-1;
            else if(row==4)v->match_cheat_result=zt_mp_mode_cheat_kill(v->match,i)?1:-1;
            else if(row==6||row==7){v->host_menu_page=row==6?8:9;v->host_menu_row=0;}
            else if(row==8){v->match_cheat_player=(i+1)%(v->multiplayer.humans+v->multiplayer.bots);v->match_cheat_result=0;}
            else {v->host_menu_page=0;v->host_menu_row=15;}v->dirty=1;return;
        }
        if(v->host_menu_page==8||v->host_menu_page==9){unsigned row=(unsigned)v->host_menu_row,page=(unsigned)v->host_menu_page,count=page==8?8:6;
            if(row>=count){v->host_menu_page=3;v->host_menu_row=page==8?6:7;}
            else v->match_cheat_result=zt_mp_mode_cheat_grant(v->match,v->match_cheat_player,page==8?r367_weapons[row]:r367_items[row])?1:-1;
            v->dirty=1;return;
        }
        if(v->host_menu_page==7){if(v->host_menu_row==1)v->match_return=1;v->host_menu_page=0;v->host_menu_row=19;v->dirty=1;return;}
        if(v->host_menu_page==6||v->host_menu_page>=10||
           (v->host_menu_page==2&&v->host_menu_row>=r367_enhancement_row()&&v->host_menu_row!=r367_enhancement_row()+3))return;
    }
#endif
    if(v->host_menu_page==14){if(v->host_menu_row==8)r370_back(v);else v->host_menu_capture=v->host_menu_column?1:2;v->dirty=1;return;}
    if(v->host_menu_page>=11&&v->host_menu_page<=13){
        unsigned p=(unsigned)v->host_menu_page,row=(unsigned)v->host_menu_row,n=zt_mp_rows(&v->multiplayer,p);
        if(row==n-1){r370_back(v);return;}
        if(p==11&&row==3){v->host_menu_page=13;v->host_menu_row=0;return;}
        if(p==11&&row==4){v->host_menu_page=12;v->host_menu_row=0;return;}
        if(p==11&&row==n-3){v->host_menu_page=14;v->host_menu_row=0;v->host_menu_column=0;return;}
        if(p==11&&row==n-2){
#if defined(ZT_R401_IN_PROCESS)
        r401_multiplayer_mode(v);
#elif defined(ZT_R393_LAUNCH)
        if(!zt_mp_launch(&v->multiplayer))fprintf(stderr,"Multiplayer preview failed or encountered an unsupported native branch.\n");
        v->dirty=1;
#else
        fprintf(stderr,"Multiplayer setup saved; native gameplay adapter is not connected.\n");
#endif
        return;}
        zt_mp_adjust(&v->multiplayer,p,row,1);r370_save(v);return;
    }
#ifdef ZT_R367_ITEMS
    if(v->host_menu_page==2&&v->host_menu_row==r367_enhancement_row()+1){v->multiplayer.enabled^=1u;r370_save(v);return;}
    if(v->host_menu_page==2&&v->host_menu_row==r367_enhancement_row()+2){if(v->multiplayer.enabled){v->host_menu_page=11;v->host_menu_row=0;v->mp_from_frontend=0;}return;}
    if(v->host_menu_page==2&&v->host_menu_row==r367_enhancement_row()+3){v->host_menu_page=0;v->host_menu_row=16;return;}
#endif
#ifdef ZT_R367_ITEMS
    if(v->host_menu_page>=8&&v->host_menu_page<=10){
        int page=v->host_menu_page;unsigned row=(unsigned)v->host_menu_row,count=page==8?(v->dev_host_grant?3u:8u):page==9?(v->dev_host_grant?2u:6u):(v->dev_scanner_toggle?1u:3u);
        if(row>=count){v->host_menu_page=page==10?2:3;v->host_menu_row=page==10?r367_enhancement_row():page==8?6:7;}
        else if(page==8&&v->dev_host_grant){static const unsigned kinds[]={2,8,12};v->dev_grant_result=v->dev_host_grant(v->dev_host_context,kinds[row])?1:-1;if(v->dev_grant_result==1)v->host_menu_open=0;else fprintf(stderr,"BZT grant refused: no free inventory slot or unsupported state.\n");}
        else if(page==9&&v->dev_host_grant){v->dev_grant_result=v->dev_host_grant(v->dev_host_context,row==0?1u:3u)?1:-1;if(v->dev_grant_result==1)v->host_menu_open=0;}
        else if(page==10&&v->dev_scanner_toggle){if(!v->dev_scanner_toggle(v->dev_host_context))fprintf(stderr,"BZT scanner toggle refused.\n");}
        else r367_submit(v,page==10?ZT_R367_TOGGLE:ZT_R367_GRANT,page==8?r367_weapons[row]:page==9?r367_items[row]:r367_equipment[row]);
        return;
    }
#endif
    if(v->host_menu_page==7){
        if(v->host_menu_row==1&&(v->game||v->dev_host_adapter))v->r328_return_requested=1;
        v->host_menu_page=0;v->host_menu_row=19;
    }else if(v->host_menu_page==5){
        if(v->host_menu_row==0){
            r406_toggle_pain(v);
        }else if(v->host_menu_row==1){v->host_menu_page=6;v->host_menu_row=0;}
        else{v->host_menu_page=0;v->host_menu_row=18;}
    }else if(v->host_menu_page==6){
        if(v->host_menu_row<2)v->host_menu_capture=v->host_menu_column?1:2;
        else{v->host_menu_page=5;v->host_menu_row=1;}
    }else if(v->host_menu_page==4){
        if(v->host_menu_row==8){v->host_menu_page=2;v->host_menu_row=6;return;}
        unsigned mask=zt_r288_hd_mask(&v->enhancements);
        if(v->host_menu_row<6)mask^=r290_hd_bits[v->host_menu_row];
        else if(v->host_menu_row==6)mask=mask==ZT_HD_ALL?0u:ZT_HD_ALL;
        v->enhancements.hd_texture_mask=mask;v->enhancements.hd_texture_mask_set=1;
        v->hd_epoch++;v->hud_loaded=0;zt_r274_hud_free(&v->hd_hud);zt_r275_hud_free(&v->whole_hud);zt_r284_wall_free(&v->title_hd);v->title_loaded=0;
        v->window3d_cache_valid=0;v->r220_attempted_valid=0;v->last_present_valid=0;
        (void)zt_r160_enhancements_save(&v->enhancements,ZT_HOST_ENHANCEMENTS_FILE);
    }else if(v->host_menu_page==3){
        if(v->host_menu_row==0)v->cheats.infinite_health^=1;
        else if(v->host_menu_row==1)v->cheats.infinite_ammo^=1;
        else if(v->host_menu_row==2)v->cheats.invincibility^=1;
        else if(v->host_menu_row==3)v->cheats.no_clip^=1;
        else if(v->host_menu_row==4){if(v->game)(void)zt_r245_request_kill(v->game);return;}
#ifdef ZT_R367_ITEMS
        else if(v->host_menu_row==5)v->cheats.infinite_items^=1;
        else if(v->host_menu_row==6){if(v->game&&v->game->r311_inventory_requested)r367_submit(v,ZT_R367_ALL,1);else {v->host_menu_page=8;v->host_menu_row=0;}return;}
        else if(v->host_menu_row==7){v->host_menu_page=9;v->host_menu_row=0;return;}
#endif
        else {v->host_menu_page=0;v->host_menu_row=15;}
        (void)zt_r165_cheats_save(&v->cheats,ZT_HOST_CHEATS_FILE);
        zt_r165_sync_game_options(v);
    }else if(v->host_menu_page==2){
        if(v->host_menu_row==0){
#ifdef ZT_R401_IN_PROCESS
            if(v->match)return;
#endif
            v->enhancements.stabilize_frame_rate^=1;
            if(v->game)(void)zt_r161_game_stabilize_set(v->game,
                        v->enhancements.stabilize_frame_rate);
        }
        else if(v->host_menu_row==1)v->enhancements.window_resolution_3d^=1;
        else if(v->host_menu_row==2)v->enhancements.remove_vertical_striping^=1;
        else if(v->host_menu_row==3)v->enhancements.smooth_gradients^=1;
        else if(v->host_menu_row==4)v->enhancements.disable_player_knockback^=1;
        else if(v->host_menu_row==5)v->enhancements.skip_intro_parts^=1;
        else if(v->host_menu_row==6){v->host_menu_page=4;v->host_menu_row=0;}
        else if(v->host_menu_row==7){v->hud_capture=1;}
        else if(v->host_menu_row==8)v->enhancements.quick_kick^=1;
        else if(v->host_menu_row==9)v->enhancements.remove_checkerboarding^=1;
#ifdef ZT_R311_CANDIDATE
        else if(v->host_menu_row==10)v->enhancements.extended_inventory^=1;
        else if(v->host_menu_row==11)v->enhancements.responsive_movement^=1;
        else if(v->host_menu_row==12){v->enhancements.smooth_automap^=1;v->map_clock.valid=0;v->map_follow.valid=0;v->last_present_valid=0;}
        #ifdef ZT_R367_ITEMS
        else if(v->host_menu_row==13){v->host_menu_page=10;v->host_menu_row=0;}
        else if(v->host_menu_row==14){v->host_menu_page=0;v->host_menu_row=16;}
#else
        else if(v->host_menu_row==13){v->host_menu_page=0;v->host_menu_row=16;}
#endif
#else
        else if(v->host_menu_row==10)v->enhancements.responsive_movement^=1;
        else if(v->host_menu_row==11){v->enhancements.smooth_automap^=1;v->map_clock.valid=0;v->map_follow.valid=0;v->last_present_valid=0;}
        #ifdef ZT_R367_ITEMS
        else if(v->host_menu_row==12){v->host_menu_page=10;v->host_menu_row=0;}
        else if(v->host_menu_row==13){v->host_menu_page=0;v->host_menu_row=16;}
#else
        else if(v->host_menu_row==12){v->host_menu_page=0;v->host_menu_row=16;}
#endif
#endif
        zt_r165_sync_game_options(v);
        (void)zt_r160_enhancements_save(&v->enhancements,ZT_HOST_ENHANCEMENTS_FILE);
    }else if(v->host_menu_page==1){
        if(v->host_menu_row<ZT_HOST_MODERN_BINDINGS){
            v->host_menu_capture=v->host_menu_column?1:2;
        }else if(v->host_menu_row>=ZT_HOST_MODERN_BINDINGS&&v->host_menu_row<=ZT_HOST_MODERN_BINDINGS+3){
            int row=v->host_menu_row-ZT_HOST_MODERN_BINDINGS;
            if(row==0)r404_edit(v)->move_x_axis=(r404_edit(v)->move_x_axis+1)%ZT_HOST_PAD_AXES;
            else if(row==1)r404_edit(v)->move_y_axis=(r404_edit(v)->move_y_axis+1)%ZT_HOST_PAD_AXES;
            else if(row==2)r404_edit(v)->look_x_axis=(r404_edit(v)->look_x_axis+1)%ZT_HOST_PAD_AXES;
            else r404_edit(v)->deadzone_percent=r404_edit(v)->deadzone_percent>=60?10:
                                          r404_edit(v)->deadzone_percent+5;
            r404_save(v);
        }
#ifdef ZT_R401_IN_PROCESS
        else if(v->match&&v->host_menu_row==ZT_HOST_MODERN_BINDINGS+4){v->match_edit_player=(v->match_edit_player+1)%v->multiplayer.humans;}
        else if(v->match&&v->host_menu_row==ZT_HOST_MODERN_BINDINGS+5){r404_edit(v)->scheme^=1;r404_save(v);}
#endif
        else{v->host_menu_page=0;v->host_menu_row=1;}
    }else if(v->host_menu_row==0){
        r404_edit(v)->scheme=1-r404_edit(v)->scheme;
        v->map_zoom=0;v->map_zoom_valid=0;v->map_clock.valid=0;v->map_follow.valid=0;v->map_follow_visible=0;
        r404_save(v);
    }else if(v->host_menu_row==1){
        v->host_menu_page=1;v->host_menu_row=0;
    }else if(v->host_menu_row==2){
        ZTHostGamepadR151 *pad=r404_edit_pad(v);pad->enabled=!pad->enabled;
        if(!pad->enabled)zt_host_pad_close(pad);
        else {pad->retry_frames=120u;(void)r406_scan_pad(v,0);}
        r406_pad_save(v);
    }else if(v->host_menu_row>=3&&v->host_menu_row<=10){
        v->host_menu_capture=1;
    }else if(v->host_menu_row==11){
        (void)r406_scan_pad(v,1);r406_pad_save(v);
    }else if(v->host_menu_row==12){
        ZTHostGamepadR151 *pad=r404_edit_pad(v);zt_host_pad_close(pad);pad->path[0]=0;
        (void)r406_scan_pad(v,0);r406_pad_save(v);
    }else if(v->host_menu_row==13){
        v->video.smooth_presentation=!v->video.smooth_presentation;
        (void)zt_r156_video_save(ZT_HOST_VIDEO_FILE,&v->video);
    }else if(v->host_menu_row==14){
        v->video.presentation_hz=zt_r156_presentation_neighbor(
                         v->video.presentation_hz,1);
        (void)zt_r156_video_save(ZT_HOST_VIDEO_FILE,&v->video);
    }else if(v->host_menu_row==15){
        v->host_menu_page=3;v->host_menu_row=0;
    }else if(v->host_menu_row==16){
        v->host_menu_page=2;v->host_menu_row=0;
    }else if(v->host_menu_row==17){
        v->audio_muted=!v->audio_muted;
        zt_r164_audio_apply(v);
    }else if(v->host_menu_row==18){
        v->host_menu_page=5;v->host_menu_row=0;
    }else if(v->host_menu_row==19){
        if(v->game||v->dev_host_adapter){v->r328_return_failed=0;v->host_menu_page=7;v->host_menu_row=0;}
    }else v->host_menu_open=0;
    v->dirty=1;
}
/* Host save bindings must not overlap gameplay or host-menu keys. */
static int r324_key_allowed(const ZTR147CharacterView*v,unsigned a,KeySym k){
    if(k==NoSymbol||k==XK_F12||k==XK_Escape||k==XK_q||k==XK_Q||k==XK_Up||k==XK_Down||k==XK_Left||k==XK_Right||k==XK_Return||k==XK_KP_Enter||k==XK_w||k==XK_s||k==XK_z||k==XK_x||k==XK_c||k==XK_W||k==XK_S||k==XK_Z||k==XK_X||k==XK_C)return 0;
    for(unsigned i=0;i<ZT_R159_ACTIONS;i++)if(i!=a&&r404_edit_const(v)->key[i]==(unsigned long)k)return 0;
    return 1;
}
static int r342_zoom_key_allowed(const ZTR147CharacterView *v,unsigned a,KeySym key){
    if(!key||key==XK_F12||key==XK_Escape)return 0;
    for(unsigned i=0;i<ZT_R159_ACTIONS;i++)if(i!=a&&r404_edit_const(v)->key[i]==(unsigned long)key)return 0;
    return 1;
}
static int r342_zoom_pad_allowed(const ZTR147CharacterView *v,unsigned a,int token){
    if(token==-1)return 0;
    for(unsigned i=0;i<ZT_R159_ACTIONS;i++)if(i!=a&&r404_edit_const(v)->pad[i]==token)return 0;
    if(token<=-2){int axis=(-token-2)/2;if(axis==r404_edit_const(v)->move_x_axis||axis==r404_edit_const(v)->move_y_axis||axis==r404_edit_const(v)->look_x_axis)return 0;}
    return 1;
}
#ifdef ZT_R367_ITEMS
static void r368_equipment_action(ZTR147CharacterView *v,unsigned action){
    static const unsigned kinds[]={6,9,1,0};
    if(action<ZT_R159_TOGGLE_FLASHLIGHT||action>ZT_R159_TOGGLE_SELECTED||
       v->controls.scheme!=ZT_R159_MODERN||v->host_menu_open||!v->game||
       !zt_r164_in_gameplay(v->game))return;
    unsigned k=kinds[action-ZT_R159_TOGGLE_FLASHLIGHT];
    (void)zt_r367_request(v->game,k?ZT_R367_TOGGLE:ZT_R368_TOGGLE_SELECTED,k);
}
#endif
static int r342_zoom_active(const ZTR147CharacterView *v){
    return v->controls.scheme==ZT_R159_MODERN&&!v->host_menu_open&&v->game&&zt_r164_in_gameplay(v->game)&&zt_r342_map_layout(&v->game->vdp);
}
static void r342_zoom_change(ZTR147CharacterView *v,unsigned in,unsigned out){
    if((!in&&!out)||!r342_zoom_active(v))return;
    int z=zt_r347_zoom_step(v->map_zoom,in,out);
    if(z!=v->map_zoom){v->map_zoom=z;v->map_zoom_valid=0;v->map_clock.valid=0;v->map_follow.valid=0;v->map_follow_visible=0;v->last_present_valid=0;fprintf(stderr,"Automap zoom: %u cells\n",zt_r347_cells(z));}
}
static int r324_pad_allowed(const ZTR147CharacterView*v,unsigned a,int token){
    if(token==-1)return 0;
    for(unsigned i=0;i<ZT_R159_ACTIONS;i++)if(i!=a&&r404_edit_const(v)->pad[i]==token)return 0;
    for(unsigned i=0;i<ZT_HOST_PAD_ACTIONS;i++)if(r406_edit_pad_const(v)->binding[i]==token)return 0;
    if(token<=-2){int axis=(-token-2)/2;if(axis==r404_edit_const(v)->move_x_axis||axis==r404_edit_const(v)->move_y_axis||axis==r404_edit_const(v)->look_x_axis)return 0;}
    return 1;
}
#ifdef ZT_R325_GLOBAL_LOAD
#ifdef ZT_R321_CRASH
#define R330_PHASE(p) zt_crash_phase(p)
#define R330_EVENT(e) zt_crash_event(e)
#else
#define R330_PHASE(p) ((void)0)
#define R330_EVENT(e) ((void)0)
#endif
/* Host thread only; retain the old runtime until the replacement parks. */
static void r328_replace_runtime(ZTR147CharacterView *v,ZTR158Game *fresh){
    ZTR158Game *old=v->game;
    R330_PHASE(6);R330_EVENT("runtime_replace_begin");
    r217_overlay_destroy(v->overlay_worker);v->overlay_worker=NULL;
    zt_r215_worker_destroy(v->scratch_worker);v->scratch_worker=NULL;
    memset(&v->smooth_view_cache,0,sizeof v->smooth_view_cache);
    free(v->live_view_cache);v->live_view_cache=NULL;v->active_view_cache=NULL;
    v->last_present_valid=0;v->window3d_cache_valid=0;v->r220_attempted_valid=0;
    v->dirty=1;v->hd_epoch++;
    zt_r158_game_stop(old);free(old);v->game=fresh;
    v->present_pose_valid=0;v->window3d_metadata_valid=0;v->hud_view_valid=0;v->map_zoom_valid=0;v->map_clock.valid=0;v->map_follow.valid=0;v->map_follow_visible=0;
    v->r216_sent_valid=0;v->r232_retry_vblank=0;v->scenery_id=0;
    v->window3d_profile_last=0;v->r229_title_last=0;
}
/* Fresh original reset, using the existing intro skip for this return only.
 * Keep the old parked runtime until the original menu is reached. */
static int r328_return_main_menu(ZTR147CharacterView *v){
    ZTR158Game *old=v->game,*fresh=NULL;
    int st,ready=0;
    R330_PHASE(5);R330_EVENT("return_menu_begin");
    if(!old||old->state!=ZT_R158_AT_VBLANK||old->audio.wav||old->z80_trace)goto reject;
    fresh=calloc(1,sizeof *fresh);if(!fresh)goto reject;
    if(zt_r164_game_init_boot(fresh,old->cpu.rom,old->cpu.rom_len)){free(fresh);goto reject;}
    if(!fresh->audio.ring)goto dispose;
    fresh->skip_intro_parts=1;
    fresh->r315_responsive_movement=!!v->enhancements.responsive_movement;
    fresh->r319_mute_player_pain=!v->player_pain_sounds;
#ifdef ZT_R311_CANDIDATE
    fresh->r311_inventory_requested=!!v->enhancements.extended_inventory;
#endif
    zt_r161_frame_set(&fresh->stability,v->enhancements.stabilize_frame_rate);
    st=zt_r158_game_start(fresh);
    for(unsigned i=0;i<1800u&&st==ZT_R158_AT_VBLANK;i++){
        int stage=zt_r165_game_intro_stage(fresh);
        unsigned sel=((unsigned)fresh->ram[0x872]<<8)|fresh->ram[0x873];
        if(stage==5&&sel==1u){
            for(unsigned j=0;j<12u&&st==ZT_R158_AT_VBLANK;j++)st=zt_r158_game_vblank(fresh,0,0);
            ready=st==ZT_R158_AT_VBLANK&&zt_r165_game_intro_stage(fresh)==5&&fresh->ram[0x872]==0&&fresh->ram[0x873]==1;
            if(ready)break;
        }
        unsigned pad=(stage==5&&!sel)?128u:0u;
        st=zt_r158_game_vblank(fresh,(uint8_t)pad,0);
        if(pad&&st==ZT_R158_AT_VBLANK)st=zt_r158_game_vblank(fresh,0,0);
    }
    if(!ready)goto dispose;
    r328_replace_runtime(v,fresh);
    zt_r164_audio_attach(v,fresh);
    zt_r165_sync_game_options(v);
    (void)zt_r208_game_options(fresh,v->video.smooth_presentation,zt_r288_high3d(&v->enhancements));
    v->host_menu_open=0;v->host_menu_page=0;v->host_menu_row=0;v->host_menu_capture=0;v->game_menu_paused=0;
    v->quick_notice=0;v->r328_return_failed=0;v->r328_wait_pad_release=1;
    zt_r156_clock_reset(&v->host_clock,(uint64_t)(zt_gui_now()*1000000000.0),&v->video);
    R330_PHASE(0);
#ifdef ZT_R321_CRASH
    r321_sample(v);
#endif
    R330_EVENT("return_menu_complete");
    fprintf(stderr,"R328: returned to original main menu (selection 1)\n");
    return 0;
dispose:
    if(fresh->thread_started)zt_r158_game_stop(fresh);else zt_r325_dispose_unstarted(fresh);
    free(fresh);
reject:
    R330_PHASE(0);R330_EVENT("return_menu_rejected");
    v->r328_return_failed=1;v->dirty=1;
    fprintf(stderr,"R328: return to main menu rejected; current runtime retained\n");return -1;
}
static int r325_quickload(ZTR147CharacterView*v){
    R330_PHASE(4);R330_EVENT("quickload_begin");
    ZTR158Game *fresh=calloc(1,sizeof *fresh),*old=v->game;
    if(!fresh||!old){free(fresh);goto reject;}
    if(zt_r325_prepare(old,fresh,"zt_quicksave.dat")){free(fresh);goto reject;}
    if(zt_r158_game_start(fresh)!=ZT_R158_AT_VBLANK){
        if(fresh->thread_started)zt_r158_game_stop(fresh);else zt_r325_dispose_unstarted(fresh);
        free(fresh);goto reject;
    }
    r328_replace_runtime(v,fresh);
    zt_r164_audio_attach(v,fresh);
    /* Keep current user options, except inventory capacity which belongs to the save.
     * Apply changes only after the replacement has parked. */
    zt_r165_sync_game_options(v);
    (void)zt_r161_game_stabilize_set(fresh,v->enhancements.stabilize_frame_rate);
    (void)zt_r208_game_options(fresh,v->video.smooth_presentation,zt_r288_high3d(&v->enhancements));
    v->host_menu_open=0;v->host_menu_capture=0;v->game_menu_paused=0;
    zt_r156_clock_reset(&v->host_clock,(uint64_t)(zt_gui_now()*1000000000.0),&v->video);
    v->quick_notice=2;v->quick_notice_until=zt_gui_now()+4.0;
    R330_PHASE(0);
#ifdef ZT_R321_CRASH
    r321_sample(v);
#endif
    R330_EVENT("quickload_complete");
    fprintf(stderr,"Quicksave/Quickload: loaded (fresh gameplay runtime)\n");
    return 0;
reject:
    R330_PHASE(0);R330_EVENT("quickload_rejected");
    v->quick_notice=-2;v->quick_notice_until=zt_gui_now()+4.0;
    fprintf(stderr,"Quicksave/Quickload: load rejected\n");return -1;
}
#endif
static int r371_spy_key_allowed(const ZTR147CharacterView *v,KeySym key){
    if(key==XK_F2||key==XK_Tab||key==XK_Delete||key==XK_BackSpace||key==XK_space)return 0;
    if(zt_mp_spy_arrow(key))return 1;
    return r324_key_allowed(v,ZT_R159_ACTIONS,key);
}
static void zt_r151_host_menu_key(ZTR147CharacterView *v,KeySym key) {
    if(v->host_menu_page==14){
        unsigned row=(unsigned)v->host_menu_row,player=row/2u,a=row%2u;
        if(v->host_menu_capture){
            if(key==XK_Escape)v->host_menu_capture=0;
            else if(v->host_menu_capture==2&&row<8){
                if(r371_spy_key_allowed(v,key)&&key<=0x1fffffffUL&&zt_mp_spy_bind_key(&v->multiplayer,player,a,(unsigned)key)){r370_save(v);v->host_menu_capture=0;}
                else fprintf(stderr,"Spycam key conflicts with an existing control.\n");
            }
        }else if(key==XK_Escape)r370_back(v);
        else if(key==XK_Up)v->host_menu_row=(v->host_menu_row+8)%9;
        else if(key==XK_Down)v->host_menu_row=(v->host_menu_row+1)%9;
        else if(key==XK_Tab)v->host_menu_column^=1;
        else if(key==XK_Return||key==XK_KP_Enter)zt_r151_host_menu_select(v);
        else if(key==XK_Delete&&row<8){
            if(v->host_menu_column)zt_mp_spy_bind_pad(&v->multiplayer,player,a,-1);else zt_mp_spy_bind_key(&v->multiplayer,player,a,0);
            r370_save(v);
        }
        v->dirty=1;return;
    }
    if(v->host_menu_page>=11&&v->host_menu_page<=13){
        if(key==XK_Escape){r370_back(v);return;}
        if(key==XK_Left||key==XK_Right){if(!zt_host_dev_row_available(v,v->host_menu_row))return;zt_mp_adjust(&v->multiplayer,(unsigned)v->host_menu_page,(unsigned)v->host_menu_row,key==XK_Right?1:-1);r370_save(v);v->dirty=1;return;}
    }
    if(v->host_menu_capture==2){
        if(key==XK_Escape)v->host_menu_capture=0;
        else if(v->host_menu_page==6 && v->host_menu_row<2){
            unsigned a=ZT_R159_QUICKSAVE+(unsigned)v->host_menu_row;
            if(r324_key_allowed(v,a,key)){r404_edit(v)->key[a]=(unsigned long)key;r404_save(v);v->host_menu_capture=0;}
            else fprintf(stderr,"Quicksave binding conflicts with an existing control.\n");
        }else if(v->host_menu_page==1 && v->host_menu_row<ZT_HOST_MODERN_BINDINGS &&
                key!=NoSymbol && key!=XK_F12){
            unsigned a=r342_modern_action(v->host_menu_row);
            if((a>=ZT_R159_ZOOM_IN&&!r342_zoom_key_allowed(v,a,key))||
               (a<ZT_R159_ZOOM_IN&&(r404_edit(v)->key[ZT_R159_TOGGLE_FLASHLIGHT]==(unsigned long)key||r404_edit(v)->key[ZT_R159_TOGGLE_NIGHT_VISION]==(unsigned long)key||r404_edit(v)->key[ZT_R159_TOGGLE_BIO_SCANNER]==(unsigned long)key||r404_edit(v)->key[ZT_R159_TOGGLE_SELECTED]==(unsigned long)key))){fprintf(stderr,"Binding conflicts with an existing control.\n");return;}
            r404_edit(v)->key[a]=(unsigned long)key;
            r404_save(v);
            v->host_menu_capture=0;
        }
    }else if(key==XK_Escape){
        if(v->host_menu_capture)v->host_menu_capture=0;
        else if(v->host_menu_page){int was=v->host_menu_page;
#ifdef ZT_R367_ITEMS
            if(was>=8&&was<=10){v->host_menu_page=was==10?2:3;v->host_menu_row=was==10?r367_enhancement_row():was==8?6:7;return;}
#endif
            v->host_menu_page=was==4?2:was==6?5:0;v->host_menu_row=was==6?1:was==4?6:was==2?16:was==3?15:was==5?18:was==7?19:was==15?20:1;}
        else v->host_menu_open=0;
    }else if(!v->host_menu_capture){
        int count=zt_r159_menu_rows(v);
        
#ifdef ZT_R401_IN_PROCESS
        if(v->match&&(v->host_menu_page==3||v->host_menu_page==8||v->host_menu_page==9)&&(key==XK_Page_Up||key==XK_Page_Down)){unsigned n=v->multiplayer.humans+v->multiplayer.bots;v->match_cheat_player=(v->match_cheat_player+n+(key==XK_Page_Down?1:-1))%n;v->match_cheat_result=0;}
        else if(v->match&&(v->host_menu_page==0||v->host_menu_page==1||v->host_menu_page==5||v->host_menu_page==6)&&(key==XK_Page_Up||key==XK_Page_Down))v->match_edit_player=(v->match_edit_player+v->multiplayer.humans+(key==XK_Page_Down?1:-1))%v->multiplayer.humans;
        else
#endif
        if(key==XK_Up)v->host_menu_row=(v->host_menu_row+count-1)%count;
        else if(key==XK_Down)v->host_menu_row=(v->host_menu_row+1)%count;
        else if((v->host_menu_page==1||v->host_menu_page==6) && key==XK_Tab){
            v->host_menu_column=1-v->host_menu_column;
        }else if(v->host_menu_page==1 && (key==XK_Left||key==XK_Right) &&
                v->host_menu_row>=ZT_HOST_MODERN_BINDINGS&&v->host_menu_row<=ZT_HOST_MODERN_BINDINGS+3){
            int n=key==XK_Right?1:-1;
            int row=v->host_menu_row-ZT_HOST_MODERN_BINDINGS;
            if(row==0)r404_edit(v)->move_x_axis=(r404_edit(v)->move_x_axis+n+ZT_HOST_PAD_AXES)%ZT_HOST_PAD_AXES;
            else if(row==1)r404_edit(v)->move_y_axis=(r404_edit(v)->move_y_axis+n+ZT_HOST_PAD_AXES)%ZT_HOST_PAD_AXES;
            else if(row==2)r404_edit(v)->look_x_axis=(r404_edit(v)->look_x_axis+n+ZT_HOST_PAD_AXES)%ZT_HOST_PAD_AXES;
            else{
                r404_edit(v)->deadzone_percent+=5*n;
                if(r404_edit(v)->deadzone_percent<10)r404_edit(v)->deadzone_percent=60;
                if(r404_edit(v)->deadzone_percent>60)r404_edit(v)->deadzone_percent=10;
            }
            r404_save(v);
        }else if(((v->host_menu_page==15&&v->host_menu_row<2)||(v->host_menu_page==5&&v->host_menu_row==0)||v->host_menu_page==2||(v->host_menu_page==4&&v->host_menu_row<7)||(v->host_menu_page==3&&(v->host_menu_row<4||v->host_menu_row==5))) && (key==XK_Left||key==XK_Right)){
            zt_r151_host_menu_select(v);
        }else if(!v->host_menu_page && (key==XK_Left||key==XK_Right) &&
                v->host_menu_row==0)zt_r151_host_menu_select(v);
        else if(!v->host_menu_page && (key==XK_Left||key==XK_Right) &&
                v->host_menu_row==14&&zt_host_dev_row_available(v,14)){
            v->video.presentation_hz=zt_r156_presentation_neighbor(
                      v->video.presentation_hz,key==XK_Right?1:-1);
            (void)zt_r156_video_save(ZT_HOST_VIDEO_FILE,&v->video);

        }else if(key==XK_Return||key==XK_KP_Enter)zt_r151_host_menu_select(v);
        else if(key==XK_Delete){
            if(v->host_menu_page==6&&v->host_menu_row<2){
                unsigned a=ZT_R159_QUICKSAVE+(unsigned)v->host_menu_row;
                if(v->host_menu_column)r404_edit(v)->pad[a]=-1;else r404_edit(v)->key[a]=0;
                r404_save(v);
            }else if(v->host_menu_page==1&&v->host_menu_row<ZT_HOST_MODERN_BINDINGS){
                if(v->host_menu_column)r404_edit(v)->pad[r342_modern_action(v->host_menu_row)]=-1;
                else r404_edit(v)->key[r342_modern_action(v->host_menu_row)]=0;
                r404_save(v);
            }else if(!v->host_menu_page && v->host_menu_row>=3&&v->host_menu_row<=10){
                r404_edit_pad(v)->binding[v->host_menu_row-3]=-1;r406_pad_save(v);
            }
        }
    }
    v->dirty=1;
}
static void zt_r151_host_menu_poll(ZTR147CharacterView *v) {
    uint8_t bits=zt_host_pad_bits(&v->joy);
    uint8_t edge=(uint8_t)(bits&~v->host_menu_previous);
    v->host_menu_previous=bits;
    if(!v->host_menu_open)return;
    if(v->host_menu_capture==1){
        int token;
        if(zt_host_pad_capture(r404_edit_pad(v),&token)){
            if(v->host_menu_page==14&&v->host_menu_row<8){
                unsigned player=(unsigned)v->host_menu_row/2u,a=(unsigned)v->host_menu_row%2u;
                int conflict=0;
                if(!player){
                    if(!r342_zoom_pad_allowed(v,ZT_R159_ACTIONS,token))conflict=1;
                    for(unsigned i=0;i<ZT_HOST_PAD_ACTIONS;i++)if(v->joy.binding[i]==token)conflict=1;
                }
                if(conflict||!zt_mp_spy_bind_pad(&v->multiplayer,player,a,token)){fprintf(stderr,"Spycam pad binding conflicts with an existing control.\n");return;}
                r370_save(v);
            }else if(v->host_menu_page==6 && v->host_menu_row<2){
                unsigned a=ZT_R159_QUICKSAVE+(unsigned)v->host_menu_row;
                if(!r324_pad_allowed(v,a,token)){fprintf(stderr,"Quicksave binding conflicts with an existing control.\n");return;}
                r404_edit(v)->pad[a]=token;r404_save(v);
            }else if(v->host_menu_page==1 && v->host_menu_row<ZT_HOST_MODERN_BINDINGS){
                unsigned a=r342_modern_action(v->host_menu_row);
                if((a>=ZT_R159_ZOOM_IN&&!r342_zoom_pad_allowed(v,a,token))||
                   (a<ZT_R159_ZOOM_IN&&(r404_edit(v)->pad[ZT_R159_TOGGLE_FLASHLIGHT]==token||r404_edit(v)->pad[ZT_R159_TOGGLE_NIGHT_VISION]==token||r404_edit(v)->pad[ZT_R159_TOGGLE_BIO_SCANNER]==token||r404_edit(v)->pad[ZT_R159_TOGGLE_SELECTED]==token))){fprintf(stderr,"Binding conflicts with an existing control.\n");return;}
                r404_edit(v)->pad[a]=token;
                r404_save(v);
            }else if(!v->host_menu_page && v->host_menu_row>=3&&v->host_menu_row<=10){
                r404_edit_pad(v)->binding[v->host_menu_row-3]=token;r406_pad_save(v);
            }
            v->host_menu_capture=0;v->dirty=1;
        }
    }else if(!v->host_menu_capture){
        int count=zt_r159_menu_rows(v);
        if(edge&1u)v->host_menu_row=(v->host_menu_row+count-1)%count;
        if(edge&2u)v->host_menu_row=(v->host_menu_row+1)%count;
        if(edge&(1u<<ZT_PAD_START))zt_r151_host_menu_select(v);
        if(edge)v->dirty=1;
    }
}
/* One F12 lifecycle for retail, live multiplayer and prototype frontends. */
static void zt_host_menu_f12(ZTR147CharacterView *v,int pressed){
    if(pressed&&!v->host_menu_f12_down){
        v->host_menu_open=!v->host_menu_open;
        v->host_menu_page=0;v->host_menu_row=0;v->host_menu_capture=0;
        v->host_menu_column=0;v->mp_from_frontend=0;
        v->host_menu_previous=zt_host_pad_bits(&v->joy);v->dirty=1;
    }
    v->host_menu_f12_down=pressed;
}
/* Public bridge to the same host menu. No campaign-specific GUI or menu
 * implementation here; the caller provides only live audio capabilities. */
struct ZTHostMenu { ZTR147CharacterView v; };
ZTHostMenu *zt_host_menu_create(Display *d,Window w,GC gc,ZTAudio *audio,void *context,ZTHostMenuGetOptions get,ZTHostMenuSetOptions set){
    ZTHostMenu *m=calloc(1,sizeof *m);if(!m)return NULL;
    ZTR147CharacterView *v=&m->v;v->display=d;v->window=w;v->gc=gc;
    v->dev_host_adapter=1;v->dev_host_audio=audio;v->dev_host_context=context;v->dev_host_get_options=get;v->dev_host_set_options=set;
    int screen=DefaultScreen(d);unsigned depth=(unsigned)DefaultDepth(d,screen);
    v->image=XCreateImage(d,DefaultVisual(d,screen),depth,ZPixmap,0,NULL,640,464,32,0);
    v->overlay_canvas=XCreatePixmap(d,w,640,464,depth);
    zt_host_pad_init(&v->joy);
    if(!v->image||!v->overlay_canvas){zt_host_menu_destroy(m);return NULL;}
    zt_host_config_load(v);
    zt_host_audio_load(v);
    if(audio){audio->volume=v->audio_volume;audio->muted=v->audio_muted;}
    return m;
}
void zt_host_menu_set_grant(ZTHostMenu *m,ZTHostMenuGrant grant){if(m)m->v.dev_host_grant=grant;}
void zt_host_menu_set_scanner(ZTHostMenu*m,unsigned(*state)(void*),int(*toggle)(void*)){if(m){m->v.dev_scanner_state=state;m->v.dev_scanner_toggle=toggle;}}
unsigned zt_host_menu_quick_action(ZTHostMenu *m,const unsigned char keys[256]){
 if(!m||!keys)return 0;
 ZTR147CharacterView*v=&m->v;unsigned op=0;
 for(unsigned i=0;i<3;i++){
  unsigned a=i==2?ZT_R159_TOGGLE_BIO_SCANNER:ZT_R159_QUICKSAVE+i;KeySym k=(KeySym)v->controls.key[a];int token=v->controls.pad[a];
  KeyCode code=k?XKeysymToKeycode(v->display,k):0;
  unsigned down=(code&&(i==2?r342_zoom_key_allowed(v,a,k):r324_key_allowed(v,a,k))&&keys[code])||
   (v->joy.enabled&&v->joy.fd>=0&&(i==2?r342_zoom_pad_allowed(v,a,token):r324_pad_allowed(v,a,token))&&(zt_host_pad_binding_down(token,&v->joy)||(token>=0&&token<ZT_HOST_PAD_BUTTONS&&v->joy.tap_buttons[token])));
  if(down&&!v->dev_quick_down[i]&&!v->host_menu_open&&!op&&(i!=2||(v->dev_scanner_toggle&&v->controls.scheme==ZT_R159_MODERN)))op=i+1;
  v->dev_quick_down[i]=down;
 }
 return op;
}
void zt_host_menu_destroy(ZTHostMenu *m){if(!m)return;ZTR147CharacterView *v=&m->v;zt_host_pad_close(&v->joy);if(v->image)XDestroyImage(v->image);if(v->overlay_canvas)XFreePixmap(v->display,v->overlay_canvas);free(m);}
int zt_host_menu_open(const ZTHostMenu *m){return m&&m->v.host_menu_open;}
int zt_host_menu_key_event(ZTHostMenu *m,KeySym key,int pressed){
    if(!m)return 0;
    ZTR147CharacterView *v=&m->v;
    if(key==XK_F12){zt_host_menu_f12(v,pressed);return 1;}
    if(!v->host_menu_open)return 0;
    if(pressed){zt_r151_host_menu_key(v,key);v->dirty=1;}return 1;
}
void zt_host_menu_focus_lost(ZTHostMenu *m){if(m)m->v.host_menu_f12_down=0;}
int zt_host_menu_poll(ZTHostMenu *m){if(!m)return 0;ZTR147CharacterView *v=&m->v;zt_host_pad_poll(&v->joy);zt_r151_host_menu_poll(v);int dirty=v->dirty;v->dirty=0;return dirty;}
uint8_t zt_host_menu_pad_bits(const ZTHostMenu *m){return m?zt_host_pad_bits(&m->v.joy):0;}
static uint8_t zt_r147_character_keys(const unsigned char keys[256],Display *d);
static uint8_t zt_r159_ingame_buttons(const ZTR147CharacterView *,const unsigned char keys[256],ZTR160Motion *);
int zt_host_menu_responsive(const ZTHostMenu *m){return m&&m->v.enhancements.responsive_movement;}
void zt_host_menu_settings(const ZTHostMenu *m,ZTR156VideoOptions *video,ZTR160Enhancements *enh,ZTR165Cheats *cheats){
 if(!m)return;
 if(video)*video=m->v.video;
 if(enh)*enh=m->v.enhancements;
 if(cheats)*cheats=m->v.cheats;
}
int zt_host_menu_take_return(ZTHostMenu *m){
 if(!m||!m->v.r328_return_requested)return 0;
 m->v.r328_return_requested=0;m->v.host_menu_open=0;m->v.dirty=1;return 1;
}
uint8_t zt_host_menu_controls(const ZTHostMenu *m,const unsigned char keys[256],int gameplay,ZTR160Motion *motion){
    if(!motion)return 0;
    memset(motion,0,sizeof *motion);
    if(!m||!keys)return 0;
    if(!gameplay)return (uint8_t)(zt_r147_character_keys(keys,m->v.display)|zt_host_pad_bits(&m->v.joy));
    uint8_t bits=zt_r159_ingame_buttons(&m->v,keys,motion);
    if(!m->v.dev_host_set_options)motion->quick_kick=0; /* June campaign not yet integrated */
    return bits;
}
int zt_host_menu_draw(ZTHostMenu *m,unsigned w,unsigned h){
    if(!zt_host_menu_open(m))return 0;
    ZTR147CharacterView *v=&m->v;
    if(!w||!h||w>8192||h>8192)return -1;
    XSetForeground(v->display,v->gc,BlackPixel(v->display,DefaultScreen(v->display)));XFillRectangle(v->display,v->overlay_canvas,v->gc,0,0,640,464);
    zt_r151_overlay(v);
    if(w>=640&&h>=464){XCopyArea(v->display,v->overlay_canvas,v->window,v->gc,0,0,640,464,(int)((w-640)/2),(int)((h-464)/2));return 0;}
    unsigned dw=w,dh=h;if((uint64_t)w*464>(uint64_t)h*640)dw=h*640/464;else dh=w*464/640;if(!dw||!dh)return -1;
    XImage *src=XGetImage(v->display,v->overlay_canvas,0,0,640,464,AllPlanes,ZPixmap),*dst=XCreateImage(v->display,DefaultVisual(v->display,DefaultScreen(v->display)),(unsigned)DefaultDepth(v->display,DefaultScreen(v->display)),ZPixmap,0,NULL,dw,dh,32,0);
    if(!src||!dst){if(src)XDestroyImage(src);if(dst)XDestroyImage(dst);return -1;}
    dst->data=calloc((size_t)dst->bytes_per_line,dh);if(!dst->data){XDestroyImage(src);XDestroyImage(dst);return -1;}
    for(unsigned y=0;y<dh;y++)for(unsigned x=0;x<dw;x++)XPutPixel(dst,x,y,XGetPixel(src,x*640/dw,y*464/dh));
    XPutImage(v->display,v->window,v->gc,dst,0,0,(int)((w-dw)/2),(int)((h-dh)/2),dw,dh);XDestroyImage(src);XDestroyImage(dst);return 0;
}
/* R206: independently sample the original projected wall columns at the
 * real host view size. The original VDP actors, weapons, HUD and sky remain.
 * A genuine high-resolution actor/depth pass remains future work, so this
 * option is visibly marked experimental. On any failure use exact R175. */
/* Zero means the original raster; scratch and live trace have separate
 * provenance even if their native raster and camera happen to match. */
static unsigned r232_present_source(const ZTR147CharacterView *v,int used){
    return !used?0u:(v->live_view_cache&&v->active_view_cache==v->live_view_cache?2u:1u);
}
static int r232_same_present_source(const ZTR147CharacterView *v,int used){
    return v->last_present_source==r232_present_source(v,used);
}
static void r213_overlay_unavailable(ZTR147CharacterView *v,const char *reason){
    v->window3d_status=reason;
    v->window3d_drawn=v->window3d_candidates=v->window3d_changed=0;
    v->window3d_edges=v->window3d_actors=v->window3d_columns=0;
    v->window3d_w=v->window3d_h=v->r265_stripes=0;v->window3d_cache_valid=0;v->r220_attempted_valid=0;
}
/* Worker publishes a complete XRGB image, not a sparse alpha overlay.
 * Copy native-order XRGB rows directly; unusual X11 visuals retain XPutPixel.
 */
static void r263_copy_complete_view(XImage *dst,const uint32_t *pixels,unsigned x0,unsigned y0,unsigned w,unsigned h){
    const uint32_t probe=1u;
    int lsb=(*(const uint8_t*)(const void*)&probe)!=0;
    int fast=dst->bits_per_pixel==32 && dst->red_mask==0xff0000ul &&
        dst->green_mask==0x00ff00ul && dst->blue_mask==0x0000fful &&
        dst->byte_order==(lsb?LSBFirst:MSBFirst) && dst->xoffset==0;
    R264RgbMap map;
    if(!fast)r264_rgb_map(&map,dst);
    for(unsigned y=0;y<h;y++){
        const uint32_t *src=pixels+(size_t)y*w;
        if(fast)memcpy(dst->data+(size_t)(y0+y)*dst->bytes_per_line+(size_t)x0*4u,
                       src,(size_t)w*sizeof *src);
        else for(unsigned x=0;x<w;x++)XPutPixel(dst,(int)(x0+x),(int)(y0+y),r264_mapped_pixel(&map,src[x]));
    }
}
static void zt_r176_overlay_ximage(ZTR147CharacterView *v,XImage *dst,
                                   unsigned fit_x,unsigned fit_y,
                                   unsigned fit_w,unsigned fit_h){
    unsigned x0,y0,w,h,vx,vy;
    const ZTR158Game *g;
    if(!v || !dst || !v->game || !v->frame || !v->present_pose_valid)return;
    g=v->game;
    if(!zt_r288_high3d(&v->enhancements) || v->host_menu_open ||
       !zt_r164_in_gameplay(g)){r213_overlay_unavailable(v,"disabled, menu, or outside gameplay");return;}
    if(!v->window3d_metadata_valid || (!zt_r208_view_matches(g)&&!zt_r220_source_snapshot(g))){r213_overlay_unavailable(v,"no matched displayed snapshot (or DMA active)");return;}
    if(!g->cpu.rom || g->cpu.rom_len<0x8124u+512u*4u)return;
    if(zt_r209_find_view(&v->scenery_vdp,v->window3d_owner,&vx,&vy)!=0){r213_overlay_unavailable(v,"VDP viewport not found");return;}
    if(zt_r208_window_rect(fit_w,fit_h,vx,vy,&x0,&y0,&w,&h)!=0||w<16u||h<16u||w>4096u||h>4096u){r213_overlay_unavailable(v,"invalid viewport");return;}
    /* Scope the ownership key to the visible playfield, not unrelated HUD
     * animation or the changing automap. This is the actual composed frame. */
    const uint32_t *base=v->enhancements.smooth_gradients?v->window3d_raw:(v->enhancements.remove_vertical_striping&&v->r265_unfiltered_base)?v->r265_unfiltered_base:v->frame;
    uint64_t ownership=UINT64_C(14695981039346656037);
    for(unsigned y=vy;y<vy+80u;y++)for(unsigned x=vx;x<vx+256u;x++){
        unsigned i=y*320u+x;
        ownership=(ownership^v->window3d_raw[i])*UINT64_C(1099511628211);
        ownership=(ownership^v->window3d_owner[i])*UINT64_C(1099511628211);
        ownership=(ownership^v->window3d_palette[i])*UINT64_C(1099511628211);
        ownership=(ownership^v->window3d_under[i])*UINT64_C(1099511628211);
        ownership=(ownership^base[i])*UINT64_C(1099511628211);
        if(v->enhancements.remove_checkerboarding)ownership=(ownership^v->r298_map[i])*UINT64_C(1099511628211);
    }
    ZTR166ViewCache *view=v->active_view_cache?v->active_view_cache:&v->smooth_view_cache;
    int traced=view->used&&view->actor_valid;
    if(v->scenery_id)ownership^=zt_r286_scenery_scroll_key(&v->scenery_vdp,v->scenery_id);
    R217OverlayKey key={.scenery_id=v->scenery_id,.scene=traced?view->head_tick:zt_r220_source_key(g),
        .texture=traced?view->texture_key:zt_r220_texture_key(g),.ownership=ownership,
        .generation=g->cadence_generation,.issued=g->vblanks,.level=g->ram[0x28fcu],.smooth=g->smooth_enabled,
        .source=r232_present_source(v,traced),.destripe=!!v->enhancements.remove_vertical_striping,.gradients=!!v->enhancements.smooth_gradients,.geometry=!!zt_r290_geometry(&v->enhancements),.hd_world=zt_r288_hd_mask(&v->enhancements)&ZT_HD_WORLD,.hd_epoch=v->hd_epoch,.dedither=!!v->enhancements.remove_checkerboarding,
        .pose=v->present_pose,.fw=fit_w,.fh=fit_h,.vx=vx,.vy=vy,.w=w,.h=h};
    memcpy(key.cram,v->scenery_vdp.cram,sizeof key.cram);
    /* A complete image can be shown late, even while the next scratch pose
     * is being prepared. Keep at most 100 ms of history and never cross a
     * generation, level, viewport, palette or discontinuous camera change. */
    if(v->window3d_cache_valid){
        if(!r220_overlay_compatible(&key,&v->r220_completed_key))v->window3d_cache_valid=0;
        else if(r217_key_equal(&key,&v->r220_completed_key))v->r220_completed_key.issued=key.issued;
    }
    if(traced&&!v->overlay_worker)v->overlay_worker=r217_overlay_create();
    R217OverlayWorker *o=v->overlay_worker;
    if(o&&!pthread_mutex_trylock(&o->lock)){
        if(o->ready){
            v->r217_worker_time+=o->elapsed;v->r217_completed++;
            if(o->ok&&(o->stats.replaced_pixels||o->edges||o->actors||o->world_pixels||o->gradient_pixels||o->dither_pixels)&&r220_overlay_compatible(&key,&o->key)){
                uint32_t *old=v->window3d_cached_rgb;size_t cap=v->window3d_cache_pixels;
                v->window3d_cached_rgb=o->pixels;v->window3d_cache_pixels=o->capacity;
                o->pixels=old;o->capacity=cap;
                v->r220_completed_key=o->key;v->window3d_cache_valid=1;
                v->window3d_origin_x=o->key.vx;v->window3d_origin_y=o->key.vy;
                v->window3d_w=o->key.w;v->window3d_h=o->key.h;
                v->window3d_candidates=o->stats.wall_pixels;v->window3d_drawn=o->stats.replaced_pixels;
                v->r265_stripes=o->destriped;v->r281_world_pixels=o->world_pixels;v->r290_gradient_pixels=o->gradient_pixels;v->window3d_columns=o->walls.accepted;v->window3d_changed=o->changed;v->window3d_edges=o->edges;v->window3d_actors=o->actors;
            }else {
                v->r217_stale++;
                /* Failed jobs (allocation or composition error) may be
                 * transient. Retry the identical request after four VBlanks;
                 * a successful empty overlay is not a failure. */
                if(v->r220_attempted_valid&&r217_key_equal(&o->key,&v->r220_attempted_key)){
                    if(!o->ok)v->r232_retry_vblank=g->vblanks+4u;
                    else if(o->stats.replaced_pixels||o->edges||o->actors||o->world_pixels||o->gradient_pixels||o->dither_pixels){
                        /* A successful nonempty job rejected for incompatibility
                         * is NOT a completed request. If its exact input returns
                         * after a transient missing trace, allow resubmission. */
                        v->r220_attempted_valid=0;v->r232_retry_vblank=0;
                    }
                }
            }
            o->ready=0;
        }
        if(traced&&!o->busy&&!(v->window3d_cache_valid&&r217_key_equal(&key,&v->r220_completed_key))&&
           !(v->r220_attempted_valid&&r217_key_equal(&key,&v->r220_attempted_key)&&
             (!v->r232_retry_vblank||g->vblanks<v->r232_retry_vblank))){
            v->r220_attempted_key=key;v->r220_attempted_valid=1;v->r232_retry_vblank=0;
            /* R228: this is a NEW complete viewport submission. The
             * scratch pose has already passed its independent freshness
             * check; using its original issue time here starves overlays
             * for stationary poses whenever the HUD/sky changes. */
            o->key=key;
            if(key.scenery_id)o->scenery_vdp=v->scenery_vdp;
            if(key.hd_world)snprintf(o->world_root,sizeof o->world_root,"%s",v->hd_world_root);
            o->rom=g->cpu.rom;o->rom_len=g->cpu.rom_len;
            o->walls=view->walls;
            memcpy(o->raster,view->raster,sizeof o->raster);
            memcpy(o->protect,view->actor,sizeof o->protect);
            memcpy(o->raw,v->window3d_raw,sizeof o->raw);memcpy(o->base,base,sizeof o->base);
            if(key.dedither)memcpy(o->dither_map,v->r298_map,sizeof o->dither_map);
            memcpy(o->owner,v->window3d_owner,sizeof o->owner);memcpy(o->palette,v->window3d_palette,sizeof o->palette);memcpy(o->under,v->window3d_under,sizeof o->under);
            o->busy=1;pthread_cond_signal(&o->cond);
        }
        pthread_mutex_unlock(&o->lock);
    }
    if(!v->window3d_cache_valid){v->window3d_status=traced?"awaiting coherent high-resolution frame (or no eligible samples)":"awaiting original render trace";return;}
    v->window3d_status=r217_key_equal(&key,&v->r220_completed_key)?"composited (coherent)":"composited (bounded delayed frame)";
    uint32_t *pixels=v->window3d_cached_rgb;
    if(v->window3d_cache_valid){
        if(zt_r208_window_rect(fit_w,fit_h,v->window3d_origin_x,v->window3d_origin_y,&x0,&y0,&w,&h))return;
        x0+=fit_x;y0+=fit_y;
        if(x0>=(unsigned)dst->width||y0>=(unsigned)dst->height||w>(unsigned)dst->width-x0||h>(unsigned)dst->height-y0)return;
        r263_copy_complete_view(dst,pixels,x0,y0,w,h);
    }
    /* The cached overlay is released on X11 shutdown, not per host frame. */
}
/* R159: presentation-only X11 scaler: never changes 68000 RAM, VDP or VBlank.
 * Overlay is drawn to a native-size offscreen pixmap and scales with the game. */
/* The GUI owns X11. Only send the changed rectangle, or a full repaint
 * after an Expose, resize, menu transition or incompatible visual. */
static void r216_upload(ZTR147CharacterView *v,XImage *im,unsigned w,unsigned h){
    ZTR159Viewport r={0,0,w,h};
    v->r216_full_pixels+=(uint64_t)w*h;
    if(im->bits_per_pixel!=32 || im->bytes_per_line%4 || !im->data){
        v->r216_sent_valid=0;
        XPutImage(v->display,v->window,v->gc,im,0,0,0,0,w,h);
        v->r216_upload_pixels+=(uint64_t)w*h;return;
    }
    if((size_t)w*h>v->r216_sent_pixels){
        uint32_t *next=realloc(v->r216_sent,(size_t)w*h*4u);
        if(!next){v->r216_sent_valid=0;XPutImage(v->display,v->window,v->gc,im,0,0,0,0,w,h);
                  v->r216_upload_pixels+=(uint64_t)w*h;return;}
        v->r216_sent=next;v->r216_sent_pixels=(size_t)w*h;v->r216_sent_valid=0;
    }
    const uint32_t *src=(const uint32_t *)(const void *)im->data;
    size_t stride=(size_t)im->bytes_per_line/4u;
    if(v->r216_sent_valid&&!v->dirty&&v->r216_sent_w==w&&v->r216_sent_h==h){
        int changed=zt_r216_dirty_rect(src,stride,v->r216_sent,w,w,h,&r);
        if(changed==0){v->r216_upload_skips++;return;}
        if(changed<0)r=(ZTR159Viewport){0,0,w,h};
    }
    XPutImage(v->display,v->window,v->gc,im,(int)r.x,(int)r.y,(int)r.x,(int)r.y,r.width,r.height);
    for(unsigned y=r.y;y<r.y+r.height;y++)
        memcpy(v->r216_sent+(size_t)y*w+r.x,src+(size_t)y*stride+r.x,(size_t)r.width*4u);
    v->r216_sent_w=w;v->r216_sent_h=h;v->r216_sent_valid=1;
    v->r216_upload_pixels+=(uint64_t)r.width*r.height;
}
static int r216_direct_possible(const ZTR147CharacterView *v){
    const uint32_t probe=1u;
    return v->image->bits_per_pixel==32&&v->image->red_mask==0xff0000ul&&
        v->image->green_mask==0xff00ul&&v->image->blue_mask==0xfful&&
        v->image->byte_order==(*(const uint8_t *)(const void *)&probe?LSBFirst:MSBFirst);
}
typedef struct { XImage *im; R264RgbMap map; int fast; unsigned left,top,right,bottom; } R273HudTarget;
static void r273_hud_pixel(void *ctx,unsigned x,unsigned y,uint32_t rgb){
    R273HudTarget *t=ctx;
    if(x>=(unsigned)t->im->width||y>=(unsigned)t->im->height||(t->right&&(x<t->left||x>=t->right||y<t->top||y>=t->bottom)))return;
    if(t->fast)memcpy(t->im->data+(size_t)y*t->im->bytes_per_line+(size_t)x*4u,&rgb,4);
    else XPutPixel(t->im,(int)x,(int)y,r264_mapped_pixel(&t->map,rgb));
}
static void r403_load_hd(ZTR147CharacterView *v,unsigned hd){
    if(hd&&!v->hud_loaded&&!v->host_menu_open){
        char root[4096]="hi_res_textures/hud",whole[4128],exe[4096];struct stat st;
        if(stat(root,&st)||!S_ISDIR(st.st_mode)){
            ssize_t n=readlink("/proc/self/exe",exe,sizeof exe-1);
            if(n>0){exe[n]=0;char *slash=strrchr(exe,'/');if(slash){*slash=0;int len=snprintf(root,sizeof root,"%s/hi_res_textures/hud",exe);if(len<0||(size_t)len>=sizeof root)strcpy(root,"hi_res_textures/hud");}}
        }
        (void)snprintf(whole,sizeof whole,"%s/whole",root);
        int ok=-1;
        if(hd&ZT_HD_HUD)ok=zt_r274_hud_load(&v->hd_hud,root);
        if((hd&(ZT_HD_HUD|ZT_HD_WEAPONS))&&!zt_r288_hud_load(&v->whole_hud,whole,!!(hd&ZT_HD_HUD),!!(hd&ZT_HD_WEAPONS)))ok=0;
        v->hud_loaded=1;
        /* World-only packs do not need a HUD directory. Prefer the working directory. */
        strcpy(v->hd_world_root,"hi_res_textures/world/sprites");
        if(stat("hi_res_textures/world",&st)||!S_ISDIR(st.st_mode)){
            ssize_t n=readlink("/proc/self/exe",exe,sizeof exe-1);
            if(n>0){exe[n]=0;char *slash=strrchr(exe,'/');if(slash){*slash=0;
                if(snprintf(v->hd_world_root,sizeof v->hd_world_root,"%s/hi_res_textures/world/sprites",exe)>=(int)sizeof v->hd_world_root)strcpy(v->hd_world_root,"hi_res_textures/world/sprites");}}
        }
        fprintf(stderr,"R284 HD HUD: %s; root=%s; %u edited whole assets\n",ok?"no valid pack; native HUD retained":"pack loaded",root,v->whole_hud.loaded);
    }
 }
#ifdef ZT_R401_IN_PROCESS
/* Same host HD asset loader, source-aware overlay worker and scaler, with
 * independent render snapshots to prevent cross-viewer stale frames. */
typedef struct {R273HudTarget *t;unsigned x,y;} R405MapTarget;
static void r405_map_row(void *ctx,unsigned y,const uint32_t *row,unsigned w){R405MapTarget *m=ctx;for(unsigned x=0;x<w;x++)r273_hud_pixel(m->t,m->x+x,m->y+y,row[x]);}
/* The key is a fast rejection, not proof of equal source data. Two
 * native pixels can have identical RGB while originating from different
 * textures or occlusion layers. Compare the compositor inputs on a hit.
 * Byte comparison of trace padding may cause an extra compose, never a
 * stale cache hit. The trace is zero-initialized by the native renderer. */
static int r469_mp_source_equal(const R217OverlayWorker *o,const ZtMpRenderView *m){
    return !memcmp(&o->walls,&m->walls,sizeof o->walls)&&
           !memcmp(o->raster,m->raster,sizeof o->raster)&&!memcmp(o->protect,m->protect,sizeof o->protect)&&
           !memcmp(o->raw,m->raw,sizeof o->raw)&&!memcmp(o->base,m->base,sizeof o->base)&&
           !memcmp(o->owner,m->owner,sizeof o->owner)&&!memcmp(o->palette,m->palette,sizeof o->palette)&&
           !memcmp(o->under,m->under,sizeof o->under)&&!memcmp(o->dither_map,m->dither_map,sizeof o->dither_map)&&
           (!o->key.scenery_id||(!memcmp(o->scenery_vdp.vram,m->vdp.vram,sizeof m->vdp.vram)&&
             !memcmp(o->scenery_vdp.vsram,m->vdp.vsram,sizeof m->vdp.vsram)&&
             !memcmp(o->scenery_vdp.reg,m->vdp.reg,sizeof m->vdp.reg)));
}
static R479MpOverlay r479_mp_prepare(ZTR147CharacterView *v,unsigned i,const ZTR159Viewport *vp,const ZtMpRenderView *m){
    R479MpOverlay job={0};if(!m)return job;
    unsigned vx,vy,x0,y0,w,h,hd=zt_r288_hd_mask(&v->enhancements);
    if(zt_r209_find_view(&m->vdp,m->owner,&vx,&vy))return job;
    const uint8_t *rom=v->port->native.rom;size_t len=v->port->native.rom_len;
    /* Checkerboarding alone is already resolved in the native composite.
     * The scaled overlay would reproduce those exact same native samples. */
    if(m->trace_valid&&(zt_r290_geometry(&v->enhancements)||v->enhancements.smooth_gradients||
        (v->enhancements.remove_vertical_striping&&zt_r288_high3d(&v->enhancements)))&&!zt_r208_window_rect(vp->width,vp->height,vx,vy,&x0,&y0,&w,&h)&&w&&h&&w<=4096&&h<=4096){
        R217OverlayKey key={.scene=m->tick,.issued=m->tick,.generation=((uint64_t)m->subject<<16)|m->floor,.level=m->level,.smooth=v->video.smooth_presentation,.source=1,.destripe=!!v->enhancements.remove_vertical_striping,.gradients=!!v->enhancements.smooth_gradients,.geometry=!!zt_r290_geometry(&v->enhancements),.hd_world=hd&ZT_HD_WORLD,.hd_epoch=v->hd_epoch,.dedither=!!v->enhancements.remove_checkerboarding,.pose=m->pose,.fw=vp->width,.fh=vp->height,.vx=vx,.vy=vy,.w=w,.h=h};
        if(hd&ZT_HD_SCENERY)key.scenery_id=zt_r286_panorama_id(&m->vdp,rom,len);
        /* Reject late full-view images from a different interpolated pose. */
        key.ownership=UINT64_C(14695981039346656037);
        for(unsigned y=vy;y<vy+80u;y++)for(unsigned x=vx;x<vx+256u;x++){
            unsigned j=y*320u+x;
            key.ownership=(key.ownership^m->raw[j])*UINT64_C(1099511628211);
            key.ownership=(key.ownership^m->owner[j])*UINT64_C(1099511628211);
            key.ownership=(key.ownership^m->palette[j])*UINT64_C(1099511628211);
            key.ownership=(key.ownership^m->under[j])*UINT64_C(1099511628211);
            key.ownership=(key.ownership^m->base[j])*UINT64_C(1099511628211);
            key.ownership=(key.ownership^m->dither_map[j])*UINT64_C(1099511628211);
        }
        if(key.scenery_id)key.ownership^=zt_r286_scenery_scroll_key(&m->vdp,key.scenery_id);
        memcpy(key.cram,m->vdp.cram,sizeof key.cram);
        /* No HD pack loading on parallel workers until that path is audited.
         * ZT_MP_SERIAL is an opt-in A/B or resource-constrained fallback. */
        int parallel=i!=0&&!(hd&ZT_HD_WORLD)&&!getenv("ZT_MP_SERIAL");
        if(!v->match_overlay[i]&&parallel)v->match_overlay[i]=r217_overlay_create();
        if(!v->match_overlay[i])v->match_overlay[i]=calloc(1,sizeof *v->match_overlay[i]);
        R217OverlayWorker *o=v->match_overlay[i];
        if(o){
            if(!o->ready||!o->ok||!r217_key_equal(&key,&o->key)||!r469_mp_source_equal(o,m)){
                o->wall_parallel=!(hd&ZT_HD_WORLD)&&!getenv("ZT_MP_SERIAL");
                o->key=key;o->rom=rom;o->rom_len=len;o->walls=m->walls;o->scenery_vdp=m->vdp;
                snprintf(o->world_root,sizeof o->world_root,"%s",v->hd_world_root);
                memcpy(o->raster,m->raster,sizeof o->raster);memcpy(o->protect,m->protect,sizeof o->protect);
                memcpy(o->raw,m->raw,sizeof o->raw);memcpy(o->base,m->base,sizeof o->base);memcpy(o->owner,m->owner,sizeof o->owner);memcpy(o->palette,m->palette,sizeof o->palette);memcpy(o->under,m->under,sizeof o->under);memcpy(o->dither_map,m->dither_map,sizeof o->dither_map);
                r479_mp_submit(o,parallel);
                if(v->match_profile)v->match_prof_misses++;
            }
            job=(R479MpOverlay){o,x0,y0,w,h};
        }
    }
    return job;
}
static void r403_mp_draw_view(ZTR147CharacterView *v,XImage *im,unsigned i,const ZTR159Viewport *vp,const ZtMpRenderView *m,const R479MpOverlay *job){
    if(!m)return;
    unsigned vx,vy,hd=zt_r288_hd_mask(&v->enhancements);
    if(zt_r209_find_view(&m->vdp,m->owner,&vx,&vy))return;
    const uint8_t *rom=v->port->native.rom;size_t len=v->port->native.rom_len;
    R217OverlayWorker *o=job->o;
    /* All jobs completed before drawing; no stale result can be selected. */
    if(o&&o->ready&&o->ok){
        r263_copy_complete_view(im,o->pixels,vp->x+job->x,vp->y+job->y,job->w,job->h);
        if(!v->match_hd_report[i]++){fprintf(stderr,"MP HD VIEW %u world=%u geometry=%u gradients=%u\n",i,o->world_pixels,o->stats.replaced_pixels,o->gradient_pixels);}
    }
    const uint32_t endian=1;R273HudTarget t={.im=im,.fast=im->bits_per_pixel==32&&im->xoffset==0&&im->red_mask==0xff0000ul&&im->green_mask==0xff00ul&&im->blue_mask==0xfful&&im->byte_order==(*(const uint8_t*)(const void*)&endian?LSBFirst:MSBFirst)};
    if(!t.fast)r264_rgb_map(&t.map,im);
    t.left=vp->x;t.top=vp->y;t.right=vp->x+vp->width;t.bottom=vp->y+vp->height;
    if(hd&ZT_HD_HUD)zt_mp_hud_draw_hd(m,&v->hd_hud,&v->whole_hud,rom,len,vx,vy,vp->x,vp->y,vp->width,vp->height,r273_hud_pixel,&t);
    t.left=vp->x+(vx*vp->width+319u)/320u;t.right=vp->x+((vx+256u)*vp->width+319u)/320u;
    t.top=vp->y+(vy*vp->height+223u)/224u;t.bottom=vp->y+((vy+80u)*vp->height+223u)/224u;
    if((hd&ZT_HD_WEAPONS)&&(v->whole_hud.weapon_count||v->whole_hud.full_weapon_count)){uint8_t layer[256u*88u*4u],owners[256u*88u];
        if(!zt_r282_weapon_layer(&m->vdp,layer,owners))zt_r289_weapon_draw(&v->whole_hud,rom,len,&m->vdp,layer,owners,m->raw,m->owner,vp->x,vp->y,vp->width,vp->height,r273_hud_pixel,&t);}
    if(v->enhancements.quick_kick&&m->kick_phase>=2){uint8_t foreground[256u*80u];if(!zt_r297_sprite_occlusion(&m->vdp,vx,vy,foreground))zt_r297_kick_draw((hd&ZT_HD_WEAPONS)?&v->whole_hud:NULL,rom,len,m->vdp.cram,foreground,m->kick_phase,vx,vy,vp->x,vp->y,vp->width,vp->height,r273_hud_pixel,&t);}
    if(m->map_valid){
        unsigned mx=(104u*vp->width+319u)/320u,my=(136u*vp->height+223u)/224u;
        unsigned mw=(184u*vp->width+319u)/320u-mx,mh=(216u*vp->height+223u)/224u-my;
        t.left=vp->x+mx;t.top=vp->y+my;t.right=t.left+mw;t.bottom=t.top+mh;
        R405MapTarget target={&t,t.left,t.top};
        if(mw&&mh)(void)r353_rows(m->map_pixels,&m->map_markers,(ZTR352Point){m->pose.x,m->pose.y},m->map_cells,mw,mh,m->map_smooth,r405_map_row,&target);
    }
}
#endif
static void r273_hud_blit(ZTR147CharacterView *v,XImage *im,const ZTR159Viewport *vp){
    v->hud_samples=0;
    if(!v->hud_view_valid||v->host_menu_open||!(zt_r288_hd_mask(&v->enhancements)&(ZT_HD_HUD|ZT_HD_WEAPONS))||(!v->hd_hud.loaded&&!v->whole_hud.loaded))return;
    const uint32_t endian=1;
    R273HudTarget t={.im=im,.fast=im->bits_per_pixel==32&&im->xoffset==0&&im->red_mask==0xff0000ul&&im->green_mask==0xff00ul&&im->blue_mask==0xfful&&im->byte_order==(*(const uint8_t*)(const void*)&endian?LSBFirst:MSBFirst)};
    if(!t.fast)r264_rgb_map(&t.map,im);
    if(v->game&&(zt_r288_hd_mask(&v->enhancements)&ZT_HD_HUD))
        v->hud_samples=zt_r492_hud_draw(&v->hd_hud,&v->whole_hud,
            v->game->cpu.rom,v->game->cpu.rom_len,&v->scenery_vdp,v->frame,
            v->hud_vx,v->hud_vy,vp->x,vp->y,vp->width,vp->height,r273_hud_pixel,&t);
    if(v->game&&(zt_r288_hd_mask(&v->enhancements)&ZT_HD_WEAPONS)&&(v->whole_hud.weapon_count||v->whole_hud.full_weapon_count)){uint8_t layer[256u*88u*4u],owners[256u*88u];
        if(!zt_r282_weapon_layer(&v->scenery_vdp,layer,owners)){
            v->hud_samples+=zt_r289_weapon_draw(&v->whole_hud,v->game->cpu.rom,v->game->cpu.rom_len,&v->scenery_vdp,layer,owners,v->frame,v->window3d_owner,vp->x,vp->y,vp->width,vp->height,r273_hud_pixel,&t);
        }
    }
}
static void r287_title_blit(ZTR147CharacterView *v,XImage *im,const ZTR159Viewport *vp){
    v->title_samples=0;
    if(!v->game||v->host_menu_open||!(zt_r288_hd_mask(&v->enhancements)&ZT_HD_TITLE)||zt_r164_in_gameplay(v->game))return;
    if(!v->title_loaded){
        char root[4096]="hi_res_textures/title",exe[4096];struct stat st;
        if(stat(root,&st)||!S_ISDIR(st.st_mode)){
            ssize_t n=readlink("/proc/self/exe",exe,sizeof exe-1);
            if(n>0){exe[n]=0;char *slash=strrchr(exe,'/');if(slash){*slash=0;if(snprintf(root,sizeof root,"%s/hi_res_textures/title",exe)>=(int)sizeof root)strcpy(root,"hi_res_textures/title");}}
        }
        int ok=zt_r296_title_load(&v->title_hd,root);v->title_loaded=1;
        fprintf(stderr,"R296 title: %s; %u edited assets\n",ok?"no valid pack":"pack loaded",v->title_hd.count);
    }
    if(!v->title_hd.count)return;
    const uint32_t endian=1;
    R273HudTarget t={.im=im,.fast=im->bits_per_pixel==32&&im->xoffset==0&&im->red_mask==0xff0000ul&&im->green_mask==0xff00ul&&im->blue_mask==0xfful&&im->byte_order==(*(const uint8_t*)(const void*)&endian?LSBFirst:MSBFirst)};
    if(!t.fast)r264_rgb_map(&t.map,im);
    v->title_samples=zt_r296_title_draw(&v->title_hd,&v->game->vdp,v->game->cpu.rom,v->game->cpu.rom_len,zt_r165_game_intro_stage(v->game),v->frame,vp->x,vp->y,vp->width,vp->height,r273_hud_pixel,&t);
}
/* Preserve already composited native/HD foreground sprites above the centered kick. */
static int r291_kick_visible(const ZTR147CharacterView *v){
    return v->game && !v->host_menu_open && v->enhancements.quick_kick &&
           v->game->modern_motion.enabled && v->game->modern_kick_phase >= 2 && zt_r164_in_gameplay(v->game);
}
static void r291_kick_blit(ZTR147CharacterView *v,XImage *im,const ZTR159Viewport *vp){
    unsigned vx,vy;
    if(!r291_kick_visible(v)||zt_r209_find_view(&v->scenery_vdp,NULL,&vx,&vy)||vy+80u>224u)return;
    const uint32_t endian=1;
    R273HudTarget target={.im=im,.fast=im->bits_per_pixel==32&&im->xoffset==0&&im->red_mask==0xff0000ul&&im->green_mask==0xff00ul&&im->blue_mask==0xfful&&im->byte_order==(*(const uint8_t*)(const void*)&endian?LSBFirst:MSBFirst)};
    if(!target.fast)r264_rgb_map(&target.map,im);
    const ZTR275Hud *hd=(zt_r288_hd_mask(&v->enhancements)&ZT_HD_WEAPONS)?&v->whole_hud:NULL;
    uint8_t foreground[256u*80u];
    if(zt_r297_sprite_occlusion(&v->scenery_vdp,vx,vy,foreground))return;
    v->hud_samples+=zt_r297_kick_draw(hd,v->game->cpu.rom,v->game->cpu.rom_len,v->scenery_vdp.cram,foreground,v->game->modern_kick_phase,vx,vy,vp->x,vp->y,vp->width,vp->height,r273_hud_pixel,&target);
}
typedef struct {R273HudTarget *target;unsigned x,y;} ZTR348MapTarget;
static void r348_map_row(void *ctx,unsigned y,const uint32_t *row,unsigned width){
    ZTR348MapTarget *m=ctx;R273HudTarget *t=m->target;
    if(t->fast)memcpy(t->im->data+(size_t)(m->y+y)*t->im->bytes_per_line+(size_t)m->x*4u,row,(size_t)width*4u);
    else for(unsigned x=0;x<width;x++)r273_hud_pixel(t,m->x+x,m->y+y,row[x]);
}
static void r342_map_blit(ZTR147CharacterView *v,XImage *im,const ZTR159Viewport *vp){
    if(!v->map_zoom_valid||v->host_menu_open)return;
    const uint32_t endian=1;
    R273HudTarget t={.im=im,.fast=im->bits_per_pixel==32&&im->xoffset==0&&im->red_mask==0xff0000ul&&im->green_mask==0xff00ul&&im->blue_mask==0xfful&&im->byte_order==(*(const uint8_t*)(const void*)&endian?LSBFirst:MSBFirst)};
    if(!t.fast)r264_rgb_map(&t.map,im);
    unsigned x0=(104u*vp->width+319u)/320u,x1=(184u*vp->width+319u)/320u;
    unsigned y0=(136u*vp->height+223u)/224u,y1=(216u*vp->height+223u)/224u;
    unsigned side=zt_r347_cells(v->map_zoom)*8u,w=x1-x0,h=y1-y0;
    if(!w||!h||side<80u||side>ZT_R347_MAP_MAX)return;
    ZTR348MapTarget target={&t,vp->x+x0,vp->y+y0};
    if(v->map_follow_visible)
        (void)r353_rows(v->map_zoom_pixels,&v->map_follow_markers,v->map_follow_pos,side/8u,w,h,v->enhancements.smooth_automap,r348_map_row,&target);
}
static int zt_r159_blit(ZTR147CharacterView *v,int direct){
    XImage *src=v->image,*overlay=NULL;
    ZTR159Viewport vp;
    unsigned ww=v->window_width,wh=v->window_height;
    if(!ww||!wh)return 0;
    int mp_frontend=r370_frontend(v);
    if((v->host_menu_open||mp_frontend) && v->overlay_canvas){
        XPutImage(v->display,v->overlay_canvas,v->gc,v->image,0,0,0,0,640u,448u);
        if(v->host_menu_open)zt_r151_overlay(v);
        else if(mp_frontend){const char *hint=mp_frontend==1?"F2  Multiplayer...":"F2  Multiplayer Options...";
            r264_set_menu_color(v,0x101820ul);XFillRectangle(v->display,v->overlay_canvas,v->gc,8,422,624u,24u);
            r264_set_menu_color(v,0xf8d968ul);XDrawString(v->display,v->overlay_canvas,v->gc,18,439,hint,(int)strlen(hint));}
        overlay=XGetImage(v->display,v->overlay_canvas,0,0,640u,448u,AllPlanes,ZPixmap);
        if(overlay)src=overlay;
    }
    if(zt_r159_viewport(ww,wh,&vp)!=0){if(overlay)XDestroyImage(overlay);return -1;}
    double blit_start=zt_gui_now(),upload_start=blit_start;
    if(ww==640u&&wh==448u&&!zt_r288_high3d(&v->enhancements)&&!zt_r288_hd_mask(&v->enhancements)&&!r291_kick_visible(v)&&!v->map_zoom_valid){
        r216_upload(v,src,640u,448u);
    }else{
        unsigned y,x;
        if(ww>8192u||wh>8192u){if(overlay)XDestroyImage(overlay);return -1;}
        if(!v->window_image || (unsigned)v->window_image->width!=ww ||
           (unsigned)v->window_image->height!=wh){
            int scr=DefaultScreen(v->display);
            XImage *im;
            if(v->window_image){XDestroyImage(v->window_image);v->window_image=NULL;}
            im=XCreateImage(v->display,DefaultVisual(v->display,scr),
                   (unsigned)DefaultDepth(v->display,scr),ZPixmap,0,NULL,ww,wh,32,0);
            if(!im){if(overlay)XDestroyImage(overlay);return -1;}
            im->data=(char*)calloc((size_t)im->bytes_per_line,wh);
            if(!im->data){XDestroyImage(im);if(overlay)XDestroyImage(overlay);return -1;}
            v->window_image=im;
        }
        if(direct && v->window_image->bits_per_pixel==32 &&
           v->window_image->red_mask==0xff0000ul && v->window_image->green_mask==0xff00ul &&
           v->window_image->blue_mask==0xfful &&
           v->window_image->byte_order==src->byte_order && v->window_image->bytes_per_line%4==0){
            if(zt_r216_scale_frame(v->enhancements.remove_checkerboarding?v->r298_display:v->frame,320u,(uint32_t *)(void *)v->window_image->data,
                                   (size_t)v->window_image->bytes_per_line/4u,ww,wh,&vp)!=0){
                if(overlay)XDestroyImage(overlay);
                return -1;
            }
        }else{
        memset(v->window_image->data,0,(size_t)v->window_image->bytes_per_line*wh);
        if(src->bits_per_pixel==32 && v->window_image->bits_per_pixel==32 &&
           src->byte_order==v->window_image->byte_order){
            unsigned sx[8192];
            for(x=0;x<vp.width;x++)sx[x]=(unsigned)((uint64_t)x*640u/vp.width);
            unsigned last=UINT_MAX;
            for(y=0;y<vp.height;y++){
                unsigned sy=(unsigned)((uint64_t)y*448u/vp.height);
                const uint32_t *from=(const uint32_t *)(const void *)
                   (src->data+(size_t)sy*src->bytes_per_line);
                uint32_t *to=(uint32_t *)(void *)
                   (v->window_image->data+(size_t)(vp.y+y)*v->window_image->bytes_per_line);
                if(sy==last)memcpy(to+vp.x,(const char *)(to+vp.x)-v->window_image->bytes_per_line,(size_t)vp.width*4u);
                else for(x=0;x<vp.width;x++)to[vp.x+x]=from[sx[x]];
                last=sy;
            }
        }else{
            for(y=0;y<vp.height;y++)for(x=0;x<vp.width;x++)
                XPutPixel(v->window_image,(int)(vp.x+x),(int)(vp.y+y),
                          XGetPixel(src,(int)((uint64_t)x*640u/vp.width),
                                    (int)((uint64_t)y*448u/vp.height)));
        }
        }
        double overlay_start=zt_gui_now();
        v->r214_scale_time+=overlay_start-blit_start;
        zt_r176_overlay_ximage(v,v->window_image,vp.x,vp.y,vp.width,vp.height);
        r273_hud_blit(v,v->window_image,&vp);
        r342_map_blit(v,v->window_image,&vp);
        r291_kick_blit(v,v->window_image,&vp);
        r287_title_blit(v,v->window_image,&vp);
        upload_start=zt_gui_now();v->r214_overlay_time+=upload_start-overlay_start;
        r216_upload(v,v->window_image,ww,wh);
    }
    if(overlay)XDestroyImage(overlay);
    XFlush(v->display);
    v->r214_upload_time+=zt_gui_now()-upload_start;
    return 0;
}
static int zt_r147_render_character_view(ZTR147CharacterView *v) {
    if(!v || !v->display || !v->image || !v->frame) return -1;
    if(zt_native_menu_vdp_frame(&v->port->native.menu_vdp,v->frame,
                                320u,320u,224u)!=0)return -1;
    r264_copy_scaled2(v->image,v->frame,320u,224u);
    if(zt_r159_blit(v,0)!=0)return -1;
    v->dirty=0;
    return 0;
}
/* R158: the screen of the native original game.  Exact mode composes the
 * VDP state written by the original code; Smooth Presentation re-renders the
 * original 3D view at an interpolated camera on scratch RAM (see
 * native_present_r158.h).  Neither path writes game RAM or VDP state. */
static int zt_r158_render_game(ZTR147CharacterView *v,double vblank_phase) {
    ZTR158Pose pose;
    const ZTR158Pose *use=NULL;
    if(!v || !v->frame || !v->image || !v->game)return -1;
    if(v->video.smooth_presentation &&
       zt_r220_smooth_pose(v->game,vblank_phase,&pose)==0)use=&pose;
    int high=zt_r288_high3d(&v->enhancements) && !v->host_menu_open;
    if(high && !use && (zt_r208_view_matches(v->game)||zt_r220_source_snapshot(v->game))){
        const ZTR208RenderSnapshot *snap=zt_r220_source_snapshot(v->game);
        zt_r158_pose_from_ram(snap?snap->ram:v->game->head_ram,&pose);use=&pose;
    }
    /* Optional renderer never executes translated instructions on the GUI. */
    v->active_view_cache=&v->smooth_view_cache;
    int live=0;
    if(high){
        if(!v->live_view_cache)v->live_view_cache=calloc(1,sizeof *v->live_view_cache);
        live=zt_r229_live_cache(v->game,v->live_view_cache);
    }
    if(use&&!v->host_menu_open&&(!live||v->video.smooth_presentation)){
        if(!v->scratch_worker)v->scratch_worker=zt_r215_worker_create();
        if(zt_r220_worker_poll(v->scratch_worker,v->game,use,high,&v->smooth_view_cache)){
            pose=v->smooth_view_cache.pose;use=&pose;
        }else use=NULL;
    }else use=NULL;
    /* Use the completed original render trace when replay is unavailable,
     * timed out, or yielded no usable geometry. Smooth replay remains optional. */
    if(live&&(!use||(!v->smooth_view_cache.walls.accepted&&!v->smooth_view_cache.walls.actor_stores&&!v->smooth_view_cache.walls.gradient_valid))){
        v->active_view_cache=v->live_view_cache;pose=v->live_view_cache->pose;use=&pose;
    }
    ZTR166ViewCache *view=v->active_view_cache;
    uint64_t texture=zt_r220_texture_key(v->game);
    unsigned map_level=v->game->ram[0x28fcu];
    int follow=v->enhancements.smooth_automap&&!v->host_menu_open&&zt_r164_in_gameplay(v->game);
    int enhanced_map=follow||(v->map_zoom&&r342_zoom_active(v)&&!v->host_menu_open&&zt_r164_in_gameplay(v->game));
    int continuing=v->map_clock.valid&&v->map_follow_visible&&v->map_clock.level==map_level&&v->map_clock.zoom==v->map_zoom;
    /* All enhanced modes share the same world cache. Hide it in the
     * menu instead of producing a legacy stitched sample there. */
    ZTR346MapPlan map_plan=r352_plan(&v->map_clock,enhanced_map,&v->game->vdp,v->game->vblanks,map_level,v->map_zoom);
    if(map_plan==ZT_R346_MAP_HIDDEN)v->map_follow.valid=0;
    ZTR352Point follow_pos=follow?r352_follow_at(&v->map_follow,v->game->vblanks,vblank_phase):v->map_follow.b;
    int follow_move=follow&&map_plan==ZT_R346_MAP_REUSE&&
        (follow_pos.x!=v->map_follow_pos.x||follow_pos.y!=v->map_follow_pos.y);
    int zoom_due=map_plan==ZT_R346_MAP_SAMPLE;
    if(!v->dirty && !v->host_menu_open && v->last_present_valid &&
       !follow_move && zt_r346_zoom_same_frame(map_plan,v->map_zoom_valid) &&
       !(high && r217_overlay_ready(v->overlay_worker)) &&
#ifdef ZT_R312_CANDIDATE
       v->last_inventory_display==v->game->r311_inventory_display &&
       (!v->game->r311_inventory_display ||
        (!memcmp(v->last_inventory_kind,v->game->r312_inventory_kind,sizeof v->last_inventory_kind) &&
         !memcmp(v->last_inventory_amount,v->game->r312_inventory_amount,sizeof v->last_inventory_amount))) &&
#endif
       v->last_present_vblank==v->game->vblanks && v->last_present_texture==texture &&
       v->last_present_high==high && v->last_present_use==!!use && r232_same_present_source(v,!!use) &&
       (!use||(v->last_present_scene==view->head_tick&&
               v->last_present_render_texture==view->texture_key&&
               v->last_present_pose.x==use->x&&v->last_present_pose.y==use->y&&
               v->last_present_pose.angle==use->angle&&v->last_present_pose.vertical==use->vertical))){
        v->profile_skipped++;return 0;
    }
    if(v->dirty||v->last_present_high!=high){v->window3d_cache_valid=0;v->r220_attempted_valid=0;}
    double start=zt_gui_now();
    v->window3d_metadata_valid=high;
    int destripe=v->enhancements.remove_vertical_striping&&zt_r164_in_gameplay(v->game);
    unsigned hd=zt_r288_hd_mask(&v->enhancements);
    int hud_active=((hd&(ZT_HD_HUD|ZT_HD_WEAPONS))||v->hud_capture)&&!v->host_menu_open&&zt_r164_in_gameplay(v->game);
    int owned=high||destripe||hud_active;
    v->map_zoom_valid=map_plan==ZT_R346_MAP_REUSE;
    /* Only cache hits are permitted. No synchronous scratch fallback. */
    if(zt_r286_present_owned(v->game,use,view,
                              v->frame,320u,320u,224u,high,
                              owned?v->window3d_owner:NULL,owned?v->window3d_palette:NULL,high?v->window3d_under:NULL,hud_active||high||destripe||r291_kick_visible(v)||v->enhancements.remove_checkerboarding||zoom_due
#ifdef ZT_R312_CANDIDATE
                              ||v->game->r311_inventory_display==3
#endif
                              ?&v->scenery_vdp:NULL)!=0)return -1;
    if(zoom_due){
        const uint8_t *pose=v->game->ram;
        if(v->game->render_pending)pose=v->game->render_snapshot[v->game->render_pending-1u].ram;
        unsigned phase=v->video.smooth_presentation?(unsigned)(v->game->vblanks/4u):r342_word(pose,0x0eb6u);
        v->map_zoom_valid=r352_world(v->game->ram,pose,v->game->cpu.rom,v->game->cpu.rom_len,&v->scenery_vdp,phase,v->map_zoom_pixels,&v->map_follow_markers);
        if(v->map_zoom_valid){
            ZTR352Point p={r342_word(pose,0x0decu),r342_word(pose,0x0deeu)};
            r352_follow_sample(&v->map_follow,p,v->game->vblanks,follow&&continuing);
            follow_pos=follow?r352_follow_at(&v->map_follow,v->game->vblanks,vblank_phase):p;
        }else v->map_follow.valid=0;
        zt_r345_zoom_commit(&v->map_clock,v->game->vblanks,map_level,v->map_zoom,v->map_zoom_valid);
    }
    v->map_follow_visible=enhanced_map&&v->map_zoom_valid;
    v->map_follow_pos=follow_pos;
    v->scenery_id=high&&(hd&ZT_HD_SCENERY)?zt_r286_panorama_id(&v->scenery_vdp,v->game->cpu.rom,v->game->cpu.rom_len):0;
    v->hud_view_valid=hud_active&&!zt_r209_find_view(&v->scenery_vdp,v->window3d_owner,&v->hud_vx,&v->hud_vy);
    if(v->hud_view_valid&&v->hud_capture){
        int ok=zt_r274_hud_capture("hud_capture",v->frame,v->hud_vx,v->hud_vy);
        fprintf(stderr,"R281 HUD capture: %s\n",ok?"failed (directory exists or write error)":"hud_capture/<component>/reference.png and replacement.png");v->hud_capture=0;
    }
    if(zt_r164_in_gameplay(v->game))r403_load_hd(v,hd);
    double composed=zt_gui_now();v->r214_compose_time+=composed-start;
    if(v->window3d_metadata_valid||v->enhancements.remove_checkerboarding)memcpy(v->window3d_raw,v->frame,sizeof v->window3d_raw);
    v->r298_count=0;
    if(v->enhancements.remove_checkerboarding){
        v->r298_count=zt_r491_game_dither_map(&v->scenery_vdp,v->frame,
            owned?v->window3d_owner:NULL,zt_r164_in_gameplay(v->game),v->r298_layers,v->r298_map);
        unsigned dx,dy;
        if(high&&view->used&&view->actor_valid&&!zt_r209_find_view(&v->scenery_vdp,v->window3d_owner,&dx,&dy))
            v->r298_count+=zt_r298_world_dither_map(&view->walls,view->raster,view->actor,v->game->cpu.rom,v->game->cpu.rom_len,v->scenery_vdp.cram,v->window3d_raw,v->window3d_owner,v->window3d_palette,dx,dy,v->r298_map,NULL,NULL);
    }
    if(use && view->used) v->present_pose=*use;
    else {
        const ZTR208RenderSnapshot *snapshot=zt_r208_displayed_snapshot(v->game);
        if(snapshot)zt_r158_pose_from_ram(snapshot->ram,&v->present_pose);
        else zt_r158_pose_from_ram(v->game->head_ram,&v->present_pose);
    }
    v->present_pose_valid=1;
    ZTR160Enhancements display_options=v->enhancements;
    display_options.remove_vertical_striping=0;
    /* Gradient smoothing is source-aware in both the native fallback and worker. */
    display_options.smooth_gradients=0;
    zt_r160_enhance_view(&display_options,v->frame,320u,320u,224u);
    if(high&&destripe){
        if(!v->r265_unfiltered_base)v->r265_unfiltered_base=malloc(sizeof v->window3d_raw);
        if(v->r265_unfiltered_base)memcpy(v->r265_unfiltered_base,v->frame,sizeof v->window3d_raw);
    }
    if(destripe||(high&&v->enhancements.smooth_gradients)){
        unsigned vx,vy;
        if(!zt_r209_find_view(&v->scenery_vdp,v->window3d_owner,&vx,&vy)){
            uint8_t mask[256u*80u]={0};
            uint32_t *area=v->frame+(size_t)vy*320u+vx;
            int grad=high&&v->enhancements.smooth_gradients&&view->used&&view->actor_valid;
            if(grad)(void)zt_r301_smooth_background(&view->walls,view->raster,view->actor,v->scenery_vdp.cram,v->window3d_raw,v->window3d_owner,v->window3d_palette,320u,224u,vx,vy,area,(224u-vy)*320u-vx,320u,mask,0);
            if(destripe&&high&&view->used&&view->actor_valid)zt_r301_actor_filter_guard(&view->walls,view->actor,320u,224u,vx,vy,mask);
            if(destripe)(void)zt_r288_destripe_masked(area,320u,256u,80u,mask);
        }
    }
    const uint32_t *display_frame=v->frame;
    if(v->enhancements.remove_checkerboarding){
        for(size_t i=0;i<320u*224u;i++)v->r298_display[i]=zt_r298_dither_sample(v->frame[i],v->window3d_raw[i],v->r298_map[i]);
        display_frame=v->r298_display;
    }
    int direct=!v->host_menu_open&&r216_direct_possible(v)&&
       (v->window_width!=640u||v->window_height!=448u||zt_r288_high3d(&v->enhancements));
    if(!direct){const uint32_t endian_probe=1u;
     const int host_lsb=(*(const uint8_t *)(const void *)&endian_probe)!=0;
     if(v->image->bits_per_pixel==32 && v->image->red_mask==0x00ff0000ul &&
       v->image->green_mask==0x0000ff00ul &&
       v->image->blue_mask==0x000000fful &&
       (v->image->byte_order==(host_lsb?LSBFirst:MSBFirst)) &&
       (v->image->bytes_per_line%4)==0){
        zt_r166_upscale_2x_xrgb32(display_frame,320u,(uint8_t *)v->image->data,
                                   (size_t)v->image->bytes_per_line,320u,224u);
    }else{
        r264_copy_scaled2(v->image,display_frame,320u,224u);
    }
    }
    v->r214_scale_time+=zt_gui_now()-composed;
    if(zt_r159_blit(v,direct)!=0)return -1;
    v->last_present_valid=!v->host_menu_open;v->last_present_vblank=v->game->vblanks;
    v->last_present_texture=texture;v->last_present_high=high;v->last_present_use=!!use;
    v->last_present_source=r232_present_source(v,!!use&&view->used);
#ifdef ZT_R312_CANDIDATE
    v->last_inventory_display=v->game->r311_inventory_display;
    memcpy(v->last_inventory_kind,v->game->r312_inventory_kind,sizeof v->last_inventory_kind);
    memcpy(v->last_inventory_amount,v->game->r312_inventory_amount,sizeof v->last_inventory_amount);
#endif
    if(use){v->last_present_pose=*use;v->last_present_scene=view->head_tick;
        v->last_present_render_texture=view->texture_key;}
    double elapsed=zt_gui_now()-start;
    v->profile_render_time+=elapsed;v->profile_render_count++;
    if(elapsed>v->profile_render_max)v->profile_render_max=elapsed;
    v->dirty=0;
    return 0;
}
/* Called from the outer loop, even when no frame was rendered. Distinguish
 * virtual DMA stall time, game-thread wall time, and presentation time. */
static void r213_profile(ZTR147CharacterView *v,uint64_t now){
    if(v->display&&v->window&&now-v->r229_title_last>=UINT64_C(1000000000)){
        char title[256];v->r229_title_last=now;
        if(zt_r288_high3d(&v->enhancements)&&v->game&&zt_r164_in_gameplay(v->game))
            snprintf(title,sizeof title,"Zero Tolerance - " ZT_NATIVE_REVISION " | 3D: %s | %u columns / %u changed pixels | %s",v->window3d_status?v->window3d_status:"waiting",v->window3d_columns,v->window3d_changed,!v->window3d_cache_valid?"native fallback":v->r220_completed_key.source==2u?"live trace":"scratch");
        else snprintf(title,sizeof title,"Zero Tolerance - original game (native " ZT_NATIVE_REVISION ")");
        if(v->video.smooth_presentation&&v->game&&zt_r164_in_gameplay(v->game)){
            size_t n=strlen(title);
            snprintf(title+n,sizeof title-n," | Smooth: %s (%llu fail / %llu timeout)",
                v->last_present_source==1u?"replay":"fallback",
                (unsigned long long)v->smooth_view_cache.scratch_failures,(unsigned long long)v->smooth_view_cache.scratch_timeouts);
        }
        if(v->enhancements.remove_vertical_striping&&v->game&&zt_r164_in_gameplay(v->game)){
            size_t n=strlen(title);
            if(v->window3d_cache_valid)snprintf(title+n,sizeof title-n," | Destripe: %u pixels",v->r265_stripes);
            else snprintf(title+n,sizeof title-n," | Destripe: native");
        }
        if((zt_r288_hd_mask(&v->enhancements)&(ZT_HD_HUD|ZT_HD_WEAPONS))&&v->game&&zt_r164_in_gameplay(v->game)){size_t n=strlen(title);snprintf(title+n,sizeof title-n," | HD HUD: %zu pixels",v->hud_samples);}
        if((zt_r288_hd_mask(&v->enhancements)&ZT_HD_WORLD)&&zt_r288_high3d(&v->enhancements)&&v->window3d_cache_valid&&v->game&&zt_r164_in_gameplay(v->game)){size_t n=strlen(title);snprintf(title+n,sizeof title-n," | HD World: %u pixels",v->r281_world_pixels);}
        if(v->enhancements.smooth_gradients&&v->window3d_cache_valid&&v->game&&zt_r164_in_gameplay(v->game)){size_t n=strlen(title);snprintf(title+n,sizeof title-n," | Gradients: %u pixels",v->r290_gradient_pixels);}
        if(v->enhancements.remove_checkerboarding){size_t n=strlen(title);snprintf(title+n,sizeof title-n," | De-dither: %zu native pixels",v->r298_count);}
        if(v->title_samples){size_t n=strlen(title);snprintf(title+n,sizeof title-n," | HD Title: %zu pixels",v->title_samples);}
        if(v->quick_notice&&zt_gui_now()<v->quick_notice_until){size_t n=strlen(title);snprintf(title+n,sizeof title-n," | %s",v->quick_notice==1?"Quicksaved":v->quick_notice==2?"Quickloaded":v->quick_notice==-1?"Quicksave failed":"Quickload rejected");}
        XStoreName(v->display,v->window,title);
    }
    if(!getenv("ZT_RENDER_PROFILE"))return;
    const ZTR158Game *g=v->game;ZTR166ViewCache *c=&v->smooth_view_cache;
    if(!g)return;
    if(!v->window3d_profile_last){v->window3d_profile_last=now;v->profile_last_ticks=g->ticks;v->profile_last_vblanks=g->vblanks;v->profile_last_steps=g->cpu.steps;v->profile_last_wait=g->r213_bus_wait_cycles;v->profile_last_wait_calls=g->r213_bus_wait_calls;v->profile_last_dma=g->vdp.dma_words_68k;return;}
    if(now-v->window3d_profile_last<UINT64_C(1000000000))return;
    double seconds=(double)(now-v->window3d_profile_last)/1e9;
    fprintf(stderr,"R216 timing %.3fs: vblank/s=%.2f gameplay_pass/s=%.2f steps=%llu DMAwords=%u virtual_buswait_cycles=%llu buswait_calls=%llu game_ms=%.3f max=%.3f render_ms=%.3f max=%.3f renders=%u skipped=%u\n",
      seconds,(g->vblanks-v->profile_last_vblanks)/seconds,(g->ticks-v->profile_last_ticks)/seconds,
      (unsigned long long)(g->cpu.steps-v->profile_last_steps),g->vdp.dma_words_68k-v->profile_last_dma,
      (unsigned long long)(g->r213_bus_wait_cycles-v->profile_last_wait),(unsigned long long)(g->r213_bus_wait_calls-v->profile_last_wait_calls),
      1000*v->profile_game_time/(v->profile_game_count?v->profile_game_count:1u),1000*v->profile_game_max,
      1000*v->profile_render_time/(v->profile_render_count?v->profile_render_count:1u),1000*v->profile_render_max,v->profile_render_count,v->profile_skipped);
    fprintf(stderr,"R216 host stages: compose+scratch_ms=%.3f scale_ms=%.3f overlay_ms=%.3f x11_submit_ms=%.3f catchup_frames=%u clock_rephases=%u\n",
      1000*v->r214_compose_time,1000*v->r214_scale_time,1000*v->r214_overlay_time,1000*v->r214_upload_time,v->r214_catchup_frames,v->r214_rephases);
    fprintf(stderr,"R216 state: smooth=%d high=%d menu=%d present_hz=%u frame_budget=%u PC=$%06X IRQ=$%06X DMAactive=%u/%u/%u z80_faults=%llu\n",
      v->video.smooth_presentation,v->enhancements.window_resolution_3d,v->host_menu_open,v->video.presentation_hz,g->frame_interval_cycles,g->cpu.last_pc,g->irq_pc,g->vdp.dma_68k_active,g->vdp.dma_fill_active,g->vdp.dma_copy_active,(unsigned long long)g->z80_faults);
    fprintf(stderr,"R216 scratch: attempts=%llu failed=%llu timeouts=%llu budget_skips=%llu total_ms=%.3f max_ms=%.3f last_steps=%llu last_fault=$%06X info=%08X\n",
      (unsigned long long)c->scratch_attempts,(unsigned long long)c->scratch_failures,(unsigned long long)c->scratch_timeouts,(unsigned long long)c->scratch_budget_skips,c->scratch_ns/1e6,c->scratch_max_ns/1e6,(unsigned long long)c->scratch_steps,c->scratch_fault_pc,c->scratch_fault_info);
    fprintf(stderr,"R216 window3d: %s snapshot=%llu trace=%u columns=%u walls=%u/%u changed=%u edge=%u actor=%u fit=%ux%u\n",
      v->window3d_status?v->window3d_status:"waiting",(unsigned long long)zt_r208_view_key(g),c->used,v->window3d_columns,v->window3d_drawn,v->window3d_candidates,v->window3d_changed,v->window3d_edges,v->window3d_actors,v->window3d_w,v->window3d_h);
    v->profile_last_ticks=g->ticks;v->profile_last_vblanks=g->vblanks;v->profile_last_steps=g->cpu.steps;v->profile_last_wait=g->r213_bus_wait_cycles;v->profile_last_wait_calls=g->r213_bus_wait_calls;v->profile_last_dma=g->vdp.dma_words_68k;
    v->r214_compose_time=v->r214_scale_time=v->r214_overlay_time=v->r214_upload_time=0;
    v->r214_catchup_frames=v->r214_rephases=0;
    fprintf(stderr,"R216 upload: pixels=%llu full_equivalent=%llu identical_skips=%llu\n",
        (unsigned long long)v->r216_upload_pixels,(unsigned long long)v->r216_full_pixels,(unsigned long long)v->r216_upload_skips);
    fprintf(stderr,"R217 overlay worker: completed=%u rejected=%u worker_ms=%.3f\n",v->r217_completed,v->r217_stale,v->r217_worker_time*1000);
    fprintf(stderr,"R218 game thread cumulative CPU: handoffs=%llu cpu_ms=%.3f sprite_scan_ms=%.3f scans=%llu audio_vblank_ms=%.3f calls=%llu bus_wait_inclusive_ms=%.3f calls=%llu\n",
        (unsigned long long)g->r218_handoffs,g->r218_cpu_ns/1e6,g->r218_raster_ns/1e6,
        (unsigned long long)g->r218_raster_calls,g->r218_audio_ns/1e6,(unsigned long long)g->r218_audio_calls,
        g->r218_wait_ns/1e6,(unsigned long long)g->r218_wait_calls);
    fprintf(stderr,"R218 original pass timing: stabilizer_observed_cycles=%u last_pass_vblanks=%llu\n",
        g->stability.observed_cycles,(unsigned long long)(g->head_vblank[1]-g->head_vblank[0]));
    fprintf(stderr,"R240 pacing: enabled=%d active=%u on_deadline=%llu missed=%llu idle_vblanks=%llu\n",
        g->stability.enabled,g->r240_armed,(unsigned long long)g->r240_paced,
        (unsigned long long)g->r240_missed,(unsigned long long)g->r240_idle_vblanks);
    fprintf(stderr,"R219 original pass: total_cycles=%llu bus_wait_cycles=%llu original_steps=%llu (independent of stabilizer)\n",
        (unsigned long long)g->r219_pass_cycles,(unsigned long long)g->r219_pass_wait,(unsigned long long)g->r219_pass_steps);
    v->r217_completed=v->r217_stale=0;v->r217_worker_time=0;
    v->r216_upload_pixels=v->r216_full_pixels=v->r216_upload_skips=0;
    v->profile_render_count=v->profile_game_count=v->profile_skipped=0;
    v->profile_render_time=v->profile_game_time=v->profile_render_max=v->profile_game_max=0;
    c->scratch_attempts=c->scratch_failures=c->scratch_timeouts=c->scratch_budget_skips=c->scratch_ns=c->scratch_max_ns=0;
    v->window3d_profile_last=now;
}
static int zt_r147_frame_hook(void *opaque,const ZTBus *bus) {
    ZTR147CharacterView *v=(ZTR147CharacterView *)opaque;
    (void)bus;
    /* Display only, never drive the native controller/game state from here. */
    return zt_r147_render_character_view(v);
}
static uint8_t zt_r147_character_keys(const unsigned char keys[256],Display *d){
    uint8_t buttons=0u;
    for(unsigned i=8u;i<256u;i++)if(keys[i]){
        KeySym s=XkbKeycodeToKeysym(d,(KeyCode)i,0,0);
        buttons|=zt_host_original_key(s);
    }
    return buttons;
}
/* Modern movement is injected through independent original movement targets.
 * Fire/Next/Map retain Genesis B/C/Start; menu/intro input is unchanged. */
static uint8_t zt_r159_ingame_buttons(const ZTR147CharacterView *v,
                                  const unsigned char keys[256], ZTR160Motion *motion){
    unsigned char held[ZT_R159_ACTIONS]={0};
    if(motion)memset(motion,0,sizeof(*motion));
    if(v->controls.scheme==ZT_R159_ORIGINAL)
        return (uint8_t)(zt_r147_character_keys(keys,v->display)|zt_host_pad_bits(&v->joy));
    /* R164: outside original gameplay (intro, title, menus, options,
     * briefing, character select) the original menu code reads the Genesis
     * pad directly, so Modern mode also feeds the original mapping there. */
    if(v->game && !zt_r164_in_gameplay(v->game))
        return (uint8_t)(zt_r147_character_keys(keys,v->display)|zt_host_pad_bits(&v->joy));
    for(unsigned k=8;k<256;k++)if(keys[k]){
        KeySym sym=XkbKeycodeToKeysym(v->display,(KeyCode)k,0,0);
        for(unsigned a=0;a<ZT_R159_ACTIONS;a++){
            unsigned long target=v->controls.key[a];
            if(!target)continue;
            if((unsigned long)sym==target ||
               (target>='a'&&target<='z'&& (unsigned long)sym==target-32u))
                held[a]=1;
        }
    }
    {uint8_t genesis=0;
     zt_r160_modern_sample(&v->controls,held,&v->joy,motion,&genesis);
     if(!v->enhancements.quick_kick)motion->quick_kick=0;
     return genesis;}
}
int zt_port_character_select_dev(ZTNativePort *port,
                                  ZTNativeOriginalStartup *state){
    ZTR147CharacterView v={0};
    unsigned char keys[256]={0};
    uint8_t tapped=0u;
    int error=0;
    double next;
    if(!port||!state||state->blocked_pc)return -1;
    v.port=port;
    zt_host_config_load(&v);
    v.display=XOpenDisplay(NULL);
    if(!v.display){fprintf(stderr,"X11 unavailable for --interactive-character-select\n");zt_host_pad_close(&v.joy);return -1;}
    r504_window_start_size(&v);
    {int scr=DefaultScreen(v.display);
    v.window=XCreateSimpleWindow(v.display,RootWindow(v.display,scr),0,0,
                 v.window_width,v.window_height,1u,BlackPixel(v.display,scr),BlackPixel(v.display,scr));
    if(v.window)v.gc=XCreateGC(v.display,v.window,0,NULL);
    if(v.window&&v.gc)v.image=XCreateImage(v.display,DefaultVisual(v.display,scr),
           (unsigned)DefaultDepth(v.display,scr),ZPixmap,0,NULL,640u,448u,32,0);
    }
    if(!v.window||!v.gc||!v.image||v.image->bits_per_pixel>32){error=-1;goto done;}
    v.image->data=(char *)calloc((size_t)v.image->bytes_per_line,448u);
    v.overlay_canvas=XCreatePixmap(v.display,v.window,640u,448u,
                               (unsigned)DefaultDepth(v.display,DefaultScreen(v.display)));
    v.frame=(uint32_t *)malloc(320u*224u*sizeof(*v.frame));
    if(!v.image->data||!v.frame){error=-1;goto done;}
    XStoreName(v.display,v.window,"Zero Tolerance - original ROM character-selection DEVELOPMENT VIEW (NOT game title)");
    v.wm_delete=XInternAtom(v.display,"WM_DELETE_WINDOW",False);
    v.wm_protocols=XInternAtom(v.display,"WM_PROTOCOLS",False);
    if(v.wm_delete!=None)XSetWMProtocols(v.display,v.window,&v.wm_delete,1);
    XSelectInput(v.display,v.window,ExposureMask|KeyPressMask|KeyReleaseMask|
            StructureNotifyMask|FocusChangeMask);
    XMapWindow(v.display,v.window);
    r504_window_record_size(&v,v.window_width,v.window_height);
    v.open=1;
    next=zt_gui_now();
    fprintf(stderr,"R147 DEV VIEW: Up/Down select; Enter or Z/X/C confirm; Esc closes.\n"
                   "This is the original ROM character-selection, NOT power-on title.\n");
    if(zt_r147_render_character_view(&v)!=0){error=-1;goto done;}
    state->on_frame=zt_r147_frame_hook;
    state->frame_context=&v;
    while(v.open){
        while(XPending(v.display)){
            XEvent ev;
            XNextEvent(v.display,&ev);
            if(r341_destroyed(&ev,v.window)){v.window=0;v.open=0;break;}
            if(r341_close_request(&ev,v.window,v.wm_protocols,v.wm_delete)){v.open=0;break;}
            if(ev.type==FocusOut){memset(keys,0,sizeof(keys));v.host_menu_f12_down=0;continue;}
            if(ev.type==ConfigureNotify){
                v.window_width=(unsigned)ev.xconfigure.width;
                v.window_height=(unsigned)ev.xconfigure.height;
                r504_window_record_size(&v,v.window_width,v.window_height);
                v.dirty=1;continue;
            }
            if(ev.type==Expose){v.dirty=1;continue;}
            if(ev.type==KeyPress||ev.type==KeyRelease){
                unsigned code=ev.xkey.keycode;
                if(ev.type==KeyPress){
                    KeySym sym=XLookupKeysym(&ev.xkey,0);
                    if(v.r328_return_requested)continue;
                    if(sym==XK_F12){
                        zt_host_menu_f12(&v,1);memset(keys,0,sizeof keys);tapped=0;
                        continue;
                    }
                    if(v.host_menu_open){
                        zt_r151_host_menu_key(&v,sym);
                        continue;
                    }
                    if(sym==XK_Escape||sym==XK_q){v.open=0;break;}
                }
                if(ev.type==KeyRelease&&XPending(v.display)){
                    XEvent peek;XPeekEvent(v.display,&peek);
                    if(peek.type==KeyPress&&peek.xkey.time==ev.xkey.time&&
                       peek.xkey.keycode==ev.xkey.keycode)continue;
                }
                if(ev.type==KeyRelease && XLookupKeysym(&ev.xkey,0)==XK_F12){
                    zt_host_menu_f12(&v,0);
                    continue;
                }
                if(v.host_menu_open)continue;
                if(code<256u){
                    if(ev.type==KeyPress && !keys[code]){
                        unsigned char one[256]={0};one[code]=1;
                        tapped|=zt_r147_character_keys(one,v.display);
                    }
                    keys[code]=(unsigned char)(ev.type==KeyPress);
                }
            }
        }
        if(!v.open)break;
        if(zt_gui_now()>=next){
            int step;
            zt_host_pad_poll(&v.joy);
            zt_r151_host_menu_poll(&v);
            if(v.host_menu_open){
                next=zt_gui_now()+1.0/60.0;
                goto zt_r151_dev_draw;
            }
            zt_port_joypad_set_buttons(port,(uint8_t)(zt_r147_character_keys(keys,v.display)|tapped|zt_host_pad_bits(&v.joy)));
            tapped=0u;
            step=zt_native_original_menu_step_with_audio(&port->bus,
                                                         &port->z80_commands,state);
            if(step<0){
                if(state->blocked_pc)
                    fprintf(stderr,"Original menu continuation blocked at 0x%06X (not yet native).\n",
                           state->blocked_pc);
                else fprintf(stderr,"Original menu continuation error %d\n",step);
                break;
            }
            v.dirty=1;
            next=zt_gui_now()+1.0/60.0;
        }
zt_r151_dev_draw:
        if(v.dirty&&zt_r147_render_character_view(&v)!=0){error=-1;break;}
        {struct timespec delay={0,2000000L};(void)nanosleep(&delay,NULL);}
    }
    state->on_frame=NULL;state->frame_context=NULL;
done:
    r217_overlay_destroy(v.overlay_worker);v.overlay_worker=NULL;
    zt_r274_hud_free(&v.hd_hud);zt_r275_hud_free(&v.whole_hud);zt_r284_wall_free(&v.title_hd);
    free(v.window3d_cached_rgb);free(v.r265_unfiltered_base);
    free(v.r216_sent);
    if(v.window_image)XDestroyImage(v.window_image);
    if(v.overlay_canvas)XFreePixmap(v.display,v.overlay_canvas);
    if(v.image)XDestroyImage(v.image);
    if(v.frame)free(v.frame);
    if(v.gc)XFreeGC(v.display,v.gc);
    if(v.window)XDestroyWindow(v.display,v.window);
    if(v.display)XCloseDisplay(v.display);
    zt_host_pad_close(&v.joy);
    return error;
}


/* R148 incomplete but *correctly routed* power-on native front-end bridge.
 * The original $CAA4E intro graphics and palette appear on a real X11 frame.
 * START uses the cartridge's documented skip-intro behavior to reach the
 * recovered $C6362 character selection within the SAME window. No PC-authored
 * menu or fake Options page is displayed. This is NOT full front-end parity. */
static int r148_intro_frame(void *ctx,const ZTBus *bus){
    ZTR147CharacterView *v=(ZTR147CharacterView *)ctx;
    struct timespec frame_time={0,16666667L};
    if(zt_native_vblank_minimal(bus)!=0)return -1;
    /* Display each intermediate cartridge CRAM update on the host, rather
     * than executing the 60Hz Genesis fade invisibly before opening X11. */
    if(v && v->display && zt_r147_render_character_view(v)!=0)return -1;
    (void)nanosleep(&frame_time,NULL);
    return 0;
}
int zt_port_original_frontend(ZTNativePort *port){
    ZTR147CharacterView v={0};
    ZTR148IntroResult intro={0};
    ZTR148IntroText intro_text={0};
    ZTNativeOriginalStartup state={0};
    unsigned intro_page=0u;
    unsigned gameplay_ticks=0u;
    int reported_gameplay=0;
    uint32_t next_pc=0;
    unsigned char keys[256]={0};
    uint8_t tapped=0;
    int error=0,stage=0;
    double next;
    if(!port||!port->native.rom)return -1;
    if(zt_vdp_init_bf2(port->native.rom,port->native.rom_len,&port->bus)!=0 ||
       zt_port_joypad_detect(port)!=0 ||
       zt_native_original_intro_preflight_r148(&port->bus,0u,&intro)!=1){
        fprintf(stderr,"Original power-on intro cannot be staged.\n");return -1;
    }
    v.port=port;
    zt_host_config_load(&v);
    v.display=XOpenDisplay(NULL);
    if(!v.display){fprintf(stderr,"X11 display is unavailable for native original front-end.\n");zt_host_pad_close(&v.joy);return -1;}
#ifdef ZT_R321_CRASH
    r339_previous_xerror=XSetErrorHandler(r339_xerror);
    r339_previous_xio=XSetIOErrorHandler(r339_xio);
#endif
    r504_window_start_size(&v);
    {int scr=DefaultScreen(v.display);
     v.window=XCreateSimpleWindow(v.display,RootWindow(v.display,scr),0,0,
             v.window_width,v.window_height,1u,BlackPixel(v.display,scr),BlackPixel(v.display,scr));
     if(v.window)v.gc=XCreateGC(v.display,v.window,0,NULL);
     if(v.window&&v.gc)v.image=XCreateImage(v.display,DefaultVisual(v.display,scr),
             (unsigned)DefaultDepth(v.display,scr),ZPixmap,0,NULL,640u,448u,32,0);
    }
    if(!v.window||!v.gc||!v.image||v.image->bits_per_pixel>32){error=-1;goto end;}
    v.image->data=(char *)calloc((size_t)v.image->bytes_per_line,448u);
    v.overlay_canvas=XCreatePixmap(v.display,v.window,640u,448u,
                               (unsigned)DefaultDepth(v.display,DefaultScreen(v.display)));
    v.frame=(uint32_t*)malloc(320u*224u*sizeof(*v.frame));
    if(!v.image->data||!v.frame){error=-1;goto end;}
    XStoreName(v.display,v.window,"Zero Tolerance - original Genesis intro [native front-end incomplete]");
    v.wm_delete=XInternAtom(v.display,"WM_DELETE_WINDOW",False);
    v.wm_protocols=XInternAtom(v.display,"WM_PROTOCOLS",False);
    if(v.wm_delete!=None)XSetWMProtocols(v.display,v.window,&v.wm_delete,1);
    XSelectInput(v.display,v.window,ExposureMask|KeyPressMask|KeyReleaseMask|
                StructureNotifyMask|FocusChangeMask);
    XMapWindow(v.display,v.window);
    r504_window_record_size(&v,v.window_width,v.window_height);
    v.open=1;
    /* R164: by default the COMPLETE original program runs natively from its
     * reset vector: boot, intro, title, START/OPTIONS menus, briefing,
     * character selection, gameplay, game over and back to the title.  The
     * R148-R150 staged intro/character path remains for regression only. */
    if(!getenv("ZT_R163_STAGED_FRONTEND")){
        int started;
        v.game=(ZTR158Game *)calloc(1u,sizeof(*v.game));
        if(!v.game || zt_r164_game_init_boot(v.game,port->native.rom,(uint32_t)port->native.rom_len)!=0){
            fprintf(stderr,"R164 native original program allocation failed.\n");error=-1;goto end;
        }
        zt_r164_audio_attach(&v,v.game);
        v.game->skip_intro_parts=v.enhancements.skip_intro_parts;
        v.game->r315_responsive_movement=!!v.enhancements.responsive_movement;
        v.game->r319_mute_player_pain=!v.player_pain_sounds;
#ifdef ZT_R311_CANDIDATE
        v.game->r311_inventory_requested=!!v.enhancements.extended_inventory;
#endif
        zt_r161_frame_set(&v.game->stability,v.enhancements.stabilize_frame_rate);
        started=zt_r158_game_start(v.game);
        if(started!=ZT_R158_AT_VBLANK){
            fprintf(stderr,"R164 original program did not reach its first VBlank (state %d, fault $%06X).\n",
                    started,v.game->cpu.fault_pc);
#ifdef ZT_R321_CRASH
            r321_report(v.game,started,"original boot failed before first VBlank");
#endif
            error=-1;goto end;
        }
#ifdef ZT_R321_CRASH
        r321_sample(&v);
#endif
        stage=2;
        zt_r165_sync_game_options(&v);
        zt_r156_clock_reset(&v.host_clock,(uint64_t)(zt_gui_now()*1000000000.0),&v.video);
        XStoreName(v.display,v.window,"Zero Tolerance - original game (native " ZT_NATIVE_REVISION ")");
        fprintf(stderr,"R164: complete original program running natively from reset (intro, menus, options, game).\n");
        next=zt_gui_now();
        goto run_loop;
    }
    /* The window now exists BEFORE $CAB5A; the original CRAM fade-in can
     * therefore be presented at 60 Hz instead of applied instantly. */
    if(zt_native_original_intro_first_page_r148(&port->bus,
                       r148_intro_frame,&v,&next_pc)!=1 ||
       zt_native_original_intro_text_begin_r148(&port->bus,0xcb3a8u,
                                                  &intro_text)!=0){
        fprintf(stderr,"Original introductory first page failed.\n");
        error=-1;goto end;
    }
    next=zt_gui_now();
    fprintf(stderr,"Original ROM intro graphics and two timed briefing pages available. START skips to recovered character selection.\n"
                   "Full title animation, Options, gameplay and original audio are NOT completed.\n");
    if(zt_r147_render_character_view(&v)!=0){error=-1;goto end;}
run_loop:
    while(v.open){
        while(XPending(v.display)){
            XEvent ev;
            XNextEvent(v.display,&ev);
            if(r341_destroyed(&ev,v.window)){
#ifdef ZT_R321_CRASH
                zt_crash_event("window_destroyed");
#endif
                v.window=0;v.open=0;break;}
            if(r341_close_request(&ev,v.window,v.wm_protocols,v.wm_delete)){
#ifdef ZT_R321_CRASH
                zt_crash_event("window_close_requested");
#endif
                v.open=0;break;}
            if(ev.type==FocusOut){memset(keys,0,sizeof(keys));v.host_menu_f12_down=0;v.mp_f2_down=0;
#ifdef ZT_R401_IN_PROCESS
                v.match_capture_down=0;
#endif
                continue;}
            if(ev.type==ConfigureNotify){
                unsigned ww=(unsigned)ev.xconfigure.width,wh=(unsigned)ev.xconfigure.height;
                r504_window_record_size(&v,ww,wh);
                if(v.window_width!=ww||v.window_height!=wh){
                    v.window_width=ww;v.window_height=wh;v.dirty=1;
                }else r261_repaint(&v,stage==2);
                continue;
            }
            if(ev.type==Expose){r261_repaint(&v,stage==2);continue;}
            if(ev.type==KeyPress||ev.type==KeyRelease){
                unsigned code=ev.xkey.keycode;
#ifdef ZT_R401_IN_PROCESS
                if(v.match){
                    KeySym sym=XLookupKeysym(&ev.xkey,0);
                    if(sym==XK_F10&&getenv("ZT_MP_RENDER_CAPTURE")&&!v.host_menu_open){
                        if(ev.type==KeyPress&&!v.match_capture_down)r471_mp_capture(&v);
                        v.match_capture_down=ev.type==KeyPress;
                        if(code<256u)keys[code]=0;
                        continue;
                    }
                    if(sym==XK_F12){
                        if(ev.type==KeyPress&&!v.host_menu_f12_down){zt_host_menu_f12(&v,1);memset(keys,0,sizeof keys);fprintf(stderr,"MP F12 %s\n",v.host_menu_open?"OPEN":"CLOSED");}
                        else zt_host_menu_f12(&v,ev.type==KeyPress);
                        continue;
                    }
                    if(v.host_menu_open){if(ev.type==KeyPress)zt_r151_host_menu_key(&v,sym);if(code<256u)keys[code]=0;continue;}
                    if(code<256u)keys[code]=(unsigned char)(ev.type==KeyPress);
                    if(ev.type==KeyPress&&sym==XK_Escape){r402_match_end(&v);memset(keys,0,sizeof keys);}
                    continue;
                }
#endif
                if(ev.type==KeyPress){
                    KeySym sym=XLookupKeysym(&ev.xkey,0);
                    if(v.r328_return_requested)continue;
                    if(sym==XK_F2&&r370_frontend(&v)){
                        if(!v.mp_f2_down&&!v.host_menu_open){v.host_menu_open=1;v.host_menu_page=11;v.host_menu_row=0;v.mp_from_frontend=1;v.host_menu_capture=0;memset(keys,0,sizeof keys);tapped=0;v.dirty=1;}
                        v.mp_f2_down=1;continue;
                    }
                    if(sym==XK_F12){
                        zt_host_menu_f12(&v,1);memset(keys,0,sizeof keys);tapped=0;
                        continue;
                    }
#ifdef ZT_R325_GLOBAL_LOAD
                    if(stage==2&&v.game&&code<256u&&!v.host_menu_capture&&
                       v.controls.key[ZT_R159_QUICKSAVE+1]==(unsigned long)sym&&r324_key_allowed(&v,ZT_R159_QUICKSAVE+1,sym)){
                        if(!keys[code]&&!r325_quickload(&v)){memset(keys,0,sizeof keys);tapped=0;}
                        keys[code]=1;continue;
                    }
#endif
                    if(v.host_menu_open){
                        zt_r151_host_menu_key(&v,sym);
                        continue;
                    }
                    if(stage==2&&code<256u&&v.controls.scheme==ZT_R159_MODERN){
                        unsigned action=ZT_R159_ZOOM_IN;
                        for(;action<=ZT_R159_ZOOM_OUT;action++)if(v.controls.key[action]==(unsigned long)sym&&r342_zoom_key_allowed(&v,action,sym))break;
                        if(action<=ZT_R159_ZOOM_OUT&&r342_zoom_active(&v)){
                            if(!keys[code])r342_zoom_change(&v,action==ZT_R159_ZOOM_IN,action==ZT_R159_ZOOM_OUT);
                            keys[code]=1;continue;
                        }
#ifdef ZT_R367_ITEMS
                        for(action=ZT_R159_TOGGLE_FLASHLIGHT;action<=ZT_R159_TOGGLE_SELECTED;action++)
                            if(v.controls.key[action]==(unsigned long)sym&&r342_zoom_key_allowed(&v,action,sym))break;
                        if(action<=ZT_R159_TOGGLE_SELECTED&&v.game&&zt_r164_in_gameplay(v.game)){
                            if(!keys[code])r368_equipment_action(&v,action);
                            keys[code]=1;continue;
                        }
#endif
                    }
#ifdef ZT_R324_QUICKSAVE
                    if(stage==2&&v.game&&code<256u){
                        int matched=0;
                        for(unsigned i=0;i<2;i++){
                            unsigned a=ZT_R159_QUICKSAVE+i;
                            if(v.controls.key[a]==(unsigned long)sym&&r324_key_allowed(&v,a,sym)){
                                if(!keys[code]&&zt_r324_request(v.game,i+1u)){v.quick_notice=-(int)(i+1u);v.quick_notice_until=zt_gui_now()+4.0;}
                                keys[code]=1;matched=1;break;
                            }
                        }
                        if(matched)continue;
                    }
#endif
                    if(sym==XK_Escape||(sym==XK_q &&
                       !(stage==2 && v.controls.scheme==ZT_R159_MODERN))){
#ifdef ZT_R321_CRASH
                        zt_crash_event(sym==XK_Escape?"escape_exit":"q_exit");
#endif
                        v.open=0;break;}
                }
                if(ev.type==KeyRelease&&XPending(v.display)){
                    XEvent peek;XPeekEvent(v.display,&peek);
                    if(peek.type==KeyPress&&peek.xkey.time==ev.xkey.time&&
                       peek.xkey.keycode==ev.xkey.keycode)continue;
                }
                if(ev.type==KeyRelease&&XLookupKeysym(&ev.xkey,0)==XK_F2){v.mp_f2_down=0;}
                if(ev.type==KeyRelease && XLookupKeysym(&ev.xkey,0)==XK_F12){
                    zt_host_menu_f12(&v,0);
                    continue;
                }
#ifdef ZT_R325_GLOBAL_LOAD
                if(v.host_menu_open&&ev.type==KeyRelease&&code<256u)keys[code]=0;
#endif
                if(v.host_menu_open)continue;
                if(code<256u){
                    if(ev.type==KeyPress && !keys[code]){
                        unsigned char one[256]={0};one[code]=1;
                        tapped|=zt_r147_character_keys(one,v.display);
                    }
                    keys[code]=(unsigned char)(ev.type==KeyPress);
                }
            }
        }
        if(!v.open)break;
#ifdef ZT_R401_IN_PROCESS
        if(v.match){r402_match_frame(&v,keys);struct timespec delay={0,1000000};nanosleep(&delay,NULL);continue;}
#endif
        /* R156: only the unfinished gameplay-development movement slice is
         * divided down. Original intro/character selection preserve their
         * VBlank-fed cartridge sequencing. Presentation owns another clock. */
        if(stage==2){
            /* R158: the original Zero Tolerance play routine ($102C level
             * start, $1442 main loop, $0AA2 VBlank handler) runs natively.
             * The host supplies exactly one VBlank per 60 Hz period; the
             * original code's own CPU-time budget decides how many VBlanks
             * each original pass takes.  Presentation has its own clock. */
            uint64_t now=(uint64_t)(zt_gui_now()*1000000000.0);
            if(zt_gui_now()>=next){
                zt_host_pad_poll(&v.joy);
                {unsigned edge[2]={0,0};
                 for(unsigned i=0;i<2;i++){
                    unsigned a=ZT_R159_ZOOM_IN+i;int t=v.controls.pad[a];
                    unsigned down=v.joy.enabled&&v.joy.fd>=0&&r342_zoom_pad_allowed(&v,a,t)&&
                        (zt_host_pad_binding_down(t,&v.joy)||(t>=0&&t<ZT_HOST_PAD_BUTTONS&&v.joy.tap_buttons[t]));
                    edge[i]=down&&!v.zoom_pad_down[i];v.zoom_pad_down[i]=down;
                 }
                 r342_zoom_change(&v,edge[0],edge[1]);}
#ifdef ZT_R367_ITEMS
                for(unsigned i=0;i<4;i++){
                    unsigned a=ZT_R159_TOGGLE_FLASHLIGHT+i;int t=v.controls.pad[a];
                    if(!r342_zoom_pad_allowed(&v,a,t))t=-1;
                    if(zt_r368_pad_edge(&v.joy,t,&v.equipment_pad_down[i]))r368_equipment_action(&v,a);
                }
#endif
                zt_r151_host_menu_poll(&v);
#ifdef ZT_R324_QUICKSAVE
                for(unsigned i=0;i<2&&!v.r328_return_requested;i++){
                    unsigned a=ZT_R159_QUICKSAVE+i;int t=v.controls.pad[a];
                    unsigned down=(unsigned)(v.joy.enabled&&v.joy.fd>=0&&r324_pad_allowed(&v,a,t)&&(zt_host_pad_binding_down(t,&v.joy)||(t>=0&&t<ZT_HOST_PAD_BUTTONS&&v.joy.tap_buttons[t])));
#ifdef ZT_R325_GLOBAL_LOAD
                    if(i==1&&down&&!v.quick_pad_down[i]&&!v.host_menu_capture&&v.game){
                        if(!r325_quickload(&v)){memset(keys,0,sizeof keys);tapped=0;}
                    }else
#endif
                    if(down&&!v.quick_pad_down[i]&&!v.host_menu_open&&v.game&&zt_r324_request(v.game,i+1u)){v.quick_notice=-(int)(i+1u);v.quick_notice_until=zt_gui_now()+4.0;}
                    v.quick_pad_down[i]=down;
                }
#endif
                next=zt_gui_now()+1.0/60.0;
            }
#ifdef ZT_R325_GLOBAL_LOAD
            if(v.r328_return_requested){
                v.r328_return_requested=0;
                if(!r328_return_main_menu(&v)){
                    memset(keys,0,sizeof keys);tapped=0;reported_gameplay=0;gameplay_ticks=0;
                    next=zt_gui_now();continue;
                }
            }
#endif
            if(v.host_menu_open){
#ifdef ZT_R321_CRASH
                zt_crash_phase(3);r321_sample(&v);
                if(!v.game_menu_paused)zt_crash_event("f12_paused");
#endif
                v.game_menu_paused=1;
#ifdef ZT_R321_CRASH
                if(v.dirty)zt_crash_phase(2);
#endif
                if(v.dirty && zt_r158_render_game(&v,0.0)!=0){
#ifdef ZT_R321_CRASH
                    r321_report(v.game,v.game->state,"paused renderer failed");
#endif
                    error=-1;break;}
            }else{
                unsigned catchup=0u;
                if(v.game_menu_paused){
#ifdef ZT_R321_CRASH
                    zt_crash_phase(0);zt_crash_event("f12_resumed");
#endif
                    /* No VBlank backlog across a PC host-menu pause. */
                    zt_r156_clock_reset(&v.host_clock,now,&v.video);
                    v.game_menu_paused=0;
                }
                while(catchup<4u){
                    /* Re-sample after each synchronous handoff. Prefer due
                     * gameplay to optional presentation, with the same cap. */
                    now=(uint64_t)(zt_gui_now()*1000000000.0);
                    uint64_t due=v.host_clock.next_vblank_ns;
                    if(!zt_r156_vblank_step(&v.host_clock,now))break;
                    if(catchup)v.r214_catchup_frames++;
                    if(now>=due && now-due>ZT_R156_VBLANK_NS*4u)v.r214_rephases++;
                    ZTR160Motion modern={0};
                    uint8_t buttons=zt_r159_ingame_buttons(&v,keys,&modern);
                    if(v.r328_wait_pad_release){
                        if(zt_host_pad_bits(&v.joy))buttons=0;
                        else v.r328_wait_pad_release=0;
                    }
                    int st;
                    ++catchup;
                    (void)zt_r208_game_options(v.game,v.video.smooth_presentation,zt_r288_high3d(&v.enhancements));
                    (void)zt_r158_game_modern_set(v.game,&modern);
                    double game_start=zt_gui_now();
#ifdef ZT_R321_CRASH
                    zt_crash_phase(1);
#endif
                    st=zt_r158_game_vblank(v.game,buttons,0u);
#ifdef ZT_R321_CRASH
                    zt_crash_phase(st==ZT_R158_AT_VBLANK?0u:1u);
                    r321_sample(&v);
#endif
                    double game_elapsed=zt_gui_now()-game_start;
                    v.profile_game_time+=game_elapsed;v.profile_game_count++;
                    if(game_elapsed>v.profile_game_max)v.profile_game_max=game_elapsed;
                    if(st==ZT_R158_RETURNED){
                        fprintf(stderr,"Original play routine returned to $0E14 (game over); "
                                "the post-game title loop is not yet reconstructed natively.\n");
#ifdef ZT_R321_CRASH
                        r321_report(v.game,st,"original play routine returned (game over)");
#endif
                        v.open=0;break;
                    }
                    if(st!=ZT_R158_AT_VBLANK){
                        fprintf(stderr,"R158 native game stopped: state %d, fault at $%06X info %08X, "
                                "unsupported I/O %llu (last $%06X).\n",st,v.game->cpu.fault_pc,
                                v.game->cpu.fault_info,(unsigned long long)v.game->io_unsupported,
                                v.game->last_unsupported);
#ifdef ZT_R321_CRASH
                        r321_report(v.game,st,"game VBlank failed");
#else
                        if(st==ZT_R158_FAULTED &&
                           zt_r160_game_write_fault_report(v.game,"zt_native_fault.txt")==0)
                            fprintf(stderr,"Native fault details saved to zt_native_fault.txt.\n");
#endif
                        error=-1;break;
                    }
#ifdef ZT_R324_QUICKSAVE
                    if(v.game->r324_quick_result){
                        int result=v.game->r324_quick_result;v.game->r324_quick_result=0;
                        v.quick_notice=result;v.quick_notice_until=zt_gui_now()+4.0;
#ifdef ZT_R321_CRASH
                        zt_crash_event(result==1?"quicksave_complete":result==2?"quickload_complete":result==-1?"quicksave_rejected":"quickload_rejected");
#endif
                        fprintf(stderr,"Quicksave/Quickload: %s\n",result==1?"saved":result==2?"loaded":result==-1?"save unavailable":"load rejected");
                        if(result==2){
                            r217_overlay_destroy(v.overlay_worker);v.overlay_worker=NULL;
                            zt_r215_worker_destroy(v.scratch_worker);v.scratch_worker=NULL;
                            memset(&v.smooth_view_cache,0,sizeof v.smooth_view_cache);free(v.live_view_cache);v.live_view_cache=NULL;v.active_view_cache=NULL;
                            v.last_present_valid=0;v.window3d_cache_valid=0;v.r220_attempted_valid=0;v.dirty=1;v.hd_epoch++;v.map_clock.valid=0;
                            tapped=0;
                            zt_r156_clock_reset(&v.host_clock,(uint64_t)(zt_gui_now()*1000000000.0),&v.video);
                            break;
                        }
                    }
                    if(v.game->r324_quick_request&&!zt_r164_in_gameplay(v.game)){
                        v.quick_notice=-(int)v.game->r324_quick_request;v.quick_notice_until=zt_gui_now()+4.0;v.game->r324_quick_request=0;
                    }
#endif
                    if(++gameplay_ticks==1u)
                        fprintf(stderr,"R158 original game running natively; presentation %u Hz, smooth %s.\n",
                                v.video.presentation_hz,v.video.smooth_presentation?"on":"off");
                    if(!reported_gameplay && v.game->boot_mode && zt_r164_in_gameplay(v.game)){
                        reported_gameplay=1;
                        fprintf(stderr,"R164: original gameplay main loop ($1442) reached at VBlank %llu.\n",
                                (unsigned long long)v.game->vblanks);
                    }
                }
                if(error<0 || !v.open)break;
                /* R166: the reconstructed 68000 can consume several host
                 * milliseconds while reaching a VBlank. Sample the phase
                 * AFTER that work, never from the stale pre-tick clock. */
                now=(uint64_t)(zt_gui_now()*1000000000.0);
                if(zt_r156_present_due(&v.host_clock,now)){
                    double phase=zt_r166_vblank_phase(&v.host_clock,now);
#ifdef ZT_R321_CRASH
                    zt_crash_phase(2);
#endif
                    if(zt_r158_render_game(&v,phase)!=0){
#ifdef ZT_R321_CRASH
                        r321_report(v.game,v.game->state,"game renderer failed");
#endif
                        error=-1;break;}
#ifdef ZT_R321_CRASH
                    zt_crash_phase(0);
#endif
                }
            }
            {
                uint64_t cur=(uint64_t)(zt_gui_now()*1000000000.0);
                r213_profile(&v,cur);
                /* Paused gameplay deadlines are intentionally stale. */
                uint64_t budget=v.host_menu_open?UINT64_C(1000000):zt_r166_sleep_budget_ns(&v.host_clock,cur,UINT64_C(1000000));
                if(budget){
                    struct timespec delay={(time_t)(budget/UINT64_C(1000000000)),
                                           (long)(budget%UINT64_C(1000000000))};
                    (void)nanosleep(&delay,NULL);
                }
            }
            continue;
        }
        if(zt_gui_now()>=next){
            uint8_t input;
            zt_host_pad_poll(&v.joy);
            zt_r151_host_menu_poll(&v);
            input=v.host_menu_open?0u:
                 (uint8_t)(zt_r147_character_keys(keys,v.display)|tapped|
                           zt_host_pad_bits(&v.joy));
            int intro_result=0;
            if(stage==0 && !v.host_menu_open){
                /* A real 60Hz VBlank tick drives the recovered original
                 * $CB1E4 text loop. Brief press/release events stay queued
                 * until the cartridge's four-frame controller sample. */
                zt_port_joypad_set_buttons(port,input);
                if(zt_native_vblank_minimal(&port->bus)!=0){error=-1;break;}
                intro_result=zt_native_original_intro_text_tick_r148(&port->bus,
                                                                  &intro_text);
                if(intro_text.vblank_phase==0u)tapped=0u;
                if(intro_result<0){
                    fprintf(stderr,"Original intro text continuation failed: %d\n",intro_result);
                    error=-1;break;
                }
                if(intro_result==2 && intro_page==0u){
                    unsigned fade_frames=0u,fade_updates=0u;
                    uint32_t text_source=0u;
                    /* Original $CAB78..$CABF6: after the first $CB1E4
                     * completes, fade out, upload the second original
                     * scene and its palette, then start its own text. */
                    if(zt_native_original_palette_1f866(&port->bus,
                              0xff0776u,4u,r148_intro_frame,&v,
                              &fade_frames,&fade_updates)!=0 ||
                       zt_native_original_intro_second_page_r148(&port->bus,
                              r148_intro_frame,&v,&text_source)!=1 ||
                       zt_native_original_intro_text_begin_r148(&port->bus,
                              text_source,&intro_text)!=0){
                        fprintf(stderr,"Original second briefing page could not be staged.\n");
                        error=-1;break;
                    }
                    intro_page=1u;
                    intro_result=0;
                    tapped=0u;
                    XStoreName(v.display,v.window,
                         "Zero Tolerance - original Genesis second briefing [frontend incomplete]");
                }else if(intro_result==2 && intro_page==1u){
                    /* The $CABFC fade and $C62E8 audio flush follow the
                     * completed second $CB1E4 text in the cartridge.
                     * Until the original return dispatcher is integrated,
                     * continue to the previously recovered character-select
                     * development path rather than invent an Options menu. */
                    unsigned fade_frames=0u,fade_updates=0u;
                    if(zt_native_original_palette_1f866(&port->bus,
                          0xff0776u,4u,r148_intro_frame,&v,
                          &fade_frames,&fade_updates)!=0){error=-1;break;}
                    intro_result=1;
                }
                v.dirty=1;
            }else{
                tapped=0u;
            }
            if(stage==0 && intro_result==1){
                int boot;
                /* $CAB6C START takes the $CABFC fade-out route.  The
                 * second page's natural completion already faded above. */
                if(intro_text.finished==1u){
                    unsigned fade_frames=0u,fade_updates=0u;
                    if(zt_native_original_palette_1f866(&port->bus,
                         0xff0776u,4u,r148_intro_frame,&v,
                         &fade_frames,&fade_updates)!=0){error=-1;break;}
                }
                /* Reuse the verified original $C6362 character-selection
                 * bridge; the authentic New Game/Options dispatcher remains
                 * unfinished, so this is not yet a complete game frontend. */
                zt_port_joypad_set_buttons(port,0u);
                /* The real cartridge calls $FC0 from its $DFC fresh-game
                 * branch before entering $C6362. Missing this call left
                 * every character marked DECEASED on a clean boot. */
                {
                    int roster=zt_native_new_game_roster_fc0(&port->bus);
                    if(roster<0){
                        fprintf(stderr,"Original new-game roster initialization blocked (%d; saved-password decoder remains incomplete).\n",roster);
                        error=-1;break;
                    }
                }
                boot=zt_vdp_init_bf2(port->native.rom,port->native.rom_len,&port->bus)==0
                    ?zt_native_original_title_graphics_with_audio(&port->bus,
                                                     &port->z80_commands,&state):-1;
                if(boot!=-4 || state.blocked_pc){
                    fprintf(stderr,"Original character selection blocked: 0x%06X\n",state.blocked_pc);
                    error=-1;break;
                }
                stage=1;
                v.dirty=1;
                XStoreName(v.display,v.window,"Zero Tolerance - original character selection [gameplay incomplete]");
                /* Do not immediately forward the held skip key as confirmation. */
                memset(keys,0,sizeof(keys));
            }else if(stage==1 && !v.host_menu_open){
                int step;
                zt_port_joypad_set_buttons(port,input);
                state.on_frame=zt_r147_frame_hook;
                state.frame_context=&v;
                step=zt_native_original_menu_step_with_audio(&port->bus,
                                                             &port->z80_commands,&state);
                if(step<0){
                    fprintf(stderr,"Original character-select continuation blocked at 0x%06X.\n",
                            state.blocked_pc);
                    error=-1;break;
                }
                if(step==0){
                    /* Original $0C6362 returned to $0E10: the next original
                     * instruction is BSR $102C.  Snapshot RAM/VDP exactly here
                     * for the native original play routine (R158). */
                    ZTNativeCampaignHandoff handoff={0};
                    static uint8_t ram_at_0e10[65536];
                    int campaign,started;
                    memcpy(ram_at_0e10,port->native.ram,sizeof ram_at_0e10);
                    v.game=(ZTR158Game *)calloc(1u,sizeof(*v.game));
                    if(!v.game || zt_r158_game_init(v.game,port->native.rom,
                            (uint32_t)port->native.rom_len,ram_at_0e10,
                            &port->native.menu_vdp,0xFFF000u)!=0){
                        fprintf(stderr,"R158 native game allocation failed.\n");
                        error=-1;break;
                    }
                    /* Apply saved host pacing before native game starts; it
                     * never changes the default original Genesis mode. */
                    zt_r161_frame_set(&v.game->stability,
                                      v.enhancements.stabilize_frame_rate);
                    /* The R150-R153 hand reconstructions of $102C subsets stay
                     * available as a cross-check; they now run on the port's
                     * copy only and no longer gate gameplay. */
                    campaign=zt_port_begin_campaign_from_menu(port,&handoff);
                    if(campaign==0)
                        fprintf(stderr,"Original character %u confirmed; selector 0x%02X "
                                "(R150-R153 staging cross-check passed).\n",
                                (unsigned)handoff.character,(unsigned)handoff.selector);
                    else
                        fprintf(stderr,"R150-R153 staging cross-check returned %d "
                                "(informational; R158 runs the original $102C).\n",campaign);
                    started=zt_r158_game_start(v.game);
                    if(started!=ZT_R158_AT_VBLANK){
                        fprintf(stderr,"R158 native game did not reach its first VBlank (state %d, "
                                "fault $%06X info %08X).\n",started,v.game->cpu.fault_pc,
                                v.game->cpu.fault_info);
#ifdef ZT_R321_CRASH
                        r321_report(v.game,started,"staged campaign startup failed");
#endif
                        error=-1;break;
                    }
                    stage=2;
                    zt_r165_sync_game_options(&v);
                    gameplay_ticks=0u;
                    zt_r156_clock_reset(&v.host_clock,
                         (uint64_t)(zt_gui_now()*1000000000.0),&v.video);
                    v.game_menu_paused=0;
                    tapped=0u;
                    memset(keys,0,sizeof(keys));
                    XStoreName(v.display,v.window,
                        "Zero Tolerance - original game (native " ZT_NATIVE_REVISION ")");
                }
                v.dirty=1;
            }
            next=zt_gui_now()+1.0/60.0;
        }
        if(v.dirty && zt_r147_render_character_view(&v)!=0){error=-1;break;}
        {struct timespec delay={0,2000000L};(void)nanosleep(&delay,NULL);}
    }
#ifdef ZT_R401_IN_PROCESS
    r402_match_end(&v);
#endif
    state.on_frame=NULL;state.frame_context=NULL;
    r217_overlay_destroy(v.overlay_worker);v.overlay_worker=NULL;
    zt_r215_worker_destroy(v.scratch_worker);v.scratch_worker=NULL;
    free(v.live_view_cache);v.live_view_cache=NULL;
    if(v.game){
        if(v.game->audio_ready)
            fprintf(stderr,"R164 audio: Z80 program %d, Z80 faults %llu, YM writes %llu, PSG writes %llu, "
                    "48 kHz frames %llu (non-silent %llu), device %s, underruns %llu, overruns %llu.\n",
                    v.game->z80.program,(unsigned long long)v.game->z80_faults,
                    (unsigned long long)v.game->audio.ym_writes,(unsigned long long)v.game->audio.psg_writes,
                    (unsigned long long)v.game->audio.frames_out,(unsigned long long)v.game->audio.nonzero_frames,
                    v.game->audio.device_ok?"ALSA":"none",(unsigned long long)v.game->audio.underruns,
                    (unsigned long long)v.game->audio.overruns);
        zt_r158_game_stop(v.game);free(v.game);v.game=NULL;
    }
end:
    r217_overlay_destroy(v.overlay_worker);v.overlay_worker=NULL;
    zt_r274_hud_free(&v.hd_hud);zt_r275_hud_free(&v.whole_hud);zt_r284_wall_free(&v.title_hd);
    free(v.window3d_cached_rgb);free(v.r265_unfiltered_base);
    free(v.r216_sent);
    if(v.window_image)XDestroyImage(v.window_image);
    if(v.overlay_canvas)XFreePixmap(v.display,v.overlay_canvas);
    if(v.image)XDestroyImage(v.image);
    if(v.frame)free(v.frame);
    if(v.gc)XFreeGC(v.display,v.gc);
    if(v.window)XDestroyWindow(v.display,v.window);
    if(v.display)XCloseDisplay(v.display);
    zt_host_pad_close(&v.joy);
    return error;
}

#else
int zt_port_original_frontend(ZTNativePort *p){(void)p;fprintf(stderr,"X11 unavailable for original front-end\n");return -1;}
int zt_port_character_select_dev(ZTNativePort *p, struct ZTNativeOriginalStartup *state){
    (void)p;(void)state;fprintf(stderr,"X11 not available for character-selection development view\n");return -1;
}
int zt_port_menu_preview(const ZTNativePort *p) {
    (void)p;fprintf(stderr,"X11 not available for VDP preview\n");return -1;
}
int zt_port_gui(const ZTNativePort *p) {
    (void)p;
    fprintf(stderr, "This build has no X11 support. Use --dump-grid.\n");
    return -1;
}
int zt_port_play(ZTNativePort *p) {
    (void)p;
    fprintf(stderr,"This build has no X11 support for --play.\n");
    return -1;
}
#endif
