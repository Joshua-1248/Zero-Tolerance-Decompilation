# R164 audio verification tools (not shipped)

* `z80_write_diff.py REF NATIVE [frames]`: compares the native Z80
  YM2612/PSG write stream (`ZT_Z80_TRACE=` from `test_r158_game_run` or
  `zt_pc`) with a reference harness `z80w` trace. It checks value and order
  write for write, and reports the timing offset and inter-write agreement.
* `render_trace.c`: feeds a reference write stream through the native chip
  models alone, producing a 48 kHz WAV. This separates chip accuracy from game
  timing.
* `compare_audio.py NATIVE.wav REF.raw|wav [rate]`: aligns the two by their
  energy envelope, then reports the level ratio and the per-second 1/3-octave
  band spectrum distance.
* `script_to_pad.py`: converts a harness pad script into the
  `test_r158_game_run` script format.

All reference inputs are derived from your ROM: keep them private.
`tests/test_r164_audio_rom.py` (`make test-r164-audio`) runs these checks.
