/* Exercise the real GUI upload helper with an actual X server. */
#include "../src/gui_x11.c"
#include <assert.h>
int main(void){
    ZTR147CharacterView v={0};v.display=XOpenDisplay(NULL);assert(v.display);
    int scr=DefaultScreen(v.display);unsigned w=1648,h=880;
    v.window=XCreateSimpleWindow(v.display,RootWindow(v.display,scr),0,0,w,h,0,0,0);
    v.gc=XCreateGC(v.display,v.window,0,NULL);XMapWindow(v.display,v.window);XSync(v.display,False);
    XImage *im=XCreateImage(v.display,DefaultVisual(v.display,scr),(unsigned)DefaultDepth(v.display,scr),ZPixmap,0,NULL,w,h,32,0);assert(im&&im->bits_per_pixel==32);
    im->data=calloc((size_t)im->bytes_per_line,h);assert(im->data);
    for(unsigned y=0;y<h;y++)for(unsigned x=0;x<w;x++)XPutPixel(im,x,y,0x00556677u);
    v.dirty=1;r216_upload(&v,im,w,h);v.dirty=0;
    assert(v.r216_upload_pixels==(uint64_t)w*h);
    r216_upload(&v,im,w,h);assert(v.r216_upload_skips==1);
    for(unsigned y=200;y<500;y++)for(unsigned x=320;x<1320;x++)XPutPixel(im,x,y,0x00112233u);
    r216_upload(&v,im,w,h);assert(v.r216_upload_pixels==(uint64_t)w*h+300000u);
    XSync(v.display,False);XImage *check=XGetImage(v.display,v.window,0,0,w,h,AllPlanes,ZPixmap);assert(check);
    for(unsigned y=0;y<h;y++)for(unsigned x=0;x<w;x++)assert(XGetPixel(im,x,y)==XGetPixel(check,x,y));
    XDestroyImage(check);XClearWindow(v.display,v.window);v.dirty=1;r216_upload(&v,im,w,h);XSync(v.display,False);
    check=XGetImage(v.display,v.window,0,0,w,h,AllPlanes,ZPixmap);assert(check);
    for(unsigned y=0;y<h;y++)for(unsigned x=0;x<w;x++)assert(XGetPixel(im,x,y)==XGetPixel(check,x,y));
    assert(v.r216_upload_pixels==2u*(uint64_t)w*h+300000u);
    printf("PASS R216 X11 upload: full=%u partial=300000 identical=0 forced repaint=%u; actual drawable pixels match\n",w*h,w*h);
    XDestroyImage(check);XDestroyImage(im);free(v.r216_sent);XFreeGC(v.display,v.gc);XDestroyWindow(v.display,v.window);XCloseDisplay(v.display);return 0;
}
