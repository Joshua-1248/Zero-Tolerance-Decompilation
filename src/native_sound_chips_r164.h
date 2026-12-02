#ifndef ZT_NATIVE_SOUND_CHIPS_R164_H
#define ZT_NATIVE_SOUND_CHIPS_R164_H
/* R164: native YM2612 (OPN2) and SN76489 (Sega VDP PSG) sound-chip models.
 * Written for this project from the documented behaviour of the chips (no
 * third-party emulator source).  The YM2612 renders one sample per 144 chip
 * clocks (53,267 Hz NTSC); the PSG runs at clock/16.  Timers are evaluated
 * at register-access time on the caller's timeline because the original Zero
 * Tolerance driver paces DAC playback by polling the Timer A overflow flag. */
#include <stdint.h>

typedef struct {
    /* static per-operator parameters */
    uint8_t dt, mul, tl, ks, ar, am, dr, sr, sl, rr, ssg;
    /* dynamic */
    uint32_t phase;        /* 20-bit */
    uint32_t inc;
    uint16_t att;          /* 10-bit attenuation */
    uint8_t state;         /* 0 attack 1 decay 2 sustain 3 release */
    uint8_t key, ssg_inv;
    int16_t out[2];
} ZTYMOp;

typedef struct {
    ZTYMOp op[4];          /* register order: op1, op3, op2, op4 -> stored as S1..S4 */
    uint16_t fnum; uint8_t block, kc, fb, alg, pan, ams, fms;
    uint8_t fnum_hi_latch;
    int32_t out;
} ZTYMCh;

typedef struct {
    ZTYMCh ch[6];
    uint16_t ch3_fnum[3]; uint8_t ch3_block[3], ch3_kc[3];
    uint8_t ch3_mode;
    uint8_t addr[2];
    uint8_t lfo_en, lfo_freq, lfo_cnt; uint32_t lfo_sub;
    uint32_t eg_timer; uint32_t eg_counter;
    uint8_t dac_en; uint8_t dac;
    uint8_t ch3_latch[3];
    /* timers (control path, independent of synthesis) */
    uint16_t ta_val; uint8_t tb_val; uint8_t timer_ctrl, status;
    int64_t ta_cnt, tb_cnt;         /* remaining chip samples * 16 for B */
    int64_t timer_clock;            /* last update, in chip samples */
} ZTYM2612;

typedef struct {
    uint16_t tone[3]; uint8_t vol[4]; uint8_t noise_ctl;
    uint16_t cnt[4]; uint8_t out[4]; uint16_t lfsr;
    uint8_t latch;
} ZTPSG;

void zt_ym_reset(ZTYM2612 *y);
/* Register write on the synthesis path (applied in time order). */
void zt_ym_write(ZTYM2612 *y, unsigned port, uint8_t v);
/* Render one 53,267 Hz sample; returns stereo in 14-bit-ish range. */
void zt_ym_sample(ZTYM2612 *y, int32_t *l, int32_t *r);
/* Control path: timers/status at an absolute chip-sample time. */
void zt_ym_timer_write(ZTYM2612 *y, double sample_time, unsigned port, uint8_t v, uint8_t *addr_latch);
uint8_t zt_ym_status(ZTYM2612 *y, double sample_time);

void zt_psg_reset(ZTPSG *p);
void zt_psg_write(ZTPSG *p, uint8_t v);
/* Advance one PSG clock/16 tick; returns mono sample. */
int32_t zt_psg_tick(ZTPSG *p);
#endif
