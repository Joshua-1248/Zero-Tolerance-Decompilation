#ifndef ZT_NATIVE_MENU_VDP_H
#define ZT_NATIVE_MENU_VDP_H
#include <stdint.h>
#include <stddef.h>
/* Host-native storage and port decoding for original Genesis tile/colour
 * writes; does not emulate a 68000, run Z80 code, or synthesize a game frame.
 * Port command format follows the original Genesis VDP control protocol. */
typedef struct {
    uint8_t vram[65536];
    uint8_t cram[128];
    uint8_t vsram[80];
    uint8_t reg[32];
    /* R181 write-through SAT Y/size/link fields. X/attr stay live in VRAM.
     * The legacy direct-VRAM unit-fixture path remains valid until the first
     * SAT write through an emulated VDP data/DMA port activates this cache. */
    uint8_t sat_cache[80][4];
    uint8_t sat_cache_live;
    uint16_t address;
    uint16_t first_control;
    uint8_t command;
    uint8_t pending;
    /* Mode-5 DMA logical state. R194 schedules CPU-bus source DMA in the
     * clocked path; legacy untimed callers retain the synchronous reader. */
    uint8_t dma_fill_pending;
    uint8_t dma_68k_pending;
    /* R188: last four Mode-5 data-bus words (not clocked FIFO occupancy).
     * DMA fill to CRAM/VSRAM sources the next FIFO word after the seed. */
    uint16_t fifo_data[4];
    uint8_t fifo_index;
    /* R189: 4-entry Mode-5 FIFO timing queue. Unlike fifo_data (the bus
     * latch), fifo_ready stores the master-clock time each word drains.
     * Opt-in for the playable 68000 path; legacy untimed fixtures retain
     * their historical status values. Exact refresh slot timing is TODO. */
    uint64_t fifo_ready[4];
    /* First slot permits retiming a partially serviced VRAM word. */
    uint64_t fifo_first[4];
    uint64_t fifo_now; /* latest drained absolute master clock */
    /* R203: one read-ahead latch, separate from the write FIFO. */
    uint64_t read_next, read_deadline;
    uint16_t read_address, read_latch;
    uint8_t read_command, read_phase, read_pending, read_valid;
    /* R190: snapshot every queued CPU write's destination and command.
     * Register changes after enqueue must not retarget older FIFO words.
     * The data-port address still auto-increments at enqueue time. */
    uint16_t fifo_word[4];
    uint16_t fifo_address[4];
    uint8_t fifo_command[4];
    /* A value of 2 means this FIFO entry seeds DMA Fill. The seed's
     * target, increment, source, count and fill-data latch are captured
     * at acceptance, not inferred from later register writes. */
    uint8_t fifo_deferred[4];
    uint16_t fifo_fill_word[4];
    uint16_t fifo_fill_source[4];
    uint32_t fifo_fill_length[4];
    uint8_t fifo_fill_increment[4];
    uint8_t fifo_fill_inflight;
    /* R192: a DMA Fill burst drains one byte/word per reserved VDP slot.
     * These are the active burst's captured bus values, not CPU registers. */
    /* R193: timed VRAM Copy uses two VRAM access slots per transferred byte.
     * Its source is read at the transfer slot so overlapping copies remain
     * sequential. The CPU queue reserves the transfer's future slots. */
    uint8_t dma_copy_pending;
    uint8_t dma_copy_active;
    uint8_t dma_copy_increment;
    uint8_t dma_copy_phase;   /* 0: source read; 1: latched-byte write */
    uint8_t dma_copy_latched;
    uint16_t dma_copy_from;
    uint16_t dma_copy_to;
    uint32_t dma_copy_remaining;
    uint64_t dma_copy_ready;
    /* R194: active 68000-source DMA reserves one VDP slot per CRAM/VSRAM
     * word, or two per VRAM word. A source word is read at the first slot,
     * committed when its destination slot arrives; CPU bus is held for the
     * entire transfer. The callback is live only while the DMA is active. */
    uint8_t dma_68k_active;
    uint8_t dma_68k_command;
    uint8_t dma_68k_increment;
    uint8_t dma_68k_phase; /* 0: 68K bus read, 1: VRAM write */
    uint8_t dma_68k_reading; /* suppress reentrant VDP advancement */
    uint16_t dma_68k_latched;
    uint16_t dma_68k_to;
    uint32_t dma_68k_source;
    uint32_t dma_68k_remaining;
    uint64_t dma_68k_ready;
    uint64_t dma_68k_end;
    uint16_t (*dma_68k_reader)(void *, uint32_t);
    void *dma_68k_reader_user;
    uint8_t dma_fill_active;
    uint8_t dma_fill_command;
    uint8_t dma_fill_increment;
    uint16_t dma_fill_at;
    uint16_t dma_fill_word;
    uint16_t dma_fill_source;
    uint32_t dma_fill_remaining;
    uint32_t dma_fill_total;
    uint64_t dma_fill_ready;
    uint64_t fifo_cursor;
    uint64_t fifo_stall_mclk;
    uint32_t fifo_stalls;
    uint8_t fifo_head;
    uint8_t fifo_count;
    uint8_t fifo_timed;
    /* R200: playable clock zero is V224/H00, not raster line zero. */
    uint8_t fifo_vblank_origin;
    /* R174: 68000 VINT occurrence persists through status reads until
     * the CPU acknowledges level 6 (or reset).  Separate from IRQ enable. */
    uint8_t vint_occurred;
    /* ODD status is visible only in Mode-5 interlace. */
    uint8_t odd_field;
    /* Scanline-derived Mode-5 sprite status, read-to-clear on CPU status.
     * Scan progression is approximate until the VDP is bus-slot clocked. */
    uint8_t sprite_collision;
    uint8_t sprite_overflow;
    uint16_t sprite_next_line;
    /* R187: X=0 sprite suppression carries across a saturated tile-fetch
     * scanline until the next sprite fetch; CPU scan and raster share it. */
    uint8_t sprite_mask_carry;
    /* R175: Mode-5 H-INT is a line counter independent of interrupt enable.
     * A pending interrupt is cleared by the CPU level-4 acknowledge, not
     * the VDP status port.  CPU IRQ dispatch is a separate integration step. */
    uint8_t hint_counter;
    uint8_t hint_pending;
    uint16_t hint_next_line;
    uint32_t hint_occurrences;
    uint32_t dma_words_68k;
    uint32_t dma_bytes_fill;
    uint32_t dma_bytes_copy;
    unsigned unsupported_commands;
    unsigned transfers;
    unsigned control_writes;
} ZTNativeMenuVDP;
void zt_native_menu_vdp_reset(ZTNativeMenuVDP *vdp);
/* Called at the original hardware VBlank event; does not dispatch an IRQ. */
void zt_native_menu_vdp_vblank(ZTNativeMenuVDP *vdp);
/* CPU acknowledges the VDP level-6 interrupt, not a status-port read. */
void zt_native_menu_vdp_vint_ack(ZTNativeMenuVDP *vdp);
/* Advance H-INT counter across visible Mode-5 scanlines [next,last_exclusive).
 * The first line processes the counter before the CPU's line execution.
 * Does not dispatch an unimplemented level-4 CPU exception. */
