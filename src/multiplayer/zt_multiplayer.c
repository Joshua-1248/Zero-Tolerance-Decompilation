#define _POSIX_C_SOURCE 200809L
#include "zt_multiplayer.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <limits.h>
#include <time.h>
static unsigned clamp(unsigned v,unsigned lo,unsigned hi){return v<lo?lo:v>hi?hi:v;}
void zt_mp_defaults(ZtMpSetup*s){memset(s,0,sizeof *s);s->humans=2;s->score_limit=10;s->time_limit=10;s->spycam=1;for(unsigned i=0;i<ZT_MP_ACTORS;i++)s->character[i]=i%5;}
void zt_mp_validate(ZtMpSetup*s){s->enabled=!!s->enabled;s->deathmatch=!!s->deathmatch;s->spycam=!!s->spycam;s->deathmatch_character_select=!!s->deathmatch_character_select;s->deathmatch_bot_random_respawn=!!s->deathmatch_bot_random_respawn;s->humans=clamp(s->humans,1,4);s->bots=clamp(s->bots,0,32);s->level=clamp(s->level,0,47);s->score_limit=clamp(s->score_limit,0,100);s->time_limit=clamp(s->time_limit,0,60);for(unsigned i=0;i<ZT_MP_ACTORS;i++)s->character[i]=i>=ZT_MP_HUMANS&&s->character[i]==ZT_MP_RANDOM_CHARACTER?ZT_MP_RANDOM_CHARACTER:clamp(s->character[i],0,4);
for(unsigned i=0;i<ZT_MP_HUMANS;i++)for(unsigned a=0;a<ZT_MP_SPY_ACTIONS;a++){
 unsigned k=s->spy_key[i][a],c=s->spy_pad_code[i][a];
 if(k>0x1fffffffu)s->spy_key[i][a]=0;
 if(c>97u||c==33u)s->spy_pad_code[i][a]=0;
 for(unsigned j=0;j<=i;j++)for(unsigned b=0;b<ZT_MP_SPY_ACTIONS;b++){
  if(j==i&&b>=a)break;
  if(k&&s->spy_key[j][b]==k)s->spy_key[i][a]=0;
  if(j==i&&c&&s->spy_pad_code[j][b]==c)s->spy_pad_code[i][a]=0;
 }
}}
int zt_mp_load(ZtMpSetup*s,const char*path){zt_mp_defaults(s);FILE*f=fopen(path,"r");if(!f)return 0;char line[128],key[40],extra;unsigned val,idx,action;while(fgets(line,sizeof line,f)){if(!strchr(line,'\n')&&!feof(f)){int c;while((c=fgetc(f))!=EOF&&c!='\n'){}continue;}if(sscanf(line,"%39[^=]=%u %c",key,&val,&extra)!=2)continue;
#define READ(k) if(!strcmp(key,#k))s->k=val;else
READ(enabled) READ(deathmatch) READ(level) READ(humans) READ(bots) READ(score_limit) READ(time_limit) READ(spycam) READ(deathmatch_character_select) READ(deathmatch_bot_random_respawn) if(sscanf(key,"character%u%c",&idx,&extra)==1&&idx<ZT_MP_ACTORS)s->character[idx]=val;
else if(sscanf(key,"spy_key%u_%u%c",&idx,&action,&extra)==2&&idx<ZT_MP_HUMANS&&action<ZT_MP_SPY_ACTIONS)s->spy_key[idx][action]=val;
else if(sscanf(key,"spy_pad%u_%u%c",&idx,&action,&extra)==2&&idx<ZT_MP_HUMANS&&action<ZT_MP_SPY_ACTIONS)s->spy_pad_code[idx][action]=val;
#undef READ
}int ok=!ferror(f);fclose(f);zt_mp_validate(s);return ok;}
int zt_mp_save(const ZtMpSetup*s,const char*path){ZtMpSetup v=*s;zt_mp_validate(&v);char tmp[4096];if(snprintf(tmp,sizeof tmp,"%s.XXXXXX",path)>=(int)sizeof tmp)return 0;int fd=mkstemp(tmp);if(fd<0)return 0;FILE*f=fdopen(fd,"w");if(!f){close(fd);unlink(tmp);return 0;}
int ok=fprintf(f,"enabled=%u\ndeathmatch=%u\nlevel=%u\nhumans=%u\nbots=%u\nscore_limit=%u\ntime_limit=%u\nspycam=%u\ndeathmatch_character_select=%u\ndeathmatch_bot_random_respawn=%u\n",v.enabled,v.deathmatch,v.level,v.humans,v.bots,v.score_limit,v.time_limit,v.spycam,v.deathmatch_character_select,v.deathmatch_bot_random_respawn)>0;for(unsigned i=0;i<ZT_MP_ACTORS;i++)if(fprintf(f,"character%u=%u\n",i,v.character[i])<0)ok=0;for(unsigned i=0;i<ZT_MP_HUMANS;i++)for(unsigned a=0;a<ZT_MP_SPY_ACTIONS;a++)if(fprintf(f,"spy_key%u_%u=%u\nspy_pad%u_%u=%u\n",i,a,v.spy_key[i][a],i,a,v.spy_pad_code[i][a])<0)ok=0;if(fflush(f)||fsync(fd))ok=0;if(fclose(f))ok=0;if(ok&&rename(tmp,path)==0)return 1;unlink(tmp);return 0;}
const char*zt_mp_character(unsigned c){static const char*names[]={"Satoe Ishii","Scott Haile","Justin Wolf","Tony Ramos","Thomas Gjoerup"};return c<5?names[c]:c==ZT_MP_RANDOM_CHARACTER?"Random":"Invalid";}
unsigned zt_mp_rows(const ZtMpSetup*s,unsigned p){return p==12?s->bots+2:p==13?s->humans+1:s->deathmatch?13:9;}
void zt_mp_label(const ZtMpSetup*s,unsigned p,unsigned row,char*b,size_t n){if(p==12){if(!row)snprintf(b,n,"Number of Bots: %u",s->bots);else if(row<=s->bots)snprintf(b,n,"Bot %u: %s",row,zt_mp_character(s->character[4+row-1]));else snprintf(b,n,"Back");return;}if(p==13){if(row<s->humans)snprintf(b,n,"Player %u: %s",row+1,zt_mp_character(s->character[row]));else snprintf(b,n,"Back");return;}switch(row){case 0:snprintf(b,n,"Game Type: %s",s->deathmatch?"Deathmatch":"Co-Op");break;case 1:snprintf(b,n,"Level Select: %s / map %u ($%02X)",(const char*[]){"Space Station","High Rise","Basement"}[s->level/16],s->level%16+1,s->level);break;case 2:snprintf(b,n,"Human Players: %u (%s)",s->humans,s->humans>1?"split-screen":"single view");break;case 3:snprintf(b,n,"Player Characters...");break;case 4:snprintf(b,n,"Bots... (%u)",s->bots);break;case 5:snprintf(b,n,"Spycam: %s",s->spycam?"On":"Off");break;default:if(s->deathmatch&&row==6){if(s->score_limit)snprintf(b,n,"Score Limit: %u",s->score_limit);else snprintf(b,n,"Score Limit: Unlimited");}else if(s->deathmatch&&row==7){if(s->time_limit)snprintf(b,n,"Time Limit: %u minutes",s->time_limit);else snprintf(b,n,"Time Limit: Unlimited");}else if(s->deathmatch&&row==8)snprintf(b,n,"Select Character on Death: %s",s->deathmatch_character_select?"On":"Off");else if(s->deathmatch&&row==9)snprintf(b,n,"Random Bots Change on Death: %s",s->deathmatch_bot_random_respawn?"On":"Off");else if(row==zt_mp_rows(s,p)-3)snprintf(b,n,"Spycam Bindings...");else if(row==zt_mp_rows(s,p)-2)snprintf(b,n,"Start Multiplayer (runtime not connected)");else snprintf(b,n,"Back to original menu");}}
uint32_t zt_mp_character_seed(void){uint32_t x=0;FILE*f=fopen("/dev/urandom","rb");if(f){if(fread(&x,sizeof x,1,f)!=1)x=0;fclose(f);}if(!x){struct timespec ts={0};clock_gettime(CLOCK_MONOTONIC,&ts);x=(uint32_t)ts.tv_nsec^(uint32_t)ts.tv_sec^(uint32_t)getpid();}return x?x:1u;}
unsigned zt_mp_random_character(uint32_t *state,unsigned exclude){uint32_t x=*state?*state:1u;unsigned n=exclude<5?4:5;do{x^=x<<13;x^=x>>17;x^=x<<5;}while(x>UINT32_MAX-UINT32_MAX%n);*state=x;unsigned c=(x-1)%n;return exclude<5&&c>=exclude?c+1:c;}
static unsigned wrap(unsigned a,unsigned n,int d){return d<0?(a+n-1)%n:(a+1)%n;}
void zt_mp_adjust(ZtMpSetup*s,unsigned p,unsigned row,int d){if(p==12){if(!row)s->bots=wrap(s->bots,33,d);else if(row<=s->bots)s->character[4+row-1]=wrap(s->character[4+row-1],6,d);}else if(p==13){if(row<s->humans)s->character[row]=wrap(s->character[row],5,d);}else switch(row){case 0:s->deathmatch^=1;break;case 1:s->level=wrap(s->level,48,d);break;case 2:s->humans=1+wrap(s->humans-1,4,d);break;case 5:s->spycam^=1;break;case 6:if(s->deathmatch)s->score_limit=5*wrap(s->score_limit/5,21,d);break;case 7:if(s->deathmatch)s->time_limit=5*wrap(s->time_limit/5,13,d);break;case 8:if(s->deathmatch)s->deathmatch_character_select^=1;break;case 9:if(s->deathmatch)s->deathmatch_bot_random_respawn^=1;break;default:break;}}
int zt_mp_rect(unsigned count,unsigned i,unsigned w,unsigned h,ZtMpRect*out){if(!out||count<1||count>4||i>=count||w<2||h<2)return 0;if(count==1)*out=(ZtMpRect){0,0,w,h};else if(count==2){unsigned x=i?w/2:0;*out=(ZtMpRect){x,0,i?w-x:w/2,h};}else{unsigned x=(i&1)?w/2:0,y=(i&2)?h/2:0;*out=(ZtMpRect){x,y,(i&1)?w-x:w/2,(i&2)?h-y:h/2};}return 1;}
int zt_mp_compose(unsigned count,const ZtMpFrame*f,uint32_t*out,unsigned w,unsigned h,unsigned pitch){ZtMpRect r[4];if(!f||!out||count<1||count>4||w>8192||h>8192||pitch<w||pitch>8192)return 0;for(unsigned i=0;i<count;i++)if(!zt_mp_rect(count,i,w,h,&r[i])||!f[i].pixels||!f[i].width||!f[i].height||f[i].width>8192||f[i].height>8192||f[i].pitch<f[i].width||f[i].pitch>8192)return 0;for(unsigned y=0;y<h;y++)memset(out+(size_t)y*pitch,0,w*sizeof *out);for(unsigned i=0;i<count;i++)for(unsigned y=0;y<r[i].h;y++)for(unsigned x=0;x<r[i].w;x++)out[(size_t)(r[i].y+y)*pitch+r[i].x+x]=f[i].pixels[(size_t)(y*f[i].height/r[i].h)*f[i].pitch+x*f[i].width/r[i].w];return 1;}
static unsigned total(const ZtMpSession*s){return s->setup.humans+s->setup.bots;}
static int ops_ok(const ZtMpBackend*o){return o&&o->new_level&&o->free_level&&o->new_actor&&o->free_actor&&o->attach&&o->detach&&o->tick&&o->render;}
void zt_mp_stop(ZtMpSession*s){if(!s)return;if(ops_ok(&s->ops)){for(unsigned l=0;l<48;l++)if(s->worlds[l].context){for(unsigned i=0;i<ZT_MP_ACTORS;i++)if(s->worlds[l].members&(UINT64_C(1)<<i))s->ops.detach(s->user,s->worlds[l].context,i,s->actors[i]);s->ops.free_level(s->user,s->worlds[l].context);}for(unsigned i=0;i<ZT_MP_ACTORS;i++)if(s->actors[i])s->ops.free_actor(s->user,s->actors[i]);}memset(s,0,sizeof *s);}
int zt_mp_start(ZtMpSession*s,const ZtMpSetup*setup,const ZtMpBackend*ops,void*u){if(!s||s->running||!setup||!ops_ok(ops))return 0;ZtMpSetup v=*setup;zt_mp_validate(&v);if(!v.enabled||v.humans+v.bots<2)return 0;memset(s,0,sizeof *s);s->setup=v;s->ops=*ops;s->user=u;ZtMpWorld*w=&s->worlds[v.level];if(!ops->new_level(u,v.level,&w->context)||!w->context)goto fail;uint32_t random_state=zt_mp_character_seed();for(unsigned i=0;i<total(s);i++){unsigned k=i<v.humans?i:4+i-v.humans;unsigned c=v.character[k]==ZT_MP_RANDOM_CHARACTER?zt_mp_random_character(&random_state,5):v.character[k];if(!ops->new_actor(u,i,c,&s->actors[i])||!s->actors[i])goto fail;if(!ops->attach(u,w->context,i,s->actors[i]))goto fail;w->members|=UINT64_C(1)<<i;s->level[i]=v.level;}for(unsigned i=0;i<v.humans;i++)s->spy[i]=i;s->running=1;return 1;fail:zt_mp_stop(s);return 0;}
int zt_mp_move(ZtMpSession*s,unsigned a,unsigned l){if(!s||!s->running||s->faulted||s->finished||a>=total(s)||l>=48)return 0;unsigned old=s->level[a];if(old==l)return 1;ZtMpWorld*w=&s->worlds[l];int fresh=!w->context;if(fresh&&(!s->ops.new_level(s->user,l,&w->context)||!w->context)){if(w->context)s->ops.free_level(s->user,w->context);w->context=NULL;return 0;}if(!s->ops.attach(s->user,w->context,a,s->actors[a])){if(fresh){s->ops.free_level(s->user,w->context);w->context=NULL;}return 0;}s->ops.detach(s->user,s->worlds[old].context,a,s->actors[a]);s->worlds[old].members&=~(UINT64_C(1)<<a);w->members|=UINT64_C(1)<<a;s->level[a]=l;return 1;}
int zt_mp_tick(ZtMpSession*s,const ZtMpCommand*c){if(!s||!s->running||s->faulted||s->finished||!c)return 0;for(unsigned l=0;l<48;l++){ZtMpWorld*w=&s->worlds[l];if(!w->members)continue;if(!s->ops.tick(s->user,w->context,w->members,s->actors,c,s->ticks+1)){s->faulted=1;return 0;}w->ticks++;}s->ticks++;/* Legacy fixtures default to 60 Hz; live gameplay sets its actual rate. */if(s->setup.deathmatch&&s->setup.time_limit&&s->ticks>=(uint64_t)s->setup.time_limit*60u*(s->tick_hz?s->tick_hz:60u))s->finished=1;return 1;}
int zt_mp_spy(ZtMpSession*s,unsigned viewer,unsigned subject){if(!s||!s->running||s->faulted||viewer>=s->setup.humans||subject>=total(s)||(!s->setup.spycam&&viewer!=subject))return 0;s->spy[viewer]=subject;return 1;}
int zt_mp_render(ZtMpSession*s,uint32_t*out,unsigned w,unsigned h,unsigned pitch){ZtMpFrame frames[4]={{0}};if(!s||!s->running||s->faulted)return 0;for(unsigned i=0;i<s->setup.humans;i++){unsigned a=s->spy[i];if(!s->ops.render(s->user,s->worlds[s->level[a]].context,a,s->actors[a],i,&frames[i]))return 0;}return zt_mp_compose(s->setup.humans,frames,out,w,h,pitch);}
int zt_mp_score(ZtMpSession*s,unsigned actor){if(!s||!s->running||s->faulted||s->finished||!s->setup.deathmatch||actor>=total(s))return 0;if(s->score[actor]<UINT_MAX)s->score[actor]++;if(s->setup.score_limit&&s->score[actor]>=s->setup.score_limit)s->finished=1;return 1;}
/* One first-hop field per bot; 1024 means unreachable. */
int zt_mp_bot_routes(const uint8_t*p,unsigned from,unsigned avoid,unsigned first[1024]){
    if(!p||!first||from>=1024||!p[from])return 0;
    unsigned q[1024],head=0,tail=0;
    for(unsigned i=0;i<1024;i++)first[i]=1024;
    first[from]=from;q[tail++]=from;
    while(head<tail){unsigned v=q[head++],x=v%32,y=v/32;unsigned a[4]={x?v-1:1024,x<31?v+1:1024,y?v-32:1024,y<31?v+32:1024};
        for(unsigned j=0;j<4;j++){unsigned k=a[j];if(k>=1024||k==avoid||!p[k]||first[k]!=1024)continue;first[k]=v==from?k:first[v];q[tail++]=k;}}
    return 1;
}
int zt_mp_bot_route(const uint8_t*p,unsigned from,unsigned goal,unsigned avoid,unsigned*next){
    unsigned first[1024];if(!next||goal>=1024||!zt_mp_bot_routes(p,from,avoid,first)||first[goal]>=1024)return 0;
    *next=first[goal];return 1;
}
int zt_mp_bot_fire(const ZtMpObservation*o){return o&&o->level<48&&o->level==o->target_level&&o->hostile&&o->visible&&o->aimed&&o->armed;}

