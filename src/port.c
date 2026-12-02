#include "port.h"
#include "native_campaign_setup_r149.h"
#include "native_campaign_postload_r152.h"
#include "native_level_status_r153.h"
#include "player_controls_r10.h"
#include "native_tile_decode_r149.h"
#include "player_collision_r11.h"
#include "player_corner_r12.h"
#include "controller_r3.h"
#include "item_inventory_r24.h"
#include "z80_driver_r18.h"
#include <openssl/sha.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

/* Native work-RAM/ROM adapter for recovered isolated routines. Not a console
 * hardware emulator: unsupported I/O is counted rather than invented. */
static uint8_t read8(void *ctx, uint32_t address) {
    ZTNativeBus *n = (ZTNativeBus *)ctx;
    address &= 0xffffffu;
    if (n->pad_present && address == 0xA10003u) {
        unsigned b = n->pad_buttons;
        /* Standard Genesis 3-button pad: TH=1 returns UD/LR/B/C,
         * TH=0 returns UD / 00 / A / Start. Active-low bits. */
        return (uint8_t)((n->pad_th & 0x40u)
            ? (0x7Fu & ~(b & 0x3Fu))
            : (0x33u & ~((b & 0x03u) | ((b >> 2u) & 0x30u))));
    }
    if (n->pad_present && address == 0xA10009u)
        return n->pad_ctrl;
    if (address < n->rom_len) return n->rom[address];
    if (address >= 0xff0000u) return n->ram[address & 0xffffu];
    n->unsupported_reads++;
    return 0;
}
static uint16_t read16(void *ctx, uint32_t address) {
    ZTNativeBus *n = (ZTNativeBus *)ctx;
    address &= 0xffffffu;
    if (address == 0xA11100u) {
        /* Host Z80 bus ownership acknowledge. No Z80 audio execution. */
        return n->z80_bus_requested ? 0u : 0x0100u;
    }
    if (address == 0xc00000u || address == 0xc00002u)
        return zt_native_menu_vdp_data_read(&n->menu_vdp);
    /* Status/HV counter and other VDP reads still need recovered timing. */
    uint32_t high = read8(ctx, address);
    return (uint16_t)((high << 8) | read8(ctx, address + 1u));
}
static uint32_t read32(void *ctx, uint32_t address) {
    uint32_t high = read16(ctx, address);
    return (high << 16) | read16(ctx, address + 2u);
}
static void write8(void *ctx, uint32_t address, uint8_t value) {
    ZTNativeBus *n = (ZTNativeBus *)ctx;
    address &= 0xffffffu;
    if (n->pad_present && address == 0xA10003u) {
        n->pad_th=(uint8_t)(value&0x40u);return;
    }
    if (n->pad_present && address == 0xA10009u) {
        n->pad_ctrl=value;return;
    }
    if (address >= 0xff0000u) n->ram[address & 0xffffu] = value;
    else n->unsupported_writes++;
}
static uint16_t zt_r169_port_dma_read(void *context, uint32_t addr) {
    ZTNativeBus *n = (ZTNativeBus *)context;
    addr &= 0xFFFFFFu;
    /* 68000 work RAM repeats throughout $E00000-$FFFFFF, not just $FFxxxx.
     * ROM words are fetched from the verified, user-supplied cart only. */
    if (addr >= 0xE00000u) {
        unsigned o = addr & 0xFFFFu;
        return (uint16_t)(((unsigned)n->ram[o] << 8u) |
                          n->ram[(o + 1u) & 0xFFFFu]);
    }
    if (addr + 1u < n->rom_len)
        return (uint16_t)(((unsigned)n->rom[addr] << 8u) | n->rom[addr+1u]);
    /* Peripheral/open-bus DMA sources require a separate bus model. */
    n->unsupported_reads++;
    return 0xFFFFu;
}
static void write16(void *ctx, uint32_t address, uint16_t value) {
    ZTNativeBus *n = (ZTNativeBus *)ctx;
    address &= 0xffffffu;
    if (address == 0xA11100u) {
        n->z80_bus_requested=(uint8_t)((value&0x100u)!=0u);
        return;
    }
    if (address == 0xc00004u || address == 0xc00006u) {
        zt_native_menu_vdp_control(&n->menu_vdp, value);
        if (n->menu_vdp.dma_68k_pending)
            (void)zt_native_menu_vdp_dma_68k(&n->menu_vdp,
                                               zt_r169_port_dma_read, n);
        return;
    }
    if (address == 0xc00000u || address == 0xc00002u) {
        zt_native_menu_vdp_data_write(&n->menu_vdp, value); return;
    }
    write8(ctx, address, (uint8_t)(value >> 8));
    write8(ctx, address + 1u, (uint8_t)value);
}
static void write32(void *ctx, uint32_t address, uint32_t value) {
    address &= 0xffffffu;
    if (address == 0xc00004u || address == 0xc00006u ||
        address == 0xc00000u || address == 0xc00002u) {
        /* Long VDP writes are ordered 16-bit bus cycles, each of which may
         * start/complete a DMA; do not skip the 68K memory callback. */
        write16(ctx, address, (uint16_t)(value >> 16u));
        write16(ctx, address, (uint16_t)value);
        return;
    }
    write16(ctx, address, (uint16_t)(value >> 16));
    write16(ctx, address + 2u, (uint16_t)value);
}

