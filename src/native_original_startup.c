#define _POSIX_C_SOURCE 200809L
#include "native_original_startup.h"
#include "native_original_vblank.h"
#include "native_original_bulk.h"
#include "native_original_menu_selection.h"
#include "startup_menu_r44.h"
#include "vdp_command_queue_r40.h"
#include "menu_graphics_r43.h"
#include "native_original_hud_d98e.h"
#include "native_original_counter_1e00e.h"
#include "native_original_mode_r143.h"
#include "native_original_vdp_setup_r143.h"
#include "native_original_builder_r144.h"
#include "native_original_palette_r145.h"
#include "native_original_joypad_r146.h"
#include "menu_input_r43.h"
#include "native_original_menu_anim_r147.h"
#include <errno.h>
#include <string.h>
#include <time.h>

typedef struct {
    ZTNativeOriginalStartup *state;
    ZTZ80SoundQueueR17 *audio;
} ZTStartupBridge;

static int pulse_recovered_irq(void *opaque, const ZTBus *bus) {
    struct timespec delay={0,16666667L};
    ZTStartupBridge *bridge=(ZTStartupBridge *)opaque;
    /* Host clock/IRQ scheduling drives the ORIGINAL FF0000 frame-counter
       handshake. Do not claim this is the Genesis' cycle-exact VBlank. */
    while (nanosleep(&delay,&delay)!=0) {
        if(errno!=EINTR) return -1;
    }
    if(zt_native_vblank_minimal(bus)!=0)return -1;
    if(bridge && bridge->state && bridge->state->on_frame)
        return bridge->state->on_frame(bridge->state->frame_context,bus);
    return 0;
}

/* $079A enters $C5BB6 before touching the VDP DMA queue. The Z80
 * READY/REFUSAL handshake requires a running original sound driver, not
 * merely the copied driver bytes in ZTNativePort. A fabricated ready flag
 * would make the original game appear to boot when the hardware protocol
 * is actually missing. Expose the original PC as the true blocker. */
static int strict_vdp_queue_external(void *ctx, const ZTBus *bus,
                                     uint32_t pc) {
    ZTStartupBridge *bridge=(ZTStartupBridge *)ctx;
    (void)bus;
    bridge->state->blocked_pc=pc;
    return -1;
}