const char *zt_mp_spy_action_name(unsigned a){return a==ZT_MP_SPY_NEXT?"Spy Next Player":a==ZT_MP_SPY_PREVIOUS?"Spy Previous Player":"Invalid";}
int zt_mp_spy_bind_key(ZtMpSetup*s,unsigned v,unsigned a,unsigned k){
 if(!s||v>=ZT_MP_HUMANS||a>=ZT_MP_SPY_ACTIONS||k>0x1fffffffu)return 0;
 for(unsigned i=0;k&&i<ZT_MP_HUMANS;i++)for(unsigned j=0;j<ZT_MP_SPY_ACTIONS;j++)if((i!=v||j!=a)&&s->spy_key[i][j]==k)return 0;
 s->spy_key[v][a]=k;return 1;
}
int zt_mp_spy_bind_pad(ZtMpSetup*s,unsigned v,unsigned a,int token){
 if(!s||v>=ZT_MP_HUMANS||a>=ZT_MP_SPY_ACTIONS||token< -33||token>63)return 0;
 unsigned code=token==-1?0u:(unsigned)(token+34);
 if(code&&s->spy_pad_code[v][a^1u]==code)return 0;
 s->spy_pad_code[v][a]=code;return 1;
}
int zt_mp_spy_pad(const ZtMpSetup*s,unsigned v,unsigned a){
 if(!s||v>=ZT_MP_HUMANS||a>=ZT_MP_SPY_ACTIONS)return -1;
 unsigned c=s->spy_pad_code[v][a];return c&&c<=97u&&c!=33u?(int)c-34:-1;
}
int zt_mp_spy_cycle(ZtMpSession*s,unsigned v,int direction){
 if(!s||!s->running||s->faulted||!s->setup.spycam||v>=s->setup.humans||!direction)return 0;
 unsigned n=total(s),a=s->spy[v];if(a>=n)return 0;
 return zt_mp_spy(s,v,direction>0?(a+1)%n:(a+n-1)%n);
}
int zt_mp_spy_input(ZtMpSession*s,unsigned v,ZtMpSpyLatch*l,unsigned keys,unsigned pads,unsigned taps,int allow){
 if(!l)return 0;
 keys&=3u;pads&=3u;taps&=3u;
 unsigned edge=(keys&~l->keys)|(pads&~l->pads)|taps;l->keys=keys;l->pads=pads;
 if(!allow||edge==0||edge==3)return 0;
 return zt_mp_spy_cycle(s,v,edge==1?1:-1);
}