/* Public port objects must be initialized to zero before their first load.
 * An invalid replacement ROM must never dispose of an already validated ROM. */
int zt_port_load_rom(ZTNativePort *port, const char *path) {
    uint8_t digest[SHA256_DIGEST_LENGTH];
    char hex[SHA256_DIGEST_LENGTH * 2u + 1u];
    uint8_t *new_rom;
    ZTZ80SoundQueueR17 boot_queue;
    ZTZ80LoadStatusR18 boot_status;
    FILE *fp;
    size_t len;
    if (!port || !path) return -1;
    fp = fopen(path, "rb");
    if (!fp) { perror(path); return -2; }
    if (fseek(fp, 0, SEEK_END) != 0) { fclose(fp); return -3; }
    {
        long file_size = ftell(fp);
        if (file_size != (long)ZT_RETAIL_SIZE) {
            fprintf(stderr, "Unsupported ROM size: %ld; expected %u bytes\n",
                    file_size, ZT_RETAIL_SIZE);
            fclose(fp);
            return -4;
        }
        len = (size_t)file_size;
    }
    rewind(fp);
    new_rom = (uint8_t *)malloc(len);
    if (!new_rom) { fclose(fp); return -5; }
    if (fread(new_rom, 1, len, fp) != len || ferror(fp)) {
        fclose(fp);
        free(new_rom);
        return -6;
    }
    fclose(fp);
    if (!SHA256(new_rom, len, digest)) {
        free(new_rom);
        return -7;
    }
    for (size_t i = 0; i < SHA256_DIGEST_LENGTH; i++)
        (void)snprintf(hex + i*2u, sizeof(hex) - i*2u, "%02x", digest[i]);
    hex[sizeof(hex) - 1u] = '\0';
    if (strcmp(hex, ZT_RETAIL_SHA256) != 0) {
        fprintf(stderr, "ROM SHA-256 mismatch: %s\nExpected: %s\n",
                hex, ZT_RETAIL_SHA256);
        free(new_rom);
        return -8;
    }

    /* Execute the original 68000 Z80 driver-copy/reset handshake before
     * publishing a new ROM. A loader failure cannot destroy the old game.
     * The subsequent audio sequencer and FM/PSG rendering remain missing. */
    memset(&boot_queue, 0, sizeof(boot_queue));
    memset(&boot_status, 0, sizeof(boot_status));
    if (zt_z80_driver_load_r18(&boot_queue, new_rom, len, &boot_status) != 0 ||
        zt_z80_driver_start_r18(&boot_status) != 0) {
        free(new_rom);
        return -9;
    }

    /* All validation succeeded. Replacing a ROM also invalidates all state
     * derived from the old one, but failure leaves that state unchanged. */
    zt_port_free(port);
    port->native.rom = new_rom;
    port->native.rom_len = len;
    zt_native_menu_vdp_reset(&port->native.menu_vdp);
    port->native.pad_present=1u;
    port->native.pad_th=0x40u;
    port->native.pad_ctrl=0x40u;
    port->z80_commands = boot_queue;
    port->z80_boot = boot_status;
    port->bus.context = &port->native;
    port->bus.read8 = read8;
    port->bus.read16 = read16;
    port->bus.read32 = read32;
    port->bus.write8 = write8;
    port->bus.write16 = write16;
    port->bus.write32 = write32;
    return 0;
}


void zt_port_joypad_set_buttons(ZTNativePort *port, uint8_t buttons) {
    if (port) port->native.pad_buttons=buttons;
}
int zt_port_joypad_detect(ZTNativePort *port) {
    ZTControllerResult result;
    if(!port || !port->native.pad_present || !port->native.rom)return -1;
    if(zt_controller_probe_8f8(&port->bus,&result)!=0)return -2;
    return result.detected_flag?0:-3;
}

void zt_port_free(ZTNativePort *port) {
    if (!port) return;
    free(port->native.rom);
    memset(port, 0, sizeof(*port));
}

