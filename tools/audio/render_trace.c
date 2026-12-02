/* R164 verification tool: drive the native sound-chip pipeline
 * (src/native_audio_r164.c + src/native_sound_chips_r164.c) with a
 * reference YM2612/PSG write trace ("frame mclk ADDR VAL ...", Z80 addresses
 * $4000-$4003 / $7F11) and write the result as a 48 kHz WAV.  Comparing that
 * WAV with reference audio of the same run isolates the chip models from game
 * timing.  Not part of the shipped program; no ROM data involved.
 * usage: render_trace trace.txt first_frame out.wav */
#include "native_audio_r164.h"
#include <stdio.h>
#include <stdlib.h>
int main(int argc, char **argv) {
    ZTAudio a; FILE *f; char line[256]; long long first, last = 0;
    if(argc < 4) { fprintf(stderr, "usage: %s trace first_frame out.wav\n", argv[0]); return 2; }
    f = fopen(argv[1], "r"); if(!f) return 2;
    first = atoll(argv[2]);
    if(!zt_audio_init(&a, 0, argv[3])) return 1;
    while(fgets(line, sizeof line, f)) {
        unsigned long long fr, mc; unsigned ad, v; long long t;
        if(sscanf(line, "%llu %llu %x %x", &fr, &mc, &ad, &v) != 4) continue;
        t = ((long long)fr - first) * 896040LL + (long long)mc;
        if(t < 0) continue;
        if(ad >= 0x4000u && ad <= 0x4003u) { zt_audio_ym_timer_write(&a, t, ad & 3u, (uint8_t)v); zt_audio_ym_event(&a, t, ad & 3u, (uint8_t)v); }
        else if(ad == 0x7F11u) zt_audio_psg_event(&a, t, (uint8_t)v);
        else continue;
        if(t - last > 896040LL) { zt_audio_render_to(&a, t - 896040LL); last = t; }
    }
    zt_audio_render_to(&a, last + 896040LL);
    printf("ym %llu psg %llu frames %llu\n", (unsigned long long)a.ym_writes, (unsigned long long)a.psg_writes, (unsigned long long)a.frames_out);
    zt_audio_shutdown(&a);
    return 0;
}
