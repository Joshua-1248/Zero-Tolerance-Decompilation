#include "z80_driver_r18.h"
#include <string.h>

int zt_z80_driver_load_r18(ZTZ80SoundQueueR17 *queue,
                           const uint8_t *retail_rom, size_t rom_size,
                           ZTZ80LoadStatusR18 *status) {
    if (!queue || !retail_rom || rom_size < ZT_Z80_DRIVER_ROM_END_R18) return -1;
    /* 0C5C38 deasserts reset (0x0100), then C5C40 acquires BUSREQ.
     * The loader returns while BUSREQ remains owned by the 68000.
     * These fields track bus control, not cycle-exact arbitration. */
    if (status) {
        status->reset_held = 0;
        ++status->reset_releases;
        status->bus_owned = 1;
        ++status->bus_requests;
    }
    memcpy(queue->ram,retail_rom+ZT_Z80_DRIVER_ROM_START_R18,
           ZT_Z80_DRIVER_LENGTH_R18);
    memset(queue->ram+ZT_Z80_DRIVER_LENGTH_R18,0,
           ZT_Z80_RAM_BYTES_R17-ZT_Z80_DRIVER_LENGTH_R18);
    return 0;
}
int zt_z80_driver_clear_status_r18(ZTZ80SoundQueueR17 *queue,
                                    ZTZ80LoadStatusR18 *status) {
    if(!queue || !status || status->bus_owned) return -1;
    status->bus_owned=1; ++status->bus_requests;
    queue->ram[0x1B20]=0;
    status->bus_owned=0; ++status->bus_releases;
    return 0;
}
int zt_z80_driver_start_r18(ZTZ80LoadStatusR18 *status) {
    if (!status || !status->bus_owned) return -1;
    /* The original spins for 15 decrements; this model preserves final
     * register state and sequencing but not the temporal delay. */
    status->reset_held=1;
    ++status->reset_asserts;
    status->bus_owned=0;
    ++status->bus_releases;
    status->reset_held=0;
    ++status->reset_releases;
    return 0;
}
int zt_z80_sound_pop_byte_r18(ZTZ80SoundQueueR17 *queue,uint8_t *out_byte) {
    uint8_t producer,consumer;
    if (!queue || !out_byte) return -1;
    producer=queue->ram[ZT_Z80_RING_CURSOR_R17];
    consumer=queue->ram[ZT_Z80_READ_CURSOR_R18];
    /* The original Z80 assumes valid cursors; reject corrupted native state. */
    if (producer>=ZT_Z80_RING_LENGTH_R17 || consumer>=ZT_Z80_RING_LENGTH_R17)
        return -1;
    if (producer==consumer) return 0;
    *out_byte=queue->ram[ZT_Z80_RING_DATA_R17+consumer];
    queue->ram[ZT_Z80_READ_CURSOR_R18]=(uint8_t)((consumer+1u)&63u);
    return 1;
}
int zt_z80_sound_next_command_r18(ZTZ80CommandReaderR18 *reader,
                                   uint8_t *command) {
    uint8_t value;
    int result;
    if (!reader || !reader->queue || !command) return -1;
    for (;;) {
        result=zt_z80_sound_pop_byte_r18(reader->queue,&value);
        if (result<=0) return result;
        if (reader->awaiting_command) {
            reader->awaiting_command=0;
            *command=value;
            return 1;
        }
        if (value==0xFFu) reader->awaiting_command=1;
        else ++reader->ignored_untagged_bytes;
    }
}
