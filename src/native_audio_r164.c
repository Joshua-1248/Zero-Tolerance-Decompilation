/* R164 native audio output.  See native_audio_r164.h.
 *
 * Time base: the Genesis master clock (53,693,175 Hz NTSC).  The YM2612
 * produces one sample every 1008 master clocks (144 YM clocks of mclk/7),
 * the PSG advances its dividers every 240 master clocks (16 clocks of
 * mclk/15).  Register writes are applied at the exact YM sample in which they
 * occur; PSG output is box-averaged over each YM sample.  The 53,267 Hz
 * stream is then resampled to 48 kHz with a linear interpolator behind a
 * gentle one-pole low-pass, close to the analogue output filtering of a
 * model-1 console, followed by a DC blocker. */
#define _POSIX_C_SOURCE 200809L
#include "native_crash_worker_r355.h"
#include "native_audio_r164.h"
#include <dlfcn.h>
#include <stdlib.h>
#include <string.h>

/* --------------------------------------------------------------- events */
static void push_event(ZTAudio *a, int64_t t, uint8_t kind, uint8_t port, uint8_t v) {
    if(t < a->rendered_mclk) t = a->rendered_mclk;     /* never rewrite the past */
    if(a->ev_n == a->ev_cap) {
        size_t nc = a->ev_cap ? a->ev_cap * 2u : 4096u;
        ZTAudioEvent *ne = realloc(a->ev, nc * sizeof *ne);
        if(!ne) return;
        a->ev = ne; a->ev_cap = nc;
    }
    /* Keep the queue ordered (68000 and Z80 writes interleave in time);
     * appends are almost always already in order. */
    size_t i = a->ev_n++;
    while(i > 0 && a->ev[i - 1].t > t) { a->ev[i] = a->ev[i - 1]; i--; }
    a->ev[i].t = t; a->ev[i].kind = kind; a->ev[i].port = port; a->ev[i].value = v;
}
void zt_audio_ym_event(ZTAudio *a, int64_t mclk, unsigned port, uint8_t value) {
    a->ym_writes++;
    push_event(a, mclk, 0, (uint8_t)(port & 3u), value);
}
void zt_audio_psg_event(ZTAudio *a, int64_t mclk, uint8_t value) {
    a->psg_writes++;
    push_event(a, mclk, 1, 0, value);
}
void zt_audio_ym_timer_write(ZTAudio *a, int64_t mclk, unsigned port, uint8_t value) {
    if(port & 1u) a->ym_busy_until = mclk + ZT_YM_BUSY_MCLK;
    zt_ym_timer_write(&a->ym, (double)mclk / ZT_YM_SAMPLE_MCLK, port & 3u, value, a->ym_ctl_addr);
}
uint8_t zt_audio_ym_status(ZTAudio *a, int64_t mclk) {
    uint8_t st = zt_ym_status(&a->ym, (double)mclk / ZT_YM_SAMPLE_MCLK);
    return mclk < a->ym_busy_until ? (uint8_t)(st | 0x80u) : st;
}

/* ----------------------------------------------------------------- ALSA */
typedef int (*alsa_open_fn)(void **, const char *, int, int);
typedef int (*alsa_set_params_fn)(void *, int, int, unsigned, unsigned, int, unsigned);
typedef long (*alsa_writei_fn)(void *, const void *, unsigned long);
typedef int (*alsa_recover_fn)(void *, int, int);
typedef int (*alsa_close_fn)(void *);
typedef int (*alsa_drain_fn)(void *);
static struct { alsa_open_fn open; alsa_set_params_fn set_params; alsa_writei_fn writei;
                alsa_recover_fn recover; alsa_close_fn close; alsa_drain_fn drop; } alsa;

#define PERIOD_FRAMES 512u

