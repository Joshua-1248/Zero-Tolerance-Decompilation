#include "native_menu_vdp.h"
#include <limits.h>
#include "native_vdp_beam_r172.h"
#include <string.h>
#include <stdio.h>
#include <stdlib.h>

void zt_native_menu_vdp_reset(ZTNativeMenuVDP *v) {
    if (!v) return;
    memset(v, 0, sizeof(*v));
    v->reg[15] = 2u;
}

/* Mode-5 VINT occurrence/status flag and interlaced field parity.
 * The flag is set even when register 1 disables CPU level-6 interrupts.
 * CPU IRQ acknowledgement belongs to the original game thread, not here. */
static void zt_r175_hint_line(ZTNativeMenuVDP *v) {
    if (v->hint_counter == 0u) {
        v->hint_counter = v->reg[10];
        v->hint_pending = 1u;
        v->hint_occurrences++;
    } else {
        v->hint_counter--;
    }
}

void zt_native_menu_vdp_hint_scan(ZTNativeMenuVDP *v, unsigned last_exclusive) {
    unsigned visible;
    if (!v) return;
    visible = (v->reg[1] & 8u) ? 240u : 224u;
    if (last_exclusive > visible) last_exclusive = visible;
    while (v->hint_next_line < last_exclusive) {
        zt_r175_hint_line(v);
        v->hint_next_line++;
    }
}

void zt_native_menu_vdp_hint_ack(ZTNativeMenuVDP *v) {
    if (v) v->hint_pending = 0u;
}

int zt_native_menu_vdp_hint_irq(const ZTNativeMenuVDP *v) {
    return v && v->hint_pending && (v->reg[0] & 0x10u);
}

void zt_native_menu_vdp_vblank(ZTNativeMenuVDP *v) {
    if (!v) return;
    /* H-INT counter decrements only through active lines.  On the first
     * VBlank line a zero counter still asserts H-INT, but VBlank does not
     * repeatedly clock it.  End-of-VBlank reload supplies next line 0.
     * Matches the active/VBlank split in Genesis Plus GX's system.c. */
    zt_native_menu_vdp_hint_scan(v, (v->reg[1] & 8u) ? 240u : 224u);
    if (v->hint_counter == 0u) {
        v->hint_pending = 1u;
        v->hint_occurrences++;
    }
    v->hint_counter = v->reg[10];
    v->hint_next_line = 0u;
    /* Finish the prior frame before resetting sprite scan progression. */
    zt_native_menu_vdp_scan_sprites(v, (v->reg[1] & 8u) ? 240u : 224u);
    v->sprite_next_line = 0u;
    v->sprite_mask_carry = 0u;
    v->vint_occurred = 1u;
    if (v->reg[12] & 0x02u) v->odd_field ^= 1u;
    else v->odd_field = 0u;
}

void zt_native_menu_vdp_vint_ack(ZTNativeMenuVDP *v) {
    if (v) v->vint_occurred = 0u;
}

/* R181: The Mode-5 VDP maintains a write-through cache of the first four
 * bytes (Y, sprite size and link) of each Sprite Attribute Table entry.
 * Pattern/attribute and X fields remain live VRAM reads.  The production
 * path populates the cache when a VDP-port or DMA write first reaches the
 * selected SAT. Legacy synthetic fixtures that seed vram[] directly before
 * any SAT bus transaction use the un-cached fallback; no CPU path bypasses
 * this helper. This is not a cycle-exact SAT fetch model. */
static unsigned zt_vdp_sat_base(const ZTNativeMenuVDP *v) {
    unsigned h40 = (v->reg[12] & 1u) != 0u;
    return (unsigned)(v->reg[5] & (h40 ? 0x7eu : 0x7fu)) << 9u;
}
static void zt_vdp_sat_write_byte(ZTNativeMenuVDP *v,
                                  unsigned address, uint8_t value) {
    unsigned base = zt_vdp_sat_base(v);
    unsigned offset = (address - base) & 65535u;
    unsigned max = (v->reg[12] & 1u) ? 80u : 64u;
    if (offset >= max * 8u || (offset & 7u) >= 4u) return;
    if (!v->sat_cache_live) {
        for (unsigned i = 0u; i < 80u; i++) {
            for (unsigned j = 0u; j < 4u; j++)
                v->sat_cache[i][j] = v->vram[(base + i * 8u + j) & 65535u];
        }
        v->sat_cache_live = 1u;
    }
    v->sat_cache[offset / 8u][offset & 7u] = value;
}
static void zt_vdp_vram_store(ZTNativeMenuVDP *v,
                               unsigned address, uint8_t value) {
    address &= 65535u;
    v->vram[address] = value;
    zt_vdp_sat_write_byte(v, address, value);
}
static uint8_t zt_vdp_sat_byte(const ZTNativeMenuVDP *v,
                               unsigned index, unsigned field) {
    if (v->sat_cache_live) return v->sat_cache[index][field];
    return v->vram[(zt_vdp_sat_base(v) + index * 8u + field) & 65535u];
}

/* CD5 DMA transfers are started by a completed control command. Untimed
 * fixtures still perform Copy immediately; the timed 68000 port schedules
 * Copy through VDP slots. Fill waits for a DATA seed, while 68K-to-VDP DMA
 * requests the native CPU-bus reader (source data is not in this structure).
 * Transfer counts are *words* for 68K DMA, *bytes* for fill/copy. */
static unsigned zt_vdp_dma_length(const ZTNativeMenuVDP *v) {
    unsigned n = (unsigned)v->reg[19] | ((unsigned)v->reg[20] << 8u);
    return n ? n : 65536u;
}
static void zt_vdp_dma_finish(ZTNativeMenuVDP *v, unsigned length) {
    unsigned src = ((unsigned)v->reg[22] << 8u) | v->reg[21];
    src = (src + length) & 0xFFFFu;
    v->reg[21] = (uint8_t)src;
    v->reg[22] = (uint8_t)(src >> 8u);
    v->reg[19] = v->reg[20] = 0u;
}
static void zt_vdp_dma_copy(ZTNativeMenuVDP *v) {
    unsigned length = zt_vdp_dma_length(v);
    unsigned src = ((unsigned)v->reg[22] << 8u) | v->reg[21];
    for (unsigned i = 0u; i < length; ++i) {
        /* Read then write each byte; overlapping source/destination must be
         * sequential, not memmove-like. All offsets wrap at 64 KiB. */
        uint8_t data = v->vram[(uint16_t)(src + i)];
        zt_vdp_vram_store(v, v->address, data);
        v->address = (uint16_t)(v->address + v->reg[15]);
    }
    v->dma_bytes_copy += length;
    zt_vdp_dma_finish(v, length);
}
/* A Mode-5 control command takes two words, but its low address bits and
 * CD1:CD0 become live on the FIRST word.  Reading status or accessing data
 * cancels the second-word latch without undoing those already-live bits.
 * See Charles MacDonald, Genesis VDP v1.5f, section 7. */
static void zt_vdp_retime_slots(ZTNativeMenuVDP *v);
static void zt_vdp_read_start(ZTNativeMenuVDP *v, uint64_t clock);
static void zt_vdp_read_cancel(ZTNativeMenuVDP *v) {
    v->read_pending = v->read_valid = v->read_phase = 0u;
}

void zt_native_menu_vdp_control(ZTNativeMenuVDP *v, uint16_t word) {
    if (!v) return;
    v->control_writes++;
    /* A new control word supersedes speculative read-ahead. */
    zt_vdp_read_cancel(v);
    if (!v->pending) {
        v->address = (uint16_t)((v->address & 0xC000u) | (word & 0x3FFFu));
        v->command = (uint8_t)((v->command & 0x3Cu) | (word >> 14u));
        /* Bit 13 is don't-care; $8xxx and $Axxx both write a VDP register. */
        if ((word & 0xC000u) == 0x8000u) {
            unsigned index = (word >> 8u) & 31u;
            if (index < 24u) {
                unsigned changed = v->reg[index] ^ (uint8_t)word;
                v->reg[index] = (uint8_t)word;
                /* Caller drains through the current clock before CTRL.
                 * Display, visible height and horizontal mode select slots. */
                if (v->fifo_timed && ((index == 1u && (changed & 0x48u)) ||
                                      (index == 12u && (changed & 1u))))
                    zt_vdp_retime_slots(v);
            }
            /* Register writes reset the access code, not the address. */
            v->command = 0u;
            return;
        }
        v->first_control = word;
        v->pending = 1u;
        return;
    }
    v->address = (uint16_t)((v->address & 0x3FFFu) | ((word & 3u) << 14u));
    v->command = (uint8_t)((v->command & 3u) | ((word >> 2u) & 0x3Cu));
    v->pending = 0u;
    v->dma_fill_pending = v->dma_68k_pending = v->dma_copy_pending = 0u;
    if (!(v->command & 0x20u) || !(v->reg[1] & 0x10u)) {
        zt_vdp_read_start(v, v->fifo_now);
        return;
    }
    switch (v->reg[23] >> 6u) {
    case 0u: case 1u:
        if ((v->command & 0x1Fu) == 1u ||
            (v->command & 0x1Fu) == 3u ||
            (v->command & 0x1Fu) == 5u)
            v->dma_68k_pending = 1u;
        else v->unsupported_commands++;
        break;
    case 2u:
        /* All destination codes arm Fill. The next DATA-port write supplies
         * its seed, even when CD0-CD3 select an unsupported destination. */
        v->dma_fill_pending = 1u;
        break;
    case 3u:
        /* For VRAM Copy only CD4 is significant; CD0-CD3 are ignored.
         * Copy without CD4 is not modeled as a permanent VDP lockup. */
        if (v->command & 0x10u) {
            if (v->fifo_timed) v->dma_copy_pending = 1u;
            else zt_vdp_dma_copy(v);
        }
        else v->unsupported_commands++;
        break;
    }
}

/* R189: a four-word FIFO, independent from the R188 four-word DATA latch.
 * Master-clock access positions follow the H32/H40 active-display VDP
 * access slots used by Genesis Plus GX.  Blanking uses an even distribution
 * of the documented 166/204 slots (not yet a measured slot-by-slot table).
 * VRAM uses two access slots per word, CRAM/VSRAM one. R190 defers ordinary
 * CPU DATA writes until each FIFO drain. R191 also commits DMA Fill on
 * its seed's FIFO drain. R192 assigns one slot per subsequent fill byte.
 * R194 schedules ROM/RAM-source DMA and CPU bus ownership as well. */
#define ZT_FIFO_LINE_MCLK ZT_R172_LINE_MCLK
#define ZT_FIFO_FRAME_LINES (ZT_R172_FRAME_MCLK / ZT_R172_LINE_MCLK)
static const uint16_t zt_fifo_h32_slots[16] = {
     230, 510, 810, 970, 1130, 1450, 1610, 1770,
    2090, 2250, 2410, 2730, 2890, 3050, 3350, 3370
};
static const uint16_t zt_fifo_h40_slots[18] = {
     352, 820, 948, 1076, 1332, 1460, 1588, 1844, 1972,
    2100, 2356, 2484, 2612, 2868, 2996, 3124, 3364, 3380
};
/* Only external 68000 DMA into CRAM/VSRAM loses an additional slot
 * per blanking refresh. The gross blanking grid is still approximate;
 * distribute the five/six lost slots across it without changing other
 * transfers or active-display timing. Both reservation and execution
 * must use the same slot selector to keep bus release in sync. */
static uint64_t zt_fifo_next_slot_kind(const ZTNativeMenuVDP *v,
                                       uint64_t clock, unsigned refresh_loss) {
    unsigned h40 = (v->reg[12] & 1u) != 0u;
    const uint16_t *slots = h40 ? zt_fifo_h40_slots : zt_fifo_h32_slots;
    unsigned n_active = h40 ? 18u : 16u;
    unsigned n_blank = h40 ? 204u : 166u;
    unsigned lost = refresh_loss ? (h40 ? 6u : 5u) : 0u;
    /* Convert to the same raster phase as the playable H/V counter.
     * Keep returned deadlines in the original absolute CPU clock domain.
     * Standalone VDP fixtures still use raster line 0/H start at clock 0. */
    uint64_t pos = clock % ZT_R172_FRAME_MCLK;
    if (v->fifo_vblank_origin)
        pos = (pos + zt_r172_raster_origin(v->reg[12])) % ZT_R172_FRAME_MCLK;
    uint64_t line = pos / ZT_FIFO_LINE_MCLK;
    unsigned offset = (unsigned)(pos % ZT_FIFO_LINE_MCLK);
    unsigned visible = (v->reg[1] & 8u) ? 240u : 224u;
    for (;;) {
        int active = ((line % ZT_FIFO_FRAME_LINES) < visible) &&
                     ((v->reg[1] & 0x40u) != 0u);
        if (active) {
            for (unsigned i = 0u; i < n_active; ++i)
                if (slots[i] > offset) return clock + slots[i] - offset;
        } else {
            /* Uniform approximation until blanking fetch/refresh slots
             * are reconstructed, preserving 166/204 accesses per line. */
            /* R213: invert floor((i+1)*line/(n+1)) > offset.
             * The first candidate is exact, not an approximation; the
             * following loop only skips refresh positions. This avoids
             * scanning up to 204 earlier slots for every DMA word. */
            unsigned i = ((offset+1u)*(n_blank+1u)-1u) / (unsigned)ZT_FIFO_LINE_MCLK;
            for (; i < n_blank; ++i) {
                if (lost && ((2u*i*lost + n_blank) / (2u*n_blank) !=
                             (2u*(i+1u)*lost + n_blank) / (2u*n_blank)))
                    continue;
                unsigned slot = (i+1u)*(unsigned)ZT_FIFO_LINE_MCLK / (n_blank+1u);
                return clock + slot - offset;
            }
        }
        clock += ZT_FIFO_LINE_MCLK - offset;
        ++line;
        offset = 0u;
    }
}
static uint64_t zt_fifo_next_slot(const ZTNativeMenuVDP *v, uint64_t clock) {
    return zt_fifo_next_slot_kind(v, clock, 0u);
}
static uint64_t zt_dma_68k_next_slot(const ZTNativeMenuVDP *v, uint64_t clock) {
    return zt_fifo_next_slot_kind(v, clock,
        v->dma_68k_command == 3u || v->dma_68k_command == 5u);
}
/* R219: reserve whole scanlines without walking every individual slot.
 * The actual transfer still commits at the unchanged individual deadlines. */
