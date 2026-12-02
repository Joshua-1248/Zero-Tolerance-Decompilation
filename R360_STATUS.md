# Zero Tolerance R360 — traversal geometry in Window-Resolution 3D

Baseline: R359. Retail ROM remains the authority. No ROM or user quicksave is distributed.

## Cause and correction

The original renderer's $D6A8 upper/lower span clipping path calls the background copier through $D6DE/$D716. The R359 presentation observer incorrectly cleared the entire wall-column provenance on entering this path, even when the original background operation left most or all of the column intact. The result was unnecessary low-resolution fallback around traversal structures such as elevators and staircases.

R360 preserves the preceding wall provenance until the actual original background writes occur. Writes originating from the original $D6E0/$D718 return sites invalidate only their affected rows and record explicit clipping metadata. New wall columns clear the corresponding stale clipping flags. The window-resolution edge pass respects these masks and cannot extend the reconstructed walls across those original clipped rows. No guest code, traversal physics, save format, or original texture data is changed. Clipped boundaries retain the original native row precision; unverified source pixels retain the original fallback rather than invented geometry.

## Verification

The traversal probe covers 432 controlled camera poses, all 48 map slots, traversal cell classes 80–90: 380 inside and 52 outside looking in. Per compiler, 3,914,345 captured original wall source bytes match exactly, compared with 3,142,066 in R359; zero mismatched or unknown captured wall source bytes. Original raster hashes match R359 in all 432 cases; new GCC/Clang sweep logs are identical. The comparison builds the previous observer against the current header and edge pass (the new mask stays zero with the old observer, so the new guard is inert). Minimum valid packed columns increases from 26 to 126 out of 128. Unclassified nonzero raster bytes decrease from 914,451 to 143,041. 51,680 clipped rows were verified across the sweep. At the fitted 960x672 output size (768x240 viewport), eligible nonzero reconstructed output pixels increase from 56,472,531 to 70,355,592. Neither wall pass overwrites the verified clip mask. Coverage is nondecreasing in every scene. These counts are not FPS benchmarks.

Live original-renderer observations at ten controlled interior/exterior poses per compiler in map slots 00, 02, 15, 20, 22 match the scratch-rendered original raster and wall/clip provenance. Both production executables also pass the recovered-save X11 regression at virtual 1280x896 with a 240 Hz presentation setting, Window-Resolution 3D enabled, smooth automap and all five zoom settings, movement, rebinding, saved settings and clean shutdown. The supplied save is unchanged.

Of 3,862 inherited archive entries, 3,852 are byte-identical. Changes are confined to the presentation observer and header, window-resolution edge pass, revision strings, Makefile, README and rebuilt binaries. The R359 stack fixes and all other gameplay source remain intact.

## Scope limitations

The camera fixtures are controlled placements, not a complete continuous elevator ride or spiral staircase traversal. Physical-display confirmation remains outstanding. The remaining unclassified original pixels continue to use the faithful native raster fallback; clipped spans have not been independently reconstructed at subpixel precision. No new sanitizer or extended stack soak was performed for this revision.

## Reproduce

From the source root, with the private retail ROM and previous source archive:

```sh
bash verification/r360/reproduce.sh /path/to/retail.bin /path/to/ZeroTolerance_RE13_R359_FULL_SOURCE_GCC_CLANG_NO_ROM.zip
```

See `verification/r360/summary.log`, `sweep/`, `live-*.log`, `x11-*.log` and build logs for evidence. The two included Linux executables are built from this source with GCC and Clang.