int zt_mp_spy_poll(ZtMpSession*s,unsigned v,ZtMpSpyLatch*l,ZtMpKeyRead key,ZtMpPadRead pad,void*u,int allow){
 if(!s||v>=ZT_MP_HUMANS||!l)return 0;
 unsigned keys=0,pads=0,taps=0;
 for(unsigned a=0;a<ZT_MP_SPY_ACTIONS;a++){
  unsigned k=s->setup.spy_key[v][a];int token=zt_mp_spy_pad(&s->setup,v,a);
  if(k&&key&&key(u,k))keys|=1u<<a;
  if(token!=-1&&pad){unsigned state=pad(u,v,token);if(state&1u)pads|=1u<<a;if(state&2u)taps|=1u<<a;}
 }
 return zt_mp_spy_input(s,v,l,keys,pads,taps,allow);
}

/* A shared host spawn policy, independent of native character initialization.
 * Cardinal BFS prevents spawning through solid walls. In Deathmatch, prefer
 * distance from live occupants, with a bounded penalty for seed distance. */
static int spawn_search(const uint8_t edges[1024],const uint8_t safe[1024],const uint8_t occupied[1024],unsigned seed,int spread,unsigned *out){
    if(!edges||!safe||!occupied||!out||seed>=1024||!edges[seed])return 0;
    unsigned q[1024],dist[1024],head=0,tail=0,best=1024;int bestscore=INT_MIN;
    for(unsigned i=0;i<1024;i++)dist[i]=1024;
    dist[seed]=0;q[tail++]=seed;
    while(head<tail){unsigned c=q[head++],x=c%32,y=c/32;
        if(safe[c]&&!occupied[c]&&x>0&&x<31&&y>0&&y<31){
            int score=-(int)dist[c];
            if(spread){unsigned near=16;for(unsigned j=0;j<1024;j++)if(occupied[j]==1){unsigned d=(unsigned)abs((int)x-(int)(j%32))+(unsigned)abs((int)y-(int)(j/32));if(d<near)near=d;}score+=4*(int)near;}
            if(score>bestscore||(score==bestscore&&c<best)){bestscore=score;best=c;}
        }
        unsigned adj[4]={x?c-1:1024,x<31?c+1:1024,y?c-32:1024,y<31?c+32:1024};
        for(unsigned i=0;i<4;i++){unsigned n=adj[i];if(n>=1024||!(edges[c]&(1u<<i))||!(edges[n]&(1u<<(i^1u)))||dist[n]!=1024)continue;dist[n]=dist[c]+1;q[tail++]=n;}
    }
    if(best>=1024)return 0;
    *out=best;return 1;
}

