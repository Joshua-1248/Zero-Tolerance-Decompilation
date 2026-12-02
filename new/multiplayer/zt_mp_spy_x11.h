#ifndef ZT_MP_SPY_X11_H
#define ZT_MP_SPY_X11_H
#include "zt_multiplayer.h"
#include <X11/Xlib.h>
#include <X11/keysym.h>
#include <string.h>
/* Explicitly assigned arrows are camera controls during an enabled match.
 * The saved movement profiles are never rewritten. */
static inline int zt_mp_spy_arrow(KeySym key){
    return key==XK_Left||key==XK_Right||key==XK_Up||key==XK_Down;
}
static inline void zt_mp_spy_gameplay_keys(Display *d,const ZtMpSetup *s,
                                            const unsigned char raw[256],unsigned char gameplay[256]){
    memcpy(gameplay,raw,256);
    if(!s->enabled||!s->spycam)return;
    for(unsigned i=0;i<s->humans&&i<ZT_MP_HUMANS;i++)for(unsigned a=0;a<ZT_MP_SPY_ACTIONS;a++){
        KeySym key=s->spy_key[i][a];
        if(zt_mp_spy_arrow(key)){
            KeyCode code=XKeysymToKeycode(d,key);
            if(code)gameplay[code]=0;
        }
    }
}
#endif
