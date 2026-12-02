/* Test-only Xlib interposer. Never linked into the game. */
#define _GNU_SOURCE
#include <X11/Xlib.h>
#include <dlfcn.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
int XPending(Display *d){
    int (*real_pending)(Display *)=dlsym(RTLD_NEXT,"XPending");
    const char *trigger=getenv("ZT_TEST_EXIT_TRIGGER"),*mode=getenv("ZT_TEST_EXIT_MODE");
    if(trigger&&mode&&access(trigger,F_OK)==0){
        (void)unlink(trigger);
        const char msg[]="R339_TEST: instant exit stderr marker\n";
        (void)write(2,msg,sizeof msg-1);
        if(!strcmp(mode,"zero"))_exit(0);
        if(!strcmp(mode,"protocol")){XDestroyWindow(d,0);XSync(d,False);}
        _exit(73);
    }
    return real_pending(d);
}
