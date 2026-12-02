#include "z80_sound_queue_r17.h"

/* Unlike an emulator, this function holds the actual sound-command bytes
 * in a native Z80 RAM image. The real 68000 requests the bus at A11100,
 * waits until bit 0 clears, then reads the cursor from A00036. The future
 * hardware layer will coordinate ownership; the producer's byte-level
 * semantics are preserved here without simulating 68000 CPU registers. */
static void begin_bus(ZTZ80SoundQueueR17 *state) {
    ++state->bus_requests;
    ++state->transactions;
}
static void end_bus(ZTZ80SoundQueueR17 *state) {
    ++state->bus_releases;
}
static void write_ring(ZTZ80SoundQueueR17 *state, uint8_t *cursor, uint8_t v) {
    state->ram[ZT_Z80_RING_DATA_R17 + *cursor] = v;
    *cursor = (uint8_t)((*cursor + 1u) & (ZT_Z80_RING_LENGTH_R17 - 1u));
    state->ram[ZT_Z80_RING_CURSOR_R17] = *cursor;
}
int zt_z80_sound_raw_byte_r17(ZTZ80SoundQueueR17 *state, uint32_t value) {
    uint8_t cursor;
    if (!state) return -1;
    cursor = state->ram[ZT_Z80_RING_CURSOR_R17];
    /* The original producer expects cursor values in 0..63. */
    if (cursor >= ZT_Z80_RING_LENGTH_R17) return -1;
    begin_bus(state);
    write_ring(state, &cursor, (uint8_t)value);
    end_bus(state);
    return 0;
}
int zt_z80_sound_raw_u24_r17(ZTZ80SoundQueueR17 *state, uint32_t value) {
    uint8_t cursor;
    unsigned i;
    if (!state) return -1;
    cursor = state->ram[ZT_Z80_RING_CURSOR_R17];
    if (cursor >= ZT_Z80_RING_LENGTH_R17) return -1;
    begin_bus(state);
    for (i = 0u; i != 3u; ++i) {
        write_ring(state, &cursor, (uint8_t)value);
        /* ASR.L from the 68000 is arithmetic; low three bytes are
         * identical to shifting the unsigned bit pattern for this count. */
        value >>= 8u;
    }
    end_bus(state);
    return 0;
}
int zt_z80_sound_command_r17(ZTZ80SoundQueueR17 *state, uint8_t command,
                              const uint32_t *args, size_t argc) {
    uint8_t cursor;
    size_t i;
    if (!state || (argc != 0u && !args)) return -1;
    cursor = state->ram[ZT_Z80_RING_CURSOR_R17];
    if (cursor >= ZT_Z80_RING_LENGTH_R17) return -1;
    begin_bus(state);
    /* 0C5CE4 prefixes these commands with FF (distinct from 0C5CF0). */
    write_ring(state, &cursor, 0xffu);
    write_ring(state, &cursor, command);
    for (i = 0; i < argc; ++i)
        write_ring(state, &cursor, (uint8_t)args[i]);
    end_bus(state);
    return 0;
}
int zt_z80_audio_action_r17(ZTZ80SoundQueueR17 *state,
                             const ZTAudioActionR16 *action) {
    uint8_t command;
    size_t used;
    if (!state || !action) return -1;
    switch (action->kind) {
    case ZT_AUD_PREPARE_0_C5D88:        /* 0C5D88 -> 0C5D70 -> C5CE4 */
        command = 0x05u;
        used = 1u;
        break;
    case ZT_AUD_PLAY_0_C5D6A:           /* 0C5D6A -> 0C5D70 */
        command = 0x10u;
        used = 1u;
        break;
    case ZT_AUD_STOP_CHANNEL_C5DF0:     /* 0C5DF0 -> 0C5DD0 */
        command = 0x01u;
        used = 2u;
        break;
    case ZT_AUD_START_CHANNEL_C5DCA:   /* 0C5DCA */
        command = 0x02u;
        used = 2u;
        break;
    case ZT_AUD_COMMIT_CHANNEL_C5DE8:  /* 0C5DE8 -> 0C5DD0 */
        command = 0x00u;
        used = 2u;
        break;
    case ZT_AUD_START_CHANNEL15_C5EAA: /* 0C5EAA -> 0C5DD0 */
        command = 0x1au;
        used = 2u;
        break;
    default: return -1;
    }
    if (action->argc < used) return -1;
    return zt_z80_sound_command_r17(state, command, action->arg, used);
}
void zt_z80_audio_bridge_r17(void *ctx, const ZTAudioActionR16 *action) {
    ZTZ80AudioBridgeR17 *bridge = (ZTZ80AudioBridgeR17 *)ctx;
    if (!bridge) return;
    ++bridge->action_count;
    bridge->last_status = zt_z80_audio_action_r17(bridge->queue, action);
    if (bridge->last_status != 0) ++bridge->errors;
}
