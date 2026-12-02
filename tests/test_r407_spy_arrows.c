#define _POSIX_C_SOURCE 200809L
#include "../new/multiplayer/zt_mp_spy_x11.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
int main(void){
    Display *d=XOpenDisplay(NULL);assert(d);
    ZtMpSetup s,t;zt_mp_defaults(&s);s.enabled=1;s.humans=4;
    const KeySym arrows[]={XK_Left,XK_Right,XK_Up,XK_Down};
    unsigned char raw[256]={0},gameplay[256];
    for(unsigned i=0;i<4;i++){
        assert(zt_mp_spy_arrow(arrows[i]));
        assert(zt_mp_spy_bind_key(&s,i/2,i%2,(unsigned)arrows[i]));
        KeyCode k=XKeysymToKeycode(d,arrows[i]);assert(k);raw[k]=1;
    }
    assert(!zt_mp_spy_arrow(XK_w)&&!zt_mp_spy_arrow(XK_F12));
    assert(!zt_mp_spy_bind_key(&s,3,0,XK_Left));
    KeyCode w=XKeysymToKeycode(d,XK_w);assert(w);raw[w]=1;
    char path[]="/tmp/zt_r407_XXXXXX";int fd=mkstemp(path);assert(fd>=0);close(fd);
    assert(zt_mp_save(&s,path)&&zt_mp_load(&t,path));unlink(path);assert(!memcmp(&s,&t,sizeof s));
    zt_mp_spy_gameplay_keys(d,&t,raw,gameplay);
    for(unsigned i=0;i<4;i++){KeyCode k=XKeysymToKeycode(d,arrows[i]);assert(raw[k]&&!gameplay[k]);}
    assert(gameplay[w]);
    ZtMpSession m={0};m.setup=t;m.running=1;m.spy[0]=0;m.spy[1]=1;
    ZtMpSpyLatch l={0};unsigned held=raw[XKeysymToKeycode(d,XK_Left)]?1:0;
    assert(zt_mp_spy_input(&m,0,&l,held,0,0,1)&&m.spy[0]==1);
    assert(!zt_mp_spy_input(&m,0,&l,held,0,0,1)&&m.spy[0]==1);
    assert(!zt_mp_spy_input(&m,0,&l,0,0,0,1));
    assert(zt_mp_spy_input(&m,0,&l,2,0,0,1)&&m.spy[0]==0);
    t.humans=1;zt_mp_spy_gameplay_keys(d,&t,raw,gameplay);
    assert(gameplay[XKeysymToKeycode(d,XK_Up)]&&gameplay[XKeysymToKeycode(d,XK_Down)]);
    assert(zt_mp_spy_bind_key(&t,0,0,0));zt_mp_spy_gameplay_keys(d,&t,raw,gameplay);
    assert(gameplay[XKeysymToKeycode(d,XK_Left)]&&!gameplay[XKeysymToKeycode(d,XK_Right)]);
    t.spycam=0;zt_mp_spy_gameplay_keys(d,&t,raw,gameplay);assert(!memcmp(raw,gameplay,256));
    t.spycam=1;t.enabled=0;zt_mp_spy_gameplay_keys(d,&t,raw,gameplay);assert(!memcmp(raw,gameplay,256));
    XCloseDisplay(d);puts("PASS four arrows, config roundtrip, duplicate rejection, camera edges, gameplay priority, inactive player, unbind, disabled spycam");return 0;
}
