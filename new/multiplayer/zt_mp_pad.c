#define _POSIX_C_SOURCE 200809L
#include "zt_mp_pad.h"
#include <linux/joystick.h>
#include <fcntl.h>
#include <unistd.h>
#include <string.h>
#include <errno.h>
void zt_mp_pad_open(ZtMpPad*p,const char*path){memset(p,0,sizeof *p);p->fd=path&&*path?open(path,O_RDONLY|O_NONBLOCK|O_CLOEXEC):-1;}
void zt_mp_pad_close(ZtMpPad*p){if(p->fd>=0)close(p->fd);memset(p,0,sizeof *p);p->fd=-1;}
void zt_mp_pad_poll(ZtMpPad*p){if(p->fd<0)return;struct js_event e;ssize_t n;while((n=read(p->fd,&e,sizeof e))==(ssize_t)sizeof e){unsigned t=e.type&~JS_EVENT_INIT;if(t==JS_EVENT_AXIS&&e.number<32)p->axis[e.number]=e.value;else if(t==JS_EVENT_BUTTON&&e.number<64){uint64_t b=UINT64_C(1)<<e.number;if(e.value)p->buttons|=b;else p->buttons&=~b;}}if(n>=0||(errno!=EAGAIN&&errno!=EWOULDBLOCK&&errno!=EINTR))zt_mp_pad_close(p);}
uint8_t zt_mp_pad_game(const ZtMpPad*p){if(!p||p->fd<0)return 0;return (p->axis[1]<-19660?1:0)|(p->axis[1]>19660?2:0)|(p->axis[0]<-19660?4:0)|(p->axis[0]>19660?8:0)|(p->buttons&1?16:0)|(p->buttons&2?32:0);}
unsigned zt_mp_pad_token(const ZtMpPad*p,int token){if(!p||p->fd<0)return 0;if(token>=0)return token<64?(unsigned)((p->buttons>>token)&1):0;if(token< -33||token== -1)return 0;unsigned n=(unsigned)(-token-2);return (n&1)?p->axis[n/2]>=19660:p->axis[n/2]<=-19660;}
