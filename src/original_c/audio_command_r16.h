#ifndef ZT_AUDIO_COMMAND_R16_H
#define ZT_AUDIO_COMMAND_R16_H
#include <stddef.h>
#include <stdint.h>

/* The verified table is at ROM 0C5EB4 through 0C6099, exactly 162 3-byte
 * descriptors. 0C609A is executable code, NOT descriptor 162. The original
 * routine does no bounds check, so the safe native API rejects >161. */
#define ZT_AUDIO_DESCRIPTOR_BASE_R16 0x0C5EB4u
#define ZT_AUDIO_DESCRIPTOR_COUNT_R16 162u

typedef enum {
    ZT_AUD_PREPARE_0_C5D88,
    ZT_AUD_PLAY_0_C5D6A,
    ZT_AUD_STOP_CHANNEL_C5DF0,
    ZT_AUD_START_CHANNEL_C5DCA,
    ZT_AUD_COMMIT_CHANNEL_C5DE8,
    ZT_AUD_START_CHANNEL15_C5EAA
} ZTAudioActionTypeR16;

/* Arguments reflect the 68000 stack layout at each JSR, with arg[0] closest
 * to SP. Callback names describe control flow, NOT the still-unrecovered
 * internals of the low-level Z80/YM2612/PSG driver. */
typedef struct {
    ZTAudioActionTypeR16 kind;
    uint32_t arg[4];
    unsigned argc;
} ZTAudioActionR16;
typedef void (*ZTAudioActionCallbackR16)(void *context, const ZTAudioActionR16 *action);

typedef struct {
    uint16_t audio_flags;          /* 00FF0014 */
    uint16_t rotating_slot;        /* 00FF270A */
    int32_t previous_slot13;       /* 00FF270C */
    int32_t previous_slot14;       /* 00FF2710 */
    uint16_t busy_channel15_a;     /* 00FF2716 */
    uint16_t busy_channel15_b;     /* 00FF2718 */
    ZTAudioActionCallbackR16 on_action;
    void *callback_context;
    unsigned actions_emitted;
    unsigned rejected_ids;
} ZTAudioCommandStateR16;

typedef struct {
    const uint8_t *rom;
    size_t rom_size;
    ZTAudioCommandStateR16 *state;
    int last_status;
} ZTAudioBackendR16;

/* Returns 0 for an accepted descriptor (even a gated, silent sound);
 * returns -1 for invalid inputs or invalid sound ID. */
int zt_audio_command_r16(ZTAudioCommandStateR16 *state,
                         const uint8_t *rom, size_t rom_size,
                         unsigned sound_id);
/* Compatible with ZTR15LocalSound for integration, not a synthesizer. */
void zt_audio_local_backend_r16(void *context, uint16_t sound_id);
#endif