int zt_port_load_level(ZTNativePort *port, unsigned world, unsigned level) {
    uint32_t address;
    ZTNativePort *next;
    int result = 0;
    if (!port || !port->native.rom || world > 2u || level > 15u)
        return -1;

    /* Stage new RAM and recovered level metadata away from the active game.
     * None of the original routines should see half-initialized live state. */
    next = (ZTNativePort *)calloc(1u, sizeof(*next));
    if (!next) return -7;
    next->native.rom = port->native.rom; /* borrowed; never freed here */
    next->native.rom_len = port->native.rom_len;
    next->bus = port->bus;
    next->bus.context = &next->native;
    if (zt_level_init_102c(&next->bus, (uint8_t)((world << 4u) | level),
                           &next->level) != 0) result = -2;
    else if (zt_level_copy_10dc(next->native.rom, next->native.rom_len,
                                &next->bus, &next->level) != 0) result = -3;
    else if (zt_layout_grid_1256(next->native.rom, next->native.rom_len,
                                 &next->bus, &next->grid) != 0) result = -4;
    else if (zt_spawn_cell_12b6(&next->bus, &next->spawn) != 0) result = -5;
    /* An unsupported bus access returns a diagnostic placeholder, not
     * Genesis hardware behavior. Never publish a level derived from one. */
    if (!result && (next->native.unsupported_reads != 0u ||
                    next->native.unsupported_writes != 0u)) result = -8;
    if (!result) {
        address = next->grid.grid_address;
        if (address < 0xff0000u || address > 0xfffc00u)
            result = -6;
        else {
            memcpy(next->map, next->native.ram + (address & 0xffffu), 1024u);
            memcpy(next->properties, next->native.ram + 0x7bc6u, 256u);
        }
    }
    if (!result) {
        memcpy(port->native.ram, next->native.ram, sizeof(port->native.ram));
        port->native.unsupported_reads = next->native.unsupported_reads;
        port->native.unsupported_writes = next->native.unsupported_writes;
        port->level = next->level;
        port->grid = next->grid;
        port->spawn = next->spawn;
        memcpy(port->map, next->map, sizeof(port->map));
        memcpy(port->properties, next->properties, sizeof(port->properties));
    }
    free(next);
    return result;
}

/* Recovered-RAM bridge. It deliberately stops before the missing 0xDD3E+
 * player loop, actor callbacks, tile events, and weapons. Reads and writes are
 * big-endian like the original 68000 bus, with signed WORD fields explicit. */
static uint16_t ram_word(const uint8_t *ram, unsigned off) {
    return (uint16_t)(((uint16_t)ram[off] << 8u) | ram[off + 1u]);
}
static int32_t ram_sword(const uint8_t *ram, unsigned off) {
    uint16_t raw = ram_word(ram, off);
    return (raw & 0x8000u) ? (int32_t)raw - 65536 : (int32_t)raw;
}
static void put_word(uint8_t *ram, unsigned off, int32_t value) {
    uint16_t bits = (uint16_t)(uint32_t)value;
    ram[off] = (uint8_t)(bits >> 8u);
    ram[off + 1u] = (uint8_t)bits;
}

