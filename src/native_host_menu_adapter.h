#ifndef ZT_NATIVE_HOST_MENU_ADAPTER_H
#define ZT_NATIVE_HOST_MENU_ADAPTER_H
/* Existing X11 F12 menu, for development frontends which have not yet
 * entered the complete shared native gameplay runtime. */
#ifdef ZT_HAVE_X11
#include <X11/Xlib.h>
#include <X11/keysym.h>
#include "native_host_gamepad_r151.h"
#include "native_audio_r164.h"
#include "native_direct_controls_r160.h"
#include "native_host_timing_r156.h"
#include "native_enhancements_r160.h"
#include "native_cheats_r165.h"
/* Original active-high U,D,L,R,B,C,A,Start order. */
static inline uint8_t zt_host_original_key(KeySym k){
    switch(k){
    case XK_Up:case XK_w:case XK_W:return 1;
    case XK_Down:case XK_s:case XK_S:return 2;
    case XK_Left:return 4;
    case XK_Right:return 8;
    case XK_c:case XK_C:return 16;
    case XK_x:case XK_X:return 32;
    case XK_z:case XK_Z:return 64;
    case XK_Return:case XK_KP_Enter:return 128;
    default:return 0;
    }
}
typedef struct ZTHostMenu ZTHostMenu;
typedef unsigned (*ZTHostMenuGetOptions)(void *);
typedef int (*ZTHostMenuSetOptions)(void *,unsigned);
ZTHostMenu *zt_host_menu_create(Display *,Window,GC,ZTAudio *,void *,ZTHostMenuGetOptions,ZTHostMenuSetOptions);
/* Optional profile-specific grant adapter; no retail ROM IDs in the prototype menu. */
typedef int (*ZTHostMenuGrant)(void *,unsigned);
void zt_host_menu_set_grant(ZTHostMenu *,ZTHostMenuGrant);
void zt_host_menu_set_scanner(ZTHostMenu *,unsigned (*)(void *),int (*)(void *));
unsigned zt_host_menu_quick_action(ZTHostMenu *,const unsigned char keys[256]);
void zt_host_menu_destroy(ZTHostMenu *);
int zt_host_menu_open(const ZTHostMenu *);
int zt_host_menu_key_event(ZTHostMenu *,KeySym,int);
void zt_host_menu_focus_lost(ZTHostMenu *);
int zt_host_menu_poll(ZTHostMenu *);
uint8_t zt_host_menu_pad_bits(const ZTHostMenu *);
int zt_host_menu_responsive(const ZTHostMenu *);
void zt_host_menu_settings(const ZTHostMenu *,ZTR156VideoOptions *,ZTR160Enhancements *,ZTR165Cheats *);
int zt_host_menu_take_return(ZTHostMenu *);
uint8_t zt_host_menu_controls(const ZTHostMenu *,const unsigned char keys[256],int gameplay,ZTR160Motion *);
int zt_host_menu_draw(ZTHostMenu *,unsigned,unsigned);
#endif
#endif
