#include "../new/multiplayer/zt_mp_mode.c"
#include "retail_rom_check.h"
#include <assert.h>
static void dead(ZtMpCombatMember *a){a->alive=0;put(a->ram,0xde4,0);put(a->ram,0xde6,0);put(a->ram,0xde2,1);}
int main(int argc,char **argv){assert(argc==2);uint8_t *rom=malloc(2097152);FILE *f=fopen(argv[1],"rb");assert(rom&&f&&fread(rom,1,2097152,f)==2097152&&fgetc(f)==EOF);fclose(f);assert(zt_test_is_exact_retail_rom(rom,2097152));unsigned frames=0,cases=0;
for(unsigned level=0;level<48;level+=16)for(unsigned expanded=0;expanded<2;expanded++){
 ZtMpSetup setup;zt_mp_defaults(&setup);setup.enabled=1;setup.deathmatch=0;setup.level=level;setup.humans=level==32?4:level==16?1:2;setup.bots=level==16?2:0;setup.score_limit=setup.time_limit=0;for(unsigned j=0;j<setup.humans;j++)setup.character[j]=(uint8_t)j;
 ZtMpMode*m=zt_mp_mode_start(rom,2097152,&setup,expanded,0,100,1);assert(m);ZtMpCommand cmd[36]={0};ZtMpCombatWorld*w=m->session.worlds[level].context;unsigned n=setup.humans+setup.bots;
 for(unsigned i=0;i<n-1;i++){dead(m->session.actors[i]);}assert(zt_mp_mode_tick(m,cmd)==1&&!zt_mp_mode_cutscene(m));
 dead(m->session.actors[n-1]);if(level==32)w->pending_transition.countdown=1;
 assert(zt_mp_mode_tick(m,cmd)==1&&zt_mp_mode_cutscene(m)&&m->defeat);uint64_t ticks=m->session.ticks,audio=m->ending->audio.frames_out;uint8_t snapshot[RAM];memcpy(snapshot,w->ram,RAM);unsigned different=0,last=0,i;int result=1;uint32_t ref[320*224];
 for(i=0;i<2000&&result==1;i++){cmd[0].pad=i<30?16:i<250?0:((i%60<8)?16:0);result=zt_mp_mode_vblank(m,cmd);if(result<0)fprintf(stderr,"fault %x %x last=%x field=%u\n",m->ending->cpu.fault_pc,m->ending->cpu.fault_info,m->ending->cpu.last_pc,i);assert(result>=0);assert(m->session.ticks==ticks&&!memcmp(snapshot,w->ram,RAM));if(result==1){const uint32_t*p;unsigned x,y;assert(zt_mp_mode_frame(m,&p,&x,&y)&&x==320&&y==224&&!zt_mp_mode_view(m,0));assert(!zt_native_menu_vdp_frame(&m->ending->vdp,ref,320,320,224)&&!memcmp(p,ref,sizeof ref));unsigned hash=0;for(unsigned j=0;j<320*224;j++)hash=hash*33u+p[j];if(hash!=last)different++;last=hash;frames++;}}
 if(result!=0)fprintf(stderr,"timeout last=%x irq=%x map=%u sp=%x fields=%u\n",m->ending->cpu.last_pc,m->ending->irq_pc,m->ending->ram[0x28fc],m->ending->cpu.a[7],i);
 assert(result==0&&m->session.finished&&different>5&&m->ending->audio.frames_out>audio);printf("PASS defeat map=%u expanded=%u humans=%u bots=%u fields=%u changed=%u\n",level,expanded,setup.humans,setup.bots,i,different);fflush(stdout);cases++;zt_mp_mode_stop(m);
}
ZtMpSetup dm;zt_mp_defaults(&dm);dm.enabled=1;dm.deathmatch=1;dm.level=0;dm.humans=2;dm.score_limit=dm.time_limit=0;ZtMpMode*m=zt_mp_mode_start(rom,2097152,&dm,0,0,100,1);assert(m);dead(m->session.actors[0]);dead(m->session.actors[1]);ZtMpCommand cmd[36]={0};for(unsigned i=0;i<47;i++)assert(zt_mp_mode_tick(m,cmd)==1&&!zt_mp_mode_cutscene(m));assert(((ZtMpCombatMember*)m->session.actors[0])->alive&&((ZtMpCombatMember*)m->session.actors[1])->alive);zt_mp_mode_stop(m);free(rom);printf("PASS %u co-op defeats, %u exact native frames; deathmatch respawns\n",cases,frames);return 0;}
