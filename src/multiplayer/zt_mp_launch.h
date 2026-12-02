#ifndef ZT_MP_LAUNCH_H
#define ZT_MP_LAUNCH_H
#include "zt_multiplayer.h"
#ifdef ZT_R401_IN_PROCESS
#include <X11/Xlib.h>
#include <stddef.h>
#include <stdint.h>
/* The game host owns this display, window and presentation resources.
 * A match never creates a second process or top-level window. */
typedef struct {
    Display *display; Window window; Atom wm_protocols,wm_delete;
    void *user;
    int (*present)(void *,const uint32_t *,unsigned,unsigned,unsigned);
    void (*close)(void *,int destroyed);
    int volume,muted,device,expanded;
} ZtMpHost;
int zt_mp_run_host(const uint8_t *,size_t,const ZtMpSetup *,ZtMpHost *);
#else
#ifdef ZT_R400_INTEGRATED
int zt_mp_runtime_main(int argc,char **argv);
#endif
int zt_mp_launch_set_rom(const char *path);
int zt_mp_launch(const ZtMpSetup *setup);
#endif
#endif
