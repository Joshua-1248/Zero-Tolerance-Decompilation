#include "native_controls_r159.h"
#include "native_game_r158.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int16_t word(const ZTCpu *c,unsigned a){
    uint16_t v=(uint16_t)((c->ram[a]<<8)|c->ram[a+1]);
    return (int16_t)v;
}
static void setword(ZTCpu *c,unsigned a,int value){
    uint16_t v=(uint16_t)value;c->ram[a]=(uint8_t)(v>>8);c->ram[a+1]=(uint8_t)v;
}
int main(void){
    ZTR159Controls cfg;unsigned char keys[ZT_R159_ACTIONS]={0};
    ZTHostGamepadR151 pad;ZTR160Motion motion;uint8_t bits;
    ZTR158Game *g=calloc(1,sizeof(*g));
    assert(g);g->cpu.user=g;g->cpu.ram=g->ram;
    zt_r159_controls_defaults(&cfg);
    zt_host_pad_init(&pad);pad.fd=0;pad.enabled=1;pad.axis_count=4;
    pad.axes[0]=-22000;pad.axes[1]=-24000;pad.axes[3]=11000;
    zt_r160_modern_sample(&cfg,keys,&pad,&motion,&bits);
    assert(bits==0 && motion.enabled);
    assert(motion.forward>0 && motion.forward<32767);
    assert(motion.lateral<0 && motion.lateral>-32767);
    assert(motion.turn>0 && motion.turn<32767);
    g->modern_motion=motion;
    zt_r160_apply_motion(&g->cpu);
    assert(word(&g->cpu,0x0E84)>0 && word(&g->cpu,0x0E84)<40);
    assert(word(&g->cpu,0x0E88)<0 && word(&g->cpu,0x0E88)>-40);
    assert(word(&g->cpu,0x0E80)>0 && word(&g->cpu,0x0E80)<16);
    assert(g->ram[0x2E]==0); /* no A, never fake an attack or modifier */
    memset(keys,0,sizeof keys);pad.axes[0]=pad.axes[1]=pad.axes[3]=0;
    keys[ZT_R159_FIRE]=1;keys[ZT_R159_NEXT]=1;
    keys[ZT_R159_JUMP]=1;keys[ZT_R159_STRAFE_RIGHT]=1;
    zt_r160_modern_sample(&cfg,keys,&pad,&motion,&bits);
    assert(bits==0x30); /* B+C, not Genesis A */
    assert(motion.jump && motion.lateral==32767);
    g->modern_motion=motion;zt_r160_apply_motion(&g->cpu);
    assert(word(&g->cpu,0x0E88)==40);
    assert(word(&g->cpu,0x0E20)==9 && word(&g->cpu,0x0E1A)==0);
    setword(&g->cpu,0x0E20,0);zt_r160_apply_motion(&g->cpu);
    assert(word(&g->cpu,0x0E20)==0); /* held jump doesn't re-trigger */
    keys[ZT_R159_JUMP]=0;keys[ZT_R159_CROUCH]=1;
    zt_r160_modern_sample(&cfg,keys,&pad,&motion,&bits);
    g->modern_motion=motion;zt_r160_apply_motion(&g->cpu);
    assert(word(&g->cpu,0x0E1C)==-16 && word(&g->cpu,0x0E24)==30);
    /* Quick Turn is a discrete original angle-state update, not a pad combo.
     * Simulate key press/release sampled by host VBlanks before a slow tick. */
    memset(keys,0,sizeof keys);
    keys[ZT_R159_QUICK_TURN]=1;
    zt_r160_modern_sample(&cfg,keys,&pad,&motion,&bits);
    assert(bits==0 && motion.quick_turn==1 && motion.turn==0);
    setword(&g->cpu,0x0E04,500);
    zt_r160_sample_quick_turn(g,&motion);
    keys[ZT_R159_QUICK_TURN]=0;
    zt_r160_modern_sample(&cfg,keys,&pad,&motion,&bits);
    zt_r160_sample_quick_turn(g,&motion);
    assert(g->modern_quick_turn_pending==1);
    g->modern_motion=motion;
    zt_r160_apply_motion(&g->cpu);
    assert(word(&g->cpu,0x0E04)==244 && !g->modern_quick_turn_pending);
    zt_r160_apply_motion(&g->cpu);
    assert(word(&g->cpu,0x0E04)==244); /* one turn, no repeats */
    /* Holding the key cannot retrigger a turn even across many updates. */
    keys[ZT_R159_QUICK_TURN]=1;
    zt_r160_modern_sample(&cfg,keys,&pad,&motion,&bits);
    zt_r160_sample_quick_turn(g,&motion);
    g->modern_motion=motion;zt_r160_apply_motion(&g->cpu);
    assert(word(&g->cpu,0x0E04)==500);
    for(int i=0;i<12;i++){
        zt_r160_sample_quick_turn(g,&motion);
        zt_r160_apply_motion(&g->cpu);
        assert(word(&g->cpu,0x0E04)==500);
    }
    /* Ignore the Quick Turn while the original script controls the player;
     * retain its edge until player controls resume. */
    keys[ZT_R159_QUICK_TURN]=0;
    zt_r160_modern_sample(&cfg,keys,&pad,&motion,&bits);
    zt_r160_sample_quick_turn(g,&motion);
    keys[ZT_R159_QUICK_TURN]=1;
    zt_r160_modern_sample(&cfg,keys,&pad,&motion,&bits);
    zt_r160_sample_quick_turn(g,&motion);
    g->modern_motion=motion;
    setword(&g->cpu,0x0DE2,1);
    zt_r160_apply_motion(&g->cpu);
    assert(word(&g->cpu,0x0E04)==500 && g->modern_quick_turn_pending);
    setword(&g->cpu,0x0DE2,0);
    zt_r160_apply_motion(&g->cpu);
    assert(word(&g->cpu,0x0E04)==244 && !g->modern_quick_turn_pending);
    /* An AVP-style gamepad binding supplies the same discrete action; no
     * joystick-to-Genesis A/B/C chord may be introduced. */
    keys[ZT_R159_QUICK_TURN]=0;
    zt_r160_modern_sample(&cfg,keys,&pad,&motion,&bits);
    zt_r160_sample_quick_turn(g,&motion); /* release previous Q press */
    cfg.pad[ZT_R159_QUICK_TURN]=5;
    pad.button_count=8;pad.buttons[5]=1;
    zt_r160_modern_sample(&cfg,keys,&pad,&motion,&bits);
    assert(bits==0 && motion.quick_turn);
    zt_r160_sample_quick_turn(g,&motion);
    g->modern_motion=motion;zt_r160_apply_motion(&g->cpu);
    assert(word(&g->cpu,0x0E04)==500);
    pad.buttons[5]=0;
    zt_r160_modern_sample(&cfg,keys,&pad,&motion,&bits);
    zt_r160_sample_quick_turn(g,&motion);
    /* Original scheme disables any queued Modern action without yaw changes. */
    motion.enabled=0;
    zt_r160_sample_quick_turn(g,&motion);
    assert(!g->modern_prev_quick_turn && !g->modern_quick_turn_pending);
    g->modern_motion=motion;
    setword(&g->cpu,0x0E04,77);
    zt_r160_apply_motion(&g->cpu);
    assert(word(&g->cpu,0x0E04)==77);
    g->modern_motion.enabled=0;
    setword(&g->cpu,0x0E88,22);
    zt_r160_apply_motion(&g->cpu);
    assert(word(&g->cpu,0x0E88)==22); /* original mapping untouched */
    free(g);
    puts("PASS R160 direct analog and independent player actions");
    return 0;
}