static void *output_thread(void *arg) {
    ZTAudio *a = arg;
    int16_t buf[PERIOD_FRAMES * 2u];
    for(;;) {
        size_t got = 0;
        pthread_mutex_lock(&a->lock);
        /* Wait (briefly) for a full period; feed silence on underrun so the
         * device clock keeps running and latency stays bounded. */
        while(!a->quit) {
            size_t avail = (a->wr + a->ring_frames - a->rd) % a->ring_frames;
            if(avail >= PERIOD_FRAMES) break;
            struct timespec ts; clock_gettime(CLOCK_REALTIME, &ts);
            ts.tv_nsec += 12000000L; if(ts.tv_nsec >= 1000000000L) { ts.tv_sec++; ts.tv_nsec -= 1000000000L; }
            if(pthread_cond_timedwait(&a->cond, &a->lock, &ts)) break;
        }
        if(a->quit) { pthread_mutex_unlock(&a->lock); break; }
        {
            size_t avail = (a->wr + a->ring_frames - a->rd) % a->ring_frames;
            got = avail < PERIOD_FRAMES ? avail : PERIOD_FRAMES;
            for(size_t i = 0; i < got; i++) {
                buf[2 * i] = a->ring[2 * a->rd]; buf[2 * i + 1] = a->ring[2 * a->rd + 1];
                a->rd = (a->rd + 1u) % a->ring_frames;
            }
            if(got < PERIOD_FRAMES) a->underruns++;
        }
        pthread_mutex_unlock(&a->lock);
        if(got < PERIOD_FRAMES) memset(buf + 2 * got, 0, (PERIOD_FRAMES - got) * 4u);
        long w = alsa.writei(a->pcm, buf, PERIOD_FRAMES);
        if(w < 0) alsa.recover(a->pcm, (int)w, 1);
    }
    return NULL;
}

/* POSIX dlsym returns object pointers; copy the bits into function pointers. */
#define SYM(dst, name) do { void *p_ = dlsym(a->alsa_lib, name); memcpy(&(dst), &p_, sizeof p_); } while(0)
int zt_audio_open_device(ZTAudio *a) {
    if(a->device_ok) return 1;
    const char *dev = getenv("ZT_AUDIO_DEVICE");
    a->alsa_lib = dlopen("libasound.so.2", RTLD_NOW | RTLD_LOCAL);
    if(!a->alsa_lib) return 0;
    SYM(alsa.open, "snd_pcm_open");
    SYM(alsa.set_params, "snd_pcm_set_params");
    SYM(alsa.writei, "snd_pcm_writei");
    SYM(alsa.recover, "snd_pcm_recover");
    SYM(alsa.close, "snd_pcm_close");
    SYM(alsa.drop, "snd_pcm_drop");
    if(!alsa.open || !alsa.set_params || !alsa.writei || !alsa.recover || !alsa.close) goto fail;
    /* SND_PCM_STREAM_PLAYBACK=0, FORMAT_S16_LE=2, ACCESS_RW_INTERLEAVED=3 */
    if(alsa.open(&a->pcm, dev && *dev ? dev : "default", 0, 0) < 0) { a->pcm = NULL; goto fail; }
    if(alsa.set_params(a->pcm, 2, 3, 2, ZT_AUDIO_RATE, 1, 60000) < 0) { alsa.close(a->pcm); a->pcm = NULL; goto fail; }
    if(ZT_WORKER_CREATE(&a->thread, NULL, output_thread, a, ZT_CRASH_AUDIO)) { alsa.close(a->pcm); a->pcm = NULL; goto fail; }
    a->thread_on = 1;
    a->device_ok = 1;
    return 1;
fail:
    dlclose(a->alsa_lib); a->alsa_lib = NULL;
    return 0;
}