static unsigned zt_blank_prefix(unsigned i,unsigned n,unsigned lost) {
    return i - (2u*i*lost+n)/(2u*n);
}
static uint64_t zt_fifo_reserve(const ZTNativeMenuVDP *v,uint64_t clock,
                                uint32_t count,unsigned refresh_loss) {
    if(!count)return clock;
    unsigned h40=v->reg[12]&1u, na=h40?18u:16u, nb=h40?204u:166u;
    unsigned lost=refresh_loss?(h40?6u:5u):0u;
    unsigned visible=(v->reg[1]&8u)?240u:224u;
    unsigned display=v->reg[1]&0x40u;
    const uint16_t *slots=h40?zt_fifo_h40_slots:zt_fifo_h32_slots;
    uint64_t pos=clock%ZT_R172_FRAME_MCLK;
    if(v->fifo_vblank_origin)pos=(pos+zt_r172_raster_origin(v->reg[12]))%ZT_R172_FRAME_MCLK;
    unsigned line=(unsigned)(pos/ZT_FIFO_LINE_MCLK),off=(unsigned)(pos%ZT_FIFO_LINE_MCLK);
    unsigned per_frame=display?visible*na+(262u-visible)*(nb-lost):262u*(nb-lost);
    for(;;){
        if(!off && count>per_frame){
            uint32_t frames=(count-1u)/per_frame;
            count-=frames*per_frame;clock+=(uint64_t)frames*ZT_R172_FRAME_MCLK;
        }
        unsigned used=0, available;
        if(display && line<visible){
            while(used<na && slots[used]<=off)++used;
            available=na-used;
            if(count<=available)return clock+slots[used+count-1u]-off;
        }else{
            used=((off+1u)*(nb+1u)-1u)/(unsigned)ZT_FIFO_LINE_MCLK;
            if(used>nb)used=nb;
            unsigned prefix=zt_blank_prefix(used,nb,lost);
            available=nb-lost-prefix;
            if(count<=available){
                unsigned lo=used+1u,hi=nb,target=prefix+count;
                while(lo<hi){unsigned mid=lo+(hi-lo)/2u;
                    if(zt_blank_prefix(mid,nb,lost)<target)lo=mid+1u;else hi=mid;}
                return clock+lo*(unsigned)ZT_FIFO_LINE_MCLK/(nb+1u)-off;
            }
        }
        count-=available;clock+=ZT_FIFO_LINE_MCLK-off;off=0;
        if(++line==262u)line=0;
    }
}
static unsigned zt_dma_refresh_loss(const ZTNativeMenuVDP *v){
    return v->dma_68k_command==3u || v->dma_68k_command==5u;
}
/* CPU DATA transfers are captured at enqueue, not decoded at drain. In
 * particular, later control writes, address increments and register-15
 * changes cannot silently redirect an already accepted transfer. This
 * helper is also called by the original immediate/untimed path. */
static void be_write(uint8_t *buf, unsigned len, unsigned addr, uint16_t value);
static void zt_vdp_cpu_data_commit(ZTNativeMenuVDP *v, uint8_t command,
                                   uint16_t address, uint16_t word) {
    unsigned a = address;
    switch (command & 0x1Fu) {
    case 1: /* VRAM word: odd addresses exchange the two bytes. */
        if (a & 1u) word = (uint16_t)((word << 8u) | (word >> 8u));
        zt_vdp_vram_store(v, a & ~1u, (uint8_t)(word >> 8u));
        zt_vdp_vram_store(v, (a & ~1u) + 1u, (uint8_t)word);
        break;
    case 3:
        be_write(v->cram, sizeof(v->cram), a & 0x7Eu, word);
        break;
    case 5:
        if ((a & 0x7Eu) < sizeof(v->vsram))
            be_write(v->vsram, sizeof(v->vsram), a & 0x7Eu, word);
        break;
    default: return;
    }
    v->transfers++;
}
/* The seed and bulk DMA Fill share this same bus-data helper. Timed mode
 * invokes it with n=0 when the seed drains, then commits each later byte
 * from zt_vdp_fill_step(). Untimed fixtures pass n>0 and stay synchronous. */
static void zt_vdp_dma_fill_apply(ZTNativeMenuVDP *v, unsigned command,
                                   uint16_t address, unsigned increment,
                                   unsigned n, uint16_t seed,
                                   uint16_t fill_word) {
    uint16_t at = address;
    if (command == 1u) {
        zt_vdp_vram_store(v, at, (uint8_t)seed);
        zt_vdp_vram_store(v, at ^ 1u, (uint8_t)(seed >> 8u));
    } else if (command == 3u) {
        be_write(v->cram, sizeof(v->cram), at & 0x7Eu, seed);
    } else if (command == 5u) {
        if ((at & 0x7Eu) < sizeof(v->vsram))
            be_write(v->vsram, sizeof(v->vsram), at & 0x7Eu, seed);
    }
    at = (uint16_t)(at + increment);
    for (unsigned i = 0u; i < n; ++i) {
        if (command == 1u) {
            zt_vdp_vram_store(v, at ^ 1u, (uint8_t)(seed >> 8u));
        } else if (command == 3u) {
            be_write(v->cram, sizeof(v->cram), at & 0x7Eu, fill_word);
        } else if (command == 5u) {
            if ((at & 0x7Eu) < sizeof(v->vsram))
                be_write(v->vsram, sizeof(v->vsram), at & 0x7Eu, fill_word);
        }
        at = (uint16_t)(at + increment);
    }
    v->dma_bytes_fill += n;
}

static int zt_vdp_cpu_data_valid(uint8_t command) {
    unsigned code = command & 0x1Fu;
    return code == 1u || code == 3u || code == 5u;
}
static int zt_vdp_cpu_data_read_mode(uint8_t command) {
    unsigned code = command & 0x1Fu;
    return code == 0u || code == 4u || code == 8u || code == 12u;
}
void zt_native_menu_vdp_fifo_enable(ZTNativeMenuVDP *v) {
    if (!v) return;
    v->fifo_timed = 1u;
    zt_vdp_read_cancel(v);
    v->fifo_vblank_origin = 0u;
    v->fifo_head = v->fifo_count = 0u;
    v->fifo_cursor = v->fifo_stall_mclk = v->fifo_now = 0u;
    v->fifo_stalls = 0u;
    v->fifo_fill_inflight = 0u;
    v->dma_fill_active = 0u;
    v->dma_copy_active = v->dma_copy_pending = 0u;
    v->dma_68k_active = v->dma_68k_reading = 0u;
    v->dma_68k_reader = NULL;
    v->dma_68k_reader_user = NULL;
}
/* The CPU seed occupies its FIFO slot; each DMA Fill transfer then uses
 * one additional VDP memory access slot. Preserve the order of already
 * accepted FIFO words by reserving the entire burst at seed acceptance.
 * Exact physical refresh slots remain approximations. */
static void zt_vdp_fill_step(ZTNativeMenuVDP *v) {
    unsigned a = v->dma_fill_at;
    switch (v->dma_fill_command) {
    case 1u:
        zt_vdp_vram_store(v, a ^ 1u, (uint8_t)(v->dma_fill_word >> 8u));
        break;
    case 3u:
        be_write(v->cram, sizeof(v->cram), a & 0x7Eu, v->dma_fill_word);
        break;
    case 5u:
        if ((a & 0x7Eu) < sizeof(v->vsram))
            be_write(v->vsram, sizeof(v->vsram), a & 0x7Eu, v->dma_fill_word);
        break;
    default:
        break;
    }
    v->dma_bytes_fill++;
    v->dma_fill_at = (uint16_t)(a + v->dma_fill_increment);
    unsigned completed = v->dma_fill_total - (--v->dma_fill_remaining);
    unsigned source = ((unsigned)v->dma_fill_source + completed) & 65535u;
    v->reg[21] = (uint8_t)source;
    v->reg[22] = (uint8_t)(source >> 8u);
    unsigned remain = v->dma_fill_remaining & 65535u;
    v->reg[19] = (uint8_t)remain;
    v->reg[20] = (uint8_t)(remain >> 8u);
    if (v->dma_fill_remaining) {
        v->dma_fill_ready = zt_fifo_next_slot(v, v->dma_fill_ready);
    } else {
        v->dma_fill_active = 0u;
        --v->fifo_fill_inflight;
    }
}
/* A Copy command has no DATA-port seed: the second CTRL word starts it.
 * Hardware performs one VRAM read and one VRAM write for each byte, using
 * two available VRAM access slots. Reserve the full burst ahead of later
 * CPU FIFO entries, but only read/write VRAM on the corresponding slot. */
void zt_native_menu_vdp_dma_copy_start(ZTNativeMenuVDP *v, uint64_t mclk) {
    if (!v || !v->dma_copy_pending || !v->fifo_timed) return;
    zt_native_menu_vdp_fifo_advance(v, mclk);
    unsigned n = zt_vdp_dma_length(v);
    v->dma_copy_from = (uint16_t)(((unsigned)v->reg[22] << 8u) | v->reg[21]);
    v->dma_copy_to = v->address;
    v->dma_copy_increment = v->reg[15];
    v->dma_copy_remaining = n;
    v->dma_copy_phase = 0u;
    v->dma_copy_latched = 0u;
    v->dma_copy_active = 1u;
    v->dma_copy_pending = 0u;
    uint64_t cursor = v->fifo_cursor > mclk ? v->fifo_cursor : mclk;
    /* The first byte uses the first two access slots. Each later byte also
     * needs a read and write slot, including during the blanking interval. */
    v->dma_copy_ready = zt_fifo_next_slot(v, cursor);
    cursor = zt_fifo_reserve(v, cursor, 2u*n, 0u);
    v->fifo_cursor = cursor;
    /* Address auto-increments as the internal transfer progresses, not
     * merely because the CPU wrote a control command. */
}
/* R194: a 68K-source DMA blocks 68000 instruction execution until its
 * last VDP memory-access slot. The VDP nevertheless performs individual
 * 68K reads and VRAM/CRAM/VSRAM writes at their reserved slot times.
 * Two slots per VRAM word, one for a CRAM or VSRAM word. As with the
 * R193 scheduler, blanking slots remain even-spaced approximations. */
uint64_t zt_native_menu_vdp_dma_68k_start(ZTNativeMenuVDP *v,
                                           uint16_t (*read_word)(void *, uint32_t),
                                           void *user, uint64_t mclk) {
    if (!v || !v->dma_68k_pending || !v->fifo_timed || !read_word) return mclk;
    zt_native_menu_vdp_fifo_advance(v, mclk);
    unsigned n = zt_vdp_dma_length(v);
    unsigned code = v->command & 0x1Fu;
    unsigned slots = code == 1u ? 2u : 1u;
    v->dma_68k_source = ((uint32_t)(v->reg[23] & 0x7Fu) << 17u) |
                         ((uint32_t)v->reg[22] << 9u) |
                         ((uint32_t)v->reg[21] << 1u);
    v->dma_68k_to = v->address;
    v->dma_68k_increment = v->reg[15];
    v->dma_68k_command = (uint8_t)code;
    v->dma_68k_remaining = n;
    v->dma_68k_phase = 0u;
    v->dma_68k_latched = 0u;
    v->dma_68k_reader = read_word;
    v->dma_68k_reader_user = user;
    v->dma_68k_active = 1u;
    v->dma_68k_reading = 0u;
    v->dma_68k_pending = 0u;
    uint64_t cursor = v->fifo_cursor > mclk ? v->fifo_cursor : mclk;
    v->dma_68k_ready = zt_dma_68k_next_slot(v, cursor);
    cursor = zt_fifo_reserve(v, cursor, n*slots, zt_dma_refresh_loss(v));
    v->dma_68k_end = cursor;
    v->fifo_cursor = cursor;
    return cursor;
}
/* Rebuild the outstanding reservation chain in its OLD chronological
 * order, using the NEW slot calendar. No memory is committed here.
 * A queued Fill seed owns its following burst; an active Copy/68K VRAM
 * half-word retains its already latched read and needs only a write slot.
 * Concurrent reprogramming of the same DMA engine remains unsupported. */
