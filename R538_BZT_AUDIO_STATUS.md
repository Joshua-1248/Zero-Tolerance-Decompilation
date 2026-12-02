# R538 — BZT native audio repair

Baseline R537. Verified July 3 MiB prototype only. No gameplay advancement beyond $15002.

## Root causes

1. The startup path uploaded the original 6,284-byte driver and enqueued its 31 startup bytes, including FF 0B plus four little-endian cartridge data pointers. The frontend then called bzt_z80_load(), copying the driver again over the write/read cursors at $0036/$0037. The menu command overwrote the pending startup bytes; the driver ran but had no sound-bank pointers. R538 validates the uploaded driver (except the two live cursor bytes) against the ROM's verified driver hash and attaches without modifying RAM. The original 31 bytes plus six menu-track command bytes are consumed in order.
2. Class 1 stop/start and class 2/3 start packets omitted one argument. July $7A9CC and $7A9D4 branch to the shared two-argument tail at $7A9B4 (reads 8(A6) and 12(A6)). FF 01 now sends channel and previous sound parameter; FF 00 sends channel and current second parameter (class 1) or first descriptor parameter (classes 2/3). The previously incorrect R508 packet test oracle is corrected accordingly. The real driver no longer consumes the next FF command as a missing argument.
3. The X11 frontend omitted BZT_GAME_FIRST_VBLANK_WAIT from its active phases. R538 services that phase, then continues ticking the existing audio subsystem at the explicitly frozen development boundary, without running further 68000 gameplay or advancing the original frame counter. Audio-only clock is independent of gameplay frames. This is development presentation behavior, not a completed gameplay tick or a claim of original interrupt timing.

## Shared engine

Uses the unchanged retail native Z80 driver, YM2612/PSG synthesizers, resampler, ALSA output, and WAV writer. No separate BZT synthesis or audio engine. All BZT-exclusive production edits are under src/bzt/; the only other production source edit is the R538 host revision string. ZTU untouched. The actual host output device was not tested; PCM generation and WAV files were tested headlessly. Set ZT_AUDIO_WAV to a writable path to capture native audio.

## Validation

Both GCC and Clang: 34,048 dispatch combinations, 99,584 queued bytes, 133 flushes, 256 frontend prefixes, five invalid/timeout cases; 5/5 cold starts through $15002; music on/off/on; sound-test IDs 00 and 49 produce nonzero PCM and YM writes; options UI flag changes; audio continues at frozen viewport without advancing original frame counter or modifying the wall raster. Menu PCM captured by both production executables is byte-identical (22,428 stereo frames at 48 kHz, 20,999 nonzero frames, RMS 785.04, peak 2,992). Both retail and BZT menu PPM hashes match R537. Actual playback quality, complete voice gating, June prototype behavior, other sound IDs' audio, cycle-exact chip accuracy and gameplay sound-event integration are not verified. The full multiplayer suite was not rerun. The focused packet-test wrapper initially failed due to nested main macros; corrected by adding a July-only argument path to R508 and rerunning packet and cold-start tests on both compilers. No ROMs or captured audio included.

## Build

Production host source recompiled and linked for both GCC and Clang using the existing unchanged R537 compiled engine objects (generated CPU/view/Z80 code and recovered libraries). Both binaries report R538. Run `make check-bzt-layout`; use `BZT_3M=/path/to/rom bash verification/r538/run_audio.sh gcc` or `clang` with the existing build objects, or build the required objects first. Do not infer that R538 completes BZT gameplay.