static int strict_original_call(void *ctx, const ZTBus *bus,
                                uint32_t pc, ZT44MenuRegs *regs) {
    ZTStartupBridge *bridge=ctx;
    ZTNativeOriginalStartup *state=bridge->state;
    (void)regs;
    switch(pc) {
    case 0x0C615Au:
        /* Original sound ID/class/channel dispatch. Real Z80 sound rendering
         * is still absent; lower-level effects are recorded as deferred. */
        if(zt_native_original_sound_c615a(bus,(uint16_t)regs->d0,
                                     &state->deferred_audio)!=0)break;
        ++state->completed_calls;
        return 0;
    case 0x0C683Cu:
    case 0x0C6896u: {
        unsigned ticks=0u;
        if(zt_native_original_menu_anim_r147(bus,
                pc==0x0C683Cu?1:-1,pulse_recovered_irq,bridge,&ticks)!=0)break;
        state->frames+=ticks;
        ++state->completed_calls;
        return 0;
    }
    case 0x000804u:
        if(zt_native_original_joypad_804(bus)!=0)break;
        ++state->completed_calls;
        return 0;
    case 0x013298u:
        /* Original retail 68000 at $013298 is exactly RTS (4E75):
         * $0017FC initializes A1 to this idle per-frame callback. */
        ++state->completed_calls;
        return 0;
    case 0x01F85Eu: {
        unsigned frames=0u,updates=0u;
        if(zt_native_original_palette_1f85e(bus,regs->a0,
               (uint16_t)regs->d1,pulse_recovered_irq,bridge,&frames,&updates)!=0)break;
        state->frames+=frames;
        ++state->completed_calls;
        return 0;
    }
    case 0x01F866u: {
        unsigned frames=0u,updates=0u;
        /* $C65xx confirmed selection: authentic $01F866 fade-out.
         * The original helper was reconstructed in R145, but was not
         * previously reachable through the native character-select loop.
         * No made-up level transition is performed after this callback. */
        if(zt_native_original_palette_1f866(bus,regs->a0,
               (uint16_t)regs->d1,pulse_recovered_irq,bridge,&frames,&updates)!=0)break;
        state->frames+=frames;
        ++state->completed_calls;
        return 0;
    }
    case 0x0C6A16u:
        if (zt_native_original_profile_c6a16(bus)!=0)break;
        ++state->completed_calls;
        return 0;
    case 0x0C6934u:
        if (zt_native_original_profile_c6934(bus)!=0)break;
        ++state->completed_calls;
        return 0;
    case 0x0C69B8u:
        if (zt_native_original_profile_c69b8(bus)!=0)break;
        ++state->completed_calls;
        return 0;
    case 0x002022u:
        if (zt_native_original_pattern_2022(bus,regs->a0,
               (uint16_t)regs->d0,(uint16_t)regs->d1,(uint16_t)regs->d3)!=0)break;
        ++state->completed_calls;
        return 0;
    case 0x0C6520u:
        if (zt_native_original_builder_c6520(bus)!=0)break;
        ++state->completed_calls;
        return 0;
    case 0x01F610u:
    case 0x01F62Cu:
    case 0x01F578u:
        if(zt_native_original_vdp_setup_r143(bus,pc)!=0)break;
        ++state->completed_calls;
        return 0;
    case 0x001D46u:
        if(zt_native_original_mode_1d46(bus,regs,strict_original_call,ctx)!=0)break;
        ++state->completed_calls;
        return 0;
    case 0x011286u:
        if(zt_native_original_palette_11286(bus,regs,strict_original_call,ctx)!=0)break;
        ++state->completed_calls;
        return 0;
    case 0x000BAEu:
        if(zt_native_original_cram_bae(bus,regs)!=0)break;
        ++state->completed_calls;
        return 0;
    case 0x00D494u:
        if(zt_native_original_scale_d494(bus,regs)!=0)break;
        ++state->completed_calls;
        return 0;
    case 0x01E00Eu:
        /* Original $1E00E..$1E04B, unsigned decimal-to-tile counter. */
        if(zt_native_original_counter_1e00e(bus,(uint16_t)regs->d6)!=0)break;
        ++state->completed_calls;
        return 0;
    case 0x00D98Eu:
        if(zt_native_original_hud_d98e(bus)!=0)break;
        ++state->completed_calls;
        return 0;
    case 0x002CDCu:
        /* Original $2CDC-$2CEB: saves D7, 61 NOP/DBF cycles, restores D7.
         * No observable RAM or VDP effects; CPU-cycle parity is not claimed. */
        ++state->completed_calls;
        return 0;
    case 0x00079Au: {
        uint32_t flushed=0u;
        /* R91 exact original $00079A-$000803 queue translation. Call
         * chain is blocked at Z80 readiness until the real driver protocol
         * has a native backend. No substituted DMA or false-ready result. */
        if (zt_vdp_command_flush_r40(bus,strict_vdp_queue_external,
                                     bridge,0u,64u,1024u,&flushed)!=0)
            break;
        ++state->completed_calls;
        return 0;
    }
    case 0x001A34u:
        if (zt_native_wait_vblank(bus,pulse_recovered_irq,bridge,1u)!=0) break;
        ++state->completed_calls;
        ++state->frames;
        return 0;
    case 0x001A0Cu:
        if (zt_native_vdp_blank_1a0c(bus)!=0) break;
        ++state->completed_calls;
        return 0;
    case 0x0C633Au: {
        /* 0C633A -> 0C5D90 -> 0C5C9C/0C5CE4: FF 0C to original Z80
           ring; no guessed music/audio device used. */
        if (!bridge->audio ||
            zt_z80_sound_command_r17(bridge->audio,0x0Cu,NULL,0u)!=0) break;
        ++state->completed_calls;
        return 0;
    }
    case 0x00E238u: {
        /* Original instruction 00E238: MOVE.B (4,PC,D3.W),D3.
         * PC for this addressing mode is the displacement word at E23A;
         * index register is SIGN-EXTENDED low D3.W. Preserve D3 upper bits. */
        int64_t addr = (int64_t)0xE23Eu + (int16_t)(uint16_t)regs->d3;
        uint8_t mapped;
        if (!bus || !bus->read8 || addr < 0 || addr >= 0x200000) break;
        mapped = bus->read8(bus->context,(uint32_t)addr);
        regs->d3 = (regs->d3 & 0xFFFFFF00u) | mapped;
        ++state->completed_calls;
        return 0;
    }
    case 0x05755Eu:
        if (zt_native_menu_selection_5755e(bus,regs)!=0) break;
        ++state->completed_calls;
        return 0;
    case 0x001F72u:
        if (zt_native_original_bulk_1f72(bus,regs)!=0) break;
        ++state->completed_calls;
        return 0;
    case 0x000CAAu:
        if (!bus || !bus->write16 || !bus->write32) break;
        bus->write32(bus->context,0xC00004u,0x40000000u);
        for(unsigned i=0;i<32u;i++)bus->write32(bus->context,0xC00000u,0u);
        bus->write32(bus->context,0xC00004u,0x60000003u);
        for(unsigned i=0;i<2048u;i++)bus->write16(bus->context,0xC00000u,0x8000u);
        bus->write32(bus->context,0xC00004u,0x7C000002u);
        for(unsigned i=0;i<2u;i++)bus->write16(bus->context,0xC00000u,0u);
        bus->write32(bus->context,0xC00004u,0x40000010u);
        for(unsigned i=0;i<2u;i++)bus->write16(bus->context,0xC00000u,0u);
        ++state->completed_calls;
        return 0;
    case 0x000C5Au:
        if (!bus || !bus->write16 || !bus->write32) break;
        bus->write32(bus->context,0xC00004u,0x40000003u);
        for(unsigned i=0;i<1792u;i++)bus->write16(bus->context,0xC00000u,0u);
        bus->write32(bus->context,0xC00004u,0x7C000002u);
        for(unsigned i=0;i<2u;i++)bus->write16(bus->context,0xC00000u,0u);
        bus->write32(bus->context,0xC00004u,0x40000010u);
        for(unsigned i=0;i<2u;i++)bus->write16(bus->context,0xC00000u,0u);
        ++state->completed_calls;
        return 0;
    default: break;
    }
    if(state->blocked_pc==0u)state->blocked_pc=pc;
    return -1;
}
int zt_native_original_startup_with_audio(const ZTBus *bus,
                                           ZTZ80SoundQueueR17 *audio,
                                           ZTNativeOriginalStartup *state) {
    ZTStartupBridge bridge;
    int status;
    if(!bus || !state) return -1;
    memset(state,0,sizeof(*state));
    bridge.state=state;
    bridge.audio=audio;
    status=zt44_startup_menu(bus,strict_original_call,&bridge,1u);
    if(state->blocked_pc!=0u) return -2;
    return status;
}
int zt_native_original_startup(const ZTBus *bus,
                               ZTNativeOriginalStartup *state) {
    return zt_native_original_startup_with_audio(bus,NULL,state);
}

