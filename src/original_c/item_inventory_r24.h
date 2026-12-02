#ifndef ZT_ITEM_INVENTORY_R24_H
#define ZT_ITEM_INVENTORY_R24_H
#include <stddef.h>
#include <stdint.h>

/* Retail 0x011084..0x011221, 0x01125E..0x01131D, 0x011C02..0x011C1B.
 * Native game-state model, not Motorola 68000 instruction emulation.
 * Original 68000 work RAM base A6 = 0xFF8000; exact addresses noted below.
 * The caller supplies the ORIGINAL retail ROM for the original data tables. */

typedef struct { uint16_t kind, amount; } ZTItemSlotR24; /* FF1036, 4-byte stride */
typedef struct {
    ZTItemSlotR24 slots[5];      /* FF1036..FF1049 */
    uint8_t selected_slots[5];  /* FF104A..FF104E */
    uint8_t item_count;         /* FF104F */
    uint8_t active_attribute;   /* FF1051 */
    uint8_t slot_status[5];     /* FF1052..FF1056 */
    uint16_t incoming_amount;   /* FF1034 */
    uint16_t busy;              /* FF8002: hardware wait gate */
    uint16_t special_slots[5];  /* FF105E=kind9; FF1060=6; FF1062=1;
                                   FF1064=3; FF1066=5 */
    uint16_t screen_state;      /* FF0EB2 */
    uint16_t screen_timer;      /* FF0EB4 */
    uint16_t video_variant;     /* FF271A */
    uint32_t screen_arg0;       /* FF0EAA */
    uint32_t screen_arg1;       /* FF0EAE */
    uint32_t screen_resource;   /* FF1096 */
    uint8_t unresolved_external; /* bit 0 redraw, 1 video prep, 2 tail, 3 sound, 4 VDP */
} ZTItemInventoryR24;

typedef struct {
    void (*sound)(void *,uint16_t);       /* original 0xD760 */
    void (*vdp_command)(void *,uint32_t); /* longword to 0xC00004 */
    void (*redraw_slot)(void *,unsigned); /* original 0x10A7A */
    void (*prepare_screen)(void *,uint16_t,uint32_t); /* original 0xBAE */
    void (*tail_transition)(void *,uint32_t); /* original 0xD494 / 0x1D46 */
    void *context;
} ZTItemHooksR24;

enum { ZT_ITEM_R24_INVALID=-1, ZT_ITEM_R24_CHANGED=0,
       ZT_ITEM_R24_NO_CHANGE=1, ZT_ITEM_R24_BUSY=2 };

/* The 15 original default and maximum amount entries are ROM big-endian
 * WORD tables at 0x11222 and 0x11240. Values outside 0..14 are rejected
 * by the native model; the original code has no such host safety bound. */
int zt_item_receive_r24(ZTItemInventoryR24 *s, const uint8_t *rom,
                        size_t rom_size,uint16_t kind,
                        const ZTItemHooksR24 *hooks);
/* The original 0x01125E button-edge handler: play sound 0x6B, cycle five
 * selection bytes, and update FF1051 from the ROM indexed lookup. */
int zt_item_cycle_r24(ZTItemInventoryR24 *s,const uint8_t *rom,
                      size_t rom_size,const ZTItemHooksR24 *hooks);
/* Original 0x11C02; operates on currently selected one of five slots. */
int zt_item_refresh_active_r24(ZTItemInventoryR24 *s,const uint8_t *rom,
                               size_t rom_size);
/* Original 0x11286 and 0x112F2 special screen-state transition paths. */
int zt_item_special_open_r24(ZTItemInventoryR24 *s,const ZTItemHooksR24 *hooks);
int zt_item_special_close_r24(ZTItemInventoryR24 *s,const ZTItemHooksR24 *hooks);
/* Original Genesis VDP VRAM address-longword encoder, 0x110FA..0x11112. */
uint32_t zt_item_vram_command_r24(unsigned slot);
#endif
