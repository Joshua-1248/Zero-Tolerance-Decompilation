#define _POSIX_C_SOURCE 200809L
/* Standalone saved-floor preview, NOT the production multiplayer menu. */
#include "zt_mp_lifecycle.h"
#include "zt_mp_launch.h"
#include "zt_mp_hud.h"
#include "zt_mp_live_audio.h"
#include "zt_mp_pad.h"
#include "zt_mp_boot.h"
#include "zt_mp_spawn.h"
#include "../../src/native_quicksave_r320.h"
#include <X11/Xlib.h>
#include <X11/Xutil.h>
#include <X11/keysym.h>
#include <openssl/sha.h>
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#define RAM 65536u
#define GRID 0x7cd6u
#define MAXW 640u
#define MAXH 448u
typedef struct {
    ZtMpArmedDriver driver; /* armed coordinator casts the user pointer */
    int expanded;
    ZTR158Game *source,*templates[5]; unsigned level,floor; uint8_t used[1024];
    uint32_t pixels[4][320*224]; int zoom[4]; const ZtMpSession *session;
} Preview;
static unsigned word(const uint8_t*r,unsigned a){return 256u*r[a]+r[a+1];}
static void put(uint8_t*r,unsigned a,unsigned v){r[a]=(uint8_t)(v>>8);r[a+1]=(uint8_t)v;}
static void lng(uint8_t*r,unsigned a,unsigned v){put(r,a,v>>16);put(r,a+2,v);}
#ifndef ZT_R401_IN_PROCESS
static int read_rom(uint8_t*r,const char*path){
    /* Use the full audited retail identity, not a filename or region guess. */
    static const char hash[]="02e98d4dbf68c2279bf1471bfc7df4d6b8dc864435582beea92d2915febd0eeb";
    FILE*f=fopen(path,"rb");if(!f)return 0;int ok=fread(r,1,2097152,f)==2097152&&fgetc(f)==EOF;fclose(f);if(!ok)return 0;
    unsigned char d[32];char got[65];if(!SHA256(r,2097152,d))return 0;for(unsigned i=0;i<32;i++)snprintf(got+2*i,3,"%02x",d[i]);return !strcmp(got,hash);
}
#endif
static int level_new(void*u,unsigned l,void**out){Preview*h=u;if(l!=h->level)return 0;ZtMpCombatWorld*w=calloc(1,sizeof *w);if(!w)return 0;w->ram=malloc(RAM);if(!w->ram){free(w);return 0;}memcpy(w->ram,h->source->head_ram,RAM);if(!zt_mp_pool_refresh(w->ram,&w->life)){free(w->ram);free(w);return 0;}*out=w;return 1;}
static void level_free(void*u,void*p){(void)u;ZtMpCombatWorld*w=p;free(w->ram);free(w);}
static int member_new(void*u,unsigned i,unsigned c,void**out){Preview*h=u;(void)i;if(c>=5||!h->templates[c])return 0;ZtMpCombatMember*m=calloc(1,sizeof *m);if(!m)return 0;m->ram=malloc(RAM);if(!m->ram){free(m);return 0;}memcpy(m->ram,h->templates[c]->head_ram,RAM);m->alive=1;
    if(h->expanded){m->bank=calloc(1,sizeof *m->bank);if(!m->bank||zt_native_import(m->bank,m->ram,RAM,h->driver.base.rom,h->driver.base.len)){free(m->bank);free(m->ram);free(m);return 0;}m->bank->bank.cursor.first=(uint8_t)((m->bank->bank.cursor.selected+13u)%15u);if(zt_native_publish(m->bank,m->ram,RAM,h->driver.base.rom,h->driver.base.len)){free(m->bank);free(m->ram);free(m);return 0;}m->ram[0x1051]=255;}
    *out=m;return 1;}
