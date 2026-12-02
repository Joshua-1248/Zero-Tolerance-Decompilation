/* R164 ROM-free checks of the native sound-chip models and output pipeline.
 * These are property checks of documented chip behaviour; the end-to-end
 * accuracy against reference captures of the original driver is checked by
 * the ROM-backed tests (tests/test_r164_audio_rom.py). */
#include "native_audio_r164.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int failures;
#define CHECK(c, ...) do { if(!(c)) { failures++; printf("FAIL: "); printf(__VA_ARGS__); printf("\n"); } } while(0)

static void ymw(ZTYM2612 *y, unsigned part, uint8_t r, uint8_t v) {
    zt_ym_write(y, part * 2u, r); zt_ym_write(y, part * 2u + 1u, v);
}
static int crossings(const int32_t *s, int n) {
    int c = 0;
    for(int i = 1; i < n; i++) if((s[i - 1] < 0) != (s[i] < 0)) c++;
    return c;
}

int main(void) {
    static int32_t L[53267], R[53267];
    ZTYM2612 y; ZTPSG p; ZTAudio a;

    /* 1. FM: algorithm 7, only S4 audible, 440 Hz (block 4, fnum 1083) */
    zt_ym_reset(&y);
    ymw(&y, 0, 0xB0, 0x07);                 /* ch1 alg 7, fb 0 */
    ymw(&y, 0, 0xB4, 0x80);                 /* left only */
    for(int op = 0; op < 4; op++) {
        uint8_t off = (uint8_t)(op * 4);
        ymw(&y, 0, (uint8_t)(0x30 + off), 0x01);           /* MUL 1 */
        ymw(&y, 0, (uint8_t)(0x40 + off), op == 3 ? 0x00 : 0x7F);
        ymw(&y, 0, (uint8_t)(0x50 + off), 0x1F);           /* AR 31 */
        ymw(&y, 0, (uint8_t)(0x60 + off), 0x00);
        ymw(&y, 0, (uint8_t)(0x70 + off), 0x00);
        ymw(&y, 0, (uint8_t)(0x80 + off), 0x0F);
    }
    ymw(&y, 0, 0xA4, (uint8_t)((4 << 3) | (1083 >> 8)));
    ymw(&y, 0, 0xA0, (uint8_t)(1083 & 0xFF));
    ymw(&y, 0, 0x28, 0xF0);                 /* key on all operators, ch1 */
    for(int i = 0; i < 53267; i++) zt_ym_sample(&y, &L[i], &R[i]);
    {
        int c = crossings(L + 2000, 53267 - 2000);
        double hz = c / 2.0 * 53267.0 / (53267 - 2000);
        int32_t pk = 0, rpk = 0;
        for(int i = 2000; i < 53267; i++) { if(abs(L[i]) > pk) pk = abs(L[i]); if(abs(R[i]) > rpk) rpk = abs(R[i]); }
        CHECK(fabs(hz - 440.0) < 2.0, "FM tone %.1f Hz, expected 440", hz);
        CHECK(pk > 7000 && pk <= 8192, "FM single-operator peak %d (expected ~8160, 14-bit)", pk);
        CHECK(rpk == 0, "pan: right output %d with left-only pan", rpk);
        CHECK((pk & 31) == 0, "9-bit DAC truncation: peak %d not a multiple of 32", pk);
    }
    /* key off: release to silence */
    ymw(&y, 0, 0x28, 0x00);
    for(int i = 0; i < 53267; i++) zt_ym_sample(&y, &L[i], &R[i]);
    CHECK(L[53266] == 0, "release did not reach silence (%d)", L[53266]);

    /* 2. DAC on channel 6 */
    ymw(&y, 0, 0x2B, 0x80);
    ymw(&y, 1, 0xB6, 0xC0);
    ymw(&y, 0, 0x2A, 0xFF);
    zt_ym_sample(&y, &L[0], &R[0]);
    CHECK(L[0] == ((127 << 6) >> 5 << 5) && R[0] == L[0], "DAC 0xFF -> %d/%d", L[0], R[0]);
    ymw(&y, 0, 0x2A, 0x00);
    zt_ym_sample(&y, &L[0], &R[0]);
    CHECK(L[0] == -(128 << 6), "DAC 0x00 -> %d", L[0]);

    /* 3. Timer A: period (1024 - N) samples; flag only when enabled */
    zt_ym_reset(&y);
    {
        uint8_t latch[2] = {0, 0};
        unsigned n = 1024 - 100;            /* 100-sample period */
        zt_ym_timer_write(&y, 0.0, 0, 0x24, latch); zt_ym_timer_write(&y, 0.0, 1, (uint8_t)(n >> 2), latch);
        zt_ym_timer_write(&y, 0.0, 0, 0x25, latch); zt_ym_timer_write(&y, 0.0, 1, (uint8_t)(n & 3), latch);
        zt_ym_timer_write(&y, 0.0, 0, 0x27, latch); zt_ym_timer_write(&y, 0.0, 1, 0x15, latch);
        CHECK((zt_ym_status(&y, 99.0) & 1) == 0, "timer A overflowed early");
        CHECK((zt_ym_status(&y, 100.5) & 1) == 1, "timer A did not overflow at 100 samples");
        zt_ym_timer_write(&y, 101.0, 0, 0x27, latch); zt_ym_timer_write(&y, 101.0, 1, 0x15, latch);
        CHECK((zt_ym_status(&y, 101.0) & 1) == 0, "timer A flag not reset by $27 bit 4");
        CHECK((zt_ym_status(&y, 200.5) & 1) == 1, "timer A did not reload");
    }

    /* 4. PSG: tone N=254 -> 3579545/(32*254) = 440.4 Hz; noise LFSR runs */
    zt_psg_reset(&p);
    zt_psg_write(&p, 0x80 | (254 & 15)); zt_psg_write(&p, (uint8_t)(254 >> 4));
    zt_psg_write(&p, 0x90);                 /* ch0 volume max */
    {
        int prev = -1, edges = 0, n = 3579545 / 16;
        for(int i = 0; i < n; i++) {
            int v = zt_psg_tick(&p) > 0;
            if(prev >= 0 && v != prev) edges++;
            prev = v;
        }
        CHECK(abs(edges / 2 - 440) <= 2, "PSG tone %d Hz, expected 440", edges / 2);
    }
    zt_psg_write(&p, 0x9F); zt_psg_write(&p, 0xE4); zt_psg_write(&p, 0xF0);
    {
        int changes = 0, prev = 0;
        for(int i = 0; i < 10000; i++) { int v = zt_psg_tick(&p); if(v != prev) changes++; prev = v; }
        CHECK(changes > 100, "PSG white noise inactive (%d changes)", changes);
    }

    /* 5. Pipeline: one NTSC second -> 48 kHz frames; busy flag; event order */
    if(!zt_audio_init(&a, 0, NULL)) { printf("FAIL: audio init\n"); return 1; }
    zt_audio_ym_event(&a, 2000, 0, 0x28);
    zt_audio_ym_event(&a, 1000, 0, 0x22);   /* earlier write appended later */
    CHECK(a.ev[0].t == 1000 && a.ev[1].t == 2000, "event queue not time ordered");
    zt_audio_ym_timer_write(&a, 5000, 1, 0x00);
    CHECK(zt_audio_ym_status(&a, 5000 + 1000) & 0x80, "YM busy flag missing after a data write");
    CHECK(!(zt_audio_ym_status(&a, 5000 + 1400) & 0x80), "YM busy flag held too long");
    zt_audio_render_to(&a, 53693175);
    CHECK(llabs((long long)a.frames_out - 48000) <= 2, "1 s of master clock -> %llu frames", (unsigned long long)a.frames_out);
    zt_audio_shutdown(&a);

    if(failures) { printf("FAIL R164 sound chips: %d failures\n", failures); return 1; }
    printf("PASS R164 native YM2612/PSG/DAC/timer/busy/pipeline properties\n");
    return 0;
}