/* ------------------------------------------------------------------ WAV */
static void wr32(FILE *f, uint32_t v) { uint8_t b[4] = {(uint8_t)v, (uint8_t)(v >> 8), (uint8_t)(v >> 16), (uint8_t)(v >> 24)}; fwrite(b, 1, 4, f); }
static void wr16(FILE *f, uint16_t v) { uint8_t b[2] = {(uint8_t)v, (uint8_t)(v >> 8)}; fwrite(b, 1, 2, f); }
static void wav_header(FILE *f, uint32_t frames) {
    fwrite("RIFF", 1, 4, f); wr32(f, 36u + frames * 4u); fwrite("WAVEfmt ", 1, 8, f);
    wr32(f, 16); wr16(f, 1); wr16(f, 2); wr32(f, ZT_AUDIO_RATE); wr32(f, ZT_AUDIO_RATE * 4u);
    wr16(f, 4); wr16(f, 16); fwrite("data", 1, 4, f); wr32(f, frames * 4u);
}

/* ------------------------------------------------------------ lifecycle */
int zt_audio_init(ZTAudio *a, int want_device, const char *wav_path) {
    memset(a, 0, sizeof *a);
    zt_ym_reset(&a->ym);
    zt_psg_reset(&a->psg);
    a->volume = 100;
    a->ring_frames = ZT_AUDIO_RATE / 4u;     /* 250 ms */
    a->ring = calloc(a->ring_frames * 2u, sizeof *a->ring);
    if(!a->ring) return 0;
    pthread_mutex_init(&a->lock, NULL);
    pthread_cond_init(&a->cond, NULL);
    if(wav_path && *wav_path) {
        a->wav = fopen(wav_path, "wb");
        if(a->wav) wav_header(a->wav, 0);
    }
    if(want_device) a->device_ok = zt_audio_open_device(a);
    return 1;
}
void zt_audio_close_device(ZTAudio *a) {
    if(!a)return;
    if(a->thread_on) {
        pthread_mutex_lock(&a->lock); a->quit = 1; pthread_cond_broadcast(&a->cond); pthread_mutex_unlock(&a->lock);
        pthread_join(a->thread, NULL); a->thread_on = 0;
    }
    if(a->pcm) { if(alsa.drop) alsa.drop(a->pcm); alsa.close(a->pcm); a->pcm = NULL; }
    if(a->alsa_lib) { dlclose(a->alsa_lib); a->alsa_lib = NULL; }
    a->device_ok=0; a->quit=0; a->rd=a->wr=0;
}
void zt_audio_shutdown(ZTAudio *a) {
    zt_audio_close_device(a);
    if(a->wav) {
        fseek(a->wav, 0, SEEK_SET); wav_header(a->wav, (uint32_t)a->wav_frames);
        fclose(a->wav); a->wav = NULL;
    }
    if(a->ring) { pthread_mutex_destroy(&a->lock); pthread_cond_destroy(&a->cond); }
    free(a->ring); a->ring = NULL;
    free(a->ev); a->ev = NULL; a->ev_n = a->ev_cap = 0;
}

/* ------------------------------------------------------------ rendering */
static int16_t clip16(double v) { return v > 32767.0 ? 32767 : v < -32768.0 ? -32768 : (int16_t)v; }

static void emit(ZTAudio *a, int16_t *out, size_t n) {
    if(!n) return;
    if(a->wav) { fwrite(out, 4, n, a->wav); a->wav_frames += n; }
    for(size_t i = 0; i < n; i++) if(out[2 * i] || out[2 * i + 1]) a->nonzero_frames++;
    a->frames_out += n;
    if(!a->thread_on) return;
    pthread_mutex_lock(&a->lock);
    for(size_t i = 0; i < n; i++) {
        size_t nw = (a->wr + 1u) % a->ring_frames;
        if(nw == a->rd) { a->rd = (a->rd + 1u) % a->ring_frames; a->overruns++; }
        a->ring[2 * a->wr] = out[2 * i]; a->ring[2 * a->wr + 1] = out[2 * i + 1];
        a->wr = nw;
    }
    pthread_cond_broadcast(&a->cond);
    pthread_mutex_unlock(&a->lock);
}

