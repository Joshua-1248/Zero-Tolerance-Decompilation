#include "../new/multiplayer/zt_mp_pad.h"
#include <linux/joystick.h>
#include <assert.h>
#include <unistd.h>
#include <fcntl.h>
#include <stdio.h>
static void event(int fd,unsigned type,unsigned n,int v){struct js_event e={.type=type,.number=n,.value=v};assert(write(fd,&e,sizeof e)==sizeof e);}
int main(void){ZtMpPad pads[4];int fds[4][2];for(unsigned i=0;i<4;i++){assert(!pipe(fds[i]));assert(!fcntl(fds[i][0],F_SETFL,O_NONBLOCK));zt_mp_pad_open(&pads[i],NULL);pads[i].fd=fds[i][0];}
 for(unsigned i=0;i<4;i++){event(fds[i][1],JS_EVENT_AXIS|JS_EVENT_INIT,0,(i&1)?-25000:25000);event(fds[i][1],JS_EVENT_AXIS,1,(i&2)?25000:-25000);event(fds[i][1],JS_EVENT_BUTTON,i,1);}
 for(unsigned i=0;i<4;i++){zt_mp_pad_poll(&pads[i]);assert(zt_mp_pad_game(&pads[i])==((i&1?4:8)|(i&2?2:1)|(i==0?16:0)|(i==1?32:0)));for(unsigned j=0;j<4;j++)assert(zt_mp_pad_token(&pads[i],(int)j)==(i==j));assert(zt_mp_pad_token(&pads[i],i&1?-2:-3));assert(!zt_mp_pad_token(&pads[i],-1));assert(!zt_mp_pad_token(&pads[i],64));assert(!zt_mp_pad_token(&pads[i],-34));}
 event(fds[2][1],JS_EVENT_BUTTON,2,0);zt_mp_pad_poll(&pads[2]);assert(!zt_mp_pad_token(&pads[2],2));close(fds[1][1]);zt_mp_pad_poll(&pads[1]);assert(pads[1].fd==-1&&!zt_mp_pad_game(&pads[1]));assert(zt_mp_pad_game(&pads[0])==(1|8|16));
 for(unsigned i=0;i<4;i++){zt_mp_pad_close(&pads[i]);if(i!=1)close(fds[i][1]);}puts("PASS 4 independent Linux joystick streams, signed axis tokens, button release, disconnect isolation");}
