#include "../new/multiplayer/zt_mp_mode.c"
#include "retail_rom_check.h"
#include <assert.h>
int main(int argc,char **argv){
    assert(argc==2);uint8_t *rom=malloc(2097152);FILE *f=fopen(argv[1],"rb");assert(rom&&f&&fread(rom,1,2097152,f)==2097152);fclose(f);assert(zt_test_is_exact_retail_rom(rom,2097152));
    ZtMpSetup s;zt_mp_defaults(&s);s.enabled=1;s.humans=2;s.bots=0;s.level=0;s.character[0]=s.character[1]=0;
    ZtMpMode *m=zt_mp_mode_start(rom,2097152,&s,0,0,100,1);assert(m&&m->audio_on);
    ZTR158Game *g=m->audio.game;ZtMpCombatWorld *w=m->session.worlds[0].context;
    unsigned high=g->ram[0x15]&~3u;int muted=g->audio.muted;unsigned seq[]={3,2,0,1,3,0,3};
    for(unsigned i=0;i<sizeof seq/sizeof seq[0];i++){
        assert(zt_mp_mode_audio_options_set(m,seq[i]));assert(zt_mp_mode_audio_options_get(m)==seq[i]);assert((g->ram[0x15]&3)==seq[i]&&(g->ram[0x15]&~3u)==high);assert(!g->z80.fault&&g->audio.muted==muted);
        for(unsigned j=0;j<36;j++){ZtMpCombatMember *a=m->session.actors[j];if(a)assert((a->ram[0x15]&3)==seq[i]);}
        for(unsigned j=0;j<4;j++)assert(zt_mp_live_audio_tick(&m->audio,w,0));
    }
    puts("PASS original live sound driver: seven option settings, synchronized peers and 28 audio ticks");zt_mp_mode_stop(m);free(rom);return 0;
}