static void zt_vdp_retime_slots(ZTNativeMenuVDP *v) {
    uint64_t cursor = v->fifo_now;
    unsigned q = 0u;
    unsigned fill = v->dma_fill_active, copy = v->dma_copy_active;
    unsigned ext = v->dma_68k_active;
    while (q < v->fifo_count || fill || copy || ext) {
        unsigned head = (v->fifo_head + q) & 3u;
        uint64_t f = q < v->fifo_count ? v->fifo_ready[head] : UINT64_MAX;
        uint64_t a = fill ? v->dma_fill_ready : UINT64_MAX;
        uint64_t b = copy ? v->dma_copy_ready : UINT64_MAX;
        uint64_t c = ext ? v->dma_68k_ready : UINT64_MAX;
        if (ext && c <= f && c <= a && c <= b) {
            uint32_t n = v->dma_68k_remaining * (v->dma_68k_command == 1u ? 2u : 1u)
                         - v->dma_68k_phase;
            if (n) v->dma_68k_ready = zt_dma_68k_next_slot(v, cursor);
            cursor = zt_fifo_reserve(v, cursor, n, zt_dma_refresh_loss(v));
            v->dma_68k_end = cursor;
            ext = 0u;
        } else if (copy && b <= f && b <= a) {
            uint32_t n = 2u * v->dma_copy_remaining - v->dma_copy_phase;
            if (n) v->dma_copy_ready = zt_fifo_next_slot(v, cursor);
            cursor = zt_fifo_reserve(v, cursor, n, 0u);
            copy = 0u;
        } else if (fill && a <= f) {
            if (v->dma_fill_remaining) v->dma_fill_ready = zt_fifo_next_slot(v, cursor);
            cursor = zt_fifo_reserve(v, cursor, v->dma_fill_remaining, 0u);
            fill = 0u;
        } else {
            unsigned n = ((v->fifo_command[head] & 6u) == 0u) ? 2u : 1u;
            unsigned partial = n == 2u && v->fifo_first[head] <= v->fifo_now;
            for (unsigned i = partial; i < n; ++i) {
                cursor = zt_fifo_next_slot(v, cursor);
                if (!i) v->fifo_first[head] = cursor;
            }
            v->fifo_ready[head] = cursor;
            if (v->fifo_deferred[head] == 2u)
                cursor = zt_fifo_reserve(v, cursor, v->fifo_fill_length[head], 0u);
            ++q;
        }
    }
    v->fifo_cursor = cursor;
}

static void zt_vdp_68k_step(ZTNativeMenuVDP *v) {
    if (!v->dma_68k_phase) {
        uint32_t source = v->dma_68k_source & 0xFFFFFFu;
        /* Hardware 68K DMA can source unusual memory-mapped bus regions.
         * A source callback must never recursively drain its own pending
         * VDP transfer while servicing an I/O read. */
        v->dma_68k_reading = 1u;
        v->dma_68k_latched = v->dma_68k_reader(v->dma_68k_reader_user,
                                                source);
        v->dma_68k_reading = 0u;
        /* Source DMA drives the same four-word bus history as CPU writes.
         * The word arrives on the source slot, before a split VRAM commit. */
        v->fifo_data[v->fifo_index] = v->dma_68k_latched;
        v->fifo_index = (uint8_t)((v->fifo_index + 1u) & 3u);
        if (v->dma_68k_command == 1u) {
            v->dma_68k_phase = 1u;
            v->dma_68k_ready = zt_dma_68k_next_slot(v, v->dma_68k_ready);
            return;
        }
    }
    /* Complete destination transfer and visible DMA registers at the
     * destination slot, not at the initial source read slot. */
    zt_vdp_cpu_data_commit(v, v->dma_68k_command,
                           v->dma_68k_to, v->dma_68k_latched);
    v->dma_68k_to = (uint16_t)(v->dma_68k_to + v->dma_68k_increment);
    v->address = v->dma_68k_to;
    v->dma_68k_source = (v->dma_68k_source & 0xFE0000u) |
                          ((v->dma_68k_source + 2u) & 0x1FFFFu);
    ++v->dma_words_68k;
    unsigned source_reg = (v->dma_68k_source >> 1u) & 65535u;
    v->reg[21] = (uint8_t)source_reg;
    v->reg[22] = (uint8_t)(source_reg >> 8u);
    unsigned left = --v->dma_68k_remaining & 65535u;
    v->reg[19] = (uint8_t)left;
    v->reg[20] = (uint8_t)(left >> 8u);
    if (v->dma_68k_remaining) {
        v->dma_68k_phase = 0u;
        v->dma_68k_ready = zt_dma_68k_next_slot(v, v->dma_68k_ready);
    } else {
        v->dma_68k_active = 0u;
        v->dma_68k_reader = NULL;
        v->dma_68k_reader_user = NULL;
    }
}
static void zt_vdp_copy_step(ZTNativeMenuVDP *v) {
    if (!v->dma_copy_phase) {
        /* First VRAM access: capture the source byte before the following
         * write slot. Do not sample an overlapping live source again. */
        v->dma_copy_latched = v->vram[v->dma_copy_from];
        v->dma_copy_phase = 1u;
        v->dma_copy_ready = zt_fifo_next_slot(v, v->dma_copy_ready);
        return;
    }
    /* Second VRAM access: write the byte sampled on the read slot. */
    zt_vdp_vram_store(v, v->dma_copy_to, v->dma_copy_latched);
    v->dma_copy_from = (uint16_t)(v->dma_copy_from + 1u);
    v->dma_copy_to = (uint16_t)(v->dma_copy_to + v->dma_copy_increment);
    v->address = v->dma_copy_to;
    ++v->dma_bytes_copy;
    unsigned source = v->dma_copy_from;
    v->reg[21] = (uint8_t)source;
    v->reg[22] = (uint8_t)(source >> 8u);
    unsigned remaining = --v->dma_copy_remaining & 65535u;
    v->reg[19] = (uint8_t)remaining;
    v->reg[20] = (uint8_t)(remaining >> 8u);
    if (v->dma_copy_remaining) {
        v->dma_copy_phase = 0u;
        v->dma_copy_ready = zt_fifo_next_slot(v, v->dma_copy_ready);
    } else {
        v->dma_copy_active = 0u;
    }
}
/* Read-ahead uses otherwise free memory slots after outstanding writes.
 * A VRAM word is two byte fetches; CRAM, VSRAM and byte VRAM use one.
 * The existing calendar is approximate during blanking. The read latch
 * never consumes a write FIFO entry. */
static uint16_t zt_vdp_read_memory(ZTNativeMenuVDP *v, unsigned code, unsigned a);
static void zt_vdp_read_start(ZTNativeMenuVDP *v, uint64_t clock) {
    if (!v->fifo_timed || !zt_vdp_cpu_data_read_mode(v->command) ||
        v->read_pending || v->read_valid || v->dma_68k_reading) return;
    if (clock < v->fifo_now) clock = v->fifo_now;
    if (clock < v->fifo_cursor) clock = v->fifo_cursor;
    v->read_command = v->command & 0x1fu;
    v->read_address = v->address;
    v->read_phase = 0u;
    v->read_pending = 1u;
    v->read_next = zt_fifo_next_slot(v, clock);
    v->read_deadline = v->read_command == 0u ?
        zt_fifo_next_slot(v, v->read_next) : v->read_next;
}
static void zt_vdp_read_step(ZTNativeMenuVDP *v) {
    unsigned a = v->read_address;
    if (v->read_command == 0u && !v->read_phase) {
        v->read_latch = v->vram[a ^ 1u]; /* low byte first */
        v->read_phase = 1u;
        v->read_next = v->read_deadline;
        return;
    }
    if (v->read_command == 0u)
        v->read_latch |= (uint16_t)v->vram[a] << 8u;
    else
        v->read_latch = zt_vdp_read_memory(v, v->read_command, a);
    v->address = (uint16_t)(a + v->reg[15]);
    v->read_pending = 0u;
    v->read_valid = 1u;
}
uint64_t zt_native_menu_vdp_read_ready(ZTNativeMenuVDP *v, uint64_t mclk) {
    if (!v || !v->fifo_timed || v->dma_68k_reading) return mclk;
    zt_native_menu_vdp_fifo_advance(v, mclk);
    zt_vdp_read_start(v, mclk);
    return v->read_pending ? v->read_deadline : mclk;
}
void zt_native_menu_vdp_fifo_advance(ZTNativeMenuVDP *v, uint64_t mclk) {
    if (!v || !v->fifo_timed || v->dma_68k_reading) return;
    if (mclk > v->fifo_now) v->fifo_now = mclk;
    for (;;) {
        uint64_t fifo_at = v->fifo_count ? v->fifo_ready[v->fifo_head] : UINT64_MAX;
        uint64_t fill_at = v->dma_fill_active ? v->dma_fill_ready : UINT64_MAX;
        uint64_t copy_at = v->dma_copy_active ? v->dma_copy_ready : UINT64_MAX;
        uint64_t dma68_at = v->dma_68k_active ? v->dma_68k_ready : UINT64_MAX;
        uint64_t read_at = v->read_pending ? v->read_next : UINT64_MAX;
        if (fifo_at > mclk && fill_at > mclk && copy_at > mclk &&
            dma68_at > mclk && read_at > mclk) break;
        if (v->read_pending && read_at < fifo_at && read_at < fill_at &&
            read_at < copy_at && read_at < dma68_at) {
            zt_vdp_read_step(v);
            continue;
        }
        if (dma68_at <= fill_at && dma68_at <= copy_at &&
            dma68_at <= fifo_at) {
            zt_vdp_68k_step(v);
            continue;
        }
        if (copy_at <= fill_at && copy_at <= fifo_at) {
            zt_vdp_copy_step(v);
            continue;
        }
        if (fill_at <= fifo_at) {
            zt_vdp_fill_step(v);
            continue;
        }
        unsigned head = v->fifo_head;
        if (v->fifo_deferred[head] == 1u) {
            zt_vdp_cpu_data_commit(v, v->fifo_command[head],
                                   v->fifo_address[head], v->fifo_word[head]);
        } else if (v->fifo_deferred[head] == 2u) {
            /* Seed is its own addressed DATA-port transaction. Bulk Fill
             * starts on the next available access slot, not this one. */
            zt_vdp_dma_fill_apply(v, v->fifo_command[head] & 0x0Fu,
                                  v->fifo_address[head],
                                  v->fifo_fill_increment[head], 0u,
                                  v->fifo_word[head], v->fifo_fill_word[head]);
            v->dma_fill_active = 1u;
            v->dma_fill_command = v->fifo_command[head] & 0x0Fu;
            v->dma_fill_increment = v->fifo_fill_increment[head];
            v->dma_fill_at = (uint16_t)(v->fifo_address[head] +
                                      v->fifo_fill_increment[head]);
            v->dma_fill_word = v->dma_fill_command == 1u ?
                               v->fifo_word[head] : v->fifo_fill_word[head];
            v->dma_fill_source = v->fifo_fill_source[head];
            v->dma_fill_total = v->dma_fill_remaining = v->fifo_fill_length[head];
            v->dma_fill_ready = zt_fifo_next_slot(v, fifo_at);
        }
        v->fifo_deferred[head] = 0u;
        v->fifo_head = (uint8_t)((head + 1u) & 3u);
        --v->fifo_count;
    }
}
uint64_t zt_native_menu_vdp_fifo_write(ZTNativeMenuVDP *v,
                                        uint16_t word, uint64_t mclk) {
    uint64_t accepted = mclk;
    uint64_t cursor;
    unsigned slot_count;
    if (!v) return mclk;
    if (!v->fifo_timed) {
        zt_native_menu_vdp_data_write(v, word);
        return mclk;
    }
    zt_native_menu_vdp_fifo_advance(v, accepted);
    if (v->fifo_count == 4u) {
        accepted = v->fifo_ready[v->fifo_head];
        v->fifo_stall_mclk += accepted - mclk;
        v->fifo_stalls++;
        zt_native_menu_vdp_fifo_advance(v, accepted);
    }
    zt_vdp_read_cancel(v);
    /* A Fill's seed uses the ordinary DATA-port access width; its burst
     * receives separate slots reserved below. */
    slot_count = ((v->command & 0x06u) == 0u) ? 2u : 1u;
    cursor = v->fifo_cursor > accepted ? v->fifo_cursor : accepted;
    unsigned tail = (v->fifo_head + v->fifo_count) & 3u;
    for (unsigned i = 0u; i < slot_count; ++i) {
        cursor = zt_fifo_next_slot(v, cursor);
        if (!i) v->fifo_first[tail] = cursor;
    }
    v->fifo_cursor = cursor;
    v->fifo_ready[tail] = cursor;
    ++v->fifo_count;
    /* Data latch accepts a seed immediately; its addressed transfer does
     * not reach memory until this FIFO entry has drained. */
    v->pending = 0u;
    v->fifo_data[v->fifo_index] = word;
    v->fifo_index = (uint8_t)((v->fifo_index + 1u) & 3u);
    v->fifo_word[tail] = word;
    v->fifo_address[tail] = v->address;
    v->fifo_command[tail] = v->command;
    if (v->dma_fill_pending) {
        unsigned n = zt_vdp_dma_length(v);
        v->fifo_deferred[tail] = 2u;
        v->fifo_fill_length[tail] = n;
        v->fifo_fill_increment[tail] = v->reg[15];
        v->fifo_fill_word[tail] = v->fifo_data[v->fifo_index];
        v->fifo_fill_source[tail] = (uint16_t)
            ((unsigned)v->reg[21] | ((unsigned)v->reg[22] << 8u));
        v->dma_fill_pending = 0u;
        ++v->fifo_fill_inflight;
        /* Reserve the fill's memory slots now, so later CPU FIFO writes
         * cannot overtake DMA. The queue entry itself still drains at its
         * own saved fifo_ready[tail], before the burst begins. */
        v->fifo_cursor = zt_fifo_reserve(v, v->fifo_cursor, n, 0u);
        /* Command writes can continue while internal Fill is active.
         * Keep the software's VDP address progression consistent with the
         * existing single-command model; bytes wait for the drain. */
        v->address = (uint16_t)(v->address + (n + 1u) * v->reg[15]);
    } else {
        v->fifo_deferred[tail] = (uint8_t)zt_vdp_cpu_data_valid(v->command);
        if (v->fifo_deferred[tail] || zt_vdp_cpu_data_read_mode(v->command))
            v->address = (uint16_t)(v->address + v->reg[15]);
        else v->unsupported_commands++;
    }
    return accepted;
}