static int step_player_slice_impl(ZTNativePort *port, uint8_t buttons,
                                   uint8_t previous_buttons,
                                   ZTPlayerControlEdgeR10 on_edge,
                                   void *edge_context) {
    ZTPlayerMotionR10 m;
    ZTPlayerDisplacementR11 d;
    ZTDirectionR10 directions[512];
    ZTMapCollisionR11 collision;
    ZTMoveOutcomeR11 outcome;
    uint8_t *ram;
    const uint8_t *rom;
    uint32_t grid;
    if (!port || !port->native.rom || port->native.rom_len != ZT_RETAIL_SIZE ||
        port->level.bytes_copied != 22800u) return -1;
    ram = port->native.ram;
    rom = port->native.rom;
    grid = ((uint32_t)ram_word(ram, 0x1024u) << 16u) |
           ram_word(ram, 0x1026u);
    /* A stale/invalid map pointer may never be followed. Offset 0xFC00 is
     * the final possible 1024-byte region in 64 KiB of Genesis work RAM. */
    if (grid != port->grid.grid_address || grid < 0xFF0000u ||
        grid > 0xFFFC00u) return -2;
    m = (ZTPlayerMotionR10){0};
    m.buttons = buttons;
    m.previous_buttons = previous_buttons;
    m.phase_counter = ram_word(ram, 0x0DE2u);
    m.character_variant = ram_word(ram, 0x1030u);
    m.vertical_motion = ram_sword(ram, 0x0E1Au);
    m.scripted_motion = ram_sword(ram, 0x0E1Cu);
    m.motion_acceleration = ram_sword(ram, 0x0E20u);
    m.scripted_timer = ram_sword(ram, 0x0E24u);
    m.turn_target = ram_sword(ram, 0x0E80u);
    m.turn_current = ram_sword(ram, 0x0E7Eu);
    m.forward_target = ram_sword(ram, 0x0E84u);
    m.forward_current = ram_sword(ram, 0x0E82u);
    m.lateral_target = ram_sword(ram, 0x0E88u);
    m.lateral_current = ram_sword(ram, 0x0E86u);
    m.heading = ram_word(ram, 0x0E04u);
    m.direction_x = ram_word(ram, 0x0E00u);
    m.direction_y = ram_word(ram, 0x0E02u);
    /* 0x1125E weapon selection is not connected in this recovery branch.
     * Do not silently swallow that original external call. */
    if (m.phase_counter == 0u && (buttons & 0x20u) &&
        !(previous_buttons & 0x20u) && !on_edge) return -3;
    for (unsigned i = 0; i < 512u; ++i) {
        unsigned off = 0x8124u + i * 4u;
        directions[i].x = (uint16_t)(((uint16_t)rom[off] << 8u) | rom[off+1u]);
        directions[i].y = (uint16_t)(((uint16_t)rom[off+2u] << 8u) | rom[off+3u]);
    }
    if (zt_player_controls_tick_r10(&m, on_edge, edge_context, directions) != 0)
        return -4;
    d = (ZTPlayerDisplacementR11){0};
    d.x = ram_sword(ram, 0x0DECu);
    d.y = ram_sword(ram, 0x0DEEu);
    d.residual_x = ram_sword(ram, 0x0DF0u);
    d.residual_y = ram_sword(ram, 0x0DF2u);
    d.forward_current = m.forward_current;
    d.lateral_current = m.lateral_current;
    d.direction_x = (m.direction_x & 0x8000u) ? (int32_t)m.direction_x - 65536 : (int32_t)m.direction_x;
    d.direction_y = (m.direction_y & 0x8000u) ? (int32_t)m.direction_y - 65536 : (int32_t)m.direction_y;
    collision.grid = ram + (grid & 0xFFFFu);
    collision.grid_length = 1024u;
    collision.property = ram + 0x7BC6u;
    collision.shape = rom + 0xE23Eu;
    outcome = zt_player_displacement_r11(&d, zt_map_probe_r11, &collision);
    if (outcome == ZT_R11_INVALID) return -5;
    /* 0x00DE3E..0x00E1AD: follow the original R11 continuation into
     * fractional-position corner correction. The original skips this
     * routine when displacement branches directly to 0xE1AE. Keep all
     * mutations staged until BOTH passes have completed. */
    if (outcome == ZT_R11_CONTINUE &&
        zt_player_corner_adjust_r12(&d, &collision) != 0) return -6;
    /* Commit one coherent, original-code-backed early-motion slice. */
    ram[0x002Eu] = buttons;
    ram[0x0032u] = previous_buttons;
    put_word(ram, 0x0E1Au, m.vertical_motion);
    put_word(ram, 0x0E1Cu, m.scripted_motion);
    put_word(ram, 0x0E20u, m.motion_acceleration);
    put_word(ram, 0x0E24u, m.scripted_timer);
    put_word(ram, 0x0E80u, m.turn_target);
    put_word(ram, 0x0E7Eu, m.turn_current);
    put_word(ram, 0x0E84u, m.forward_target);
    put_word(ram, 0x0E82u, m.forward_current);
    put_word(ram, 0x0E88u, m.lateral_target);
    put_word(ram, 0x0E86u, m.lateral_current);
    put_word(ram, 0x0E04u, m.heading);
    put_word(ram, 0x0E00u, m.direction_x);
    put_word(ram, 0x0E02u, m.direction_y);
    put_word(ram, 0x0DECu, d.x);
    put_word(ram, 0x0DEEu, d.y);
    put_word(ram, 0x0DF0u, d.residual_x);
    put_word(ram, 0x0DF2u, d.residual_y);
    return (int)outcome;
}

int zt_port_step_player_slice(ZTNativePort *port, uint8_t buttons,
                              uint8_t previous_buttons) {
    return step_player_slice_impl(port, buttons, previous_buttons, NULL, NULL);
}

void zt_port_dump_map(const ZTNativePort *port) {
    if (!port) return;
    for (size_t row = 0; row < 32u; ++row) {
        for (size_t col = 0; col < 32u; ++col)
            printf("%02X%c", port->map[row*32u+col], col==31u?'\n':' ');
    }
}

/* R127: join recovered R10-R12 player updates to original R13/R14
 * tile events, and route the R14 sound event through R16/R17's original
 * ROM descriptor and Z80 command producer. No sound chip is synthesized.
 * The caller's entire game state is immutable until all steps succeed. */
#include "tile_events_r14.h"
#include "audio_command_r16.h"
#include "z80_sound_queue_r17.h"

typedef struct {
    ZTNativePort *stage;
    ZTAudioCommandStateR16 audio;
    ZTZ80AudioBridgeR17 producer;
    int status;
    unsigned notifications;
} ZTEventR127;

/* The original 68000 ring writer does not bound unread occupancy, because
 * the real Z80 continuously consumes it. This recovered native branch has
 * no running Z80 sequencer yet: refuse an overflowing sound transaction
 * instead of silently overwriting pending original driver commands. */
