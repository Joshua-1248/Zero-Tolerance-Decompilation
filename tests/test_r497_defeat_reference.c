/* R496 baseline: the same retail session keeps ticking with no living team. */
#include "../verification/r497/r496_mode_reference.h"
#include "retail_rom_check.h"
#include <assert.h>
int main(int argc,char**argv){
    assert(argc==2);uint8_t *rom=malloc(2097152);FILE *f=fopen(argv[1],"rb");assert(rom&&f&&fread(rom,1,2097152,f)==2097152&&fgetc(f)==EOF);fclose(f);assert(zt_test_is_exact_retail_rom(rom,2097152));
    ZtMpSetup s;zt_mp_defaults(&s);s.enabled=1;s.deathmatch=0;s.humans=2;s.bots=0;s.level=0;s.score_limit=s.time_limit=0;
    ZtMpMode *m=zt_mp_mode_start(rom,2097152,&s,0,0,100,1);assert(m);
    for(unsigned i=0;i<2;i++){ZtMpCombatMember *a=m->session.actors[i];a->alive=0;put(a->ram,0xde4,0);put(a->ram,0xde6,0);put(a->ram,0xde2,1);}
    ZtMpCommand cmd[36]={0};for(unsigned t=0;t<90;t++)assert(zt_mp_mode_tick(m,cmd)==1&&!zt_mp_mode_cutscene(m)&&!m->session.finished);
    printf("REPRO R496: %llu further gameplay ticks with no living participants, no defeat or completion state\n",(unsigned long long)m->session.ticks);zt_mp_mode_stop(m);free(rom);return 0;
}
