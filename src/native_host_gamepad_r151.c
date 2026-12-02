#define _POSIX_C_SOURCE 200809L
#include "native_host_gamepad_r151.h"
#include <errno.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#ifdef __linux__
#include <fcntl.h>
#include <linux/joystick.h>
#include <sys/ioctl.h>
#include <unistd.h>
#endif

static int axis_down(int token,const int16_t *axes,int count) {
    int64_t n=-(int64_t)token-2,axis;
    if(token>=-1 || !axes || n<0)return 0;
    axis=n/2;
    if(axis>=count || axis>=ZT_HOST_PAD_AXES)return 0;
    return (n&1) ? axes[axis]>=19660 : axes[axis]<=-19660;
}
static int pad_down(int token,const int16_t *axes,int count,
                    const unsigned char *buttons,int button_count) {
    if(token>=0)return buttons && token<button_count && buttons[token]!=0;
    return axis_down(token,axes,count);
}
void zt_host_pad_init(ZTHostGamepadR151 *p) {
    static const int defaults[ZT_HOST_PAD_ACTIONS]={-4,-5,-2,-3,0,1,2,7};
    if(!p)return;
    memset(p,0,sizeof(*p));p->fd=-1;p->enabled=1;
    memcpy(p->binding,defaults,sizeof(defaults));
}
void zt_host_pad_close(ZTHostGamepadR151 *p) {
    if(!p)return;
#ifdef __linux__
    if(p->fd>=0)close(p->fd);
#endif
    p->fd=-1;p->axis_count=0;p->button_count=0;
    memset(p->axes,0,sizeof(p->axes));
    memset(p->prev_axes,0,sizeof(p->prev_axes));
    memset(p->buttons,0,sizeof(p->buttons));
    memset(p->prev_buttons,0,sizeof(p->prev_buttons));
    memset(p->tap_buttons,0,sizeof(p->tap_buttons));
}
int zt_host_pad_scan(ZTHostGamepadR151 *p) {
    if(!p || !p->enabled)return 0;
#ifdef __linux__
    if(p->fd>=0)return 1;
    for(unsigned i=0;i<16u;i++){
        char path[64];unsigned char axes=0,buttons=0;
        int fd;
        if(p->path[0]){
            if(i)break;
            (void)snprintf(path,sizeof(path),"%s",p->path);
        }else (void)snprintf(path,sizeof(path),"/dev/input/js%u",i);
        fd=open(path,O_RDONLY|O_NONBLOCK);
        if(fd<0)continue;
        p->fd=fd;
        (void)ioctl(fd,JSIOCGAXES,&axes);
        (void)ioctl(fd,JSIOCGBUTTONS,&buttons);
        p->axis_count=axes>ZT_HOST_PAD_AXES?ZT_HOST_PAD_AXES:axes;
        p->button_count=buttons>ZT_HOST_PAD_BUTTONS?ZT_HOST_PAD_BUTTONS:buttons;
        if(ioctl(fd,JSIOCGNAME(sizeof(p->name)),p->name)<0)
            (void)snprintf(p->name,sizeof(p->name),"Linux joystick");
        p->name[sizeof(p->name)-1u]='\0';
        (void)snprintf(p->path,sizeof(p->path),"%s",path);
        p->retry_frames=0u;
        return 1;
    }
#else
    (void)p;
#endif
    return 0;
}
/* AVP-style explicit controller selection. Unlike automatic scanning,
 * cycling skips disconnected joystick paths and persists the chosen path. */
