#include "../new/multiplayer/zt_mp_combat.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
static unsigned got[16], count;
static int sink(void *u,const ZtMpCombatSound *s,size_t n){(void)u;assert(n<=16);for(size_t i=0;i<n;i++)got[i]=s[i].sound;count=(unsigned)n;return 1;}
int main(void){
    ZtMpCombatWorld w={0};w.clock.initialized=1;w.clock.level=0;w.clock.last_tick=1;
    w.result.behavior.attack_count=4;
    for(unsigned i=0;i<4;i++){w.result.listeners[i]=3;w.result.behavior.attack[i].sound=i==3?30:27;w.result.behavior.attack[i].peer=i==1?1:0;w.result.behavior.attack[i].player_pain=i<2;}
    for(unsigned viewer=0;viewer<2;viewer++)for(unsigned mask=0;mask<4;mask++){
        ZtMpCombatAudioCursor c={0};count=0;
        assert(zt_mp_combat_audio_preferences(&w,viewer,&c,sink,NULL,mask)==1);
        assert(count==4u-(mask&1u)-((mask>>1)&1u));assert(got[count-2]==27&&got[count-1]==30);
        assert(zt_mp_combat_audio_preferences(&w,viewer,&c,sink,NULL,mask)==0);
    }
    puts("PASS per-victim pain preference: all masks and two listeners; normal sound 27 and ranged sound retained; no replay");return 0;
}
