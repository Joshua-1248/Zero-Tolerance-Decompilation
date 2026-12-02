/* Native original-code intro stage skip; separate from cheat unit hooks. */
#include "native_game_r158.h"

/* Scene identification uses original 68000 wait/coroutine return locations,
 * not guessed VBlank timestamps or a substitute PC frontend. The stack
 * contains the original JSR return address while a 1-VBlank wait is running.
 * Only operate when the native thread is parked at an IRQ handoff. */
int zt_r165_game_intro_stage(const ZTR158Game *g){
    uint32_t ret=0u,sp,pc;
    if(!g||!g->boot_mode||!g->thread_started||
       g->state!=ZT_R158_AT_VBLANK||g->head_valid)return 0;
    pc=g->irq_pc;
    sp=g->cpu.a[7]&0xffffu;
    if(sp<=0xfffcu){
        ret=((uint32_t)g->ram[sp]<<24)|((uint32_t)g->ram[sp+1u]<<16)|
            ((uint32_t)g->ram[sp+2u]<<8)|g->ram[sp+3u];
    }
    /* The SEGA screen uses several original $057xxx wait loops. */
    if((pc>=0x57200u&&pc<0x57600u)||
       (ret>=0x57200u&&ret<=0x57580u))return 1;
    /* Legal/copyright page: original $1CEAA and $1CEF8 loops. */
    if(ret==0x1CEB0u||ret==0x1CEFEu)return 2;
    /* Accolade logo: its driver has its own wait at $052D72/$052D7C. */
    if(pc>=0x52D40u&&pc<=0x52D90u)return 3;
    /* Technopop's animated splash, before the original title scroll. */
    if(pc==0x1F606u||pc==0x1F60Au)return 4;
    /* Original title/game menu remains interactive; never fast-forward it. */
    if(ret==0x1D14Au)return 5;
    return 0;
}

/* Only the two startup call sites at $A2C/$A32 use this adapter.  Do not
 * change the PC, virtual clock, input state or stack on a skipped call.
 * The original caller continues at $A38 and reaches the usual title setup.
 * The option is latched before the reset thread starts, not on key presses.
 * Check the live CPU identity so a scratch or offline invocation is never
 * treated as a startup skip. */
void zt_r231_boot_intro_call(ZTCpu *c,void (*original)(ZTCpu *),uint32_t ret){
    if(c->io_write==zt_r158_io_write && c->user){
        ZTR158Game *g=c->user;
        if(c==&g->cpu && g->boot_mode && g->r231_skip_boot &&
           (ret==0xA32u || ret==0xA38u)){
            g->r231_skipped_calls++;
            return;
        }
    }
    PUSH32(c,ret); original(c);
}
