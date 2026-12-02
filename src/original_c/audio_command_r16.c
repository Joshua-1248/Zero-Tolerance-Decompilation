#include "audio_command_r16.h"

static void emit(ZTAudioCommandStateR16 *s, ZTAudioActionTypeR16 kind,
                 unsigned count, uint32_t a, uint32_t b,
                 uint32_t c, uint32_t d) {
    ZTAudioActionR16 action = {kind, {a,b,c,d}, count};
    ++s->actions_emitted;
    if (s->on_action) s->on_action(s->callback_context, &action);
}

/* Native C reconstruction of original dispatcher 0C615A..0C62E7.
 * The ROM obtains three bytes by indexing sound_id*3 at 0C5EB4:
 *    class, effect_parameter, auxiliary_parameter.
 * Class 0=two general callbacks; 1=rotating slot 13/14;
 * class 2=15 if both channel busy flags are clear; class 3=15 if
 * FF2718 is clear. There are no CPU registers or instruction emulation here.
 * Subroutine effects below remain explicit low-level callback events.
 */
int zt_audio_command_r16(ZTAudioCommandStateR16 *s,
                         const uint8_t *rom, size_t rom_size,
                         unsigned sound_id) {
    size_t offset;
    uint8_t type, parameter, auxiliary;
    uint16_t slot;
    int32_t previous;
    if (!s || !rom || rom_size < ZT_AUDIO_DESCRIPTOR_BASE_R16 +
        ZT_AUDIO_DESCRIPTOR_COUNT_R16 * 3u) return -1;
    if (sound_id >= ZT_AUDIO_DESCRIPTOR_COUNT_R16) {
        ++s->rejected_ids;
        return -1;
    }
    offset = ZT_AUDIO_DESCRIPTOR_BASE_R16 + sound_id * 3u;
    type = rom[offset];
    parameter = rom[offset + 1u];
    auxiliary = rom[offset + 2u];
    switch (type) {
    case 0:
        if (!(s->audio_flags & 0x0001u)) break;
        emit(s, ZT_AUD_PREPARE_0_C5D88, 1, auxiliary, 0, 0, 0);
        emit(s, ZT_AUD_PLAY_0_C5D6A, 1, parameter, 0, 0, 0);
        break;
    case 1:
        if (!(s->audio_flags & 0x0004u)) break;
        slot = (s->rotating_slot == 13u) ? 13u : 14u;
        previous = slot == 13u ? s->previous_slot13 : s->previous_slot14;
        /* Original BMI treats negative signed long as a free slot. */
        if (previous >= 0)
            emit(s, ZT_AUD_STOP_CHANNEL_C5DF0, 2,
                 slot, (uint32_t)previous, 0, 0);
        if (slot == 13u) s->previous_slot13 = auxiliary;
        else s->previous_slot14 = auxiliary;
        emit(s, ZT_AUD_START_CHANNEL_C5DCA, 3,
             slot, parameter, auxiliary, 0);
        /* C5DE8 is called with two longwords left on the 68k stack. */
        emit(s, ZT_AUD_COMMIT_CHANNEL_C5DE8, 2,
             slot, auxiliary, 0, 0);
        if (s->rotating_slot >= 14u) s->rotating_slot = 13u;
        else s->rotating_slot = (uint16_t)(s->rotating_slot + 1u);
        break;
    case 2:
        if (!(s->audio_flags & 0x0008u) ||
            s->busy_channel15_a || s->busy_channel15_b) break;
        emit(s, ZT_AUD_START_CHANNEL15_C5EAA, 4,
             15, auxiliary, 15, parameter);
        emit(s, ZT_AUD_COMMIT_CHANNEL_C5DE8, 2,
             15, parameter, 0, 0);
        break;
    case 3:
        if (s->busy_channel15_b) break;
        emit(s, ZT_AUD_START_CHANNEL15_C5EAA, 4,
             15, auxiliary, 15, parameter);
        emit(s, ZT_AUD_COMMIT_CHANNEL_C5DE8, 2,
             15, parameter, 0, 0);
        break;
    default:
        /* All 162 real ROM descriptors are in classes 0..3. This branch
         * mirrors 0C61A0 for corrupt data only. */
        break;
    }
    return 0;
}

void zt_audio_local_backend_r16(void *context, uint16_t sound_id) {
    ZTAudioBackendR16 *backend = (ZTAudioBackendR16 *)context;
    if (!backend) return;
    backend->last_status = zt_audio_command_r16(backend->state,
        backend->rom, backend->rom_size, (unsigned)(sound_id & 0xffu));
}