/* The R43 $29DA graphics initializer belongs to the authentic five-slot
 * menu path whose selection controller lives at $C6362 (referenced from
 * $0E0A and $1802). Do not confuse this with R44's $2CEC level/status
 * selection screen. Both original source models remain available. */
static int strict_graphics_call(void *ctx, const ZTBus *bus, uint32_t pc,
                                uint32_t *a0,uint32_t *d0,uint32_t *d1,
                                uint32_t *d2,uint32_t *d3,uint32_t *d6) {
    ZT44MenuRegs r={0};
    r.a0=*a0;r.d0=*d0;r.d1=*d1;r.d2=*d2;r.d3=*d3;r.d6=*d6;
    if(strict_original_call(ctx,bus,pc,&r)!=0)return -1;
    *a0=r.a0;*d0=r.d0;*d1=r.d1;*d2=r.d2;*d3=r.d3;*d6=r.d6;
    return 0;
}
static int strict_controller_call(void *ctx, const ZTBus *bus,
                                  uint32_t pc, uint32_t a0, uint16_t d0,
                                  uint16_t d1, uint16_t d3) {
    ZT44MenuRegs r={0};
    r.a0=a0;r.d0=d0;r.d1=d1;r.d3=d3;
    /* Original $C63FC is JSR (A1), and $17FC sets A1=$013298.
       Resolve the saved-A1 sentinel; do not call an invented handler. */
    if(pc==0xFFFFFFFFu)pc=a0;
    return strict_original_call(ctx,bus,pc,&r);
}
int zt_native_original_title_graphics_with_audio(const ZTBus *bus,
                               ZTZ80SoundQueueR17 *audio,
                               ZTNativeOriginalStartup *state) {
    ZTStartupBridge bridge;
    int status;
    if(!bus||!state)return -1;
    memset(state,0,sizeof(*state));
    bridge.state=state;
    bridge.audio=audio;
    status=zt43_menu_graphics_setup(bus,strict_graphics_call,&bridge);
    if(state->blocked_pc!=0u)return -2;
    if(status==0) {
        /* Graphics staging succeeded, but ORIGINAL menu controller ($C6362)
           is only partially implemented. Verify its first real external callback;
           never claim we have booted the interactive title screen. */
        if (zt43_menu_controller(bus,strict_controller_call,&bridge,0x013298u,1u)!=0) {
            if(state->blocked_pc!=0u)return -2;
            /* One authentic controller frame was polled. The full original
             * menu loop still requires persistent live host state. */
            return -4;
        }
    }
    return status;
}

