#include "native_cheats_r165.h"
#include "native_game_r158.h"
#include "native_enhancements_r160.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

/* The unit runner models the original main-loop visibility predicate. */
int zt_r164_in_gameplay(const ZTR158Game *g){
    return g && g->head_valid && g->vblanks-g->head_seen_vblank<90u;
}
static void ck(int x,const char *why){
    if(!x){fprintf(stderr,"FAIL: %s\n",why);exit(1);}
}
int main(void){
    ZTR158Game *g=calloc(1u,sizeof *g);uint8_t *rom=calloc(0x12000u,1u);
    ZTR165Cheats tmp; ZTR160Enhancements enh;
    const char *cf="/tmp/r165_cheat_test.cfg",*ef="/tmp/r165_enhance_test.cfg";
    ck(g&&rom,"allocation");
    pthread_mutex_init(&g->lock,NULL);
    g->cpu.ram=g->ram;g->cpu.rom=rom;g->cpu.rom_len=0x12000u;
    g->cpu.user=g;g->cpu.ram_write16_filter=zt_r165_ammo_write_filter;
    g->thread_started=1;g->state=ZT_R158_AT_VBLANK;
    g->head_valid=1;g->head_seen_vblank=5u;g->vblanks=6u;
    zt_r165_cheats_defaults(&tmp);
    ck(!tmp.infinite_health&&!tmp.infinite_ammo&&!tmp.invincibility&&!tmp.no_clip,"cheats default off");
    ck(zt_r165_game_set_options(g,0,0,0,0,0)==0,"disabled settings");
    g->cpu.z=1;zt_r165_skip_damage_when_invincible(&g->cpu);
    ck(g->cpu.z==1,"damage code original when cheat disabled");
    g->ram[0x0DE4]=0;g->ram[0x0DE5]=70;g->ram[0x0DE6]=0;g->ram[0x0DE7]=100;
    zt_r165_restore_health_after_hit(&g->cpu);
    ck(g->ram[0x0DE5]==70,"health damage retained without cheat");
    g->ram[0x0DF0]=1;g->ram[0x0DF1]=2;g->ram[0x0DF2]=3;g->ram[0x0DF3]=4;
    zt_r165_clear_hit_knockback(&g->cpu);
    ck(g->ram[0x0DF0]==1&&g->ram[0x0DF3]==4,"original hit impulse retained");
    ck(zt_r165_game_set_options(g,1,0,0,1,0)==0,"health / knockback options");
    zt_r165_restore_health_after_hit(&g->cpu);
    ck(g->ram[0x0DE5]==100,"pre-hit health restored");
    zt_r165_clear_hit_knockback(&g->cpu);
    ck(!g->ram[0x0DF0]&&!g->ram[0x0DF1]&&!g->ram[0x0DF2]&&!g->ram[0x0DF3],"attack impulse zeroed");
    ck(zt_r165_game_set_options(g,0,0,1,0,0)==0,"invincibility option");
    g->cpu.z=1;zt_r165_skip_damage_when_invincible(&g->cpu);
    ck(g->cpu.z==0,"original branch takes no-damage path");
    g->ram[0x1036]=0;g->ram[0x1037]=8; /* 99-unit ammo kind */
    g->ram[0x1038]=1;g->ram[0x1039]=0; /* last round */
    rom[0x11240u+16u]=0x63;rom[0x11241u+16u]=0;
    ck(zt_r165_game_set_options(g,0,1,0,0,0)==0,"infinite ammo option");
    ck(g->ram[0x1038]==2&&g->ram[0x1039]==0,"last round safety buffer");
    zt_mem_wr16(&g->cpu,0xFF1038u,0x100u);
    ck(g->ram[0x1038]==2&&g->ram[0x1039]==0,"ammo decrement blocked");
    zt_mem_wr16(&g->cpu,0xFF1038u,0x300u);
    ck(g->ram[0x1038]==3&&g->ram[0x1039]==0,"ammo pickup not blocked");
    g->ram[0x103Au]=0;g->ram[0x103Bu]=3;
    zt_mem_wr16(&g->cpu,0xFF103Au,1u);
    ck(g->ram[0x103Bu]==1,"non-ammo data unaffected");
    ck(zt_r165_game_set_options(g,0,0,0,0,0)==0,"switch all off");
    zt_mem_wr16(&g->cpu,0xFF1038u,0x100u);
    ck(g->ram[0x1038]==1,"ammo decrements normally after disabled");
    ck(zt_r165_game_set_options(g,1,1,1,1,1)==0,"enable all");
    g->cpu.d[0]=0x432;g->cpu.d[4]=0x567;
    ck(!zt_r245_noclip_move(&g->cpu),"no clip default leaves original probe active");
    ck(!zt_r245_set_noclip(g,1),"enable no clip");
    ck(zt_r245_noclip_move(&g->cpu)&&RD16(&g->cpu,0xff0dec)==0x432&&RD16(&g->cpu,0xff0dee)==0x567,"accept proposed position");
    ZTCpu copy=g->cpu;ck(!zt_r245_noclip_move(&copy),"scratch CPU cannot use live cheat");
    g->cpu.d[0]=0xffff;g->cpu.d[4]=0x2000;
    ck(zt_r245_noclip_move(&g->cpu)&&RD16(&g->cpu,0xff0dec)==0x100&&RD16(&g->cpu,0xff0dee)==0x1eff,"retain outer map bounds");
    ck(zt_r245_request_kill(g)==-1,"no valid current floor, kill rejected");
    /* Scope is physical floor, not campaign target; only its own enemy
     * markers and matching active actors are changed. */
    WR32(&g->cpu,0xff1024,0xff7cd6);WR16(&g->cpu,0xff1028,0);WR16(&g->cpu,0xff1030,2);
    g->ram[0x28fc]=1;
    for(unsigned t=0;t<10;t++){
        rom[0xab0c + 38*t+24]=0x65+t;rom[0xab0c + 38*t+25]=0x40+t;
        rom[0xaa0c + 0x65+t]=0x40+t;g->ram[0x62c6+0x40+t]=0x40+t;
        g->ram[0x7bc6+0x40+t]=0x40+t;g->ram[0x7bc6+0x65+t]=0x65+t;
    }
    g->ram[0x7cd6+100]=0x65;g->ram[0x7cd6+1024+100]=0x65;
    g->ram[0x7cd6+101]=7;
    uint32_t a=0xff11e8,b=a+76,c=b+76;
    WR32(&g->cpu,0xff24ea,a);WR16(&g->cpu,0xff24e8,3);
    WR32(&g->cpu,a,b);WR32(&g->cpu,b,c);WR32(&g->cpu,c,0);
    WR16(&g->cpu,a+4,0x14);WR16(&g->cpu,b+4,0x14);WR16(&g->cpu,c+4,0x10);
    WR8(&g->cpu,a+50,0);WR8(&g->cpu,b+50,1);WR8(&g->cpu,c+50,0);
    ck(!zt_r245_request_kill(g),"request scoped to current player and floor");
    WR16(&g->cpu,0xff1030,3);zt_r245_service_kill(g);
    ck(g->r245_kill_status==2&&g->ram[0x7cd6+100]==0x65&&RD16(&g->cpu,0xff24e8)==3,"changed character rejects queued request");
    WR16(&g->cpu,0xff1030,2);ck(!zt_r245_request_kill(g),"queue same floor");zt_r245_service_kill(g);
    ck(g->r245_kill_status==1&&g->r245_kill_active==1&&g->r245_kill_dormant==1,"one active and one dormant target");
    ck(g->ram[0x7cd6+100]==0x40&&g->ram[0x7cd6+1024+100]==0x65&&g->ram[0x7cd6+101]==7,"other floor and non-enemy tile untouched");
    ck(RD32(&g->cpu,0xff24ea)==b&&RD32(&g->cpu,b)==c&&RD16(&g->cpu,b+4)==0x14&&RD16(&g->cpu,c+4)==0x10&&RD16(&g->cpu,0xff24e8)==2,"other floor actor and non-enemy retained");
    g->ram[0x7cd6+100]=0x65;zt_r245_service_kill(g);ck(g->ram[0x7cd6+100]==0x65,"one-shot, no persistent killing");
    tmp=g->cheats;
    ck(zt_r165_cheats_save(&tmp,cf)==0,"cheat settings save");
    zt_r165_cheats_defaults(&tmp);
    ck(zt_r165_cheats_load(&tmp,cf)==0&&tmp.invincibility&&tmp.infinite_ammo&&tmp.infinite_health&&tmp.no_clip,"cheat settings reload");
    zt_r160_enhancements_defaults(&enh);
    enh.disable_player_knockback=1;enh.skip_intro_parts=1;
    ck(zt_r160_enhancements_save(&enh,ef)==0,"enhancement save");
    zt_r160_enhancements_defaults(&enh);
    ck(zt_r160_enhancements_load(&enh,ef)==0&&enh.disable_player_knockback&&enh.skip_intro_parts,"enhancement reload");
    g->state=ZT_R158_RUNNING;
    ck(zt_r165_game_set_options(g,0,0,0,0,0)==-1,"cannot mutate while running");
    unlink(cf);unlink(ef);pthread_mutex_destroy(&g->lock);free(rom);free(g);
    puts("PASS R165 native cheats and knockback hooks");return 0;
}
