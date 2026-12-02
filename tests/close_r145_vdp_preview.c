#include <X11/Xlib.h>
#include <stdio.h>
#include <string.h>
int main(void){
    Display*d=XOpenDisplay(NULL);
    Window root,parent,*children=NULL,w=0;
    unsigned count=0;
    if(!d)return 2;
    root=DefaultRootWindow(d);
    if(!XQueryTree(d,root,&root,&parent,&children,&count)){XCloseDisplay(d);return 3;}
    for(unsigned i=0;i<count;i++){
        char*name=NULL;
        if(XFetchName(d,children[i],&name)&&name){
            if(strstr(name,"Zero Tolerance - original ROM menu VDP snapshot"))w=children[i];
            XFree(name);
        }
        if(w)break;
    }
    if(children)XFree(children);
    if(!w){XCloseDisplay(d);return 4;}
    XEvent e;
    memset(&e,0,sizeof(e));
    e.xclient.type=ClientMessage;
    e.xclient.window=w;
    e.xclient.message_type=XInternAtom(d,"WM_PROTOCOLS",False);
    e.xclient.format=32;
    e.xclient.data.l[0]=(long)XInternAtom(d,"WM_DELETE_WINDOW",False);
    e.xclient.data.l[1]=CurrentTime;
    if(!XSendEvent(d,w,False,NoEventMask,&e)){XCloseDisplay(d);return 5;}
    XFlush(d);
    XCloseDisplay(d);
    puts("PASS R145 native X11 original-ROM VDP preview opened and closed");
    return 0;
}