/* Host-native persistent frame adapter for the recovered inner loop of
 * R91 menu_input_r43.c / original $C63F4..$C651E. Its caller schedules
 * successive frames; do not re-run $C6362 initialization every tick. */
int zt_native_original_menu_step_with_audio(const ZTBus *bus,
              ZTZ80SoundQueueR17 *audio, ZTNativeOriginalStartup *state){
    ZTStartupBridge bridge;
    ZT44MenuRegs r={0};
    uint8_t current,previous;
    uint16_t choice;
    int action;
    if(!bus || !state || !bus->read8 || !bus->read16 || !bus->write16)return -1;
    if(state->blocked_pc)return -2;
    bridge.state=state;bridge.audio=audio;
    if(strict_original_call(&bridge,bus,0x001A34u,&r)!=0 ||
       strict_original_call(&bridge,bus,0x013298u,&r)!=0 ||
       strict_original_call(&bridge,bus,0x000804u,&r)!=0)return -2;
    current=bus->read8(bus->context,0xff002eu);
    previous=bus->read8(bus->context,0xff0032u);
    if(((current&1u)!=0u) && ((previous&1u)==0u)){
        r.d0=0x6bu;
        if(strict_original_call(&bridge,bus,0x0c615au,&r)!=0)return -2;
        choice=(uint16_t)(bus->read16(bus->context,0xff1030u)+1u);
        if(choice>=5u)choice=0u;
        bus->write16(bus->context,0xff1030u,choice);
        if(strict_original_call(&bridge,bus,0x0c683cu,&r)!=0)return -2;
        return 1;
    }
    if(((current&2u)!=0u) && ((previous&2u)==0u)){
        r.d0=0x6bu;
        if(strict_original_call(&bridge,bus,0x0c615au,&r)!=0)return -2;
        choice=(uint16_t)(bus->read16(bus->context,0xff1030u)-1u);
        if((int16_t)choice<0)choice=4u;
        bus->write16(bus->context,0xff1030u,choice);
        if(strict_original_call(&bridge,bus,0x0c6896u,&r)!=0)return -2;
        return 1;
    }
    action=(current & (uint8_t)~previous & 0xf0u)!=0u;
    if(!action)return 1;
    choice=bus->read16(bus->context,0xff1030u);
    if(choice>=5u)return -1;
    r.d0=bus->read8(bus->context,0xff28ecu+choice)==1u?0x6bu:0x69u;
    if(strict_original_call(&bridge,bus,0x0c615au,&r)!=0)return -2;
    if(r.d0==0x69u)return 1;
    r.a0=0xff0776u;r.d1=4u;
    if(strict_original_call(&bridge,bus,0x01f866u,&r)!=0)return -2;
    return 0;
}