void zt_native_menu_vdp_hint_scan(ZTNativeMenuVDP *vdp, unsigned last_exclusive);
/* Original 68000 level-4 interrupt acknowledgement (not status read). */
void zt_native_menu_vdp_hint_ack(ZTNativeMenuVDP *vdp);
/* Current level-4 IRQ request after register-0 interrupt-enable gating. */
int zt_native_menu_vdp_hint_irq(const ZTNativeMenuVDP *vdp);
/* Scan the unprocessed visible lines [previous,last_exclusive), up to 240.
 * This derives sprite status independently of host presentation calls. */
void zt_native_menu_vdp_scan_sprites(ZTNativeMenuVDP *vdp, unsigned last_exclusive);
void zt_native_menu_vdp_control(ZTNativeMenuVDP *vdp, uint16_t word);
/* Reading control/status cancels a half-written command. Untimed clients
 * report an empty FIFO; timed clients first call fifo_advance() to update
 * occupancy before obtaining the FULL/EMPTY status bits. */
uint16_t zt_native_menu_vdp_status_read(ZTNativeMenuVDP *vdp);
/* R190 clocked 4-word FIFO: absolute NTSC VDP master clocks, 3420 per
 * scanline. Active H32/H40 use measured access slots; blanking slots are
 * evenly spaced (approximation). Ordinary CPU DATA writes and DMA Fill
 * seeds commit when their FIFO entry drains. R192 commits each subsequent
 * DMA Fill byte/word at its own access slot and holds DMA Busy until the
 * last one. R193 similarly schedules VRAM Copy bytes at two slots each;
 * R194 schedules 68000-to-VDP source DMA too, stalling the host's original
 * 68000 until the reserved transfer slots have completed. */