void zt_audio_render_to(ZTAudio *a, int64_t mclk) {
    int16_t out[2048 * 2];
    size_t on = 0, ei = 0;
    double step = (double)ZT_AUDIO_RATE * ZT_YM_SAMPLE_MCLK / ZT_MASTER_HZ;  /* <1 */
    if(a->thread_on) {
        /* The host presents VBlanks at its own 60 Hz clock while the device
         * consumes 48 kHz: steer the output rate by at most 0.5% (8 cents) to
         * hold ~60 ms in the ring, so latency neither grows nor underruns. */
        size_t fill; double err;
        pthread_mutex_lock(&a->lock);
        fill = (a->wr + a->ring_frames - a->rd) % a->ring_frames;
        pthread_mutex_unlock(&a->lock);
        err = ((double)fill - 2880.0) / 2880.0;
        if(err > 1.0) err = 1.0;
        if(err < -1.0) err = -1.0;
        step *= 1.0 - 0.005 * err;
    }
    const double gain = (a->muted ? 0.0 : a->volume / 100.0);
    while((a->ym_sample_index + 1) * ZT_YM_SAMPLE_MCLK <= mclk) {
        int64_t s_end = (a->ym_sample_index + 1) * ZT_YM_SAMPLE_MCLK;
        int32_t l, r, psg = 0, pn = 0;
        /* apply every write that happened before the end of this sample */
        while(ei < a->ev_n && a->ev[ei].t < s_end) {
            const ZTAudioEvent *e = &a->ev[ei++];
            if(e->kind == 0) zt_ym_write(&a->ym, e->port, e->value);
            else zt_psg_write(&a->psg, e->value);
        }
        zt_ym_sample(&a->ym, &l, &r);
        if(!a->psg_next) a->psg_next = ZT_PSG_TICK_MCLK;
        while(a->psg_next <= s_end) { psg += zt_psg_tick(&a->psg); pn++; a->psg_next += ZT_PSG_TICK_MCLK; }
        if(pn) psg /= pn;
        a->ym_sample_index++;
        /* mix: an FM channel spans +-8192 (14 bit); a PSG channel at full
         * volume is ~0.51 of that (PSG table peak 2048 x 2.05).  The overall
         * gain was matched against reference captures of the same original
         * music (tools/audio/compare_audio.py). */
        {
            double fl = (double)l * 1.1 + psg * 2.25, fr = (double)r * 1.1 + psg * 2.25;
            /* one-pole low-pass (~11 kHz corner at 53 kHz) */
            a->lp_l += (fl - a->lp_l) * 0.62; a->lp_r += (fr - a->lp_r) * 0.62;
            /* DC blocker */
            double yl = a->lp_l - a->dcx_l + 0.9995 * a->dc_l, yr = a->lp_r - a->dcx_r + 0.9995 * a->dc_r;
            a->dcx_l = a->lp_l; a->dcx_r = a->lp_r; a->dc_l = yl; a->dc_r = yr;
            a->prev_l = a->cur_l; a->prev_r = a->cur_r;
            a->cur_l = (int32_t)yl; a->cur_r = (int32_t)yr;
        }
        /* linear resampler: output points fall between prev and cur */
        a->rs_pos += step;
        while(a->rs_pos >= 1.0) {
            a->rs_pos -= 1.0;
            double f = 1.0 - a->rs_pos / step;        /* position inside [prev,cur] */
            if(f < 0.0) f = 0.0;
            if(f > 1.0) f = 1.0;
            out[2 * on] = clip16((a->prev_l + (a->cur_l - a->prev_l) * f) * gain);
            out[2 * on + 1] = clip16((a->prev_r + (a->cur_r - a->prev_r) * f) * gain);
            if(++on == 2048) { emit(a, out, on); on = 0; }
        }
    }
    emit(a, out, on);
    a->rendered_mclk = a->ym_sample_index * ZT_YM_SAMPLE_MCLK;
    if(ei) { memmove(a->ev, a->ev + ei, (a->ev_n - ei) * sizeof *a->ev); a->ev_n -= ei; }
}