int zt_host_pad_cycle(ZTHostGamepadR151 *p,int direction) {
    if(!p || !p->enabled || !direction)return 0;
#ifdef __linux__
    char paths[16][64];
    int found=-1,selected,count=0;
    for(int i=0;i<16;i++){
        int fd;
        char path[64];
        (void)snprintf(path,sizeof(path),"/dev/input/js%d",i);
        fd=open(path,O_RDONLY|O_NONBLOCK);
        if(fd<0)continue;
        close(fd);
        (void)snprintf(paths[count],sizeof(paths[count]),"%s",path);
        if(!strcmp(path,p->path))found=count;
        count++;
    }
    if(!count)return 0;
    selected=found<0?(direction>0?0:count-1):
             (found+(direction>0?1:count-1))%count;
    zt_host_pad_close(p);
    memcpy(p->path,paths[selected],sizeof(p->path));
    return zt_host_pad_scan(p);
#else
    (void)direction;
    return 0;
#endif
}
void zt_host_pad_event(ZTHostGamepadR151 *p,unsigned type,
                       unsigned number,int16_t value) {
    if(!p)return;
#ifdef __linux__
    type&=~(unsigned)JS_EVENT_INIT;
    if(type==JS_EVENT_BUTTON && number<ZT_HOST_PAD_BUTTONS){
        unsigned char down=(unsigned char)(value!=0);
        if(down&&!p->buttons[number])p->tap_buttons[number]=1u;
        p->buttons[number]=down;
    }else if(type==JS_EVENT_AXIS && number<ZT_HOST_PAD_AXES)
        p->axes[number]=value;
#else
    (void)type;(void)number;(void)value;
#endif
}
void zt_host_pad_poll(ZTHostGamepadR151 *p) {
    if(!p)return;
    memcpy(p->prev_axes,p->axes,sizeof(p->axes));
    memcpy(p->prev_buttons,p->buttons,sizeof(p->buttons));
    memset(p->tap_buttons,0,sizeof(p->tap_buttons));
    if(!p->enabled){if(p->fd>=0)zt_host_pad_close(p);return;}
#ifdef __linux__
    if(p->fd<0){if(p->retry_frames++<120u)return;p->retry_frames=0u;
       if(!zt_host_pad_scan(p))return;}
    for(unsigned count=0u;count<256u;count++){
        struct js_event event;
        ssize_t n=read(p->fd,&event,sizeof(event));
        if(n==(ssize_t)sizeof(event)){
            zt_host_pad_event(p,event.type,event.number,event.value);
            continue;
        }
        if(n<0 && (errno==EAGAIN || errno==EWOULDBLOCK))break;
        if(n<0 && errno==EINTR)continue;
        zt_host_pad_close(p);break; /* unplugged, EOF or malformed read */
    }
#endif
}
int zt_host_pad_binding_down(int token,const ZTHostGamepadR151 *p) {
    if(!p)return 0;
    return pad_down(token,p->axes,p->axis_count,p->buttons,p->button_count);
}
uint8_t zt_host_pad_bits(const ZTHostGamepadR151 *p) {
    uint8_t bits=0u;
    if(!p || !p->enabled || p->fd<0)return 0u;
    for(unsigned i=0;i<ZT_HOST_PAD_ACTIONS;i++){
        int t=p->binding[i],down=zt_host_pad_binding_down(t,p);
        if(t>=0 && t<ZT_HOST_PAD_BUTTONS && p->tap_buttons[t])down=1;
        if(down)bits|=(uint8_t)(1u<<i);
    }
    return bits;
}
int zt_host_pad_capture(const ZTHostGamepadR151 *p,int *token) {
    if(!p || !token || p->fd<0)return 0;
    for(int b=0;b<p->button_count;b++)
        if((p->buttons[b] && !p->prev_buttons[b]) || p->tap_buttons[b]){
            *token=b;return 1;
        }
    for(int a=0;a<p->axis_count;a++){
        if(p->axes[a]>=19660 && p->prev_axes[a]<19660){
            *token=-3-2*a;return 1;
        }
        if(p->axes[a]<=-19660 && p->prev_axes[a]>-19660){
            *token=-2-2*a;return 1;
        }
    }
    return 0;
}
const char *zt_host_pad_action_name(unsigned action) {
    static const char *names[]={"Up / forward","Down / back","Left / turn left",
       "Right / turn right","Genesis B","Genesis C","Genesis A","Genesis Start"};
    return action<ZT_HOST_PAD_ACTIONS?names[action]:"Invalid";
}
int zt_host_pad_binding_name(int token,char *buffer,size_t capacity) {
    int64_t n=-(int64_t)token-2;
    if(!buffer || !capacity)return -1;
    if(token==-1)return snprintf(buffer,capacity,"Unbound");
    if(token>=0)return snprintf(buffer,capacity,"Button %d",token);
    return snprintf(buffer,capacity,"Axis %lld %c",(long long)(n/2),(n&1)?'+':'-');
}
int zt_host_pad_load(ZTHostGamepadR151 *p,const char *path) {
    char line[128];FILE *f;
    if(!p || !path)return -1;
    f=fopen(path,"r");if(!f)return -1;
    while(fgets(line,sizeof(line),f)){
        char *end;long val;unsigned item;
        if(sscanf(line,"bind%u=",&item)==1 && item<ZT_HOST_PAD_ACTIONS){
            char *eq=strchr(line,'=');if(!eq)continue;
            errno=0;val=strtol(eq+1,&end,10);
            if(errno || end==eq+1 || (*end!='\n' && *end!='\0') ||
               val<INT_MIN || val>INT_MAX)continue;
            /* Bound invalid tokens are harmless but avoid persistently
             * interpreting an absurd axis index from edited config. */
            if((val>=-1 && val<ZT_HOST_PAD_BUTTONS) ||
               (val<=-2 && val>=-(2*ZT_HOST_PAD_AXES+1)))
                p->binding[item]=(int)val;
        }else if(!strncmp(line,"enabled=",8)){
            p->enabled=(line[8]=='1');
        }else if(!strncmp(line,"device=",7)){
            size_t n=strcspn(line+7,"\r\n");
            if(n<sizeof(p->path)){
                memcpy(p->path,line+7,n);p->path[n]='\0';
            }
        }
    }
    fclose(f);return 0;
}
int zt_host_pad_save(const ZTHostGamepadR151 *p,const char *path) {
    FILE *f;
    if(!p || !path)return -1;
    f=fopen(path,"w");if(!f)return -1;
    if(fprintf(f,"# Zero Tolerance host gamepad bindings, AVP axis token scheme\n"
                 "enabled=%d\ndevice=%s\n",p->enabled,p->path)<0){fclose(f);return -1;}
    for(unsigned i=0;i<ZT_HOST_PAD_ACTIONS;i++){
        if(fprintf(f,"bind%u=%d\n",i,p->binding[i])<0){fclose(f);return -1;}
    }
    return fclose(f)==0?0:-1;
}