static void audio_action_guard_r128(void *context, const ZTAudioActionR16 *action) {
    ZTZ80AudioBridgeR17 *bridge = (ZTZ80AudioBridgeR17 *)context;
    unsigned producer, consumer, occupied, required;
    if (!bridge || !bridge->queue || !action) return;
    if (bridge->errors) return;
    producer = bridge->queue->ram[ZT_Z80_RING_CURSOR_R17];
    consumer = bridge->queue->ram[ZT_Z80_READ_CURSOR_R18];
    switch (action->kind) {
    case ZT_AUD_PREPARE_0_C5D88:
    case ZT_AUD_PLAY_0_C5D6A:
        required = 3u;
        break;
    case ZT_AUD_STOP_CHANNEL_C5DF0:
    case ZT_AUD_START_CHANNEL_C5DCA:
    case ZT_AUD_COMMIT_CHANNEL_C5DE8:
    case ZT_AUD_START_CHANNEL15_C5EAA:
        required = 4u;
        break;
    default:
        required = 65u;
        break;
    }
    if (producer >= ZT_Z80_RING_LENGTH_R17 ||
        consumer >= ZT_Z80_RING_LENGTH_R17 ||
        action->argc < required - 2u) {
        ++bridge->errors;
        bridge->last_status = -1;
        return;
    }
    occupied = (producer + ZT_Z80_RING_LENGTH_R17 - consumer) &
               (ZT_Z80_RING_LENGTH_R17 - 1u);
    if (required > (ZT_Z80_RING_LENGTH_R17 - 1u) - occupied) {
        ++bridge->errors;
        bridge->last_status = -2;
        return;
    }
    zt_z80_audio_bridge_r17(bridge, action);
}

static uint32_t ram_long_r127(const uint8_t *ram, unsigned off) {
    return ((uint32_t)ram_word(ram,off)<<16u) | ram_word(ram,off+2u);
}
static int32_t ram_slong_r127(const uint8_t *ram, unsigned off) {
    uint32_t u=ram_long_r127(ram,off);
    return u<0x80000000u?(int32_t)u:(int32_t)((int64_t)u-4294967296LL);
}
static void put_long_r127(uint8_t *ram, unsigned off, uint32_t value) {
    put_word(ram,off,(int32_t)(value>>16u));
    put_word(ram,off+2u,(int32_t)(value&0xffffu));
}
static void event_change_r127(void *ctx,uint32_t addr,uint8_t before,uint8_t after) {
    /* Original 01C9A0 is a link-only notification, not a redraw.
     * Linked tile updates are rejected before this callback can run. */
    (void)ctx;(void)addr;(void)before;(void)after;
}
static void event_sound_r127(void *ctx,uint16_t id) {
    ZTEventR127 *e=(ZTEventR127 *)ctx;
    if (!e || e->status) return;
    ++e->notifications;
    if(zt_audio_command_r16(&e->audio,e->stage->native.rom,
                            e->stage->native.rom_len,id)!=0 ||
       e->producer.errors) e->status=-1;
}


/* The R10 $01125E button edge is an actual R24 selection routine. It must
 * occur before the R10 smoothing pass, and both its sound command and its
 * inventory state must participate in the R127 all-or-nothing tick. */
typedef struct {
    ZTNativePort *port;
    int failure;
    unsigned sounds;
} ZTWeaponEdgeR128;

static void weapon_select_sound_r128(void *context, uint16_t id) {
    ZTWeaponEdgeR128 *w = context;
    uint8_t *ram;
    ZTAudioCommandStateR16 a;
    ZTZ80AudioBridgeR17 z;
    if (!w || w->failure) return;
    ram = w->port->native.ram;
    memset(&a, 0, sizeof(a));
    memset(&z, 0, sizeof(z));
    z.queue = &w->port->z80_commands;
    a.audio_flags = ram_word(ram, 0x0014u);
    a.rotating_slot = ram_word(ram, 0x270Au);
    a.previous_slot13 = ram_slong_r127(ram, 0x270Cu);
    a.previous_slot14 = ram_slong_r127(ram, 0x2710u);
    a.busy_channel15_a = ram_word(ram, 0x2716u);
    a.busy_channel15_b = ram_word(ram, 0x2718u);
    a.on_action = audio_action_guard_r128;
    a.callback_context = &z;
    if (zt_audio_command_r16(&a, w->port->native.rom,
                             w->port->native.rom_len, id) || z.errors) {
        w->failure = -1;
        return;
    }
    put_word(ram, 0x270Au, a.rotating_slot);
    put_long_r127(ram, 0x270Cu, (uint32_t)a.previous_slot13);
    put_long_r127(ram, 0x2710u, (uint32_t)a.previous_slot14);
    w->sounds++;
}

