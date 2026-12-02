#ifndef ZT_NATIVE_PREFERENCES_R319_H
#define ZT_NATIVE_PREFERENCES_R319_H
#include <stdio.h>
#include <stdint.h>
/* Missing/old config retains original pain sounds. */
static inline int zt_r319_preferences_load(const char *path){
    int on=1; char line[96]; FILE *f=fopen(path,"r");
    if(!f)return on;
    while(fgets(line,sizeof line,f)){
        int v; char extra;
        if(sscanf(line,"player_pain_sounds=%d %c",&v,&extra)==1&&(v==0||v==1))on=v;
    }
    fclose(f);return on;
}
static inline int zt_r319_preferences_save(const char *path,int on){
    FILE *f=fopen(path,"w"); if(!f)return -1;
    int result=fprintf(f,"# Player preferences\nplayer_pain_sounds=%d\n",!!on);
    return fclose(f)==0&&result>=0?0:-1;
}
/* Sound 27 is also used by ordinary melee and enemy attack starts. Only
 * original damage/contact sites with the local player as victim qualify. */
static inline int zt_r319_is_player_pain(unsigned site,unsigned sound,uint32_t victim){
    if(sound!=27u)return 0;
    if(site==0xE690u)return 1; /* original unprotected fire path */
    return (victim&0xffffffu)==0xff119cu &&
        (site==0x1602cu||site==0x196bau||site==0x1a5e0u||site==0x1aa10u);
}
#endif
