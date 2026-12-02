# R277 — independent large HUD status font atlas

Parent R276. Retail ROM SHA-256 `02e98d4dbf68c2279bf1471bfc7df4d6b8dc864435582beea92d2915febd0eeb` verified; ROM remains external. Both native Linux executables rebuilt with existing flags and reused original CPU objects.

## Implementation
- `hi_res_textures/hud/whole/fonts/status_numbers.png` is one complete 320×192 editable 4× atlas; native reference 80×48. Accepts integer 2×–8×. Six rows each contain ten 8×8 glyphs in order 0–9. Row zero is the left display's fixed glyph bank, originally uploaded by $2B16–$2B26 from $16E758 (digits begin at $16EA98). Rows one to five are the right display glyph masks from $16E618, combined with original alternating fill bytes 55, 65, 66, 76, 77 (as in $D98E). Exported with the captured palette 3. Templates are original artwork, not enhanced artwork.
- Recognizes the actual plane-B tile words at four native digit positions, exact ROM-derived 32-byte pattern and palette. Only standard unscrolled 64-column gameplay plane B, high-priority unflipped palette-3 glyphs accepted. Draws only matching original foreground pixels; black background and other UI protected. Original numeric logic and original VDP output untouched. Missing/unchanged/unknown art and unrecognized display modes retain native output. Both numbers use the same editable atlas without needing per-value images or tile assembly. Earlier whole assets and inventory font retained.

## Verification
- Both compilers passed 120 ROM-backed synthetic glyph-position-color cases (two left positions × ten digits, two right positions × ten digits × five colors) and exact output/background checks. ASan/UBSan passed both compilers. Truncated ROM, scrolling, unknown patterns, frame mismatch and cleanup tested.
- Regression: both compilers passed R275's 70 item placements and five portraits, and R276's 7,000 item/slot/quantity combinations. Both actual R277 executables passed live Xvfb tests at 1280×896, with only the edited status atlas present. Verified real window pixels on both displays, 1,808 HD HUD pixel writes, native restoration after disabling, and saved config. Window-resolution 3D was enabled but was in native fallback at the sampled title; this is not a new high-resolution world-rendering validation. No full campaign replay in this pass.
- Both executables report R277. Original source comparison is against R276 archive. No changed original source or generated original CPU translation files.

## Limits
Conservative original foreground mask and palette guard still apply. New templates are not finished HD art. Radio/scanner animations, independent first-person weapon frames and world-space sprites still need support. R263 reconstruction and R272 vertical-striping caveats remain.