static void weapon_select_edge_r128(void *context) {
    ZTWeaponEdgeR128 *w = context;
    ZTItemInventoryR24 inventory;
    ZTItemHooksR24 hooks;
    uint8_t *ram;
    int result;
    if (!w || w->failure) return;
    ram = w->port->native.ram;
    memset(&inventory, 0, sizeof(inventory));
    for (unsigned i = 0; i < 5u; ++i) {
        unsigned off = 0x1036u + 4u*i;
        inventory.slots[i].kind = ram_word(ram, off);
        inventory.slots[i].amount = ram_word(ram, off+2u);
        inventory.selected_slots[i] = ram[0x104Au+i];
        inventory.slot_status[i] = ram[0x1052u+i];
    }
    inventory.item_count = ram[0x104Fu];
    inventory.active_attribute = ram[0x1051u];
    if (inventory.item_count > 5u) { w->failure = -1; return; }
    for (unsigned i = 0; i < 5u; ++i) {
        if (inventory.selected_slots[i] >= 5u) {w->failure = -1; return;}
    }
    memset(&hooks, 0, sizeof(hooks));
    hooks.sound = weapon_select_sound_r128;
    hooks.context = w;
    result = zt_item_cycle_r24(&inventory, w->port->native.rom,
                               w->port->native.rom_len, &hooks);
    if (result < 0 || inventory.unresolved_external || w->failure) {
        w->failure = -1;
        return;
    }
    for (unsigned i = 0; i < 5u; ++i)
        ram[0x104Au+i] = inventory.selected_slots[i];
    ram[0x1051u] = inventory.active_attribute;
}

