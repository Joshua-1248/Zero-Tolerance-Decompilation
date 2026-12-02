/* R158: run the reconstructed original play routine ($102C/$1442/$0AA2)
 * from a captured $0E10 machine state and dump native frames.
 *   test_r158_game_run ROM state.full OUTPREFIX VBLANKS [script]
 * script: lines "VBLANK BUTTONS" (U D L R B C A S), held until next line. */
#include "native_game_r158.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static uint32_t be32(const uint8_t *p) {
    return ((uint32_t)p[0] << 24) | ((uint32_t)p[1] << 16) | ((uint32_t)p[2] << 8) | p[3];
}
static uint8_t parse_buttons(const char *s) {
    uint8_t b = 0;
    for(; *s; s++) switch(*s) {
        case 'U': b |= 1; break; case 'D': b |= 2; break; case 'L': b |= 4; break;
        case 'R': b |= 8; break; case 'B': b |= 16; break; case 'C': b |= 32; break;
        case 'A': b |= 64; break; case 'S': b |= 128; break; default: break; }
    return b;
}
static const char *tick_prefix;
static void tick_dump(ZTR158Game *g) {
    char p[512]; FILE *f;
    if(!tick_prefix || g->ticks >= 400) return;
    snprintf(p, sizeof p, "%s_t%04llu.ram", tick_prefix, (unsigned long long)g->ticks);
    f = fopen(p, "wb"); if(f) { fwrite(g->ram, 1, 65536, f); fclose(f); }
}
int main(int argc, char **argv) {
    static uint8_t rom[4u << 20], st[200000];
    static ZTR158Game g;
    static ZTNativeMenuVDP vdp;
    static unsigned script_at[4096]; static uint8_t script_b[4096]; unsigned script_n = 0, si = 0;
    FILE *f;
    size_t rom_len, n;
    unsigned vblanks;
    uint8_t pad = 0;
    int status;
    int boot;
    if(argc < 5) { fprintf(stderr, "usage: %s ROM state.full|BOOT OUTPREFIX VBLANKS [script]\n", argv[0]); return 2; }
    boot = !strcmp(argv[2], "BOOT");
    f = fopen(argv[1], "rb"); if(!f) return 2; rom_len = fread(rom, 1, sizeof rom, f); fclose(f);
    if(!boot) {
        f = fopen(argv[2], "rb"); if(!f) return 2; n = fread(st, 1, sizeof st, f); fclose(f);
        if(n != 65536 + 72 + 65536 + 128 + 80 + 32) { fprintf(stderr, "bad state %zu\n", n); return 2; }
    }
    vblanks = (unsigned)strtoul(argv[4], NULL, 10);
    if(argc > 5) {
        char line[128]; FILE *sf = fopen(argv[5], "r");
        while(sf && fgets(line, sizeof line, sf) && script_n < 4096) {
            char b[64] = ""; unsigned at;
            if(sscanf(line, "%u %63s", &at, b) >= 1) { script_at[script_n] = at; script_b[script_n] = parse_buttons(b); script_n++; }
        }
        if(sf) fclose(sf);
    }
    zt_native_menu_vdp_reset(&vdp);
    memcpy(vdp.vram, st + 65536 + 72, 65536);
    memcpy(vdp.cram, st + 65536 + 72 + 65536, 128);
    memcpy(vdp.vsram, st + 65536 + 72 + 65536 + 128, 80);
    memcpy(vdp.reg, st + 65536 + 72 + 65536 + 128 + 80, 32);
    if(boot) { if(zt_r164_game_init_boot(&g, rom, (uint32_t)rom_len) != 0) return 1; }
    else if(zt_r158_game_init(&g, rom, (uint32_t)rom_len, st, &vdp, be32(st + 65536 + 60)) != 0) return 1;
    if(getenv("ZT_R161_STABILIZE")) zt_r161_frame_set(&g.stability,1);
    tick_prefix = getenv("ZT_TICK_DUMP");
    if(tick_prefix) g.tick_hook = tick_dump;
    status = zt_r158_game_start(&g);
    for(unsigned v = 0; v < vblanks && status == ZT_R158_AT_VBLANK; v++) {
        while(si < script_n && script_at[si] <= v) pad = script_b[si++];
        if(v % (getenv("ZT_EVERY") ? (unsigned)atoi(getenv("ZT_EVERY")) : 60u) == 0 || v + 1 == vblanks) {
            char p[512];
            snprintf(p, sizeof p, "%s_%05u.ppm", argv[3], v);
            zt_native_menu_vdp_save_ppm(&g.vdp, p, 320, 224);
            snprintf(p, sizeof p, "%s_%05u.ram", argv[3], v);
            { FILE *rf = fopen(p, "wb"); if(rf) { fwrite(g.ram, 1, 65536, rf); fclose(rf); } }
        }
        status = zt_r158_game_vblank(&g, pad, 0);
        if(getenv("ZT_IRQ_PCS")) fprintf(stderr, "irqpc %06X\n", g.irq_pc);
    }
    printf("status %d vblanks %llu cycles %lld steps %llu fault %d at %06X info %08X io_unsupported %llu last %06X\n",
           status, (unsigned long long)g.vblanks, (long long)g.cpu.cycles, (unsigned long long)g.cpu.steps,
           g.cpu.fault, g.cpu.fault_pc, g.cpu.fault_info, (unsigned long long)g.io_unsupported, g.last_unsupported);
    printf("audio z80_program %d z80_faults %llu fault_pc %04X unknown %llu ym_writes %llu psg_writes %llu frames %llu nonzero %llu\n",
           g.z80.program, (unsigned long long)g.z80_faults, g.z80_fault_pc, (unsigned long long)g.z80_unknown_program,
           (unsigned long long)g.audio.ym_writes, (unsigned long long)g.audio.psg_writes,
           (unsigned long long)g.audio.frames_out, (unsigned long long)g.audio.nonzero_frames);
    zt_r158_game_stop(&g);
    return status == ZT_R158_FAULTED ? 1 : 0;
}
