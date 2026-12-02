/* Compare the pre-R550 presentation with the persistent full-window image.
 * Same ROM state, real X server readback, including letterbox and resize. */
#define _POSIX_C_SOURCE 200809L
#define main turn_fixture_main
#include "test_r550_turn_stress.c"
#undef main
#define bzt_frontend_run_window r550_test_private_window
#include "../src/bzt/bzt_frontend_x11.c"
#undef bzt_frontend_run_window
static int old_draw(Display*d,Window w,GC gc,BZTFrontend*f,unsigned width,unsigned height){
 int screen=DefaultScreen(d);uint32_t pixels[320*224];if(zt_native_menu_vdp_frame(&f->vdp,pixels,320,320,224))return -1;
 if(!width||!height||width>8192||height>8192)return -1;
 unsigned vw=width,vh=height;if((uint64_t)width*224>(uint64_t)height*320)vw=height*320/224;else vh=width*224/320;if(!vw||!vh)return -1;
 XImage*im=XCreateImage(d,DefaultVisual(d,screen),(unsigned)DefaultDepth(d,screen),ZPixmap,0,NULL,vw,vh,32,0);if(!im)return -1;
 im->data=calloc((size_t)im->bytes_per_line,vh);if(!im->data){XDestroyImage(im);return -1;}
 for(unsigned y=0;y<vh;y++)for(unsigned x=0;x<vw;x++){uint32_t c=pixels[(y*224/vh)*320+x*320/vw];unsigned long v=channel((c>>16)&255,im->red_mask)|channel((c>>8)&255,im->green_mask)|channel(c&255,im->blue_mask);XPutPixel(im,x,y,v);}
 XSetForeground(d,gc,BlackPixel(d,screen));XFillRectangle(d,w,gc,0,0,width,height);XPutImage(d,w,gc,im,0,0,(int)((width-vw)/2),(int)((height-vh)/2),vw,vh);XDestroyImage(im);XFlush(d);return 0;
}

int main(int argc,char**argv){assert(argc==2);Display*d=XOpenDisplay(NULL);assert(d);int screen=DefaultScreen(d);BZTFrontend*f=cold(argv[1],0);assert(complete(f,0));BZTPresent present={0};Window w=XCreateSimpleWindow(d,RootWindow(d,screen),0,0,640,448,0,0,0);GC gc=XCreateGC(d,w,0,NULL);XMapWindow(d,w);XSync(d,False);
 for(unsigned i=0;i<3;i++){
 unsigned width=i==0?640:i==1?1920:1000,height=i==0?448:i==1?1080:720;XResizeWindow(d,w,width,height);XSync(d,False);
 assert(!old_draw(d,w,gc,f,width,height));XSync(d,False);XImage*a=XGetImage(d,w,0,0,width,height,AllPlanes,ZPixmap);assert(a);
 assert(!draw(d,w,gc,f,width,height,&present));XSync(d,False);XImage*b=XGetImage(d,w,0,0,width,height,AllPlanes,ZPixmap);assert(b);
 for(unsigned y=0;y<height;y++){for(unsigned x=0;x<width;x++)assert(XGetPixel(a,x,y)==XGetPixel(b,x,y));}XDestroyImage(a);XDestroyImage(b);
 uint64_t t=now();for(unsigned k=0;k<12;k++){assert(!old_draw(d,w,gc,f,width,height));XSync(d,False);}double before=(now()-t)/12000000.0;
 XImage*keep=present.image;t=now();for(unsigned k=0;k<12;k++){assert(!draw(d,w,gc,f,width,height,&present));XSync(d,False);assert(present.image==keep);}double after=(now()-t)/12000000.0;
 printf("PASS %ux%u identical pixels, reuse; mean old=%.3f ms new=%.3f ms\n",width,height,before,after);
 }
 present_free(&present);XFreeGC(d,gc);XDestroyWindow(d,w);XCloseDisplay(d);bzt_frontend_close(f);free(f);return 0;
}
