#!/usr/bin/env python3
"""R164 ROM-backed audio verification.

usage: test_r164_audio_rom.py RUNNER ROM [REFDIR]

1. Runs the COMPLETE original program natively from reset (BOOT) for 600
   VBlanks with Z80 write tracing and WAV capture: the original Z80 driver must
   be identified and run without a fault, write the YM2612/PSG, and produce
   non-silent audio.
2. With REFDIR (private captures, tools/reference_harness/README.md):
   a. the native Z80 YM/PSG write stream must equal the reference stream
      write-for-write (values and order) over the same 600 frames;
   b. the native WAV must match the reference audio's envelope;
   c. the reference gameplay write stream (DAC effects) rendered by the native
      chip models alone must match the reference audio per 1/3-octave band.
"""
import os, re, subprocess, sys, tempfile
from pathlib import Path
here = Path(__file__).resolve().parent.parent
runner, rom = sys.argv[1], sys.argv[2]
ref = Path(sys.argv[3]) if len(sys.argv) > 3 and sys.argv[3] else None
with tempfile.TemporaryDirectory(prefix='zt_r164_audio_') as tmp:
    wav, tr = Path(tmp, 'boot.wav'), Path(tmp, 'z80.txt')
    env = dict(os.environ, ZT_AUDIO_WAV=str(wav), ZT_Z80_TRACE=str(tr), ZT_EVERY='100000')
    out = subprocess.run([runner, rom, 'BOOT', str(Path(tmp, 'f')), '600'], env=env,
                         capture_output=True, text=True, check=True).stdout
    m = re.search(r'audio z80_program (\d+) z80_faults (\d+) .* ym_writes (\d+) psg_writes (\d+) frames (\d+) nonzero (\d+)', out)
    assert m, out
    prog, zf, ym, psg, frames, nz = map(int, m.groups())
    assert prog == 2 and zf == 0, f'Z80 driver not running cleanly: {m.group(0)}'
    assert ym > 3000 and nz > 48000 * 5 and abs(frames - 600 * 48000 / 59.922) < 2000, m.group(0)
    print(f'boot audio: original driver identified, {ym} YM + {psg} PSG writes, {nz/48000:.1f} s non-silent')
    if ref is None or not (ref / 'boot_w.txt').is_file():
        print('SKIP reference comparisons: set R164_AUDIO_REF to the private capture directory')
    else:
        d = subprocess.run([sys.executable, str(here / 'tools/audio/z80_write_diff.py'),
                            str(ref / 'boot_w.txt'), str(tr), '600'], capture_output=True, text=True)
        print(d.stdout.strip())
        assert d.returncode == 0 and ' mismatches 0' in d.stdout, 'Z80 write stream differs from the original'
        c = subprocess.run([sys.executable, str(here / 'tools/audio/compare_audio.py'), str(wav),
                            str(ref / 'boot_ref.raw'), '44100'], capture_output=True, text=True, check=True).stdout
        corr = float(re.search(r'correlation ([0-9.]+)', c).group(1))
        print(c.splitlines()[0])
        assert corr > 0.97, 'boot music envelope differs from the reference'
        if (ref / 'game_w.txt').is_file():
            exe = Path(tmp, 'render_trace')
            subprocess.run(['cc', '-O2', '-std=c11', '-I' + str(here / 'src'), str(here / 'tools/audio/render_trace.c'),
                            str(here / 'src/native_audio_r164.c'), str(here / 'src/native_sound_chips_r164.c'),
                            '-o', str(exe), '-pthread', '-ldl', '-lm'], check=True)
            gw = Path(tmp, 'game.wav')
            first = (ref / 'game_first_frame').read_text().strip()
            subprocess.run([str(exe), str(ref / 'game_w.txt'), first, str(gw)], check=True, capture_output=True)
            c = subprocess.run([sys.executable, str(here / 'tools/audio/compare_audio.py'), str(gw),
                                str(ref / 'game_ref.raw'), '44100'], capture_output=True, text=True, check=True).stdout
            dist = [float(x) for x, r in re.findall(r'band-spectrum distance ([0-9.]+) dB .* band corr ([0-9.]+)', c)
                    if True]
            secs = [(float(a), float(b)) for a, b in re.findall(r'rms +(\d+) / +(\d+)', c)]
            audible = [d for d, (a, b) in zip(dist, secs) if b > 300]
            mean = sum(audible) / len(audible)
            print(f'gameplay chip-model check: {len(audible)} audible seconds, mean band distance {mean:.2f} dB, '
                  f'worst {max(audible):.2f} dB')
            assert mean < 1.0 and max(audible) < 3.0, c
    print('PASS R164 original Z80 driver + native YM2612/PSG/DAC audio')