/* Legacy fixture mode retains an empty FIFO until timed mode is enabled.
 * In timed mode D9=FIFO empty and D8=FIFO full follow the queued words;
 * reads clear sprite status, not the FIFO. */
uint16_t zt_native_menu_vdp_status_read(ZTNativeMenuVDP *v) {
    if (!v) return 0u;
    uint16_t value;
    v->pending = 0u;
    value = (uint16_t)((v->fifo_timed
                        ? (0x3400u | (v->fifo_count == 0u ? 0x0200u : 0u) |
                           (v->fifo_count == 4u ? 0x0100u : 0u))
                        : 0x3600u) |
                       (v->vint_occurred ? 0x0080u : 0u) |
                       (v->sprite_overflow ? 0x0040u : 0u) |
                       (v->sprite_collision ? 0x0020u : 0u) |
                       ((v->reg[12] & 0x02u) && v->odd_field ? 0x0010u : 0u) |
                       ((v->dma_fill_pending || v->fifo_fill_inflight ||
                         v->dma_copy_pending || v->dma_copy_active)
                        ? 0x0002u : 0u));
    /* Genesis Mode-5 68K status reads clear only SOVR and SCOL.  D7
     * remains set until CPU IRQ acknowledgement (Genesis Plus GX). */
    v->sprite_overflow = 0u;
    v->sprite_collision = 0u;
    return value;
}

int zt_native_menu_vdp_dma_68k(ZTNativeMenuVDP *v,
                                uint16_t (*read_word)(void *, uint32_t),
                                void *user) {
    if (!v || !v->dma_68k_pending) return 0;
    if (!read_word) return -1;
    unsigned n = zt_vdp_dma_length(v);
    uint32_t src = ((uint32_t)(v->reg[23] & 0x7Fu) << 17u) |
                   ((uint32_t)v->reg[22] << 9u) | ((uint32_t)v->reg[21] << 1u);
    uint8_t old_command = v->command;
    v->dma_68k_pending = 0u;
    v->command &= 0x1Fu;
    for (unsigned i = 0u; i < n; ++i) {
        /* 68000 DMA source wraps within the 128 KiB window selected
         * by the high source register, not through the full 24-bit bus. */
        uint32_t address = (src & 0xFE0000u) | ((src + 2u*i) & 0x1FFFFu);
        zt_native_menu_vdp_data_write(v, read_word(user, address & 0xFFFFFFu));
    }
    v->command = old_command;
    v->dma_words_68k += n;
    zt_vdp_dma_finish(v, n);
    return 0;
}

static uint16_t be_read(const uint8_t *buf, unsigned len, unsigned addr) {
    unsigned at = addr % len;
    return (uint16_t)(((uint16_t)buf[at] << 8u) |
                      buf[(at + 1u) % len]);
}
static void be_write(uint8_t *buf, unsigned len, unsigned addr, uint16_t value) {
    unsigned at = addr % len;
    buf[at] = (uint8_t)(value >> 8u);
    buf[(at + 1u) % len] = (uint8_t)value;
}
void zt_native_menu_vdp_data_write(ZTNativeMenuVDP *v, uint16_t word) {
    unsigned a;
    if (!v) return;
    v->pending = 0;
    zt_vdp_read_cancel(v);
    /* R188 data latch is independent of R189 FIFO occupancy scheduling.
     * The game adapter schedules a write before entering this routine. */
    v->fifo_data[v->fifo_index] = word;
    v->fifo_index = (uint8_t)((v->fifo_index + 1u) & 3u);
    if (v->dma_fill_pending) {
        unsigned n = zt_vdp_dma_length(v);
        unsigned command = v->command & 0x0Fu;
        uint16_t fill_word = v->fifo_data[v->fifo_index];
        v->dma_fill_pending = 0u;
        /* Legacy untimed access: the seed and fill remain synchronous.
         * Timed FIFO writes use the same bus-memory helper on seed drain. */
        zt_vdp_dma_fill_apply(v, command, v->address, v->reg[15],
                              n, word, fill_word);
        v->address = (uint16_t)(v->address + (n + 1u) * v->reg[15]);
        zt_vdp_dma_finish(v, n);
        return;
    }
    a = v->address;
    if (zt_vdp_cpu_data_valid(v->command)) {
        zt_vdp_cpu_data_commit(v, v->command, (uint16_t)a, word);
    } else if (!zt_vdp_cpu_data_read_mode(v->command)) {
        v->unsupported_commands++;
        return;
    }
    v->address = (uint16_t)(v->address + v->reg[15]);
}
static uint16_t zt_vdp_read_memory(ZTNativeMenuVDP *v, unsigned code, unsigned a) {
    uint16_t word;
    /* The next write-ring entry (not the most recent write) supplies
     * undriven bits. Timed reads capture it with the memory fetch. */
    uint16_t bus = v->fifo_data[v->fifo_index];
    switch (code) {
    case 0: word = be_read(v->vram, sizeof(v->vram), a & ~1u);
            if (a & 1u) word = (uint16_t)((word << 8u) | (word >> 8u));
            break;
    case 4: {
        /* Mode-5 VSRAM READ aliases $50-$7E to the first entry, rather
         * than returning zero (Genesis Plus GX vdp_68k_data_r_m5).
         * Retain this alias pending hardware-revision-specific traces. */
        unsigned index = a & 0x7Eu;
        word = (uint16_t)(be_read(v->vsram, sizeof(v->vsram),
                                   index >= sizeof(v->vsram) ? 0u : index)
                          & 0x07FFu);
        word |= bus & 0xF800u;
        break;
    }
    case 8:
        word = (uint16_t)((be_read(v->cram, sizeof(v->cram), a & 0x7Eu) & 0x0EEEu) |
                          (bus & 0xF111u));
        break;
    case 12:
        /* Byte VRAM drives the low lane; the FIFO history drives the high. */
        word = (uint16_t)(v->vram[a ^ 1u] | (bus & 0xFF00u));
        break;
    default: v->unsupported_commands++; return 0;
    }
    return word;
}
uint16_t zt_native_menu_vdp_data_read(ZTNativeMenuVDP *v) {
    if (!v) return 0u;
    v->pending = 0u;
    if (!zt_vdp_cpu_data_read_mode(v->command)) {
        v->unsupported_commands++;
        return 0u;
    }
    if (v->fifo_timed && !v->dma_68k_reading) {
        /* Direct fixtures may advance synchronously; the playable adapter
         * has already waited through raster deadlines before consuming. */
        uint64_t release = zt_native_menu_vdp_read_ready(v, v->fifo_now);
        zt_native_menu_vdp_fifo_advance(v, release);
        if (!v->read_valid) return 0u;
        uint16_t word = v->read_latch;
        v->read_valid = 0u;
        zt_vdp_read_start(v, v->fifo_now);
        return word;
    }
    uint16_t word = zt_vdp_read_memory(v, v->command & 0x1fu, v->address);
    v->address = (uint16_t)(v->address + v->reg[15]);
    return word;
}
void zt_native_menu_vdp_write32(ZTNativeMenuVDP *v, uint32_t port, uint32_t data) {
    if (!v) return;
    if (port == 0xC00004u || port == 0xC00006u) {
        zt_native_menu_vdp_control(v, (uint16_t)(data >> 16u));
        zt_native_menu_vdp_control(v, (uint16_t)data);
    } else if (port == 0xC00000u || port == 0xC00002u) {
        zt_native_menu_vdp_data_write(v, (uint16_t)(data >> 16u));
        zt_native_menu_vdp_data_write(v, (uint16_t)data);
    }
}

static uint32_t vdp_color(const ZTNativeMenuVDP *v, unsigned index) {
    uint16_t c = be_read(v->cram, sizeof(v->cram), (index & 63u)*2u);
    unsigned red = ((c >> 1u) & 7u) * 255u / 7u;
    unsigned green = ((c >> 5u) & 7u) * 255u / 7u;
    unsigned blue = ((c >> 9u) & 7u) * 255u / 7u;
    return 0xFF000000u | red<<16u | green<<8u | blue;
}
int zt_native_menu_vdp_plane_a(const ZTNativeMenuVDP *v, uint32_t *out,
                                size_t stride, unsigned w, unsigned h) {
    unsigned base, map_width, map_height, back;
    if (!v || !out || w == 0u || h == 0u || w > 320u || h > 240u ||
        stride < w || stride > SIZE_MAX / h) return -1;
    /* Mode-5 name table A and scroll-size registers, unscrolled tile layer.
       Nonzero scroll, sprites and window still need original integration. */
    base = (unsigned)(v->reg[2] & 0x38u) << 10u;
    map_width = (v->reg[16] & 3u) == 1u ? 64u :
                (v->reg[16] & 3u) == 3u ? 128u : 32u;
    map_height = ((v->reg[16] >> 4u) & 3u) == 1u ? 64u :
                 ((v->reg[16] >> 4u) & 3u) == 3u ? 128u : 32u;
    back = v->reg[7] & 0x3Fu;
    for (unsigned y=0u; y<h; ++y) for (unsigned x=0u; x<w; ++x) {
        unsigned cell = ((y/8u) % map_height)*map_width + ((x/8u) % map_width);
        uint16_t tile = be_read(v->vram, sizeof(v->vram), (base+cell*2u)&0xffffu);
        unsigned sx = tile & 0x0800u ? 7u - (x & 7u) : (x & 7u);
        unsigned sy = tile & 0x1000u ? 7u - (y & 7u) : (y & 7u);
        unsigned pxaddr = (((tile & 0x07FFu)*32u + sy*4u + sx/2u)&0xffffu);
        unsigned pair = v->vram[pxaddr];
        unsigned px = (sx & 1u) ? (pair & 15u) : (pair >> 4u);
        out[(size_t)y*stride+x] = vdp_color(v, px ? (((tile >> 9u)&0x30u)|px) : back);
    }
    return 0;
}

/* Native screen pixels are generated from cartridge-authored tile indices and
   VDP registers, never substitute text/layout/art. Mid-frame raster timing
   and special shadow/highlight modes are deliberately not claimed. */
static unsigned zt_vdp_map_dimension(unsigned code){
    return code==1u?64u:code==3u?128u:32u;
}
static int zt_vdp_sign11(unsigned u){
    u&=0x7ffu;
    return u&0x400u?(int)u-2048:(int)u;
}
/* Mode-5 register 11 bits 1:0 select the scroll-table line index.
 * 00: one offset for the screen; 01: first eight offsets repeat every
 * eight scanlines; 10: one offset per eight-line cell row; 11: each line.
 * Genesis Plus GX uses the equivalent line masks {0, 7, 0xf8, 0xff}.
 * Keep this one decoder shared by normal and shadow/highlight rendering. */
static unsigned zt_vdp_hscroll_line(unsigned mode, unsigned y){
    static const unsigned mask[4]={0u,7u,0xf8u,0xffu};
    return y & mask[mode & 3u];
}
/* R184: Mode-5 interlace mode 2 interprets patterns as 8x16, with
 * ten-bit pattern indices. Each host scanline samples one of two fields:
 * physical_y = 2 * scanline + odd_field. Other interlace modes retain the
 * ordinary 8x8 pattern layout. Genesis Plus GX render_bg_m5_im2 and
 * render_obj_m5_im2 use the same 10-bit, 16-row addressing rule. */
static int zt_vdp_im2(const ZTNativeMenuVDP *v) {
    return (v->reg[12] & 0x06u) == 0x06u;
}
static unsigned zt_vdp_field_y(const ZTNativeMenuVDP *v, unsigned y) {
    return zt_vdp_im2(v) ? 2u*y+(unsigned)v->odd_field : y;
}
static unsigned zt_vdp_cell_height(const ZTNativeMenuVDP *v) {
    return zt_vdp_im2(v) ? 16u : 8u;
}
static uint8_t zt_vdp_pattern_pixel(const ZTNativeMenuVDP *v,unsigned tile,
                                    unsigned x,unsigned y){
    unsigned im2=(unsigned)zt_vdp_im2(v);
    unsigned at=im2
         ? (((tile & 0x3ffu)*64u + (y&15u)*4u + (x&7u)/2u)&65535u)
         : (((tile & 0x7ffu)*32u + (y&7u)*4u + (x&7u)/2u)&65535u);
    uint8_t pair=v->vram[at];
    return (uint8_t)((x&1u)?(pair&15u):(pair>>4u));
}
/* Mode-5 Window replaces Scroll A (not Scroll B) wherever either the
 * horizontal or vertical window area is selected. Sega Technical Overview,
 * pp. 56-60: H split units are 2 cells/16px, V split units are 1 cell/8px.
 * The Window name-table width is 64 cells in H40 and 32 cells in H32;
 * Window patterns do not use either scrolling register. */
