#define _POSIX_C_SOURCE 200809L
#include "zt_campaign_select.h"
#include "../../src/bzt/bzt_native.h"
#include "native_host_gamepad_r151.h"
#include <stdio.h>
#include <string.h>
#ifdef ZT_HAVE_X11
#include <X11/Xlib.h>
#include <X11/keysym.h>
#include <X11/Xutil.h>
#include <time.h>
static void line(Display*d,Window w,GC gc,int x,int y,const char*s){XDrawString(d,w,gc,x,y,s,(int)strlen(s));}
static void draw(Display*d,Window w,GC gc,int selected,const char *status,int width,int height){
 int x=(width-480)/2,y=(height-245)/2;
 if(x<12)x=12;
 if(y<12)y=12;
 XSetForeground(d,gc,BlackPixel(d,DefaultScreen(d)));XFillRectangle(d,w,gc,0,0,(unsigned)width,(unsigned)height);
 XSetForeground(d,gc,WhitePixel(d,DefaultScreen(d)));line(d,w,gc,x,y+20,"SELECT CAMPAIGN");
 const char *names[]={"Zero Tolerance","Beyond Zero Tolerance"};
 for(int i=0;i<2;i++){
 int top=y+44+i*64;XSetForeground(d,gc,WhitePixel(d,DefaultScreen(d)));
 if(selected==i){XFillRectangle(d,w,gc,x,top,480,46);XSetForeground(d,gc,BlackPixel(d,DefaultScreen(d)));}
 else XDrawRectangle(d,w,gc,x,top,480,46);
 line(d,w,gc,x+18,top+27,names[i]);}
 XSetForeground(d,gc,WhitePixel(d,DefaultScreen(d)));line(d,w,gc,x,y+190,"Up / Down  |  Enter / Start  |  Esc to exit");
 if(status&&*status){
 const char *tail=strstr(status,". Native gameplay");
 if(tail){char first[256];size_t n=(size_t)(tail-status)+1;if(n>=sizeof first)n=sizeof first-1;memcpy(first,status,n);first[n]=0;line(d,w,gc,x,y+215,first);line(d,w,gc,x,y+232,tail+2);}
 else line(d,w,gc,x,y+221,status);
 }
 XFlush(d);
}
int zt_campaign_select(void){
 Display*d=XOpenDisplay(NULL);if(!d)return -1;
 int scr=DefaultScreen(d),width=640,height=340,selected=0,result=0,done=0;
 char path[4096],status[256]=""; const BZTProfile *bzt=bzt_find_rom(path,sizeof path);
 Window w=XCreateSimpleWindow(d,RootWindow(d,scr),0,0,(unsigned)width,(unsigned)height,0,WhitePixel(d,scr),BlackPixel(d,scr));
 XSizeHints hints={0};hints.flags=PMinSize;hints.min_width=520;hints.min_height=280;XSetWMNormalHints(d,w,&hints);
 GC gc=XCreateGC(d,w,0,NULL);XStoreName(d,w,"Zero Tolerance - Select Campaign");
 Atom wmdelete=XInternAtom(d,"WM_DELETE_WINDOW",False);XSetWMProtocols(d,w,&wmdelete,1);
 XSelectInput(d,w,ExposureMask|KeyPressMask|ButtonPressMask|StructureNotifyMask);XMapWindow(d,w);
 ZTHostGamepadR151 pad;zt_host_pad_init(&pad);zt_host_pad_load(&pad,"zt_controls.cfg");zt_host_pad_scan(&pad);uint8_t prev=zt_host_pad_bits(&pad);
 while(!done){int accept=0,redraw=0;
 while(XPending(d)){XEvent e;XNextEvent(d,&e);
 if(e.type==ClientMessage&&(Atom)e.xclient.data.l[0]==wmdelete){done=1;break;}
 if(e.type==DestroyNotify){done=1;w=0;break;}
 if(e.type==ConfigureNotify){width=e.xconfigure.width;height=e.xconfigure.height;redraw=1;}
 if(e.type==Expose)redraw=1;
 if(e.type==KeyPress){KeySym k=XLookupKeysym(&e.xkey,0);if(k==XK_Escape){done=1;break;}if(k==XK_Up||k==XK_Down||k==XK_Tab){selected=1-selected;status[0]=0;redraw=1;}if(k==XK_Return||k==XK_KP_Enter)accept=1;}
 if(e.type==ButtonPress&&e.xbutton.button==Button1){int x=(width-480)/2,y=(height-245)/2;if(x<12)x=12;if(y<12)y=12;for(int i=0;i<2;i++)if(e.xbutton.x>=x&&e.xbutton.x<x+480&&e.xbutton.y>=y+44+i*64&&e.xbutton.y<y+90+i*64){selected=i;accept=1;}}
 }
 if(done)break;
 zt_host_pad_poll(&pad);uint8_t bits=zt_host_pad_bits(&pad),edge=(uint8_t)(bits&~prev);prev=bits;
 if(edge&3u){selected=1-selected;status[0]=0;redraw=1;}if(edge&0x80u)accept=1;
 if(accept){if(selected==0){result=1;done=1;}else{if(bzt){result=2;done=1;}else snprintf(status,sizeof status,"Beyond ROM not found; place the prototype beside the executable.");redraw=1;}}
 if(redraw&&!done)draw(d,w,gc,selected,status,width,height);
 struct timespec delay={0,10000000};nanosleep(&delay,NULL);
 }
 zt_host_pad_close(&pad);XFreeGC(d,gc);if(w)XDestroyWindow(d,w);XCloseDisplay(d);return result;
}
#else
int zt_campaign_select(void){return -1;}
#endif
