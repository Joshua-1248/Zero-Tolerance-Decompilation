# RE #11 R272 — continuous fractional wall texture coordinates

Parent R271. Retail ROM SHA-256 `02e98d4dbf68c2279bf1471bfc7df4d6b8dc864435582beea92d2915febd0eeb`. ROM external. R263 reconstructed-source caveat remains.

## Implementation
R271 distributes two opaque texels evenly across repeated packed pairs, which discards captured fractional phase, especially at clipped runs. R272 evaluates the captured signed 8.8 texture accumulator at the independent host sample center. The new ramp is restricted to connected runs of at least two columns with exactly matching nonzero step (absolute step <= 256), exact adjacent accumulator deltas, matching material, segment, shade, pitch and offset, and the earlier height continuity guard. Both native lanes must match the recorded ROM source byte and visible VDP palette/ownership, without protected or actor-provenance cells. The newly selected source pair must be opaque; otherwise R271's sample remains. Clamp subcolumn phase to its observed packed cell and clamp extrapolation at disconnected run endpoints. All other cases retain R271. Native path, wall edge/actor passes, RGB postfilter and original game logic unchanged. This is a continuous approximation of captured original projection, not independent world-space raycasting.

## Validation
- GCC and Clang rebuilt and report R272. Build flags unchanged. `test-r272`, `test-r271`, `test-r269`, `test-r270`, `test-r217` passed, including GUI worker regression. Both targeted ASan/UBSan fixtures passed. Forward clipped-phase fixture has 9 corrected center-row samples; descending fixture 36, with monotonic expected texture order, same number of color transitions. Protected cells, zero-step and different segments retain prior output.
- Disabled-mode R271/R272 comparison: 24 synthetic frames, 4,423,680 pixel values per compiler, identical SHA-256 `b4e8dc4acd20d4ac1a14c098580a86b934eac1f86a6cce1e6ea5ff0b4b8612dc`.
- Both compiler retail sweeps: 48 slots, 30 scenes per slot; 1,440/1,440 original raster replays exact and matching VDP audits. 191,873,742 mutually nonzero wall overlay samples, 11,668,982 changed samples across 1,163 scenes in 43 slots. All changed samples pass wall ownership/protection and nonzero original palette checks. Per-slot logs are identical. Same-segment horizontal color transitions **increase** from 16,771,853 to 16,898,578 (126,725, about 0.76%); this is not evidence of additional stripe elimination. Three captured retail scenes inspected with compositor passes and postfilter; differences were subtle in some views. Exact user's Dockbridge Room 2 screenshot pose not reproduced. No complete playthrough or performance benchmark.
- Both Xvfb 2560x1440 smoke tests with saved stripe enhancement enabled passed 12/12 high-resolution and smooth replay observations, zero missed stabilized deadlines; GCC included 60 exposure requests. Sampled diagnostics, not actual monitor FPS evidence.
- 59 original_c files plus 3 original generated translation files unchanged against R271. Both builds use unchanged CPU objects. No new CPU ISA requirements.

## Binaries
- GCC `zt_pc` 17,580,192 bytes SHA-256 `9ed9bbd37504c3a213a9ef4ef34f2d1fcd33c18a1792981a8749c3274c5ab305`.
- Clang `zt_pc_clang` 12,900,280 bytes SHA-256 `e965debbb215b154fa29a0d7bfbcb907a1d1c9c59767382afcba10cc1ec8f28e`.

## Remaining
Visible striping is not considered resolved. Investigate fallback/ownership holes and whether RGB postfilter is altering already source-corrected walls. Full scene reconstruction and independent edge/actor depth remain open. Keep Window-Resolution 3D and Remove Vertical Striping (3D) enabled to test.