void zt_native_menu_vdp_fifo_enable(ZTNativeMenuVDP *vdp);
void zt_native_menu_vdp_fifo_advance(ZTNativeMenuVDP *vdp, uint64_t mclk);
/* Start a copy triggered by the second CTRL word using its CPU master clock.
 * The host adapter calls this immediately after that CTRL transaction. */
void zt_native_menu_vdp_dma_copy_start(ZTNativeMenuVDP *vdp, uint64_t mclk);
/* R194: begin CPU-bus-source DMA at the given master clock. Returns the
 * transfer's last reserved VDP access slot (or `mclk` when no DMA is armed).
 * Requires a live reader; while active, keep reader and user valid. The
 * reconstructed 68000 adapter waits until the returned clock before its
 * next original instruction. Direct untimed fixtures keep using dma_68k(). */
uint64_t zt_native_menu_vdp_dma_68k_start(ZTNativeMenuVDP *vdp,
                                           uint16_t (*read_word)(void *, uint32_t),
                                           void *user, uint64_t mclk);
/* Return the earliest master-clock time at which the host CPU can complete
 * its DATA-port write (possibly later if four earlier writes are queued). */
uint64_t zt_native_menu_vdp_fifo_write(ZTNativeMenuVDP *vdp,
                                        uint16_t word, uint64_t mclk);
void zt_native_menu_vdp_data_write(ZTNativeMenuVDP *vdp, uint16_t word);
/* Prepare a DATA read without advancing future events. The playable CPU
 * waits chronologically until the returned absolute master clock. */
uint64_t zt_native_menu_vdp_read_ready(ZTNativeMenuVDP *vdp, uint64_t mclk);
uint16_t zt_native_menu_vdp_data_read(ZTNativeMenuVDP *vdp);
/* Call after the second control word when DMA is armed. The reader supplies
 * original 68000-bus words (ROM/RAM) and is never retained in VDP state.
 * Returns 0 for no pending DMA or success, -1 if a reader is missing. */
int zt_native_menu_vdp_dma_68k(ZTNativeMenuVDP *vdp,
                                uint16_t (*read_word)(void *, uint32_t),
                                void *user);
/* The original 68000 MOVE.L to a VDP port is two 16-bit transfers. */
void zt_native_menu_vdp_write32(ZTNativeMenuVDP *vdp, uint32_t port, uint32_t data);
/* This is only an original-VRAM/CRAM plane-A tile layer, not a complete
 * VDP compositor (no sprite, window, scroll, shadow, interrupt or DMA). */
int zt_native_menu_vdp_plane_a(const ZTNativeMenuVDP *vdp,
                               uint32_t *rgba, size_t stride_pixels,
                               unsigned width, unsigned height);
/* Native host presentation adapter over actual cartridge-derived VDP state.
 * Supports mode-5 A/B/Window tile planes, backdrop, 4bpp palettes, tile
 * priority, pattern flips, per-line H scroll, whole-screen and 2-cell V
 * scroll, and linked sprites.
 * Mode-5 shadow/highlight intensity and sprite operators are supported.
 * The incomplete original controller may leave a partially built scene.
 * Not a cycle-exact Genesis VDP (midframe/DMA timing, analog DAC). */
/* R211: palette index of the final opaque raster pixel, UINT8_MAX otherwise. */
int zt_r211_vdp_frame_owner(const ZTNativeMenuVDP *v,uint32_t *rgba,
                            uint16_t *owner,uint8_t *palette,size_t stride,unsigned w,unsigned h);
/* R221: transparent raster cell that would win VDP composition if
 * opaque: backdrop, or lower-priority A/sprite. Low 14 bits are the
 * packed raster offset. R222: for a tagged owner, palette bits 0..5
 * identify the visible background and bits 6..7 the actual transparent
 * B tile palette bank. UINT8_MAX is invalid only when owner is UINT16_MAX.
 * Historical opaque-only APIs remain unchanged. */
