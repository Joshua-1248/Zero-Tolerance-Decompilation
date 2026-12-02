#ifndef ZT_Z80_SOUND_QUEUE_R17_H
#define ZT_Z80_SOUND_QUEUE_R17_H
#include <stddef.h>
#include <stdint.h>
#include "audio_command_r16.h"

/* Z80 address-space offsets: A00000 maps byte 0 of the Genesis Z80 RAM.
 * Derived from ROM code 0C5C9C..0C5D29 and 0C5D6A/0C5DCA/0C5EAA.
 * No Yamaha/PSG synthesis is performed here. */
#define ZT_Z80_RAM_BYTES_R17     0x2000u
#define ZT_Z80_RING_CURSOR_R17   0x0036u
#define ZT_Z80_RING_DATA_R17     0x1B40u
#define ZT_Z80_RING_LENGTH_R17   64u

typedef struct {
    uint8_t ram[ZT_Z80_RAM_BYTES_R17];
    unsigned bus_requests;
    unsigned bus_releases;
    unsigned transactions;
} ZTZ80SoundQueueR17;

/* 0C5C9C obtains the Z80 bus and loads the byte cursor from A00036.
 * 0C5CD2 releases the bus; 0C5CF0 puts one byte into the ring.
 * The producer deliberately does not test ring capacity or consumer state. */
int zt_z80_sound_raw_byte_r17(ZTZ80SoundQueueR17 *s, uint32_t value);
/* 0C5D0E: three low bytes, least-significant byte first (ASR.L #8). */
int zt_z80_sound_raw_u24_r17(ZTZ80SoundQueueR17 *s, uint32_t value);

/* 0C5CE4: 0xFF + opcode; the wrappers append their one/two parameters.
 * Exactly one bus acquisition/release for each complete command. */
int zt_z80_sound_command_r17(ZTZ80SoundQueueR17 *s, uint8_t command,
                              const uint32_t *args, size_t argc);
/* Native adaptation of R16's verified original subroutine call events.
 * The original C5DCA and C5EAA routines read only the FIRST TWO stack
 * arguments, even when the R16 caller leaves additional values on stack. */
int zt_z80_audio_action_r17(ZTZ80SoundQueueR17 *s,
                             const ZTAudioActionR16 *action);
/* Drop-in R16 on_action callback; errors cannot be returned through R16's
 * void callback signature. Report the last result in this bridge. */
typedef struct {
    ZTZ80SoundQueueR17 *queue;
    int last_status;
    unsigned action_count;
    unsigned errors;
} ZTZ80AudioBridgeR17;
void zt_z80_audio_bridge_r17(void *ctx, const ZTAudioActionR16 *action);
#endif
