#ifndef ZT_NATIVE_AUDIO_R164_H
#define ZT_NATIVE_AUDIO_R164_H
/* R164 native audio: timestamped YM2612/PSG register events from the
 * reconstructed original Z80 driver (and the 68000), synthesised by the
 * native chip models on the original master clock, resampled to 48 kHz and
 * played through ALSA (loaded at run time) or captured to a WAV file. */
#include "native_sound_chips_r164.h"
#include <pthread.h>
#include <stdint.h>
#include <stdio.h>

#define ZT_AUDIO_RATE 48000
#define ZT_MASTER_HZ 53693175.0
#define ZT_YM_SAMPLE_MCLK 1008      /* 144 YM clocks x 7 */
#define ZT_PSG_TICK_MCLK 240        /* 16 PSG clocks x 15 */
#define ZT_YM_BUSY_MCLK 1344        /* 32 internal cycles x 6 YM clocks x 7 */

typedef struct { int64_t t; uint8_t kind, port, value; } ZTAudioEvent; /* kind 0 YM, 1 PSG */

typedef struct ZTAudio {
    ZTYM2612 ym;
    ZTPSG psg;
    uint8_t ym_ctl_addr[2];
    int64_t ym_busy_until;          /* status bit 7 after a data write */
    ZTAudioEvent *ev; size_t ev_n, ev_cap;
    int64_t rendered_mclk;          /* synthesis position */
    int64_t ym_sample_index;
    int64_t psg_next;
    double rs_pos; int32_t prev_l, prev_r, cur_l, cur_r;
    double lp_l, lp_r, dc_l, dc_r, dcx_l, dcx_r;
    /* output ring (stereo int16) */
    int16_t *ring; size_t ring_frames, rd, wr; pthread_mutex_t lock; pthread_cond_t cond;
    pthread_t thread; int thread_on, quit, device_ok;
    void *alsa_lib, *pcm;
    FILE *wav; uint64_t wav_frames;
    uint64_t frames_out, underruns, overruns, ym_writes, psg_writes, nonzero_frames;
    int volume;                     /* 0..100 */
    int muted;
} ZTAudio;

int zt_audio_init(ZTAudio *a, int open_device, const char *wav_path);
void zt_audio_shutdown(ZTAudio *a);
/* Start host output (ALSA via dlopen). Returns 0 when no device is usable;
 * synthesis and WAV capture continue regardless. */
int zt_audio_open_device(ZTAudio *a);
/* Release only the host PCM device; preserve the synthesizer and clock. */
void zt_audio_close_device(ZTAudio *a);
void zt_audio_ym_event(ZTAudio *a, int64_t mclk, unsigned port, uint8_t value);
void zt_audio_psg_event(ZTAudio *a, int64_t mclk, uint8_t value);
/* Timer/status control path (Z80 polling), absolute master clock. */
void zt_audio_ym_timer_write(ZTAudio *a, int64_t mclk, unsigned port, uint8_t value);
uint8_t zt_audio_ym_status(ZTAudio *a, int64_t mclk);
/* Synthesize everything up to mclk and queue it for output. */
void zt_audio_render_to(ZTAudio *a, int64_t mclk);
#endif
