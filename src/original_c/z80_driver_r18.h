#ifndef ZT_Z80_DRIVER_R18_H
#define ZT_Z80_DRIVER_R18_H
#include <stddef.h>
#include <stdint.h>
#include "z80_sound_queue_r17.h"

/* Original Sega Genesis ROM image loader: M68000 $0C5C30-$0C5C73. */
#define ZT_Z80_DRIVER_ROM_START_R18 0x058F78u
#define ZT_Z80_DRIVER_ROM_END_R18 0x05A804u
#define ZT_Z80_DRIVER_LENGTH_R18 (ZT_Z80_DRIVER_ROM_END_R18-ZT_Z80_DRIVER_ROM_START_R18)
#define ZT_Z80_READ_CURSOR_R18 0x0037u

typedef struct {
    unsigned reset_asserts;
    unsigned reset_releases;
    unsigned bus_requests;
    unsigned bus_releases;
    int reset_held;
    int bus_owned;
} ZTZ80LoadStatusR18;

/* Copies actual Z80 driver bytes from user-supplied ORIGINAL ROM and clears
 * remaining Z80 RAM. The original 68000 writes 0x0100 to A11200
 * (RESET CANCEL, releasing reset) then acquires the bus; it RETAINS BUSREQ
 * when returning from loader C5C30. The separate C5C74 routine completes
 * reset/release. Register timing is out of scope. */
int zt_z80_driver_load_r18(ZTZ80SoundQueueR17 *queue,
                           const uint8_t *retail_rom, size_t rom_size,
                           ZTZ80LoadStatusR18 *status);
/* C5BF4: acquire bus, clear Z80 RAM status byte 1B20, release bus. */
int zt_z80_driver_clear_status_r18(ZTZ80SoundQueueR17 *queue,
                                    ZTZ80LoadStatusR18 *status);
/* C5C74: assert reset, delay, release bus, deassert reset. */
int zt_z80_driver_start_r18(ZTZ80LoadStatusR18 *status);
/* R18 models the observed R17 sound-producer -> Z80 command-reader link.
 * The Z80 $01D1 helper checks RAM[0036] (producer) versus RAM[0037]
 * (consumer), reads from RAM[1B40+index], then advances 0037 mod 64.
 * Return 1 for byte, 0 if empty, -1 for invalid cursor. */
int zt_z80_sound_pop_byte_r18(ZTZ80SoundQueueR17 *queue,uint8_t *out_byte);

typedef struct {
    ZTZ80SoundQueueR17 *queue;
    unsigned ignored_untagged_bytes;
    int awaiting_command;
} ZTZ80CommandReaderR18;
/* Main sound dispatch at Z80 $0945-$0958 skips untagged bytes, expects
 * $FF followed by command ID. Argument consumption is inside its handlers.
 * Return 1 if a tagged command ID was read, 0 if no complete ID yet.
 * A partial FF prefix survives an empty queue (non-blocking native API). */
int zt_z80_sound_next_command_r18(ZTZ80CommandReaderR18 *reader,
                                   uint8_t *command);
#endif
