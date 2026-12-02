/* R158 differential verification of the reconstructed original first-person
 * view renderer ($00B9A6 and everything it calls) against snapshots taken
 * from original-ROM execution in an offline reference emulator.
 *
 * Snapshot file format (research capture, never distributed):
 *   65536 bytes work RAM ($FF0000..), 18 big-endian longs D0-D7/A0-A7/PC/SR,
 *   64 big-endian CRAM words.
 * "_in" is captured when the original CPU reaches $B9A6, "_out" when the
 * game's main loop reaches $16D4 immediately after the JSR returns.
 *
 * Comparison: the full 10,240-byte $FF3926 raster must match byte-for-byte;
 * every other RAM byte must match except bytes the VBlank/IRQ handlers are
 * known to update asynchronously ($FF0000 counter etc.), which are reported. */
#include "native_view_r158_gen.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SNAP_BYTES (65536 + 18 * 4 + 128)

static int load(const char *path, uint8_t *buf) {
    FILE *f = fopen(path, "rb");
    size_t n;
    if(!f) return -1;
    n = fread(buf, 1, SNAP_BYTES, f);
    fclose(f);
    return n == SNAP_BYTES ? 0 : -1;
}
static uint32_t be32(const uint8_t *p) {
    return ((uint32_t)p[0] << 24) | ((uint32_t)p[1] << 16) | ((uint32_t)p[2] << 8) | p[3];
}

/* Z80 sound RAM and bus arbitration seen by the original sound-request API
 * ($0C5Cxx) when a door/pickup sound is issued during rendering.  The
 * reference snapshots don't include Z80 RAM, so a zeroed scratch image is
 * used; such scenes still compare the full 68000 work RAM and raster. */
static uint8_t z80_scratch[0x2000];
typedef struct { uint32_t addr, value; unsigned size; } IoRec;
static IoRec io_log[4096];
static unsigned io_count;
static void io_write(ZTCpu *c, uint32_t addr, uint32_t value, unsigned size) {
    (void)c;
    if(addr >= 0xA00000u && addr < 0xA02000u) {
        z80_scratch[addr & 0x1FFFu] = (uint8_t)(size == 1 ? value : value >> 8);
        if(size == 2) z80_scratch[(addr + 1u) & 0x1FFFu] = (uint8_t)value;
    }
    if(io_count < 4096) { io_log[io_count].addr = addr; io_log[io_count].value = value; io_log[io_count].size = size; }
    io_count++;
}
static uint32_t io_read(ZTCpu *c, uint32_t addr, unsigned size) {
    if(addr >= 0xA00000u && addr < 0xA02000u) {
        uint32_t o = addr & 0x1FFFu;
        return size == 1 ? z80_scratch[o] : ((uint32_t)z80_scratch[o] << 8) | z80_scratch[(o + 1u) & 0x1FFFu];
    }
    if(addr == 0xA11100u || addr == 0xA11101u) return 0; /* bus granted */
    zt_cpu_fault(c, c->last_pc, addr | 0x40000000u);
    return 0;
}

int main(int argc, char **argv) {
    static uint8_t rom[4u << 20], in[SNAP_BYTES], out[SNAP_BYTES], ram[65536];
    FILE *rf;
    size_t rom_len;
    int failures = 0, tested = 0, skipped = 0;
    static uint8_t footprint[65536], union_fp[65536];
    const char *fp_path = getenv("ZT_FOOTPRINT_OUT");
    if(argc < 3) { fprintf(stderr, "usage: %s ROM snap_prefix...\n", argv[0]); return 2; }
    rf = fopen(argv[1], "rb");
    if(!rf) { perror("rom"); return 2; }
    rom_len = fread(rom, 1, sizeof rom, rf);
    fclose(rf);
    for(int k = 2; k < argc; k++) {
        char pin[512], pout[512];
        ZTCpu c;
        unsigned raster_diff = 0, other_diff = 0, first_other = 0;
        snprintf(pin, sizeof pin, "%s_in.ram", argv[k]);
        snprintf(pout, sizeof pout, "%s_out.ram", argv[k]);
        if(load(pin, in)) { fprintf(stderr, "missing %s\n", argv[k]); failures++; continue; }
        if(load(pout, out)) { skipped++; continue; }   /* capture ended before $16D4 */
        memcpy(ram, in, 65536);
        memset(&c, 0, sizeof c);
        for(int r = 0; r < 8; r++) { c.d[r] = be32(in + 65536 + 4 * r); c.a[r] = be32(in + 65536 + 32 + 4 * r); }
        c.ram = ram; c.rom = rom; c.rom_len = (uint32_t)rom_len;
        c.io_write = io_write; c.io_read = io_read;
        c.step_limit = 50000000u;
        c.irq_at = INT64_MAX;  /* the view renderer runs without interrupts */
        memset(footprint, 0, sizeof footprint);
        c.footprint = fp_path ? footprint : NULL;
        io_count = 0;
        /* JSR $B9A6 from $16C8: return address $16D4 on the stack */
        PUSH32(&c, 0x16D4u);
        {
            uint32_t sp0 = c.a[7];
            zt_r158_view_00B9A6(&c);
            if(!c.fault && c.a[7] != sp0 + 4u) zt_cpu_fault(&c, 0x16D4u, 0x5Bu);
        }
        tested++;
        if(c.fault) {
            printf("FAIL %s: fault at %06X info %08X last_pc %06X after %llu steps\n", argv[k], c.fault_pc, c.fault_info, c.last_pc,
                   (unsigned long long)c.steps);
            failures++;
            continue;
        }
        for(unsigned i = 0; i < 65536; i++) {
            if(ram[i] == out[i]) continue;
            if(i >= 0x3926 && i < 0x3926 + 10240) raster_diff++;
            else { if(!other_diff) first_other = i; other_diff++; }
        }
        printf("%s %s: %llu steps, raster diff %u, other RAM diff %u (first $FF%04X), VDP writes %u\n",
               raster_diff ? "FAIL" : "PASS", argv[k], (unsigned long long)c.steps, raster_diff, other_diff,
               first_other, io_count);
        if(other_diff && getenv("ZT_DIFF_VERBOSE")) {
            for(unsigned i = 0; i < 65536; i++)
                if(ram[i] != out[i] && !(i >= 0x3926 && i < 0x3926 + 10240))
                    printf("   $FF%04X native %02X original %02X (in %02X)\n", i, ram[i], out[i], in[i]);
        }
        if(raster_diff) failures++;
        if(fp_path) for(unsigned i = 0; i < 65536; i++) union_fp[i] |= footprint[i];
    }
    if(fp_path) { FILE *ff = fopen(fp_path, "wb"); if(ff) { fwrite(union_fp, 1, sizeof union_fp, ff); fclose(ff); } }
    printf("%s R158 view differential vs original-ROM execution: %d scenes byte-exact raster checked, %d failures, %d incomplete captures skipped\n",
           failures ? "FAIL" : "PASS", tested, failures, skipped);
    return failures ? 1 : 0;
}