int zt_mp_spawn_cell(const uint8_t pass[1024],const uint8_t occupied[1024],unsigned seed,int spread,unsigned *out){
    if(!pass||seed>=1024)return 0;
    uint8_t edges[1024];for(unsigned c=0;c<1024;c++)edges[c]=pass[c]?15:0;
    /* Preserve the older synthetic API's seed-only exception. */
    edges[seed]=15;
    return spawn_search(edges,pass,occupied,seed,spread,out);
}
/* Native collision shapes ($E23E), tile event table ($A20A). A safe
 * placement and a traversable cell are different things: items, authored
 * entry markers, diagonal free halves and automatic doors can connect
 * rooms without being suitable places to instantiate participants.
 * Avoid floor-changing / height events in this same-floor search. */
int zt_mp_spawn_native(const uint8_t *ram,const uint8_t *rom,size_t len,unsigned floor,const uint8_t occupied[1024],unsigned seed,int spread,int authored_seed,unsigned *out){
    if(!ram||!rom||len<0xe33e||floor>=16||seed>=1024)return 0;
    static const uint8_t sides[]={15,0,9,5,6,10};
    uint8_t edges[1024],safe[1024];
    for(unsigned c=0;c<1024;c++){
        unsigned p=ram[0x7bc6+ram[0x7cd6+1024*floor+c]],s=rom[0xe23e + p],event=rom[0xa20a+p];
        edges[c]=(uint8_t)((!event||event==11||event==12||c==seed)?sides[s<6?s:0]:0);
        safe[c]=(uint8_t)(p==0||(authored_seed&&c==seed&&p==119&&!event&&s==0));
    }
    return spawn_search(edges,safe,occupied,seed,spread,out);
}