int zt_port_step_player_event_slice(ZTNativePort *port, uint8_t buttons,
                                    uint8_t previous_buttons, unsigned *event_id) {
    ZTNativePort *stage;
    ZTMapCollisionR11 map;
    ZTTileEventWorldR14 world;
    ZTTileEventStateR13 state;
    ZTTileEventSelectionR13 selected;
    ZTEventR127 sound;
    ZTWeaponEdgeR128 weapon_edge;
    uint8_t *ram;
    uint32_t base, cursor;
    size_t old_count;
    int movement, event, rc;
    if (!port || !port->native.rom || port->level.bytes_copied!=22800u) return -1;
    /* The source-backed early R10-R14 tick does not include the original
     * weapon firing/damage dispatcher. It would be wrong to report success
     * while silently dropping a held or newly pressed FIRE bit. */
    if (buttons & 0x10u) return -28;
    stage=(ZTNativePort *)malloc(sizeof(*stage));
    if (!stage) return -20;
    *stage=*port;
    stage->bus.context=&stage->native;
    memset(&weapon_edge, 0, sizeof(weapon_edge));
    weapon_edge.port = stage;
    movement=step_player_slice_impl(stage,buttons,previous_buttons,
                                    weapon_select_edge_r128,&weapon_edge);
    if (movement<0 || weapon_edge.failure) {free(stage);return movement<0?movement:-27;}
    ram=stage->native.ram;
    base=stage->grid.grid_address & 0xffffu;
    if(base>sizeof(stage->native.ram)-1024u) {free(stage);return -21;}
    map=(ZTMapCollisionR11){ram+base,1024u,ram+0x7BC6u,
                            stage->native.rom+0xE23Eu};
    memset(&world,0,sizeof(world));
    world.map=&map;
    world.mutable_grid=ram+base;
    world.grid_bus_address=stage->grid.grid_address;
    world.fallback_tile=ram+0xCCD6u;
    world.event11_replacement=ram[0x62F3u];
    world.event12_replacement=ram[0x62F4u];
    world.player_slot=ram[0x1029u];
    world.link_enabled=ram_word(ram,0x2912u);
    world.map_changed=ram_word(ram,0x0EB8u);
    cursor=ram_long_r127(ram,0x0EC2u);
    old_count=0u;
    if(cursor>=ZT_EVENT_QUEUE_START_R14 && cursor<=ZT_EVENT_QUEUE_END_R14 &&
       (cursor-ZT_EVENT_QUEUE_START_R14)%ZT_EVENT_RECORD_WORD_BYTES_R14==0u)
        old_count=(size_t)((cursor-ZT_EVENT_QUEUE_START_R14)/ZT_EVENT_RECORD_WORD_BYTES_R14);
    /* The actual cursor is initialized by original R35 world startup,
     * which is not part of R4/R6 isolated level loading. Do not invent it. */
    world.record_count=old_count;
    state=(ZTTileEventStateR13){0};
    state.x=ram_sword(ram,0x0DECu);
    state.y=ram_sword(ram,0x0DEEu);
    state.vertical_motion=ram_sword(ram,0x0E1Au);
    state.scripted_motion=ram_sword(ram,0x0E1Cu);
    state.motion_acceleration=ram_sword(ram,0x0E20u);
    state.forward_current=ram_sword(ram,0x0E82u);
    state.lateral_current=ram_sword(ram,0x0E86u);
    state.residual_x=ram_sword(ram,0x0DF0u);
    state.residual_y=ram_sword(ram,0x0DF2u);
    state.boundary_gate=ram_sword(ram,0x116Eu);
    memset(&selected,0,sizeof(selected));
    if(zt_tile_event_select_r13(&map,state.x,state.y,&selected)!=0){
        free(stage);return -22;
    }
    if((selected.event_id==11u || selected.event_id==12u) &&
       (cursor<ZT_EVENT_QUEUE_START_R14 || cursor>ZT_EVENT_QUEUE_END_R14 ||
        (cursor-ZT_EVENT_QUEUE_START_R14)%ZT_EVENT_RECORD_WORD_BYTES_R14!=0u)){
        free(stage);return -23; /* missing original startup state */
    }
    if((selected.event_id==11u || selected.event_id==12u) && world.link_enabled){
        free(stage);return -24; /* original link packet writer not connected */
    }
    memset(&sound,0,sizeof(sound));
    sound.stage=stage;
    sound.producer.queue=&stage->z80_commands;
    sound.audio.audio_flags=ram_word(ram,0x0014u);
    sound.audio.rotating_slot=ram_word(ram,0x270Au);
    sound.audio.previous_slot13=ram_slong_r127(ram,0x270Cu);
    sound.audio.previous_slot14=ram_slong_r127(ram,0x2710u);
    sound.audio.busy_channel15_a=ram_word(ram,0x2716u);
    sound.audio.busy_channel15_b=ram_word(ram,0x2718u);
    sound.audio.on_action=audio_action_guard_r128;
    sound.audio.callback_context=&sound.producer;
    world.on_change=event_change_r127;
    world.on_sound=event_sound_r127;
    world.hook_context=&sound;
    event=zt_tile_event_apply_r14(&state,&selected,&world);
    if(event==ZT_TILE_INVALID || event==ZT_TILE_NEEDS_UNTRANSLATED_HANDLER ||
       sound.status || sound.producer.errors || world.missing_external_hooks){
        free(stage);return -25;
    }
    if(event==ZT_TILE_APPLIED){
        put_word(ram,0x0DECu,state.x);
        put_word(ram,0x0DEEu,state.y);
        put_word(ram,0x0E1Au,state.vertical_motion);
        put_word(ram,0x0E1Cu,state.scripted_motion);
        put_word(ram,0x0E20u,state.motion_acceleration);
        put_word(ram,0x0E82u,state.forward_current);
        put_word(ram,0x0E86u,state.lateral_current);
        put_word(ram,0x0DF0u,state.residual_x);
        put_word(ram,0x0DF2u,state.residual_y);
    }
    if(world.record_count>old_count){
        size_t i;
        for(i=old_count;i<world.record_count;i++){
            const ZTMapMutationRecordR14 *r=&world.records[i];
            unsigned off=0x0EC6u + (unsigned)i*ZT_EVENT_RECORD_WORD_BYTES_R14;
            put_long_r127(ram,off,r->cell_bus_address);
            put_word(ram,off+4u,r->event_type);
            put_word(ram,off+6u,r->previous_tile);
            put_word(ram,off+8u,r->x_tile_origin);
            put_word(ram,off+10u,r->y_tile_origin);
            ram[off+12u]=r->zero;
            ram[off+13u]=r->player_slot;
        }
        put_long_r127(ram,0x0EC2u,ZT_EVENT_QUEUE_START_R14+
              (uint32_t)world.record_count*ZT_EVENT_RECORD_WORD_BYTES_R14);
        put_word(ram,0x0EB8u,world.map_changed);
    }
    if(sound.notifications){
        put_word(ram,0x270Au,sound.audio.rotating_slot);
        put_long_r127(ram,0x270Cu,(uint32_t)sound.audio.previous_slot13);
        put_long_r127(ram,0x2710u,(uint32_t)sound.audio.previous_slot14);
    }
    /* Original 00E870..00E886 and 00EA4A..00EA60 write the current
     * map-cell pointer to FF0E12, using integer 8.8 X/Y coordinates.
     * This is safe now because the R13 selector already bounds-checked the
     * final coordinates against the full 32x32 level. */
    {
        ZTTileEventSelectionR13 final_cell;
        if(zt_tile_event_select_r13(&map,ram_sword(ram,0x0DECu),
                                    ram_sword(ram,0x0DEEu),&final_cell)!=0){
            free(stage);return -26;
        }
        put_long_r127(ram,0x0E12u,stage->grid.grid_address+
                                   (uint32_t)final_cell.cell_index);
    }
    memcpy(stage->map,ram+base,1024u);
    *port=*stage;
    port->bus.context=&port->native;
    if(event_id)*event_id=selected.event_id;
    rc=movement;
    free(stage);
    return rc;
}

typedef struct {
    ZTNativePort *port;
    int error;
} ZTTileDecodeR149Context;
static void tile_decode_r149_cb(void *opaque,uint16_t prior_level){
    ZTTileDecodeR149Context *ctx=(ZTTileDecodeR149Context *)opaque;
    if(!ctx || ctx->error)return;
    ctx->error=zt_native_tile_decode_a9ce(ctx->port->native.ram,
        ctx->port->native.rom,ctx->port->native.rom_len,prior_level);
}

/* Host counterpart to the original $A3C scan of 10,000 VDP HV words.
 * This is NOT cycle-accurate Genesis timing. It supplies time-dependent
 * entropy without changing the cartridge's 68000 seed accumulation. */
