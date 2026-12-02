#ifndef ZT_NATIVE_PORT_H
#define ZT_NATIVE_PORT_H
#include <stddef.h>
#include <stdint.h>
#include "reset_reference.h"
#include "level_loader_r4.h"
#include "level_post_r6.h"
#include "z80_sound_queue_r17.h"
#include "z80_driver_r18.h"
#include "z80_sound_handlers_r19.h"
#include "native_menu_vdp.h"

#define ZT_RETAIL_SIZE 2097152u
#define ZT_RETAIL_SHA256 "02e98d4dbf68c2279bf1471bfc7df4d6b8dc864435582beea92d2915febd0eeb"

typedef struct {
    uint8_t *rom;
    size_t rom_len;
    uint8_t ram[65536];
    /* Original Genesis controller port host adapter; TH-high input bits use
     * the original R43 FF002E bit order, not a PC-game-specific mapping. */
    uint8_t pad_buttons, pad_th, pad_ctrl, pad_present;
    uint8_t z80_bus_requested;
    ZTNativeMenuVDP menu_vdp; /* original Genesis menu asset VDP-port staging */
    unsigned unsupported_reads;
    unsigned unsupported_writes;
} ZTNativeBus;

typedef struct {
    ZTNativeBus native;
    ZTBus bus;
    ZTLevelLoadR4 level;
    ZTGridR6 grid;
    ZTSpawnR6 spawn;
    ZTZ80SoundQueueR17 z80_commands; /* original ROM driver and R17 ring; not synthesized */
    ZTZ80LoadStatusR18 z80_boot; /* original driver reset/bus handshake state */
    uint8_t map[1024];
    uint8_t properties[256];
} ZTNativePort;

/* Initialize a newly allocated ZTNativePort to zero before first use.
 * ROM replacement is atomic: errors preserve an already loaded ROM/level.
 * Successful ROM replacement invalidates all previous derived state.
 * The original retail ROM is required at runtime; it is not distributed. */
int zt_port_load_rom(ZTNativePort *port, const char *rom_path);
void zt_port_free(ZTNativePort *port);
/* Set physically held buttons: bits 0..7=U,D,L,R,B,C,A,Start.
 * The 68000's original $804 controller reader generates press edges. */
void zt_port_joypad_set_buttons(ZTNativePort *port, uint8_t buttons);
/* Run the preserved R91 original controller probe at $8F8. */
int zt_port_joypad_detect(ZTNativePort *port);

int zt_port_load_level(ZTNativePort *port, unsigned world, unsigned level);
/* Execute only the recovered R10 player-input/smoothing and R11 collision
 * slice on live RAM. No claims about the missing remainder of the game tick.
 * Current and previous controller bits are supplied explicitly; 0x20 input
 * edges which require an unrecovered callback are rejected atomically. */
int zt_port_step_player_slice(ZTNativePort *port, uint8_t buttons,
                              uint8_t previous_buttons);
/* Original post-movement R13/R14 tile events, R24 weapon-select edge,
 * and R16/R17 sound-command producer.
 * Runs R10-R12 and tile dispatch atomically; explicit negative error means
 * original callbacks/initialization are missing and NOTHING was committed.
 * This is not the complete real-time game loop or audible music playback. */
int zt_port_step_player_event_slice(ZTNativePort *port, uint8_t buttons,
                                    uint8_t previous_buttons, unsigned *event_id);
/* Resumable Z80 sound-command consumer. Applies only completed original R19
 * handlers with fully recovered local effects. Unreconstructed/deferred
 * commands remain unread; this is NOT a music sequencer or PCM playback. */
typedef struct {
    unsigned applied;
    unsigned ignored_untagged;
    uint8_t blocked_command;
    uint8_t blocked;
    uint8_t incomplete;
} ZTNativeAudioPumpResult;
int zt_port_pump_z80_sounds(ZTNativePort *port, unsigned max_commands,
                             ZTNativeAudioPumpResult *result);
void zt_port_dump_map(const ZTNativePort *port);
int zt_port_gui(const ZTNativePort *port);
/* Original-ROM-derived incomplete main menu VDP state, development preview. */
int zt_port_menu_preview(const ZTNativePort *port);
/* R148 incomplete original power-on intro -> recovered character-select native
 * X11 bridge. Original title/options/gameplay remain NOT implemented. */
int zt_port_original_frontend(ZTNativePort *port);
struct ZTNativeOriginalStartup;
/* Explicit development viewer for recovered ORIGINAL ROM character-selection
 * (not the cartridge's power-on title). */
int zt_port_character_select_dev(ZTNativePort *port,
                                  struct ZTNativeOriginalStartup *state);
/* Interactive original-R10/R11/R12 movement development harness, not gameplay. */
int zt_port_play(ZTNativePort *port);

/* R149: source-backed but incomplete original $000E0A -> $00102C campaign
 * handoff.  Must be called only after original $0C6362 character selection
 * returns successful confirmation. Preserves live menu RAM/VDP/audio and
 * stages the original $102C/$10DC/$1154/$A9CE/$1184/$109E6/$1256/$12B6 subsets atomically.
 * Returns 0 on successful asset/spawn staging, NOT on playable game entry.
 * R150 covers $1198-$1252, and R152 $1256-$1294 including original
 * $0133A4 actor-list reset. R153 runs $B8FC's first callback $57E0C
 * (original tile/actor statistics) but stops BEFORE $B906->$57EC4.
 * The independent $12B6 grid spawn scan is still provisional. */
typedef struct {
    uint8_t selector;
    uint8_t character;
    uint16_t environment;
    uint16_t level;
    uint32_t next_unimplemented_pc;
} ZTNativeCampaignHandoff;
int zt_port_begin_campaign_from_menu(ZTNativePort *port,
                                     ZTNativeCampaignHandoff *handoff);
#endif