static void member_free(void*u,void*p){(void)u;ZtMpCombatMember*m=p;free(m->bank);free(m->ram);free(m);}
static int attach(void*u,void*wld,unsigned i,void*p){
    Preview*h=u;ZtMpCombatWorld*w=wld;ZtMpCombatMember*m=p;unsigned grid=GRID+1024*h->floor;uint8_t*r=m->ram;unsigned orig=(word(r,0xdee)>>8)*32+(word(r,0xdec)>>8),best=1024,dist=1024;
    for(unsigned y=1;y<31;y++)for(unsigned x=1;x<31;x++){
        unsigned c=y*32+x;if(h->used[c]||w->ram[0x7bc6+w->ram[grid+c]])continue;
        int blocked=0;for(unsigned k=0;k<w->life.snapshot.count;k++){const uint8_t*a=w->life.snapshot.record[w->life.snapshot.order[k]];if(a[50]==h->floor&&(word(a,32)>>8)+32*(word(a,34)>>8)==c)blocked=1;}
        if(blocked)continue;
        unsigned d=(unsigned)abs((int)x-(int)(orig%32))+(unsigned)abs((int)y-(int)(orig/32));if(d<dist){dist=d;best=c;}
    }
    if(best>=1024)return 0;
    h->used[best]=1;put(r,0xdec,256*(best%32)+128);put(r,0xdee,256*(best/32)+128);lng(r,0x1024,0xff0000+grid);lng(r,0xe12,0xff0000+grid+best);lng(r,0xe16,0xff0000+grid+best);
    unsigned heading=(word(r,0xe04)+128*i)&511;put(r,0xe04,heading);put(r,0xe00,word(h->driver.base.rom,0x8124+4*heading));put(r,0xe02,word(h->driver.base.rom,0x8126+4*heading));r[0x2e]=r[0x32]=0;
    static const unsigned reset[]={0xdf0,0xdf2,0xe1a,0xe1c,0xe20,0xe24,0xe7e,0xe80,0xe82,0xe84,0xe86,0xe88,0x116e,0x1170};for(unsigned j=0;j<sizeof reset/sizeof *reset;j++)put(r,reset[j],0);return 1;
}
static void detach(void*u,void*wld,unsigned i,void*p){(void)u;(void)wld;(void)i;(void)p;}
static int render(void*u,void*w,unsigned id,void*p,unsigned viewer,ZtMpFrame*out){
    Preview*h=u;unsigned c=word(((ZtMpCombatMember*)p)->ram,0x1030);const ZtMpCombatMember *roster[36]={0};
    if(!h->session||id>=36||viewer>=4||c>=5||!h->templates[c])return 0;
    unsigned level=h->session->level[id];uint64_t members=h->session->worlds[level].members;
    for(unsigned i=0;i<36;i++)if(members&(UINT64_C(1)<<i))roster[i]=h->session->actors[i];
    return zt_mp_hud_frame_roster(h->templates[c],w,p,(unsigned)(((ZtMpCombatWorld*)w)->clock.last_tick/4),h->zoom[viewer],&((ZtMpCombatWorld*)w)->result.weapons[id],roster,members,h->pixels[viewer],out);
}
static int held(const char keys[32],KeyCode c){return c&&((unsigned char)keys[c>>3]&(1u<<(c&7)));}
#ifndef ZT_R401_IN_PROCESS
static unsigned long channel(unsigned v,unsigned long mask){if(!mask)return 0;unsigned shift=0;while(!(mask&1)){mask>>=1;shift++;}return (((unsigned long)v*mask+127)/255)<<shift;}
static unsigned long rgb_pixel(uint32_t rgb,const Visual*v){return channel((rgb>>16)&255,v->red_mask)|channel((rgb>>8)&255,v->green_mask)|channel(rgb&255,v->blue_mask);}
#endif
static int number(const char*s,unsigned lo,unsigned hi,unsigned*out){char*end;errno=0;unsigned long n=strtoul(s,&end,10);if(errno||!*s||*end||n<lo||n>hi)return 0;*out=(unsigned)n;return 1;}
#ifdef ZT_R401_IN_PROCESS
static int runtime(int argc,char**argv,const uint8_t *host_rom,size_t host_rom_size,const ZtMpSetup *host_setup,ZtMpHost *host){
#elif defined(ZT_R400_INTEGRATED)
int zt_mp_runtime_main(int argc,char**argv){
#else
int main(int argc,char**argv){
#endif
    unsigned humans=2,bots=0,dm=1,max_ticks=0;int rc=1;
    if(argc<3||argc>7||(argc>3&&!number(argv[3],1,4,&humans))||(argc>4&&!number(argv[4],0,32,&bots))||(argc>5&&strcmp(argv[5],"dm")&&strcmp(argv[5],"coop"))||(argc>6&&!number(argv[6],1,100000,&max_ticks))||humans+bots<2){fprintf(stderr,"Usage: %s ROM QUICKSAVE|--new [humans 1-4] [bots 0-32] [dm|coop] [optional tick limit]\n",argv[0]);return 2;}
    if(argc>5)dm=!strcmp(argv[5],"dm");
    /* Boot/load is silent; restore the host capture settings before returning. */
#ifdef ZT_R401_IN_PROCESS
    char *saved_wav=getenv("ZT_AUDIO_WAV")?strdup(getenv("ZT_AUDIO_WAV")):NULL;
    char *saved_trace=getenv("ZT_Z80_TRACE")?strdup(getenv("ZT_Z80_TRACE")):NULL;
    if((getenv("ZT_AUDIO_WAV")&&!saved_wav)||(getenv("ZT_Z80_TRACE")&&!saved_trace)){free(saved_wav);free(saved_trace);return 1;}
    unsetenv("ZT_Z80_TRACE");
#endif
    unsetenv("ZT_AUDIO_WAV");
    uint8_t*rom=malloc(2097152);ZTR158Game*boot=calloc(1,sizeof *boot),*g=calloc(1,sizeof *g);Preview*h=calloc(1,sizeof *h);ZtMpSession session={0};ZtMpLifecycle*life=NULL;Display*d=NULL;XImage*im=NULL;Window win=0;GC gc=0;uint32_t*frame=NULL;ZtMpLiveAudio audio={0};ZtMpPad pads[4];for(unsigned i=0;i<4;i++)pads[i].fd=-1;unsigned listener=0;
    if(!rom||!boot||!g||!h||
#ifdef ZT_R401_IN_PROCESS
       !host||!host_rom||host_rom_size!=2097152||!host_setup
#else
       !read_rom(rom,argv[1])
#endif
       ){fprintf(stderr,"Exact retail ROM required\n");goto done;}
#ifdef ZT_R401_IN_PROCESS
    memcpy(rom,host_rom,2097152);h->expanded=host->expanded||getenv("ZT_MP_EXPANDED_INVENTORY")!=NULL;
#else
    h->expanded=getenv("ZT_MP_EXPANDED_INVENTORY")!=NULL;
#endif
    int fresh=!strcmp(argv[2],"--new");ZtMpSetup setup,cfg;zt_mp_defaults(&setup);setup.enabled=1;setup.humans=humans;setup.bots=bots;setup.deathmatch=dm;setup.score_limit=10;setup.time_limit=0;
    const char *config=NULL;
#ifndef ZT_R401_IN_PROCESS
    config=getenv("ZT_MP_CONFIG");
#endif
    if(config&&*config){if(!zt_mp_load(&cfg,config)){fprintf(stderr,"Cannot read multiplayer config\n");goto done;}setup.score_limit=cfg.score_limit;setup.time_limit=cfg.time_limit;setup.spycam=cfg.spycam;memcpy(setup.spy_key,cfg.spy_key,sizeof setup.spy_key);memcpy(setup.spy_pad_code,cfg.spy_pad_code,sizeof setup.spy_pad_code);if(fresh){setup.level=cfg.level;memcpy(setup.character,cfg.character,sizeof setup.character);}}
#ifdef ZT_R401_IN_PROCESS
    setup=*host_setup;zt_mp_validate(&setup);config="host";
#endif
    if(fresh){
        uint32_t rng=zt_mp_character_seed();for(unsigned i=0;i<humans+bots;i++){unsigned k=i<humans?i:4+i-humans;unsigned c=setup.character[k];if(c==ZT_MP_RANDOM_CHARACTER)c=setup.character[k]=zt_mp_random_character(&rng,5);if(h->templates[c])continue;ZTR158Game*t=i?calloc(1,sizeof *t):g;if(!t)goto done;h->templates[c]=t;if(!zt_mp_boot_match(t,rom,2097152,setup.level,c))goto done;fprintf(stderr,"Native roster template map=%u floor=%u character=%u\n",setup.level,t->head_ram[0x1029],c);}
    }else{
        if(zt_r164_game_init_boot(boot,rom,2097152)||zt_r158_game_start(boot)!=ZT_R158_AT_VBLANK||zt_r325_prepare(boot,g,argv[2])||zt_r158_game_start(g)!=ZT_R158_AT_VBLANK){fprintf(stderr,"Cannot load native quicksave\n");goto done;}
        zt_r158_game_stop(boot);for(unsigned i=0;i<120;i++)if(zt_r158_game_vblank(g,0,0)!=ZT_R158_AT_VBLANK)goto done;
        unsigned c=word(g->head_ram,0x1030);if(c>=5)goto done;h->templates[c]=g;for(unsigned i=0;i<36;i++)setup.character[i]=c;
    }
    if(!g->head_valid||g->head_ram[0x28fc]>=48||g->head_ram[0x1029]>=16||word(g->head_ram,0xde4)==0||word(g->head_ram,0xde4)>=32768){fprintf(stderr,"Not at a supported live gameplay floor\n");goto done;}
    for(unsigned c=0;c<5;c++)if(h->templates[c]){const uint8_t*r=h->templates[c]->head_ram;unsigned sel=r[0x104a],kind=sel<5?word(r,0x1036+4*sel):0;if((kind!=0&&!zt_mp_weapon_supported(kind))||r[0x1050]!=kind||r[0x1051]!=255||word(r,0x105a)||r[0x1029]!=g->head_ram[0x1029]){fprintf(stderr,"Unsupported initial weapon or floor for character %u\n",c);goto done;}}
    fprintf(stderr,"EXPERIMENTAL native multiplayer: independent roster and weapon sprites; native link peer rendering; independent floor traversal; no inter-map travel; optional ZT_MP_EXPANDED_INVENTORY=1 bank; experimental special effects and enemy callbacks. Saves are read-only.\n");
    if(g->r311_inventory_requested)fprintf(stderr,"Expanded save: only the projected five native slots are copied to this disposable preview.\n");
    h->driver=(ZtMpArmedDriver){{rom,2097152,zt_mp_combat_native_hit,NULL},humans,dm,NULL};h->source=g;h->level=g->head_ram[0x28fc];h->floor=g->head_ram[0x1029];setup.level=h->level;
    const char *listen=getenv("ZT_MP_LISTENER");if(listen&&(!number(listen,1,humans,&listener))){fprintf(stderr,"Invalid audio listener\n");goto done;}if(listen)listener--;
    for(unsigned i=0;i<humans;i++){char name[32];snprintf(name,sizeof name,"ZT_MP_PAD%u",i+1);const char *path=getenv(name);zt_mp_pad_open(&pads[i],path);if(path&&pads[i].fd<0){fprintf(stderr,"Cannot open %s\n",path);goto done;}}
    ZtMpBackend ops={level_new,level_free,member_new,member_free,attach,detach,zt_mp_armed_coordinator_tick,render};
    if(!zt_mp_start(&session,&setup,&ops,h)||(life=zt_mp_lifecycle_create(&session,180))==NULL){fprintf(stderr,"Cannot initialize preview roster\n");goto done;}
    h->session=&session;
    if(!zt_mp_lifecycle_spawn_stage(life,zt_mp_native_effects_available()?zt_mp_spawn_enemies:zt_mp_spawn_soldiers))goto done;
    unsigned width=humans==1?320:640,height=humans<=2?224:448;
    frame=malloc(MAXW*MAXH*sizeof *frame);if(!frame||!zt_mp_render(&session,frame,width,height,width)){fprintf(stderr,"Saved floor has no supported native viewport\n");goto done;}
#ifdef ZT_R401_IN_PROCESS
    d=host->display;win=host->window;Atom wm=host->wm_delete;
    if(!d||!win||!host->present||!host->close)goto done;
    if(!host->present(host->user,frame,width,height,humans))goto done;
#else
    d=XOpenDisplay(NULL);if(!d){fprintf(stderr,"X11 display unavailable\n");goto done;}int screen=DefaultScreen(d);Visual*v=DefaultVisual(d,screen);if(v->class!=TrueColor)goto done;
    unsigned cols=humans==1?1:2,rows=humans<=2?1:2,ww=cols*640,wh=rows*472;win=XCreateSimpleWindow(d,RootWindow(d,screen),0,0,ww,wh,0,0,0);XStoreName(d,win,"Zero Tolerance R400 multiplayer");XSelectInput(d,win,StructureNotifyMask|ExposureMask);Atom wm=XInternAtom(d,"WM_DELETE_WINDOW",False);XSetWMProtocols(d,win,&wm,1);XSizeHints hints={0};hints.flags=PMinSize|PMaxSize;hints.min_width=hints.max_width=(int)ww;hints.min_height=hints.max_height=(int)wh;XSetWMNormalHints(d,win,&hints);gc=XCreateGC(d,win,0,NULL);XMapWindow(d,win);
    for(;;){XEvent e;XNextEvent(d,&e);if(e.type==MapNotify)break;}XSetInputFocus(d,win,RevertToParent,CurrentTime);XFlush(d);
    im=XCreateImage(d,v,(unsigned)DefaultDepth(d,screen),ZPixmap,0,NULL,640,448,32,0);if(!im)goto done;im->data=calloc(448,(size_t)im->bytes_per_line);if(!im->data)goto done;
#endif
    static const KeySym key[4][6]={{XK_w,XK_s,XK_a,XK_d,XK_space,XK_q},{XK_Up,XK_Down,XK_Left,XK_Right,XK_Return,XK_Shift_R},{XK_i,XK_k,XK_j,XK_l,XK_o,XK_u},{XK_KP_8,XK_KP_2,XK_KP_4,XK_KP_6,XK_KP_Enter,XK_KP_Add}};
    KeyCode codes[4][6],spy[4][2],esc=XKeysymToKeycode(d,XK_Escape);ZtMpSpyLatch latch[4]={0};KeyCode zoom_key[4];unsigned zoom_down[4]={0};for(unsigned i=0;i<4;i++){zoom_key[i]=XKeysymToKeycode(d,XK_F5+i);for(unsigned a=0;a<2;a++)spy[i][a]=XKeysymToKeycode(d,config?setup.spy_key[i][a]:(a==0?XK_F1+i:0));for(unsigned j=0;j<6;j++)codes[i][j]=XKeysymToKeycode(d,key[i][j]);}
    int audio_on=zt_mp_live_audio_init(&audio,g,getenv("ZT_MP_AUDIO_WAV"),
#ifdef ZT_R401_IN_PROCESS
        host->device&&!getenv("ZT_MP_MUTE")
#else
        !getenv("ZT_MP_MUTE")
#endif
    );
#ifdef ZT_R401_IN_PROCESS
    g->audio.volume=host->volume;g->audio.muted=host->muted;
#endif
    if(!audio_on)fprintf(stderr,"Native multiplayer audio initialization unavailable\n");
    unsigned long moved=0,fired=0;uint64_t moved_members=0,fired_members=0,spy_changed=0;int quit=0;rc=0;printf("PREVIEW READY map=%u floor=%u humans=%u bots=%u\n",h->level,h->floor,humans,bots);fflush(stdout);
    struct timespec deadline;clock_gettime(CLOCK_MONOTONIC,&deadline);
#ifdef ZT_R401_IN_PROCESS
    /* The Enter used to start the match must not also fire P2's weapon. */
    int release_start=1;
#endif
    while(!quit&&!session.finished&&(!max_ticks||session.ticks<max_ticks)){
        while(XPending(d)){XEvent e;XNextEvent(d,&e);
#ifdef ZT_R401_IN_PROCESS
            int destroyed=e.type==DestroyNotify&&!e.xdestroywindow.send_event&&e.xdestroywindow.window==win;
            if(destroyed||(e.type==ClientMessage&&e.xclient.window==win&&e.xclient.message_type==host->wm_protocols&&e.xclient.format==32&&(Atom)e.xclient.data.l[0]==wm)){host->close(host->user,destroyed);quit=1;break;}
#else
            if(e.type==DestroyNotify||(e.type==ClientMessage&&(Atom)e.xclient.data.l[0]==wm))quit=1;
#endif
        }
        if(quit)break;
        char keys[32]={0};Window focus;int revert;XGetInputFocus(d,&focus,&revert);if(focus==win)XQueryKeymap(d,keys);if(held(keys,esc))break;
#ifdef ZT_R401_IN_PROCESS
        if(release_start){if(!held(keys,codes[1][4]))release_start=0;else memset(keys,0,sizeof keys);}
#endif
        ZtMpCommand cmd[36]={0};for(unsigned i=0;i<humans;i++){unsigned zk=held(keys,zoom_key[i]);if(zk&&!zoom_down[i])h->zoom[i]=h->zoom[i]==-5?0:h->zoom[i]-1;zoom_down[i]=zk;for(unsigned j=0;j<6;j++)if(held(keys,codes[i][j]))cmd[i].pad|=(uint8_t)(1u<<j);zt_mp_pad_poll(&pads[i]);if(focus==win)cmd[i].pad|=zt_mp_pad_game(&pads[i]);unsigned sk=0,sp=0;for(unsigned a=0;a<2;a++){if(held(keys,spy[i][a]))sk|=1u<<a;if(focus==win&&zt_mp_pad_token(&pads[i],zt_mp_spy_pad(&setup,i,a)))sp|=1u<<a;}if(zt_mp_spy_input(&session,i,&latch[i],sk,sp,0,focus==win))spy_changed|=UINT64_C(1)<<i;}
        uint64_t respawn;if(!zt_mp_lifecycle_tick(life,&session,cmd,&respawn)){fprintf(stderr,"Unsupported native branch at tick %llu; no partial world state committed\n",(unsigned long long)(session.ticks+1));rc=3;break;}
        ZtMpCombatWorld*w=session.worlds[h->level].context;moved+=(w->result.moved!=0);moved_members|=w->result.moved;for(unsigned i=0;i<humans+bots;i++)if(w->result.weapons[i].sound_count){fired++;fired_members|=UINT64_C(1)<<i;}
        if(audio_on&&!zt_mp_live_audio_tick(&audio,w,session.spy[listener])){fprintf(stderr,"Multiplayer audio stopped at tick %llu\n",(unsigned long long)session.ticks);audio_on=0;}
        if(!zt_mp_render(&session,frame,width,height,width)){fprintf(stderr,"Native viewport rejected tick\n");rc=3;break;}
#ifdef ZT_R401_IN_PROCESS
        if(!host->present(host->user,frame,width,height,humans)){rc=3;break;}
#else
        for(unsigned i=0;i<humans;i++){
            ZtMpRect r;if(!zt_mp_rect(humans,i,width,height,&r)){rc=3;quit=1;break;}
            for(unsigned y=0;y<448;y++)for(unsigned x=0;x<640;x++)XPutPixel(im,(int)x,(int)y,rgb_pixel(frame[(r.y+y*r.h/448)*width+r.x+x*r.w/640],v));
            int dx=(int)(i%cols)*640,dy=(int)(i/cols)*472;XPutImage(d,win,gc,im,0,0,dx,dy,640,448);XSetForeground(d,gc,BlackPixel(d,screen));XFillRectangle(d,win,gc,dx,dy+448,640,24);XSetForeground(d,gc,WhitePixel(d,screen));
            unsigned subject=session.spy[i];ZtMpCombatMember*m=session.actors[subject];char label[160];snprintf(label,sizeof label,"P%u viewing %u | HP %u | ammo %u | score %u | map %u | %s",i+1,subject+1,m->alive?word(m->ram,0xde4):0,m->ram[0x104a]<5?word(m->ram,0x1038+4*m->ram[0x104a]):0,session.score[subject],h->zoom[i]==-5?32u:10u+(unsigned)(-h->zoom[i])*5u,m->alive?"alive":"defeated");XDrawString(d,win,gc,dx+8,dy+464,label,(int)strlen(label));
        }
        #endif
        XFlush(d);deadline.tv_nsec+=16666667;if(deadline.tv_nsec>=1000000000){deadline.tv_sec++;deadline.tv_nsec-=1000000000;}struct timespec now;clock_gettime(CLOCK_MONOTONIC,&now);if(now.tv_sec>deadline.tv_sec||(now.tv_sec==deadline.tv_sec&&now.tv_nsec>deadline.tv_nsec))deadline=now;else while(clock_nanosleep(CLOCK_MONOTONIC,TIMER_ABSTIME,&deadline,NULL)==EINTR){}
    }
    printf("PREVIEW END ticks=%llu movement_ticks=%lu weapon_sound_ticks=%lu moved_mask=%llx fired_mask=%llx spy_mask=%llx map_zoom=%d,%d,%d,%d\n",(unsigned long long)session.ticks,moved,fired,(unsigned long long)moved_members,(unsigned long long)fired_members,(unsigned long long)spy_changed,h->zoom[0],h->zoom[1],h->zoom[2],h->zoom[3]);fflush(stdout);
done:
    for(unsigned i=0;i<4;i++)zt_mp_pad_close(&pads[i]);
    if(audio.game)printf("MP AUDIO commands=%llu frames=%llu nonzero=%llu failed=%d\n",(unsigned long long)audio.commands,(unsigned long long)g->audio.frames_out,(unsigned long long)g->audio.nonzero_frames,audio.failed);
    if(im)XDestroyImage(im);
    #ifndef ZT_R401_IN_PROCESS
    if(d){if(gc)XFreeGC(d,gc);XCloseDisplay(d);}
#else
    (void)gc;
#endif
    free(frame);zt_mp_lifecycle_free(life);zt_mp_stop(&session);if(h)for(unsigned c=0;c<5;c++)if(h->templates[c]&&h->templates[c]!=g){zt_r158_game_stop(h->templates[c]);free(h->templates[c]);}if(g)zt_r158_game_stop(g);if(boot)zt_r158_game_stop(boot);free(h);free(g);free(boot);free(rom);
#ifdef ZT_R401_IN_PROCESS
    if(saved_wav){setenv("ZT_AUDIO_WAV",saved_wav,1);free(saved_wav);}
    if(saved_trace){setenv("ZT_Z80_TRACE",saved_trace,1);free(saved_trace);}
#endif
    return rc;
}

#ifdef ZT_R401_IN_PROCESS
int zt_mp_run_host(const uint8_t *rom,size_t n,const ZtMpSetup *requested,ZtMpHost *host){
    if(!requested||!host)return 0;
    ZtMpSetup setup=*requested;zt_mp_validate(&setup);
    if(!setup.enabled||setup.humans+setup.bots<2)return 0;
    char h[16],b[16];snprintf(h,sizeof h,"%u",setup.humans);snprintf(b,sizeof b,"%u",setup.bots);
    char *argv[]={"multiplayer","host-rom","--new",h,b,setup.deathmatch?"dm":"coop",NULL};
    return runtime(6,argv,rom,n,&setup,host)==0;
}
#endif
