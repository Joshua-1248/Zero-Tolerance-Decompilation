#include "port.h"
#include "z80_sound_handlers_r19.h"
#include <string.h>

/* Original commands are framed as $FF, ID, data... in a 64-byte Z80 FIFO.
 * Keep the read cursor behind any incomplete, deferred or unresolved handler.
 * Important: R19's table incorrectly says ID $02 takes 0 arguments; nested
 * Z80 $172A reads two. This command stays BLOCKED until its true handler is
 * completely reconstructed, preventing subsequent stream desynchronization.
 * This never fabricates YM2612/PSG writes or plays synthesized sounds. */
int zt_port_pump_z80_sounds(ZTNativePort *port, unsigned max_commands,
                             ZTNativeAudioPumpResult *result) {
    ZTZ80SoundQueueR17 *queue;
    unsigned producer, consumer;
    ZTNativeAudioPumpResult outcome = {0};
    if (!port || !result || !port->native.rom || !max_commands)
        return -1;
    queue = &port->z80_commands;
    producer = queue->ram[ZT_Z80_RING_CURSOR_R17];
    consumer = queue->ram[ZT_Z80_READ_CURSOR_R18];
    if (producer >= ZT_Z80_RING_LENGTH_R17 ||
        consumer >= ZT_Z80_RING_LENGTH_R17) return -1;
    while (consumer != producer && outcome.applied < max_commands) {
        unsigned available = (producer + 64u - consumer) & 63u;
        uint8_t first = queue->ram[ZT_Z80_RING_DATA_R17 + consumer];
        uint8_t id;
        const ZTZ80CommandSpecR19 *spec;
        uint8_t args[12] = {0};
        ZTZ80SoundQueueR17 next;
        ZTZ80ApplyResultR19 applied;
        unsigned packet;
        if (first != 0xFFu) {
            consumer = (consumer + 1u) & 63u;
            queue->ram[ZT_Z80_READ_CURSOR_R18] = (uint8_t)consumer;
            ++outcome.ignored_untagged;
            continue;
        }
        if (available < 2u) {
            outcome.incomplete = 1u;
            break;
        }
        id = queue->ram[ZT_Z80_RING_DATA_R17 + ((consumer+1u)&63u)];
        spec = zt_z80_sound_spec_r19(id);
        if (!spec || !spec->has_native_local_model ||
            spec->argument_count == 0xFFu || id == 0x02u ||
            spec->argument_count > sizeof(args)) {
            outcome.blocked = 1u;
            outcome.blocked_command = id;
            break;
        }
        packet = 2u + spec->argument_count;
        if (available < packet) {
            outcome.incomplete = 1u;
            break;
        }
        for (unsigned i=0u; i<spec->argument_count; ++i)
            args[i] = queue->ram[ZT_Z80_RING_DATA_R17 +
                                 ((consumer+2u+i)&63u)];
        /* Apply to a staging Z80 image. A deferred hardware callback MUST
         * leave the full command pending, with no channel state published. */
        next = *queue;
        applied = zt_z80_sound_apply_r19(&next, id, args,
                                         spec->argument_count, NULL, NULL);
        if (applied != ZT_Z80_R19_APPLIED) {
            outcome.blocked = 1u;
            outcome.blocked_command = id;
            break;
        }
        consumer = (consumer + packet) & 63u;
        next.ram[ZT_Z80_READ_CURSOR_R18] = (uint8_t)consumer;
        *queue = next;
        ++outcome.applied;
    }
    *result = outcome;
    return 0;
}