#define ZT_R221_BACKGROUND_OWNER 0x4000u
/* R225: palette index of the resolved A/window/sprite/backdrop without B;
 * UINT8_MAX when the normal-mode snapshot cannot supply it. */
int zt_r225_vdp_frame_owner(const ZTNativeMenuVDP *v,uint32_t *rgba,
                            uint16_t *owner,uint8_t *palette,uint8_t *under,size_t stride,unsigned w,unsigned h);
int zt_r489_vdp_frame_owner(const ZTNativeMenuVDP *v,uint32_t *rgba,
                            uint16_t *owner,uint8_t *palette,uint8_t *under,uint8_t *flash_mask,size_t stride,unsigned w,unsigned h);
int zt_r221_vdp_frame_owner(const ZTNativeMenuVDP *v,uint32_t *rgba,
                            uint16_t *owner,uint8_t *palette,size_t stride,unsigned w,unsigned h);
/* Optional presentation-only ownership: final opaque Scroll B raster byte
 * 0..10239, or UINT16_MAX for all other pixels. Same RGB as regular frame. */
int zt_r205_vdp_frame_owner(const ZTNativeMenuVDP *v,uint32_t *rgba,
                            uint16_t *owner,size_t stride,unsigned w,unsigned h);
int zt_native_menu_vdp_frame(const ZTNativeMenuVDP *vdp,uint32_t *rgba,
                              size_t stride_pixels,unsigned width,
                              unsigned height);
/* Diagnostic, actual ROM-derived screen pixels; PPM P6, no packed art in source. */
int zt_native_menu_vdp_save_ppm(const ZTNativeMenuVDP *vdp,const char *path,
                                 unsigned width,unsigned height);
int zt_r279_weapon_layer(const ZTNativeMenuVDP *v,uint8_t *rgba);
typedef struct {int x,y;unsigned index,tile,tw,th,attr;} ZTR282WeaponRecord;
unsigned zt_r282_weapon_records(const ZTNativeMenuVDP *v,ZTR282WeaponRecord out[80]);
int zt_r297_sprite_occlusion(const ZTNativeMenuVDP *v,unsigned vx,unsigned vy,uint8_t *mask);
int zt_r282_weapon_layer(const ZTNativeMenuVDP *v,uint8_t *rgba,uint8_t *owners);
/* R286: original scrolling plane A artwork and conservative backdrop ownership.
 * Map pixels are ARGB, zero for transparent. The identity excludes scroll. */
uint64_t zt_r286_scenery_identity(const ZTNativeMenuVDP *v,unsigned *w,unsigned *h);
uint64_t zt_r286_scenery_scroll_key(const ZTNativeMenuVDP *v,uint64_t id);
int zt_r286_scenery_map(const ZTNativeMenuVDP *v,uint32_t *argb,size_t cap);
int zt_r286_scenery_visible(const ZTNativeMenuVDP *v,uint32_t *coords,uint32_t *rgb,unsigned w,unsigned h);
/* Full authored 128-column panorama, verified against the original ROM bank. */
uint64_t zt_r286_panorama_id(const ZTNativeMenuVDP *v,const uint8_t *rom,size_t len);
int zt_r286_panorama_visible(const ZTNativeMenuVDP *v,const uint8_t *rom,size_t len,uint64_t id,uint32_t *coords,uint32_t *rgb,unsigned w,unsigned h);
int zt_r287_title_visible(const ZTNativeMenuVDP *v,const uint8_t *rom,size_t len,uint32_t *coords,uint32_t *rgb);
int zt_r295_title_objects(const ZTNativeMenuVDP *v,const uint8_t *rom,size_t len,uint32_t *map,uint32_t *rgb);
uint64_t zt_r296_intro_identity(const ZTNativeMenuVDP *v);
int zt_r296_menu_font_map(const ZTNativeMenuVDP *v,const uint8_t *rom,size_t len,uint32_t *map,uint32_t *rgb);
int zt_r296_options_cursor_map(const ZTNativeMenuVDP *v,const uint8_t *rom,size_t len,uint32_t *map,uint32_t *rgb);
int zt_r298_dither_layers(const ZTNativeMenuVDP *v,uint16_t *layers);
/* Optional winning CRAM-63 coverage for the same native layer pass. */
int zt_r491_dither_layers(const ZTNativeMenuVDP *v,uint16_t *layers,uint8_t *flash);
#endif
