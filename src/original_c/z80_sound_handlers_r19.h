#ifndef ZT_Z80_SOUND_HANDLERS_R19_H
#define ZT_Z80_SOUND_HANDLERS_R19_H
#include <stddef.h>
#include <stdint.h>
#include "z80_sound_queue_r17.h"
#include "z80_driver_r18.h"

/* Reconstructed Z80 command handlers from the ORIGINAL retail driver image.
 * A value of 0xFF for argument_count means variable (command 0x1E).
 * This is sound-driver command decompilation, not a Z80 interpreter. */
typedef struct {
    uint8_t id;
    uint16_t entry;
    uint8_t argument_count;
    uint8_t has_native_local_model;
} ZTZ80CommandSpecR19;

typedef enum {
    ZT_Z80_R19_BAD_ARGUMENT = -1,
    ZT_Z80_R19_UNRESOLVED = 0,
    ZT_Z80_R19_APPLIED = 1,
    ZT_Z80_R19_DEFERRED = 2
} ZTZ80ApplyResultR19;

/* Callback marks a reference to Z80 subroutine 0x0CFB. The callback can
 * observe the call, but cannot establish audio-hardware equivalence. */
typedef void (*ZTZ80RefreshCallbackR19)(void *user);

const ZTZ80CommandSpecR19 *zt_z80_sound_spec_r19(uint8_t id);
size_t zt_z80_sound_spec_count_r19(void);

/* Low four bits of selected channel determine the 0x20-byte record address:
 * the ROM's 08A5 helper performs five SLA E then ONE RL D, so higher bits
 * of selector are discarded by that sequence. */
uint16_t zt_z80_sound_channel_address_r19(uint8_t selector);

/* Native models of the directly decoded handler effects. All entries not
 * listed as having local models return UNRESOLVED without modifying memory.
 * DEFERRED means local writes performed, but a called subroutine is not yet
 * reconstructed; never interpret it as complete audio playback. */
ZTZ80ApplyResultR19 zt_z80_sound_apply_r19(
    ZTZ80SoundQueueR17 *queue, uint8_t command,
    const uint8_t *args, size_t count,
    ZTZ80RefreshCallbackR19 refresh, void *user);

/* R17 producer -> R18 FIFO -> R19 native command bodies. The original Z80
 * uses a blocking byte reader; this native entry is resumable across calls.
 * Return 1 when one command completed, 0 for incomplete FIFO input,
 * -1 invalid state, -2 for variable/unknown framing (stream becomes halted).
 * Caller MUST examine result: UNRESOLVED and DEFERRED are not playback. */
typedef struct {
    ZTZ80CommandReaderR18 *reader;
    uint8_t command;
    uint8_t arguments[12];
    uint8_t expected;
    uint8_t consumed;
    int command_pending;
    int halted;
} ZTZ80CommandStreamR19;

int zt_z80_sound_consume_r19(ZTZ80CommandStreamR19 *stream,
                             ZTZ80RefreshCallbackR19 refresh,void *user,
                             ZTZ80ApplyResultR19 *result,uint8_t *completed_id);

#endif