static int zt_vdp_window_at(const ZTNativeMenuVDP *v,unsigned x,unsigned y){
    unsigned hx=(v->reg[17]&0x1fu)*16u;
    unsigned vy=(v->reg[18]&0x1fu)*8u;
    int horizontal=(v->reg[17]&0x80u)?x>=hx:x<hx;
    int vertical=(v->reg[18]&0x80u)?y>=vy:y<vy;
    return horizontal||vertical;
}
static uint16_t zt_vdp_window_tile(const ZTNativeMenuVDP *v,
                                    unsigned x,unsigned y){
    int h40=(v->reg[12]&1u)!=0;
    unsigned base=(unsigned)(v->reg[3]&(h40?0x3cu:0x3eu))<<10u;
    unsigned cols=h40?64u:32u;
    unsigned cell=(zt_vdp_field_y(v,y)/zt_vdp_cell_height(v))*cols+x/8u;
    return be_read(v->vram,sizeof(v->vram),(base+cell*2u)&65535u);
}
/* R214: sample each tile plane once per scanline. Bit 7 records priority;
 * zero represents a transparent pattern. Only plane B supplies raster
 * ownership. All address, flip and scroll rules match the old layer pass. */
static void r214_tile_line(const ZTNativeMenuVDP *v,unsigned w,unsigned y,
                          unsigned plane,uint8_t line[320],uint16_t *owner,int transparent,uint8_t *bank){
    unsigned base=plane==0u?((v->reg[4]&7u)<<13u):((v->reg[2]&0x38u)<<10u);
    unsigned cols=zt_vdp_map_dimension(v->reg[16]&3u);
    unsigned rows=zt_vdp_map_dimension((v->reg[16]>>4u)&3u);
    unsigned scrollbase=(unsigned)(v->reg[13]&0x3fu)<<10u;
    const unsigned cell_h=zt_vdp_cell_height(v),cell_shift=cell_h==16u?4u:3u;
    const unsigned colmask=cols*8u-1u,rowmask=rows*cell_h-1u;
    const int column_scroll=(v->reg[11]&4u)!=0;
    const unsigned voff=plane==0u?2u:0u;
    int vs=zt_vdp_sign11(be_read(v->vsram,sizeof(v->vsram),voff));
    unsigned hsline=zt_vdp_hscroll_line(v->reg[11]&3u,y);
    int hs=(int16_t)be_read(v->vram,sizeof(v->vram),(scrollbase+hsline*4u+voff)&65535u);
    unsigned field_y=zt_vdp_field_y(v,y);
    unsigned cached_addr=UINT_MAX;uint16_t cached_tile=0;
    unsigned ry=(unsigned)(((int)field_y+vs)&(int)rowmask);
    unsigned hx=(v->reg[17]&31u)*16u,vy=(v->reg[18]&31u)*8u;
    int window_y=plane==1u&&((v->reg[18]&128u)?y>=vy:y<vy);
    for(unsigned x=0;x<w;x++){
        unsigned rx,ty_src;
        uint16_t t;
        if(column_scroll && !(x&15u)){
            vs=zt_vdp_sign11(be_read(v->vsram,sizeof(v->vsram),((x/16u)*4u+voff)%sizeof(v->vsram)));
            ry=(unsigned)(((int)field_y+vs)&(int)rowmask);
        }
        if(plane==1u&&(window_y||((v->reg[17]&128u)?x>=hx:x<hx))){
            rx=x;ty_src=field_y;
            t=zt_vdp_window_tile(v,x,y);
        }else{
            rx=(unsigned)(((int)x-hs)&(int)colmask);ty_src=ry;
            unsigned addr=(base+((ry>>cell_shift)*cols+rx/8u)*2u)&65535u;
            if(addr!=cached_addr){cached_tile=be_read(v->vram,sizeof(v->vram),addr);cached_addr=addr;}
            t=cached_tile;
        }
        unsigned tx=t&0x0800u?7u-(rx&7u):rx&7u;
        unsigned local_y=ty_src&(cell_h-1u);
        unsigned ty=t&0x1000u?cell_h-1u-local_y:local_y;
        uint8_t ci=zt_vdp_pattern_pixel(v,t,tx,ty);
        line[x]=ci?(uint8_t)(((t>>9u)&0x30u)|((t>>8u)&0x80u)|ci):0u;
        if(bank)bank[x]=(uint8_t)((t>>7u)&0xc0u);
        if(owner){unsigned tile=t&0x7ffu;
            owner[x]=(tile>=1u&&tile<=320u&&(ci||transparent))?
                (uint16_t)(((tile-1u)*32u+ty*4u+tx/2u)|(ci?0u:(ZT_R221_BACKGROUND_OWNER|((t&0x8000u)?0x8000u:0u)))):UINT16_MAX;
        }
    }
}
/* R158: sprites are resolved per scanline as the mode-5 VDP does: SAT link
 * order, first opaque sprite pixel wins against later sprites (before plane
 * priority is applied), H40 limits of 20 sprites and 320 sprite pixels per
 * line, and sprite masking (a sprite with X=0 hides the remaining sprites on
 * its lines once a sprite with X!=0 has been seen on that line).  The
 * resolved pixels are then painted in the low- and high-priority passes. */
static void zt_vdp_sprite_line(const ZTNativeMenuVDP*v, unsigned y, unsigned w,
                               uint8_t line_ci[320],uint8_t line_pr[320],
                               uint8_t *flags,uint8_t *mask_latch,uint8_t *line_owner){
    /* A status-only scan needs occupancy, not pixel colors or priorities.
     * The latched collision flag permits skipping texture fetches entirely
     * until a status read clears it. Width/mask/overflow still advance. */
    const int status_only = line_ci == NULL;
    uint64_t occupied[5]={0};
    /* Sprite attribute table is aligned to 0x200 in H32 and 0x400 in
     * H40: register 5 bit 0 does not select a different H40 SAT base.
     * Linked-list parsing is bounded by 64 or 80 SAT entries, not by the
     * wider 7-bit link field. Genesis Plus GX parse_satb_m5 uses the
     * same mode-dependent limit (bitmap.viewport.w / 4). */
    unsigned h40=(v->reg[12]&0x01u)!=0u;
    unsigned sat=zt_vdp_sat_base(v);
    unsigned chain[80], count=0u, idx=0u;
    unsigned max_entries=h40?80u:64u;
    unsigned max_sprites=h40?20u:16u;
    unsigned max_pixels=h40?320u:256u;
    const unsigned cell_h=zt_vdp_cell_height(v);
    const int physical_y=(int)zt_vdp_field_y(v,y);
    const unsigned tile_mask=zt_vdp_im2(v)?0x3ffu:0x7ffu;
    /* R186: The hardware does NOT suppress a linked SAT entry merely
     * because it was visited earlier. A self-link or multi-entry cycle
     * repeats until the mode-dependent 64/80-entry traversal allowance
     * expires, potentially latching sprite overflow and collision. Only
     * link 0, an out-of-range index, or the bounded scan terminates it.
     * Genesis Plus GX parse_satb_m5 and Kabuto's hardware notes agree. */
    for(unsigned i=0u;i<max_entries;i++){
        if(idx>=max_entries)break;
        unsigned link=zt_vdp_sat_byte(v,idx,3u)&0x7fu;
        chain[count++]=idx;
        if(link==0u||link>=max_entries)break;
        idx=link;
    }
    {
        /* R187: The X=0 masking latch is not reset unconditionally at
         * the line boundary. If the preceding line consumed every sprite
         * tile-fetch slot with an X!=0 sprite as the last fetched tile,
         * an X=0 sprite at the beginning of this line can still mask the
         * remaining entries. Reset the outgoing latch unless THIS line
         * ends by exhausting its slots on an X!=0 sprite. */
        unsigned on_line=0u, pixels=0u;
        unsigned seen_nonzero_x=mask_latch ? *mask_latch : 0u;
        if(mask_latch) *mask_latch=0u;
        if(!status_only){memset(line_ci,0,320u);memset(line_pr,0,320u);if(line_owner)memset(line_owner,255,320u);}
        for(unsigned k=0u;k<count;k++){
            unsigned at=(sat+chain[k]*8u)&65535u;
            int ypos=(int)(((unsigned)zt_vdp_sat_byte(v,chain[k],0u)<<8u |
                            zt_vdp_sat_byte(v,chain[k],1u))&0x3ffu)
                            -(zt_vdp_im2(v)?256:128);
            uint8_t size=zt_vdp_sat_byte(v,chain[k],2u);
            unsigned tw=((size>>2u)&3u)+1u, th=(size&3u)+1u;
            if(physical_y<ypos||physical_y>=ypos+(int)(th*cell_h))continue;
            unsigned rawx=be_read(v->vram,sizeof(v->vram),(at+6u)&65535u)&0x1ffu;
            if(on_line>=max_sprites){
                if(flags) *flags |= 0x40u;
                break;
            }
            on_line++;
            if(rawx==0u){
                /* The X=0 sprite masking marker is not drawn, but its
                 * entire width still occupies the VDP per-line sprite
                 * pixel budget. Otherwise following linked sprites can
                 * incorrectly appear after the H32/H40 limit. Genesis
                 * Plus GX render_obj_m5 accounts for each sprite width
                 * before testing whether its pixels are visible. */
                if(seen_nonzero_x)break;
                pixels += tw*8u;
                if(pixels>=max_pixels)break;
                continue;
            }
            seen_nonzero_x=1u;
            const unsigned yy=(unsigned)(physical_y-ypos);
            const int xpos=(int)rawx-128;
            const uint16_t attr=be_read(v->vram,sizeof(v->vram),(at+4u)&65535u);
            const unsigned ty=(attr&0x1000u)?th*cell_h-1u-yy:yy;
            unsigned n=tw*8u;
            if(n>max_pixels-pixels)n=max_pixels-pixels;
            pixels+=n;
            /* Clipped pixels still occupy fetch slots, but need no texel
             * reads. Avoid all texture work once SCOL is latched. */
            unsigned first=xpos<0?(unsigned)-xpos:0u;
            int right=(int)w-xpos;
            unsigned last=right>0?(unsigned)right:0u;
            if(last>n)last=n;
            if(!status_only || !(*flags&0x20u))for(unsigned xx=first;xx<last;xx++){
                unsigned px=(unsigned)(xpos+(int)xx);
                unsigned tx=(attr&0x0800u)?tw*8u-1u-xx:xx;
                unsigned tile=((attr&tile_mask)+(tx/8u)*th+(ty/cell_h))&tile_mask;
                uint8_t ci=zt_vdp_pattern_pixel(v,tile,tx&7u,ty&(cell_h-1u));
                if(!ci)continue;
                if(status_only){
                    uint64_t bit=UINT64_C(1)<<(px&63u);
                    if(occupied[px>>6]&bit){*flags|=0x20u;break;}
                    occupied[px>>6]|=bit;
                }else{
                    if(line_ci[px]){if(flags)*flags|=0x20u;continue;}
                    line_ci[px]=(uint8_t)(((attr>>9u)&0x30u)|ci);
                    line_pr[px]=(uint8_t)((attr>>15u)&1u);
                    if(line_owner)line_owner[px]=(uint8_t)chain[k];
                }
            }
            if(pixels>=max_pixels){
                if(mask_latch) *mask_latch=1u;
                break;
            }
        }
    }
}
/* Parse hardware sprite events independently from host display refreshes.
 * CPU status readers can advance this to the current scanline; the VBlank
 * event finishes any remaining lines.  H-position/VRAM mid-line changes
 * still need a clocked VDP and are not claimed to be exact. */
void zt_native_menu_vdp_scan_sprites(ZTNativeMenuVDP *v, unsigned last_exclusive) {
    if (!v) return;
    unsigned height = (v->reg[1] & 8u) ? 240u : 224u;
    unsigned width = (v->reg[12] & 1u) ? 320u : 256u;
    if (last_exclusive > height) last_exclusive = height;
    if (last_exclusive <= v->sprite_next_line) return;
    /* Mode-5 blanking suppresses sprite evaluation, but scanlines still
     * elapse. Consume the blank interval without producing collision or
     * overflow: re-enabling display must not replay earlier scanlines with
     * newer VRAM/SAT contents. This rule applies to *every* caller, not
     * only the playable game's CPU-timed adapter. */
    if (!(v->reg[1] & 0x40u)) {
        v->sprite_next_line = (uint16_t)last_exclusive;
        v->sprite_mask_carry=0u;
        return;
    }
    for (unsigned y = v->sprite_next_line; y < last_exclusive; ++y) {
        uint8_t flags=v->sprite_collision?0x20u:0u;
        zt_vdp_sprite_line(v,y,width,NULL,NULL,&flags,&v->sprite_mask_carry,NULL);
        if (flags & 0x20u) v->sprite_collision = 1u;
        if (flags & 0x40u) v->sprite_overflow = 1u;
    }
    v->sprite_next_line = (uint16_t)last_exclusive;
}

/* Resolve low B/A/S then high B/A/S with one sample of each layer.
 * Priority is the high bit; ties are resolved in favor of A, then S.
 * Sprite collision and SAT masking are still evaluated by the same helper. */
