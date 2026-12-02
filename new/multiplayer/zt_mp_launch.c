#ifndef ZT_R401_IN_PROCESS
#define _XOPEN_SOURCE 700
#include "zt_mp_launch.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <spawn.h>
#include <sys/wait.h>
#include <errno.h>
extern char **environ;
static char *rom_path;
int zt_mp_launch_set_rom(const char *p){char *r=p?realpath(p,NULL):NULL;if(!r)return 0;free(rom_path);rom_path=r;return 1;}
int zt_mp_launch(const ZtMpSetup *setup){
    if(!setup||!rom_path)return 0;
    ZtMpSetup s=*setup;zt_mp_validate(&s);if(!s.enabled||s.humans+s.bots<2)return 0;
    char path[4096],h[16],b[16];ssize_t n=readlink("/proc/self/exe",path,sizeof path-1);if(n<0||(size_t)n>=sizeof path-1)return 0;path[n]=0;
#ifndef ZT_R400_INTEGRATED
    char *slash=strrchr(path,'/');if(!slash)return 0;const char *bin=strstr(slash+1,"clang")?"zt_mp_r393_clang":"zt_mp_r393_gcc";if((size_t)(slash+1-path)+strlen(bin)>=sizeof path)return 0;strcpy(slash+1,bin);
#endif
    if(!zt_mp_save(&s,ZT_MP_CFG)||access(path,X_OK))return 0;
    snprintf(h,sizeof h,"%u",s.humans);snprintf(b,sizeof b,"%u",s.bots);
#ifdef ZT_R400_INTEGRATED
    char *argv[]={path,"--multiplayer-runtime",rom_path,"--new",h,b,s.deathmatch?"dm":"coop",NULL};
#else
    char *argv[]={path,rom_path,"--new",h,b,s.deathmatch?"dm":"coop",NULL};
#endif
    size_t count=0;while(environ[count])count++;char **env=calloc(count+2,sizeof *env);if(!env)return 0;size_t j=0;for(size_t i=0;i<count;i++)if(strncmp(environ[i],"ZT_MP_CONFIG=",13))env[j++]=environ[i];env[j]="ZT_MP_CONFIG=" ZT_MP_CFG;
    pid_t pid;int e=posix_spawn(&pid,path,NULL,NULL,argv,env);free(env);if(e){fprintf(stderr,"Multiplayer preview launch: %s\n",strerror(e));return 0;}
    int status;pid_t ret;do{ret=waitpid(pid,&status,0);}while(ret<0&&errno==EINTR);return ret==pid&&WIFEXITED(status)&&WEXITSTATUS(status)==0;
}

#else
typedef int zt_mp_legacy_launcher_disabled;
#endif
