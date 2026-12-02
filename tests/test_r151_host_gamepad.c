#define _POSIX_C_SOURCE 200809L
#include "native_host_gamepad_r151.h"
#include <assert.h>
#include <fcntl.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#ifdef __linux__
#include <linux/joystick.h>
#else
#define JS_EVENT_BUTTON 1
#define JS_EVENT_AXIS 2
#endif

static void test_binding_semantics(void) {
    ZTHostGamepadR151 pad;
    char name[128];int token;
    zt_host_pad_init(&pad);
    assert(pad.fd==-1 && pad.enabled);
    assert(pad.binding[ZT_PAD_UP]==-4 && pad.binding[ZT_PAD_DOWN]==-5);
    assert(pad.binding[ZT_PAD_LEFT]==-2 && pad.binding[ZT_PAD_RIGHT]==-3);
    assert(pad.binding[ZT_PAD_START]==7);
    pad.fd=9999;pad.axis_count=3;pad.button_count=12;
    pad.axes[0]=-19660;pad.axes[1]=19660;
    pad.buttons[0]=1;pad.buttons[7]=1;
    assert(zt_host_pad_bits(&pad)==((1u<<ZT_PAD_DOWN)|(1u<<ZT_PAD_LEFT)|
                  (1u<<ZT_PAD_B)|(1u<<ZT_PAD_START)));
    assert(zt_host_pad_binding_down(-2,&pad));
    assert(!zt_host_pad_binding_down(-3,&pad));
    assert(!zt_host_pad_binding_down(INT_MIN,&pad));
    assert(!zt_host_pad_binding_down(INT_MAX,&pad));
    assert(!zt_host_pad_binding_down(-30,&pad));
    assert(!zt_host_pad_binding_down(-1,&pad));
    assert(zt_host_pad_binding_name(-4,name,sizeof(name))>0);
    assert(!strcmp(name,"Axis 1 -"));
    pad.prev_axes[0]=0;
    assert(zt_host_pad_capture(&pad,&token) && token==0); /* button first */
    pad.prev_buttons[0]=pad.buttons[0];
    pad.prev_buttons[7]=pad.buttons[7];
    assert(zt_host_pad_capture(&pad,&token)&&token==-2);
    pad.axes[0]=-19659;
    pad.prev_axes[1]=pad.axes[1];
    assert(!zt_host_pad_capture(&pad,&token));
    pad.fd=-1;
}
static void test_short_press_and_config(void) {
    ZTHostGamepadR151 pad,reloaded;
    char path[150]; FILE *f;
    zt_host_pad_init(&pad);pad.fd=9999;pad.axis_count=2;pad.button_count=16;
    zt_host_pad_event(&pad,JS_EVENT_BUTTON|0x80u,0,1);
    zt_host_pad_event(&pad,JS_EVENT_BUTTON,0,0);
    assert(zt_host_pad_bits(&pad)&(1u<<ZT_PAD_B));
    {int t=-1;assert(zt_host_pad_capture(&pad,&t)&&t==0);}
    pad.tap_buttons[0]=0;
    assert(!(zt_host_pad_bits(&pad)&(1u<<ZT_PAD_B)));
    pad.binding[ZT_PAD_UP]=-8;
    pad.binding[ZT_PAD_B]=-1;
    pad.fd=-1;
    (void)snprintf(path,sizeof(path),"/tmp/zt_r151_test_%lu.cfg",(unsigned long)getpid());
    assert(zt_host_pad_save(&pad,path)==0);
    zt_host_pad_init(&reloaded);
    assert(zt_host_pad_load(&reloaded,path)==0);
    assert(reloaded.binding[ZT_PAD_UP]==-8);
    assert(reloaded.binding[ZT_PAD_B]==-1);
    f=fopen(path,"a");assert(f);
    assert(fputs("bind0=-2147483648\nbind1=2147483648\n"
                 "bind5=bogus\nbind2=2147483647\nbind3=-34\n",f)>0);
    assert(fclose(f)==0);
    assert(zt_host_pad_load(&reloaded,path)==0);
    assert(reloaded.binding[ZT_PAD_UP]==-8);
    assert(reloaded.binding[ZT_PAD_DOWN]==-5);
    assert(reloaded.binding[ZT_PAD_LEFT]==-2);
    assert(reloaded.binding[ZT_PAD_RIGHT]==-3);
    assert(remove(path)==0);
}
#ifdef __linux__
static void test_linux_fd_stream_poll_disconnect(void) {
    int fds[2];
    ZTHostGamepadR151 pad;
    struct js_event ev;
    assert(pipe(fds)==0);
    assert(fcntl(fds[0],F_SETFL,O_NONBLOCK)==0);
    zt_host_pad_init(&pad);
    pad.fd=fds[0];pad.axis_count=2;pad.button_count=16;
    memset(&ev,0,sizeof(ev));
    ev.type=JS_EVENT_BUTTON;ev.number=0;ev.value=1;
    assert(write(fds[1],&ev,sizeof(ev))==(ssize_t)sizeof(ev));
    ev.value=0;
    assert(write(fds[1],&ev,sizeof(ev))==(ssize_t)sizeof(ev));
    zt_host_pad_poll(&pad);
    assert(zt_host_pad_bits(&pad)&(1u<<ZT_PAD_B));
    assert(pad.buttons[0]==0 && pad.tap_buttons[0]==1);
    zt_host_pad_poll(&pad);
    assert(!(zt_host_pad_bits(&pad)&(1u<<ZT_PAD_B)));
    ev.type=JS_EVENT_AXIS;ev.number=1;ev.value=-19660;
    assert(write(fds[1],&ev,sizeof(ev))==(ssize_t)sizeof(ev));
    zt_host_pad_poll(&pad);
    assert(zt_host_pad_bits(&pad)&(1u<<ZT_PAD_UP));
    ev.type=JS_EVENT_AXIS;ev.number=1;ev.value=-19659;
    assert(write(fds[1],&ev,sizeof(ev))==(ssize_t)sizeof(ev));
    zt_host_pad_poll(&pad);
    assert(!(zt_host_pad_bits(&pad)&(1u<<ZT_PAD_UP)));
    close(fds[1]);
    zt_host_pad_poll(&pad);
    assert(pad.fd==-1 && pad.axis_count==0 && pad.button_count==0);
    assert(zt_host_pad_bits(&pad)==0u);
}
#endif
int main(void) {
    test_binding_semantics();
    test_short_press_and_config();
#ifdef __linux__
    test_linux_fd_stream_poll_disconnect();
#endif
    puts("R151 AVP-derived token / capture / persistence: PASS");
    return 0;
}