static void r214_normal_frame(const ZTNativeMenuVDP *v,uint32_t *dst,size_t stride,
                              unsigned w,unsigned h,uint16_t *owner,uint8_t *palette,int transparent,uint8_t *under,uint8_t *flash_mask){
    uint8_t b[320],a[320],s[320],p[320],bbank[320],mask=0u;
    uint16_t bowner[320];
    uint32_t colors[64];for(unsigned i=0;i<64u;i++)colors[i]=vdp_color(v,i);
    for(unsigned y=0;y<h;y++){
        r214_tile_line(v,w,y,0u,b,owner?bowner:NULL,transparent,transparent&&palette?bbank:NULL);
        r214_tile_line(v,w,y,1u,a,NULL,0,NULL);
        zt_vdp_sprite_line(v,y,w,s,p,NULL,&mask,NULL);
        size_t row=(size_t)y*stride;
        for(unsigned x=0;x<w;x++){
            unsigned winner=b[x],bo=1u;
            if(a[x]&&(!winner||((a[x]^winner)&128u)==0u||(a[x]&128u))){winner=a[x];bo=0u;}
            if(s[x]&&(!winner||p[x]>=(winner>>7u))){winner=s[x];bo=0u;}
            unsigned index=winner?winner&63u:v->reg[7]&63u;
            dst[row+x]=colors[index];
            if(flash_mask)flash_mask[row+x]=(uint8_t)(index==63u);
            /* R225: resolve the same pixel with Scroll B absent. The
             * original A/window and sprite priority ordering is retained. */
            if(under){
                unsigned lower=a[x];
                if(s[x]&&(!lower||p[x]>=(lower>>7u)))lower=s[x];
                under[row+x]=(uint8_t)(lower?lower&63u:v->reg[7]&63u);
            }
            if(owner){
                uint16_t entry=bowner[x];
                owner[row+x]=bo&&winner?entry:UINT16_MAX;
                /* For a transparent B texel, test the priority of a
                 * hypothetical opaque B texel. An equal/higher priority
                 * A or sprite still wins and must never be overwritten. */
                if(transparent&&!b[x]&&entry!=UINT16_MAX&&(entry&ZT_R221_BACKGROUND_OWNER)&&
                   (!winner||((entry&0x8000u)&&!(a[x]&128u)&&!(s[x]&&p[x]))))
                    owner[row+x]=(uint16_t)(entry&0x7fffu);
                if(palette){
                    uint16_t outowner=owner[row+x];
                    palette[row+x]=outowner==UINT16_MAX?UINT8_MAX:
                        (uint8_t)(index|((transparent&&(outowner&ZT_R221_BACKGROUND_OWNER))?bbank[x]:0u));
                }
            }
        }
    }
}
/* R168: Mode-5 shadow/highlight output.  Hardware CRAM has three intensity
 * banks selected by tile priority and special palette-3 sprite pixels:
 *    shadow  = 0xxx (0..7), normal = xxx0 (0..14),
 *    highlight = 1xxx-1 (7..14), where xxx is the CRAM channel (0..7).
 * Convert 4-bit linear output to the same RGBA range as R167. Analog DAC
 * transfer characteristics are not cycle/voltage-calibrated here.
 * Sources: Sega Genesis Software Manual, Charles MacDonald VDP notes,
 * Kabuto's Mega Drive hardware notes (S/H section), Genesis Plus GX.
 */
static uint32_t zt_vdp_sh_color(const ZTNativeMenuVDP *v,unsigned index,
                                unsigned intensity){
    uint16_t c=be_read(v->cram,sizeof(v->cram),(index&63u)*2u);
    unsigned r=(c>>1u)&7u,g=(c>>5u)&7u,b=(c>>9u)&7u;
    if(intensity==0u){ /* shadow */ }
    else if(intensity==1u){r*=2u;g*=2u;b*=2u;}
    else {r+=7u;g+=7u;b+=7u;}
    return 0xff000000u | ((r*255u/14u)<<16u) |
           ((g*255u/14u)<<8u) | (b*255u/14u);
}
typedef struct {
    uint8_t index, opaque, priority;
} ZTVDPPlanePixel;
static ZTVDPPlanePixel zt_vdp_sample_plane(const ZTNativeMenuVDP*v,
                                           unsigned x,unsigned y,unsigned plane){
    ZTVDPPlanePixel out={0,0,0};
    unsigned rx,ry;
    uint16_t t;
    if(plane==1u && zt_vdp_window_at(v,x,y)){
        rx=x;ry=zt_vdp_field_y(v,y);
        t=zt_vdp_window_tile(v,x,y);
    }else{
        unsigned cols=zt_vdp_map_dimension(v->reg[16]&3u);
        unsigned rows=zt_vdp_map_dimension((v->reg[16]>>4u)&3u);
        unsigned scrollbase=(unsigned)(v->reg[13]&0x3fu)<<10u;
        unsigned mode=v->reg[11]&3u;
        unsigned hsline=zt_vdp_hscroll_line(mode,y);
        int hs=(int16_t)be_read(v->vram,sizeof(v->vram),
                         (scrollbase+hsline*4u+(plane==0u?2u:0u))&65535u);
        int vs=(v->reg[11]&4u)
          ?zt_vdp_sign11(be_read(v->vsram,sizeof(v->vsram),
                    ((x/16u)*4u+(plane==0u?2u:0u))%sizeof(v->vsram)))
          :zt_vdp_sign11(be_read(v->vsram,sizeof(v->vsram),plane==0u?2u:0u));
        unsigned base=plane==0u?((v->reg[4]&7u)<<13u):((v->reg[2]&0x38u)<<10u);
        rx=(unsigned)(((int)x-hs)&(int)(cols*8u-1u));
        ry=(unsigned)(((int)zt_vdp_field_y(v,y)+vs)&
                        (int)(rows*zt_vdp_cell_height(v)-1u));
        t=be_read(v->vram,sizeof(v->vram),
                  (base+(ry/zt_vdp_cell_height(v)*cols+rx/8u)*2u)&65535u);
    }
    unsigned tx=t&0x0800u?7u-(rx&7u):rx&7u;
    unsigned local_y=ry&(zt_vdp_cell_height(v)-1u);
    unsigned ty=t&0x1000u?zt_vdp_cell_height(v)-1u-local_y:local_y;
    unsigned ci=zt_vdp_pattern_pixel(v,t,tx,ty);
    out.index=(uint8_t)(((t>>9u)&0x30u)|ci);
    out.opaque=(uint8_t)(ci!=0u);
    /* Priority bits on transparent tiles still force normal brightness. */
    out.priority=(uint8_t)((t>>15u)&1u);
    return out;
}
static void zt_vdp_shadow_highlight_frame(const ZTNativeMenuVDP*v,
                                           uint32_t *dst,size_t stride,
                                           unsigned w,unsigned h){
    uint8_t line_ci[320],line_pr[320],mask_latch=0u;
    unsigned back=v->reg[7]&63u;
    for(unsigned y=0u;y<h;y++){
        zt_vdp_sprite_line(v,y,w,line_ci,line_pr,NULL,&mask_latch,NULL);
        for(unsigned x=0u;x<w;x++){
            ZTVDPPlanePixel b=zt_vdp_sample_plane(v,x,y,0u);
            ZTVDPPlanePixel a=zt_vdp_sample_plane(v,x,y,1u);
            unsigned index=back;
            unsigned spr=line_ci[x],sp=line_pr[x];
            /* Actual background layering: low B/A/S, then high B/A/S. */
            if(b.opaque)index=b.index;
            if(a.opaque && (!b.priority || !b.opaque))index=a.index;
            /* high B always above low A */
            if(b.opaque && b.priority && !a.priority)index=b.index;
            if(a.opaque && a.priority)index=a.index;
            int visible_sprite=(spr!=0u) &&
                (sp || (!((a.opaque&&a.priority)||(b.opaque&&b.priority))));
            unsigned intensity=(a.priority||b.priority)?1u:0u;
            if(visible_sprite){
                if(spr==0x3eu){ /* palette 3, index E: brighten underlying */
                    intensity=intensity==0u?1u:2u;
                }else if(spr==0x3fu){ /* palette 3, index F: darken underlying */
                    intensity=0u;
                }else{
                    index=spr;
                    if(sp || (spr&15u)==14u)intensity=1u;
                }
            }
            dst[(size_t)y*stride+x]=zt_vdp_sh_color(v,index,intensity);
        }
    }
}
static int zt_vdp_frame_owned(const ZTNativeMenuVDP*v,uint32_t *out,
                              size_t stride,unsigned w,unsigned h,uint16_t *owner,uint8_t *palette,int transparent,uint8_t *under,uint8_t *flash_mask){
    if(!v||!out||!w||!h||w>320u||h>240u||stride<w||stride>SIZE_MAX/h)
        return -1;
    /* Mode-5 display-enable (register 1, bit 6) is independent of VRAM,
     * plane priority and the CPU's ability to update the VDP. With display
     * off the active picture is the backdrop color, not stale tiles/sprites.
     * The same backdrop fills the first eight columns when register 0 bit 5
     * requests left-column blanking. Genesis Plus GX render_line() models
     * both by assigning its backdrop marker (0x40) to the line buffer.
     * This host renderer models frame snapshots, not midscanline toggles. */
    if(under)for(unsigned y=0;y<h;y++)memset(under+(size_t)y*stride,255,w);
    if(flash_mask)for(unsigned y=0;y<h;y++)memset(flash_mask+(size_t)y*stride,0,w);
    if(owner)for(unsigned y=0;y<h;y++)for(unsigned x=0;x<w;x++){
        owner[(size_t)y*stride+x]=UINT16_MAX;
        if(palette)palette[(size_t)y*stride+x]=UINT8_MAX;
    }
    /* Special intensity and interlaced patterns have different ownership
     * rules; no experimental replacement until those are modeled. */
    if((v->reg[12]&0x08u)||zt_vdp_im2(v)){owner=NULL;palette=NULL;under=NULL;flash_mask=NULL;}
    unsigned back=v->reg[7]&63u;
    uint32_t border=(v->reg[12]&0x08u)
                  ?zt_vdp_sh_color(v,back,1u):vdp_color(v,back);
    if(!(v->reg[1]&0x40u)){
        if(flash_mask&&back==63u)for(unsigned y=0;y<h;y++)memset(flash_mask+(size_t)y*stride,1,w);
        for(unsigned y=0u;y<h;y++)for(unsigned x=0u;x<w;x++)
            out[(size_t)y*stride+x]=border;
        return 0;
    }
    if(v->reg[12]&0x08u){
        zt_vdp_shadow_highlight_frame(v,out,stride,w,h);
    }else{
        r214_normal_frame(v,out,stride,w,h,owner,palette,transparent,under,flash_mask);
    }
    if(v->reg[0]&0x20u){
        unsigned blank_width=w<8u?w:8u;
        for(unsigned y=0u;y<h;y++)for(unsigned x=0u;x<blank_width;x++){
            out[(size_t)y*stride+x]=border;
            if(owner)owner[(size_t)y*stride+x]=UINT16_MAX;
            if(palette)palette[(size_t)y*stride+x]=UINT8_MAX;
            if(under)under[(size_t)y*stride+x]=UINT8_MAX;
            if(flash_mask)flash_mask[(size_t)y*stride+x]=(uint8_t)(back==63u);
        }
    }
    return 0;
}

int zt_native_menu_vdp_frame(const ZTNativeMenuVDP*v,uint32_t *out,
                              size_t stride,unsigned w,unsigned h){
    return zt_vdp_frame_owned(v,out,stride,w,h,NULL,NULL,0,NULL,NULL);
}
int zt_r205_vdp_frame_owner(const ZTNativeMenuVDP*v,uint32_t *out,
                            uint16_t *owner,size_t stride,unsigned w,unsigned h){
    if(!owner)return -1;
    return zt_vdp_frame_owned(v,out,stride,w,h,owner,NULL,0,NULL,NULL);
}

int zt_r211_vdp_frame_owner(const ZTNativeMenuVDP *v,uint32_t *out,
                            uint16_t *owner,uint8_t *palette,size_t stride,unsigned w,unsigned h){
    if(!owner||!palette)return -1;
    return zt_vdp_frame_owned(v,out,stride,w,h,owner,palette,0,NULL,NULL);
}

int zt_r221_vdp_frame_owner(const ZTNativeMenuVDP *v,uint32_t *out,
                            uint16_t *owner,uint8_t *palette,size_t stride,unsigned w,unsigned h){
    if(!owner||!palette)return -1;
    return zt_vdp_frame_owned(v,out,stride,w,h,owner,palette,1,NULL,NULL);
}

int zt_r225_vdp_frame_owner(const ZTNativeMenuVDP *v,uint32_t *out,
                            uint16_t *owner,uint8_t *palette,uint8_t *under,size_t stride,unsigned w,unsigned h){
    if(!owner||!palette||!under)return -1;
    return zt_vdp_frame_owned(v,out,stride,w,h,owner,palette,1,under,NULL);
}

/* Exact winning palette-63 coverage in the same normal-mode composition.
 * This is independent of RGB equality and does not alter ownership. */
int zt_r489_vdp_frame_owner(const ZTNativeMenuVDP *v,uint32_t *out,
                            uint16_t *owner,uint8_t *palette,uint8_t *under,uint8_t *flash_mask,size_t stride,unsigned w,unsigned h){
    if(!v||!owner||!palette||!under||!flash_mask||(v->reg[12]&8u)||zt_vdp_im2(v))return -1;
    return zt_vdp_frame_owned(v,out,stride,w,h,owner,palette,1,under,flash_mask);
}

int zt_native_menu_vdp_save_ppm(const ZTNativeMenuVDP *v,const char *path,
                                 unsigned w,unsigned h){
    uint32_t *frame;
    FILE *f;
    int ok=0;
    if(!path||!v||w==0u||h==0u||w>320u||h>240u)return -1;
    frame=(uint32_t *)malloc((size_t)w*h*sizeof(*frame));
    if(!frame)return -1;
    if(zt_native_menu_vdp_frame(v,frame,w,w,h)!=0){free(frame);return -1;}
    f=fopen(path,"wb");
    if(!f){free(frame);return -1;}
    if(fprintf(f,"P6\n%u %u\n255\n",w,h)<0)ok=-1;
    for(unsigned i=0;ok==0&&i<w*h;i++){
        uint32_t c=frame[i];
        unsigned char rgb[3]={(unsigned char)(c>>16u),
                              (unsigned char)(c>>8u),(unsigned char)c};
        if(fwrite(rgb,1,sizeof(rgb),f)!=sizeof(rgb))ok=-1;
    }
    if(fclose(f)!=0)ok=-1;
    free(frame);
    return ok;
}

