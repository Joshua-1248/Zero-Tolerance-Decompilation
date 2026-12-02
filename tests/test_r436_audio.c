/* R436: priority sound journal uses the real parked native sound driver. */
#include "../new/multiplayer/zt_mp_mode.c"
#include "retail_rom_check.h"
#include <assert.h>
int main(int argc,char **argv){
    assert(argc==2);uint8_t *rom=malloc(2097152);FILE *f=fopen(argv[1],"rb");assert(rom&&f&&fread(rom,1,2097152,f)==2097152);fclose(f);assert(zt_test_is_exact_retail_rom(rom,2097152));
    ZtMpSetup s;zt_mp_defaults(&s);s.enabled=1;s.humans=2;s.bots=0;s.level=0;s.character[0]=s.character[1]=0;
    ZtMpMode *m=zt_mp_mode_start(rom,2097152,&s,0,0,100,1);assert(m&&m->audio_on);
    ZtMpCombatWorld *w=m->session.worlds[0].context;ZTR158Game *g=m->audio.game;
    memset(&w->result,0,sizeof w->result);w->clock=(ZtMpActorClock){1,0,1};
    w->result.behavior.attack_count=2;
    w->result.behavior.attack[0]=(ZtMpActorAttackEvent){.kind=ZT_MP_ATTACK_NATIVE_SOUND,.sound=59,.sound_preempt=1,.sound_hold=20};
    w->result.behavior.attack[1]=(ZtMpActorAttackEvent){.kind=ZT_MP_ATTACK_NATIVE_SOUND,.sound=24,.sound_preempt=1,.sound_hold=50};
    w->result.listeners[0]=w->result.listeners[1]=1;
    put(g->ram,0x2716,1);put(g->ram,0x2718,99);uint64_t before=m->audio.commands;
    assert(zt_mp_live_audio_tick(&m->audio,w,0));assert(m->audio.commands==before+2&&word(g->ram,0x2716)==0&&word(g->ram,0x2718)==50);
    for(unsigned i=49;i>0;i--){assert(zt_mp_live_audio_tick(&m->audio,w,0));assert(word(g->ram,0x2718)==i&&m->audio.commands==before+2);}
    assert(zt_mp_live_audio_tick(&m->audio,w,0)&&word(g->ram,0x2718)==0);assert(zt_mp_live_audio_tick(&m->audio,w,0)&&word(g->ram,0x2718)==0);
    puts("PASS native live sound driver priority handoff, 50 VBlank hold countdown, no replay or underflow");
    zt_mp_mode_stop(m);free(rom);return 0;
}
