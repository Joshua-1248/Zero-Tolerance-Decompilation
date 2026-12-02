/* Real retail enemy activation and lethal native hit. Directed starting
 * pose and reduced health, not an undirected campaign playthrough. */
#define main previous_shared_tick_test
#include "test_r420_shared_tick.c"
#undef main
#include "retail_rom_check.h"
int main(int argc,char **argv){
    assert(argc==2);uint8_t *rom=malloc(2097152);FILE *f=fopen(argv[1],"rb");assert(rom&&f&&fread(rom,1,2097152,f)==2097152&&fgetc(f)==EOF);fclose(f);assert(zt_test_is_exact_retail_rom(rom,2097152));
    for(unsigned expanded=0;expanded<2;expanded++){
        ZtMpSetup s;zt_mp_defaults(&s);s.enabled=1;s.humans=2;s.bots=0;s.level=0;s.deathmatch=0;s.score_limit=s.time_limit=0;memset(s.character,0,sizeof s.character);
        ZtMpMode *m=zt_mp_mode_start(rom,2097152,&s,expanded,0,100,1);assert(m);ZtMpCombatWorld *w=m->session.worlds[0].context;
        ZtMpCombatMember *a=m->session.actors[0],*b=m->session.actors[1];b->alive=0;put(b->ram,0xde4,0);put(b->ram,0xde6,0);put(b->ram,0xde2,1);
        const unsigned fl=3,cell=137,base=GRID+1024*fl;assert(w->ram[0x7bc6+w->ram[base+cell]]==0x65);
        static const int delta[]={32,-1,-32,1};unsigned found=0;
        for(unsigned h=0;h<4;h++){unsigned p=(unsigned)((int)cell+delta[h]);if(p>=1024||(h&1&&p/32!=cell/32)||w->ram[base+p])continue;position(a,rom,fl,p);put(a->ram,0xe04,h*128);put(a->ram,0xe00,word(rom,0x8124+4*h*128));put(a->ram,0xe02,word(rom,0x8126+4*h*128));found=1;break;}
        assert(found);put(a->ram,0xde4,1);put(a->ram,0xde6,1);ZtMpCommand cmd[36]={0};unsigned tick;
        for(tick=0;tick<150&&!zt_mp_mode_cutscene(m);tick++)assert(zt_mp_mode_tick(m,cmd)==1);
        assert(m->defeat&&!a->alive&&(w->result.defeated&1)&&word(a->ram,0x1072)==0xfff);printf("PASS real enemy lethal hit expanded=%u tick=%u raw HP=%x defeated=%llx\n",expanded,tick,word(a->ram,0xde4),(unsigned long long)w->result.defeated);zt_mp_mode_stop(m);
    }free(rom);return 0;
}