/* R279: resolved visible hardware-sprite artwork in the fixed gameplay
 * weapon area. Use the same scanline ordering and priority as the native
 * compositor, never infer a sprite from a matching background color. */
static int weapon_layer(const ZTNativeMenuVDP *v,uint8_t *rgba,uint8_t *owners){
    if(!v||!rgba)return -1;
    memset(rgba,0,256u*88u*4u);if(owners)memset(owners,255,256u*88u);
    if(!(v->reg[1]&0x40u)||!(v->reg[12]&1u)||(v->reg[12]&8u)||zt_vdp_im2(v))return -1;
    uint8_t a[320],b[320],s[320],p[320],own[320],mask=0;
    for(unsigned y=0;y<128;y++){
        zt_vdp_sprite_line(v,y,320,s,p,NULL,&mask,owners?own:NULL);
        if(y<40)continue;
        r214_tile_line(v,320,y,0,b,NULL,0,NULL);
        r214_tile_line(v,320,y,1,a,NULL,0,NULL);
        for(unsigned x=32;x<288;x++){
            unsigned winner=b[x];
            if(a[x]&&(!winner||((a[x]^winner)&128u)==0u||(a[x]&128u)))winner=a[x];
            if(!s[x]||(winner&&p[x]<(winner>>7u)))continue;
            uint32_t c=vdp_color(v,s[x]);uint8_t *q=rgba+4u*((y-40)*256+x-32);
            q[0]=(uint8_t)(c>>16);q[1]=(uint8_t)(c>>8);q[2]=(uint8_t)c;q[3]=255;
            if(owners)owners[(y-40)*256+x-32]=own[x];
        }
    }
    return 0;
}

/* R297: visible hardware sprite coverage at the actual gameplay viewport. */
int zt_r297_sprite_occlusion(const ZTNativeMenuVDP *v,unsigned vx,unsigned vy,uint8_t *mask){
 if(!v||!mask||vx>64u||vy>144u)return -1;
 if(!(v->reg[1]&0x40u)||!(v->reg[12]&1u)||(v->reg[12]&8u)||zt_vdp_im2(v))return -1;
 uint8_t a[320],b[320],s[320],p[320],line_mask=0;
 for(unsigned y=0;y<vy+80u;y++){
  zt_vdp_sprite_line(v,y,320,s,p,NULL,&line_mask,NULL);
  if(y<vy)continue;
  r214_tile_line(v,320,y,0,b,NULL,0,NULL);
  r214_tile_line(v,320,y,1,a,NULL,0,NULL);
  for(unsigned x=vx;x<vx+256u;x++){
   unsigned winner=b[x];
   if(a[x]&&(!winner||((a[x]^winner)&128u)==0u||(a[x]&128u)))winner=a[x];
   mask[(y-vy)*256u+x-vx]=(uint8_t)(s[x]&&(!winner||p[x]>=(winner>>7u)));
  }
 }
 return 0;
}

int zt_r279_weapon_layer(const ZTNativeMenuVDP *v,uint8_t *rgba){return weapon_layer(v,rgba,NULL);}
int zt_r282_weapon_layer(const ZTNativeMenuVDP *v,uint8_t *rgba,uint8_t *owners){return weapon_layer(v,rgba,owners);}

/* Only the exact 21-tile graphics bank uploaded by the original held-item
 * selection and unarmed attack routines (VRAM A000-A29F). Do not collect
 * unrelated HUD sprites or marker/effect tiles from other VRAM regions. */
unsigned zt_r282_weapon_records(const ZTNativeMenuVDP *v,ZTR282WeaponRecord out[80]){
 if(!v||!out||!(v->reg[1]&0x40u)||!(v->reg[12]&1u)||(v->reg[12]&8u)||zt_vdp_im2(v))return 0;
 unsigned sat=zt_vdp_sat_base(v),idx=0,count=0;
 for(unsigned n=0;n<80&&idx<80;n++){
  unsigned at=(sat+idx*8u)&65535u,link=zt_vdp_sat_byte(v,idx,3)&127u;
  unsigned attr=be_read(v->vram,sizeof(v->vram),(at+4)&65535u),tile=attr&2047u;
  unsigned size=zt_vdp_sat_byte(v,idx,2),tw=((size>>2)&3)+1,th=(size&3)+1;
  int x=(int)(be_read(v->vram,sizeof(v->vram),(at+6)&65535u)&511u)-128;
  int y=(int)(((unsigned)zt_vdp_sat_byte(v,idx,0)<<8|zt_vdp_sat_byte(v,idx,1))&1023u)-128;
  if(tile>=0x500&&tile+tw*th<=0x515&&x!=-128)out[count++]=(ZTR282WeaponRecord){x,y,idx,tile-0x500,tw,th,attr};
  if(!link)break;
  idx=link;
 }
 return count;
}

/* R286: plane A is scenery in gameplay. Do not infer visibility by RGB alone:
 * an opaque Scroll B texel or visible hardware sprite may share its color. */
static uint64_t r286_hash(uint64_t h,unsigned b){return (h^(b&255u))*UINT64_C(1099511628211);}
uint64_t zt_r286_scenery_identity(const ZTNativeMenuVDP *v,unsigned *w,unsigned *h){
    if(!v||!w||!h||!(v->reg[1]&0x40u)||(v->reg[12]&8u)||zt_vdp_im2(v))return 0;
    unsigned cols=zt_vdp_map_dimension(v->reg[16]&3u),rows=zt_vdp_map_dimension((v->reg[16]>>4)&3u);
    *w=cols*8u;*h=rows*8u;
    unsigned base=(v->reg[2]&0x38u)<<10u;
    uint8_t seen[2048]={0};uint64_t id=UINT64_C(14695981039346656037);
    id=r286_hash(id,cols);id=r286_hash(id,rows);
    for(unsigned i=0;i<cols*rows;i++){
        unsigned t=be_read(v->vram,sizeof v->vram,(base+2u*i)&65535u),n=t&2047u;
        id=r286_hash(r286_hash(id,t>>8),t);
        if(!seen[n]){seen[n]=1;for(unsigned j=0;j<32u;j++)id=r286_hash(id,v->vram[n*32u+j]);}
    }
    return id?id:1u;
}
uint64_t zt_r286_scenery_scroll_key(const ZTNativeMenuVDP *v,uint64_t id){
    if(!v||!id)return 0;
    unsigned base=(v->reg[13]&63u)<<10u;
    for(unsigned y=0;y<224u;y++){
        unsigned a=(base+4u*zt_vdp_hscroll_line(v->reg[11]&3u,y))&65535u;
        id=r286_hash(r286_hash(id,v->vram[a]),v->vram[a+1u]);
    }
    for(unsigned j=0;j<sizeof v->vsram;j++)id=r286_hash(id,v->vsram[j]);
    for(unsigned j=0;j<sizeof v->reg;j++)id=r286_hash(id,v->reg[j]);
    return id;
}
int zt_r286_scenery_map(const ZTNativeMenuVDP *v,uint32_t *argb,size_t cap){
    unsigned w,h;if(!argb||!zt_r286_scenery_identity(v,&w,&h)||cap<(size_t)w*h)return -1;
    unsigned base=(v->reg[2]&0x38u)<<10u,cols=w/8u;
    uint32_t colors[64];for(unsigned i=0;i<64u;i++)colors[i]=vdp_color(v,i);
    for(unsigned y=0;y<h;y++)for(unsigned x=0;x<w;x++){
        unsigned t=be_read(v->vram,sizeof v->vram,(base+2u*((y/8u)*cols+x/8u))&65535u);
        unsigned tx=(t&0x800u)?7u-(x&7u):x&7u,ty=(t&0x1000u)?7u-(y&7u):y&7u;
        unsigned ci=zt_vdp_pattern_pixel(v,t,tx,ty);
        argb[(size_t)y*w+x]=ci?colors[((t>>9)&48u)|ci]:0;
    }
    return 0;
}
int zt_r286_scenery_visible(const ZTNativeMenuVDP *v,uint32_t *coords,uint32_t *rgb,unsigned w,unsigned h){
    unsigned mw,mh;if(!coords||!rgb||!w||w>320u||!h||h>224u||!zt_r286_scenery_identity(v,&mw,&mh))return -1;
    uint8_t b[320],a[320],s[320],p[320],mask=0;
    uint32_t colors[64];for(unsigned i=0;i<64u;i++)colors[i]=vdp_color(v,i);
    unsigned base=(v->reg[13]&63u)<<10u;
    for(unsigned y=0;y<h;y++){
        r214_tile_line(v,w,y,0,b,NULL,0,NULL);r214_tile_line(v,w,y,1,a,NULL,0,NULL);
        zt_vdp_sprite_line(v,y,w,s,p,NULL,&mask,NULL);
        int hs=(int16_t)be_read(v->vram,sizeof v->vram,(base+4u*zt_vdp_hscroll_line(v->reg[11]&3u,y))&65535u);
        for(unsigned x=0;x<w;x++){
            size_t i=(size_t)y*w+x;coords[i]=UINT32_MAX;rgb[i]=0;
            /* Deliberately conservative: any opaque B or sprite blocks replacement,
             * even if A would win priority. Window is HUD, not scenery. */
            if(b[x]||s[x]||zt_vdp_window_at(v,x,y)||((v->reg[0]&32u)&&x<8u))continue;
            unsigned off=(v->reg[11]&4u)?(x/16u)*4u:0u;
            int vs=zt_vdp_sign11(be_read(v->vsram,sizeof v->vsram,off%sizeof v->vsram));
            unsigned rx=(unsigned)((int)x-hs)&(mw-1u),ry=(unsigned)((int)y+vs)&(mh-1u);
            coords[i]=ry*mw+rx;rgb[i]=colors[a[x]?a[x]&63u:v->reg[7]&63u];
        }
    }
    return 0;
}

uint64_t zt_r286_panorama_id(const ZTNativeMenuVDP *v,const uint8_t *rom,size_t len){
    if(!v||!rom||len<0x1563e6u||!(v->reg[1]&0x40u)||(v->reg[12]&8u)||zt_vdp_im2(v)||v->reg[16]!=1u||(v->reg[2]&0x38u)!=0x38u)return 0;
    /* Original $2B30/$2B50 uploads 518 or 127 tiles at VRAM $2820. */
    if(!memcmp(v->vram+0x2820u,rom+0x14f046u,10u*32u))return 0x153106u;
    if(!memcmp(v->vram+0x2820u,rom+0x154406u,10u*32u))return 0x1553e6u;
    return 0;
}
int zt_r286_panorama_visible(const ZTNativeMenuVDP *v,const uint8_t *rom,size_t len,uint64_t id,uint32_t *coords,uint32_t *rgb,unsigned w,unsigned h){
    if(!id||zt_r286_panorama_id(v,rom,len)!=id||zt_r286_scenery_visible(v,coords,rgb,w,h))return -1;
    unsigned base=(v->reg[13]&63u)<<10u;
    unsigned gfx=id==0x153106u?0x14f046u:0x154406u,count=id==0x153106u?518u:127u;
    uint8_t valid[518];for(unsigned n=0;n<count;n++)valid[n]=(uint8_t)!memcmp(v->vram+0x2820u+n*32u,rom+gfx+n*32u,32u);
    for(unsigned y=0;y<h;y++){
        int hs=(int16_t)be_read(v->vram,sizeof v->vram,(base+4u*zt_vdp_hscroll_line(v->reg[11]&3u,y))&65535u);
        for(unsigned x=0;x<w;x++){
            size_t i=(size_t)y*w+x;uint32_t c=coords[i];if(c==UINT32_MAX)continue;
            unsigned ry=c/512u,rx=(unsigned)((int)x-hs)&1023u;
            if(ry>=128u){coords[i]=UINT32_MAX;continue;}
            unsigned word=be_read(v->vram,sizeof v->vram,0xe000u+2u*((ry/8u)*64u+(rx&511u)/8u));
            size_t pos=(size_t)id+2u*((ry/8u)*128u+rx/8u);
            unsigned tile=word&2047u;
            if(word!=(unsigned)(rom[pos]*256u+rom[pos+1u])||tile<321u||tile>=321u+count||!valid[tile-321u]){coords[i]=UINT32_MAX;continue;}
            coords[i]=ry*1024u+rx;
        }
    }
    return 0;
}

/* R287: original title strip. $1D1CA writes source column c to
 * resident (c+42)&127, using original map word +1. Resolve actual A winner
 * before admitting a sample; the animated soldier and menu remain native. */
