#define _POSIX_C_SOURCE 200809L
#include <X11/Xlib.h>
#include <X11/keysym.h>
#include <time.h>
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
int main(void){
    Display *d=XOpenDisplay(NULL);
    Window root,parent,*children=NULL,target=0;
    unsigned n=0;
    if(!d)return 2;
    root=DefaultRootWindow(d);
    if(!XQueryTree(d,root,&root,&parent,&children,&n))return 3;
    for(unsigned i=0;i<n;++i){
        char *title=NULL;
        if(XFetchName(d,children[i],&title)&&title){
            if(strstr(title,"Zero Tolerance R136 - native movement"))target=children[i];
            XFree(title);
        }
        if(target)break;
    }
    if(children)XFree(children);
    if(!target){XCloseDisplay(d);return 4;}
    {
        XEvent key;struct timespec pause={0,350000000L};
        memset(&key,0,sizeof(key));
        key.xkey.type=KeyPress;
        key.xkey.display=d;key.xkey.window=target;
        key.xkey.root=DefaultRootWindow(d);key.xkey.same_screen=True;
        key.xkey.keycode=XKeysymToKeycode(d,XK_w);
        if(!XSendEvent(d,target,False,KeyPressMask,&key))return 6;
        XFlush(d);
        (void)nanosleep(&pause,NULL);
        key.xkey.type=KeyRelease;
        if(!XSendEvent(d,target,False,KeyReleaseMask,&key))return 7;
        XFlush(d);
        XEvent e;memset(&e,0,sizeof(e));
        e.xclient.type=ClientMessage;
        e.xclient.window=target;
        e.xclient.message_type=XInternAtom(d,"WM_PROTOCOLS",False);
        e.xclient.format=32;
        e.xclient.data.l[0]=(long)XInternAtom(d,"WM_DELETE_WINDOW",False);
        e.xclient.data.l[1]=CurrentTime;
        if(!XSendEvent(d,target,False,NoEventMask,&e)){XCloseDisplay(d);return 5;}
        XFlush(d);
    }
    XCloseDisplay(d);return 0;
}