static int host_hv_r150(void *unused, unsigned index, uint16_t *value) {
    struct timespec when;
    uint64_t ns,scanline,horizontal;
    (void)unused;(void)index;
    if(!value || timespec_get(&when,TIME_UTC)!=TIME_UTC)return -1;
    ns=(uint64_t)when.tv_sec*UINT64_C(1000000000)+(uint64_t)when.tv_nsec;
    scanline=(ns/UINT64_C(63556))%262u;
    horizontal=((ns%UINT64_C(63556))*256u)/UINT64_C(63556);
    *value=(uint16_t)((scanline<<8u)|horizontal);
    return 0;
}

/* R149 native adapter for the *original* $0E0A confirmation fall-through
 * to $102C, not a substitute gameplay loop.  The original recovered R91 C
 * writers are reused byte-for-byte.  The in-progress front end and audio
 * must survive a successful stage; reject any failure without touching the
 * live RAM, video state or currently selected character. */
int zt_port_begin_campaign_from_menu(ZTNativePort *port,
                                     ZTNativeCampaignHandoff *handoff) {
    ZTNativePort *staged;
    ZTNativeCampaignHandoff info;
    uint16_t character;
    uint8_t selector;
    uint32_t address;
    uint32_t earlier_maps=0u;
    ZTTileDecodeR149Context decode;
    int status = -1;
    if (!port || !handoff || !port->native.rom ||
        port->native.rom_len != ZT_RETAIL_SIZE) return -1;
    character = ram_word(port->native.ram, 0x1030u);
    if (character >= 5u || port->native.ram[0x28ecu + character] != 1u)
        return -2;  /* original $0C64EE forbids this selection */
    selector = port->native.ram[0x28fcu];
    /* $102C takes the low 4 bits as level and the next two as world;
       other high bits are retained in the original selection byte. */
    staged = (ZTNativePort *)malloc(sizeof(*staged));
    if (!staged) return -3;
    memcpy(staged, port, sizeof(*staged));
    staged->bus.context = &staged->native;
    staged->native.unsupported_reads = 0u;
    staged->native.unsupported_writes = 0u;
    if (zt_level_init_102c(&staged->bus, selector, &staged->level) != 0)
        goto done;
    if (zt_level_copy_10dc(staged->native.rom, staged->native.rom_len,
                           &staged->bus, &staged->level) != 0) goto done;
    /* Complete original $1154..$1183 pre-stage: remap all earlier levels
     * using original $A9CE and clear 32 VDP longwords. Every mutation stays
     * in this private transaction until the entire stage succeeds. */
    decode=(ZTTileDecodeR149Context){staged,0};
    if(zt_pre_stage_1154(&staged->bus,tile_decode_r149_cb,&decode,
                         &earlier_maps)!=0 || decode.error ||
       earlier_maps!=staged->level.level)goto done;
    if (zt_native_campaign_setup_1184_109e6(&staged->bus) != 0)goto done;
    if (zt_native_campaign_setup_1198_1252(&staged->bus,staged->native.rom,
            staged->native.rom_len,host_hv_r150,NULL)!=0)goto done;
    /* R152 covers $1256..$1294; R153 now executes $1298->$B8FC's
     * FIRST callback $57E0C (actor/tile statistics + original counter).
     * The subsequent $B906->$57EC4 password/status serializer remains
     * unresolved. Never jump past it to claim the rest of B8FC executed.
     * The $12B6 scan below remains an independent development viewer aid. */
    if (zt_native_campaign_postload_1256_1294_r152(staged->native.rom,
            staged->native.rom_len,&staged->bus,&staged->grid) != 0 ||
        zt_native_level_statistics_57e0c_r153(&staged->bus) != 0 ||
        zt_spawn_cell_12b6(&staged->bus, &staged->spawn) != 0) goto done;
    if (staged->native.unsupported_reads || staged->native.unsupported_writes)
        goto done;
    address = staged->grid.grid_address;
    if (address < 0xff0000u || address > 0xfffc00u) goto done;
    memcpy(staged->map, staged->native.ram + (address & 0xffffu),
           sizeof(staged->map));
    memcpy(staged->properties, staged->native.ram + 0x7bc6u,
           sizeof(staged->properties));
    info.selector = selector;
    info.character = (uint8_t)character;
    info.environment = staged->level.environment;
    info.level = staged->level.level;
    /* Next original call is $B906->$57EC4 after verified $57E0C.
     * The remaining $B8FC display and $12B6 logic have NOT executed. */
    info.next_unimplemented_pc = 0x00057ec4u;
    /* Do not publish the staging object's borrowed ROM pointer or bus
       context.  In particular, retain live VDP and Z80 state. */
    memcpy(port->native.ram, staged->native.ram, sizeof(port->native.ram));
    port->native.menu_vdp = staged->native.menu_vdp;
    port->level = staged->level;
    port->grid = staged->grid;
    port->spawn = staged->spawn;
    memcpy(port->map, staged->map, sizeof(port->map));
    memcpy(port->properties, staged->properties, sizeof(port->properties));
    *handoff = info;
    status = 0;
done:
    free(staged);
    return status;
}