int zt_r287_title_visible(const ZTNativeMenuVDP *v,const uint8_t *rom,size_t len,uint32_t *coords,uint32_t *rgb){
    if(!v||!rom||!coords||!rgb||len<0x11b38eu+143u*32u||!(v->reg[1]&0x40u)||(v->reg[12]&8u)||zt_vdp_im2(v)||v->reg[16]!=3u||(v->reg[2]&0x38u)!=0x38u)return -1;
    if(memcmp(v->vram+32u,rom+0x11b38eu,143u*32u))return -1;
    uint32_t colors[64];for(unsigned i=0;i<64;i++)colors[i]=vdp_color(v,i);
    uint8_t b[320],a[320],s[320],p[320],mask=0;
    unsigned base=(v->reg[13]&63u)<<10u;
    for(unsigned y=0;y<224u;y++){
        r214_tile_line(v,320,y,0,b,NULL,0,NULL);r214_tile_line(v,320,y,1,a,NULL,0,NULL);
        zt_vdp_sprite_line(v,y,320,s,p,NULL,&mask,NULL);
        int hs=(int16_t)be_read(v->vram,sizeof v->vram,(base+4u*zt_vdp_hscroll_line(v->reg[11]&3u,y))&65535u);
        for(unsigned x=0;x<320u;x++){
            size_t i=(size_t)y*320u+x;coords[i]=UINT32_MAX;rgb[i]=0;
            if(!a[x]||(b[x]&&(b[x]&128u)&&!(a[x]&128u))||(s[x]&&p[x]>=(a[x]>>7u))||zt_vdp_window_at(v,x,y)||((v->reg[0]&32u)&&x<8u))continue;
            unsigned off=(v->reg[11]&4u)?(x/16u)*4u:0u;
            int vs=zt_vdp_sign11(be_read(v->vsram,sizeof v->vsram,off%sizeof v->vsram));
            unsigned rx=(unsigned)((int)x-hs)&1023u,ry=(unsigned)((int)y+vs)&255u;
            if(ry>=96u)continue;
            unsigned sx=(rx+1024u-336u)&1023u;
            unsigned word=be_read(v->vram,sizeof v->vram,0xe000u+2u*((ry/8u)*128u+rx/8u));
            size_t pos=0x119b8eu+2u*((ry/8u)*128u+sx/8u);
            unsigned expected=(unsigned)rom[pos]*256u+rom[pos+1u]+1u;
            if(word!=expected||!(word&2047u)||(word&2047u)>143u)continue;
            coords[i]=ry*1024u+sx;rgb[i]=colors[a[x]&63u];
        }
    }
    return 0;
}

/* R295: complete title objects, proven by original ROM bank and SAT layout.
 * Resolve sprite ownership exactly as the normal compositor; palette 1 is
 * the original animated light, palette 0 is the fixed soldier/menu art. */
int zt_r295_title_objects(const ZTNativeMenuVDP *v,const uint8_t *rom,size_t len,uint32_t *map,uint32_t *rgb){
    if(!v||!rom||!map||!rgb||len<0x125116u||!(v->reg[1]&64u)||!(v->reg[12]&1u)||(v->reg[12]&8u)||zt_vdp_im2(v)||v->reg[16]!=3u||(v->reg[2]&56u)!=56u)return -1;
    if(memcmp(v->vram+0x355u*32u,rom+0x123716u,91u*32u)||memcmp(v->vram+0x3b0u*32u,rom+0x124276u,91u*32u)||memcmp(v->vram+0x40bu*32u,rom+0x124dd6u,26u*32u))return -1;
    static const unsigned tile[21]={0xa355,0xa365,0xa371,0xa37d,0xa389,0xa395,0xa39e,0xa3a7,0x83b0,0x83c0,0x83cc,0x83d8,0x83e4,0x83f0,0x83f9,0x8402,0x840b,0x840d,0x8413,0x8417,0x841f};
    static const unsigned size[21]={15,14,14,14,11,10,10,10,15,14,14,14,11,10,10,10,4,9,5,13,9};
    static const int xs[21]={136,136,136,136,168,168,168,168,136,136,136,136,168,168,168,168,124,144,168,144,176};
    static const int ys[21]={0,32,56,80,0,32,56,80,0,32,56,80,0,32,56,80,146,144,144,168,168};
    unsigned sat=zt_vdp_sat_base(v),count=0,idx=0;int cursor_y=146;
    for(unsigned i=0;i<21;i++){
        if(idx!=i)return -1;
        unsigned at=(sat+i*8u)&65535u;
        unsigned attr=be_read(v->vram,sizeof v->vram,at+4u);
        int x=(int)(be_read(v->vram,sizeof v->vram,at+6u)&511u)-128;
        int y=(int)(((unsigned)zt_vdp_sat_byte(v,i,0)*256u+zt_vdp_sat_byte(v,i,1))&1023u)-128;
        if(attr!=tile[i]||(zt_vdp_sat_byte(v,i,2)&15u)!=size[i]||x!=xs[i]||(i!=16u?y!=ys[i]:(y!=146&&y!=170)))return -1;
        if(i==16u)cursor_y=y;
        count++;idx=zt_vdp_sat_byte(v,i,3)&127u;if(!idx)break;
    }
    if(idx||(count!=16u&&count!=21u))return -1;
    uint8_t a[320],b[320],s[320],p[320],own[320],mask=0;
    for(unsigned y=0;y<224;y++){
        r214_tile_line(v,320,y,0,b,NULL,0,NULL);r214_tile_line(v,320,y,1,a,NULL,0,NULL);zt_vdp_sprite_line(v,y,320,s,p,NULL,&mask,own);
        for(unsigned x=0;x<320;x++){
            size_t i=(size_t)y*320u+x;map[i]=UINT32_MAX;rgb[i]=0;
            unsigned win=b[x];if(a[x]&&(!win||((a[x]^win)&128u)==0u||(a[x]&128u)))win=a[x];
            if(!s[x]||(win&&p[x]<(win>>7u))||own[x]>=count||((v->reg[0]&32u)&&x<8u))continue;
            unsigned k=own[x],id,w,h;int ox,oy;
            if(k<16u){id=k<8u?1u:2u;w=56;h=104;ox=136;oy=0;}
            else if(k==16u){id=3;w=16;h=8;ox=124;oy=cursor_y;}
            else if(k<19u){id=4;w=40;h=16;ox=144;oy=144;}
            else{id=5;w=56;h=16;ox=144;oy=168;}
            int xx=(int)x-ox,yy=(int)y-oy;if(xx<0||yy<0||(unsigned)xx>=w||(unsigned)yy>=h)continue;
            map[i]=(id<<16)|((unsigned)yy*w+(unsigned)xx);rgb[i]=vdp_color(v,s[x]);
        }
    }
    return 0;
}

/* R296: complete startup logos are identified by their stable original
 * VDP layout, excluding CRAM (palette animation) and DMA registers. */
uint64_t zt_r296_intro_identity(const ZTNativeMenuVDP *v){
    if(!v||!(v->reg[1]&64u)||!(v->reg[12]&1u)||(v->reg[12]&8u)||zt_vdp_im2(v))return 0;
    uint64_t h=UINT64_C(14695981039346656037);
    for(unsigned i=0;i<sizeof v->vram;i++)h=r286_hash(h,v->vram[i]);
    for(unsigned i=0;i<sizeof v->vsram;i++)h=r286_hash(h,v->vsram[i]);
    for(unsigned i=0;i<19;i++)h=r286_hash(h,v->reg[i]);
    return h;
}
/* The 75 original 8x16 glyphs are stored as consecutive pairs of tiles.
 * Resolve Scroll A priority and original glyph source; not a screen crop. */
int zt_r296_menu_font_map(const ZTNativeMenuVDP *v,const uint8_t *rom,size_t len,uint32_t *map,uint32_t *rgb){
    if(!v||!rom||!map||!rgb||len<0x125116u+4800u||!(v->reg[1]&64u)||!(v->reg[12]&1u)||(v->reg[12]&8u)||zt_vdp_im2(v)||memcmp(v->vram+1200u*32u,rom+0x125116u,4800u))return -1;
    unsigned cols=zt_vdp_map_dimension(v->reg[16]&3u),rows=zt_vdp_map_dimension((v->reg[16]>>4)&3u),base=(v->reg[2]&56u)<<10u;
    unsigned scroll=(v->reg[13]&63u)<<10u;
    uint8_t a[320],b[320],s[320],p[320],mask=0;
    for(unsigned y=0;y<224u;y++){
        r214_tile_line(v,320,y,0,b,NULL,0,NULL);r214_tile_line(v,320,y,1,a,NULL,0,NULL);zt_vdp_sprite_line(v,y,320,s,p,NULL,&mask,NULL);
        int hs=(int16_t)be_read(v->vram,sizeof v->vram,(scroll+4u*zt_vdp_hscroll_line(v->reg[11]&3u,y))&65535u);
        for(unsigned x=0;x<320u;x++){
            unsigned i=y*320u+x;map[i]=UINT32_MAX;rgb[i]=0;
            if(!a[x]||(b[x]&&(b[x]&128u)&&!(a[x]&128u))||(s[x]&&p[x]>=(a[x]>>7u))||zt_vdp_window_at(v,x,y)||((v->reg[0]&32u)&&x<8u))continue;
            unsigned voff=(v->reg[11]&4u)?(x/16u)*4u:0u;
            int vs=zt_vdp_sign11(be_read(v->vsram,sizeof v->vsram,voff%sizeof v->vsram));
            unsigned rx=(unsigned)((int)x-hs)&(cols*8u-1u),ry=(unsigned)((int)y+vs)&(rows*8u-1u);
            unsigned t=be_read(v->vram,sizeof v->vram,(base+2u*((ry/8u)*cols+rx/8u))&65535u),tile=t&2047u;
            if(tile<1200u||tile>=1350u||(t&0x6000u)!=0x6000u||(t&0x1800u))continue;
            unsigned g=(tile-1200u)/2u,xx=g%15u*8u+(rx&7u),yy=g/15u*16u+((tile-1200u)&1u)*8u+(ry&7u);
            map[i]=yy*120u+xx;rgb[i]=vdp_color(v,a[x]&63u);
        }
    }
    return 0;
}
/* Original Options cursor: $10B4C8 selects one of six Y positions. */
int zt_r296_options_cursor_map(const ZTNativeMenuVDP *v,const uint8_t *rom,size_t len,uint32_t *map,uint32_t *rgb){
    if(!v||!rom||!map||!rgb||len<0x125116u+4800u||!(v->reg[1]&64u)||!(v->reg[12]&1u)||(v->reg[12]&8u)||zt_vdp_im2(v)||memcmp(v->vram+1200u*32u,rom+0x125116u,4800u)||memcmp(v->vram+1198u*32u,rom+0x10cb7cu,64u))return -1;
    unsigned sat=zt_vdp_sat_base(v),attr=be_read(v->vram,sizeof v->vram,sat+4u),x=be_read(v->vram,sizeof v->vram,sat+6u)&511u;
    unsigned y=((unsigned)zt_vdp_sat_byte(v,0,0)*256u+zt_vdp_sat_byte(v,0,1))&1023u;
    if(attr!=0x84aeu||x!=184u||(y!=276u&&(y<180u||y>244u||(y-180u)%16u))||(zt_vdp_sat_byte(v,0,2)&15u)!=4u||(zt_vdp_sat_byte(v,0,3)&127u))return -1;
    x-=128u;y-=128u;
    uint8_t a[320],b[320],s[320],p[320],own[320],mask=0;
    for(unsigned j=0;j<320u*224u;j++){map[j]=UINT32_MAX;rgb[j]=0;}
    for(unsigned iy=0;iy<y+8u;iy++){
        zt_vdp_sprite_line(v,iy,320,s,p,NULL,&mask,own);if(iy<y)continue;
        r214_tile_line(v,320,iy,0,b,NULL,0,NULL);r214_tile_line(v,320,iy,1,a,NULL,0,NULL);
        for(unsigned ix=x;ix<x+16u;ix++){
            unsigned winner=b[ix];if(a[ix]&&(!winner||((a[ix]^winner)&128u)==0u||(a[ix]&128u)))winner=a[ix];
            if(!s[ix]||own[ix]!=0u||(winner&&p[ix]<(winner>>7u)))continue;
            unsigned i=iy*320u+ix;map[i]=(iy-y)*16u+ix-x;rgb[i]=vdp_color(v,s[ix]);
        }
    }
    return 0;
}

/* R298: classify opaque native pixels by the same winner and priority rules
 * as r214_normal_frame. Sprite SAT identity and palette bank prevent blends
 * between a sprite and its background, or between overlapping sprite records. */
int zt_r491_dither_layers(const ZTNativeMenuVDP *v,uint16_t *layers,uint8_t *flash){
    if(!v||!layers)return -1;
    memset(layers,0,320u*224u*sizeof *layers);
    if(flash)memset(flash,0,320u*224u);
    if(!(v->reg[1]&0x40u)||!(v->reg[12]&1u)||(v->reg[12]&8u)||zt_vdp_im2(v))return -1;
    uint8_t a[320],b[320],s[320],p[320],own[320],mask=0;
    uint16_t bo[320];
    for(unsigned y=0;y<224;y++){
        r214_tile_line(v,320,y,0,b,bo,0,NULL);
        r214_tile_line(v,320,y,1,a,NULL,0,NULL);
        zt_vdp_sprite_line(v,y,320,s,p,NULL,&mask,own);
        for(unsigned x=0;x<320;x++){
            if(x<8&&(v->reg[0]&0x20u)){if(flash)flash[y*320u+x]=(uint8_t)((v->reg[7]&63u)==63u);continue;}
            unsigned winner=b[x],key=bo[x]!=UINT16_MAX?0x100u:0x200u;
            if(a[x]&&(!winner||((a[x]^winner)&128u)==0u||(a[x]&128u))){winner=a[x];key=0x300u;}
            if(s[x]&&(!winner||p[x]>=(winner>>7u))){winner=s[x];key=0x400u+((unsigned)own[x]<<3);winner|=(unsigned)p[x]<<7;}
            if(flash)flash[y*320u+x]=(uint8_t)((winner?winner&63u:v->reg[7]&63u)==63u);
            if(winner)layers[y*320u+x]=(uint16_t)(key|((winner>>4)&3u)|((winner>>5)&4u));
        }
    }
    return 0;
}

int zt_r298_dither_layers(const ZTNativeMenuVDP *v,uint16_t *layers){
    return zt_r491_dither_layers(v,layers,NULL);
}
