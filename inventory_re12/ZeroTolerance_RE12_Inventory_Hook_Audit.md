# Zero Tolerance — RE #12 inventory integration audit

**Reference:** recovered complete R297 source, not R302. R302 is the authoritative next integration base; its full source archive is not available in the recovered files. This is a static source audit, not an R303 implementation or a ROM-backed test. No production files have been changed. The R302 status describes a tested detached 15-selection bank, which must be retained.

## Required integration boundaries

- `$11084`: original pickup dispatch. Keep original quantity/default/limit tables at `$11222`/`$11240`, result flags, sound and pickup effects. The original scan assumes five physical slots. A page projection must never make an owned off-page item appear new or an empty padding cell become an acquired item.
- `$1125E`: original next selection; sound `$6B` precedes rotation. `$11280` invokes the attribute refresh. Integrate both directions via the logical selection ring; retain the original path when the enhancement is off.
- `$11C02`: reads selection byte `$FF104A`, multiplies by four, fetches the selected kind, reads original ROM table `$11C1C`, writes `$FF1051`. Use original attribute semantics for fists, including a kind-zero physical selection when necessary. Padding is not a selectable logical entry.
- `$10A7A`: original physical slot redraw. Page changes require a complete coherent five-slot projection and redraw, not a blind inventory RAM overwrite.
- `$FF105E/$FF1060/$FF1062/$FF1064/$FF1066`: passive item slot indices for kinds 9/6/1/3/5. The original code uses negative indices as absence. Off-page must not be confused with absent. Route both presence checks and quantity/depletion transitions; never supply an out-of-range physical index. The source list below includes reads, stores and reset sites, not just quantity-debit sites.
- `$D7E2/$D7E6/$D7EE`: temporary save, disable and restore of the vest index; an adapter must preserve this original suppression semantics, rather than always returning logical presence. `$D83A/$D876/$D8E8` are further vest gates. The fireproof suit has gates at `$D7DC/$E682`.
- `src/native_cheats_r165.c`: infinite-ammo write filter and last-round protection use physical slots `$FF1036..$FF1049`; ensure they cannot refill equipment or affect off-page consumption incorrectly.
- `src/native_game_r158.c`: original map marker selection checks the sign bit of `$FF1062` at two host-side sites; these are additional consumers outside generated CPU source. Audit corresponding R302 versions before modifying.

## Integration order and acceptance gates

1. Recover exact R302 source and reproduce its original `test-r302-inventory` and `test-r302-retail` targets with both compilers. Compare the generated CPU source hash to this audit; regenerate if changed.
2. Resolve passive-presence and debit routing first (including night vision/flashlight depletion transitions), with detached and live regression tests. Preserve temporary suppression and native screen effects.
3. Add transactional pickup/cycle/page/redraw hooks at verified instruction boundaries. Test full pages, duplicate pickups, depletion of selected items, switch direction, wrapping to fists, and zero padding. Preserve original flag and sound contracts.
4. Cover gameplay lifecycle: reset, selection of each character, level changes, death, resume/password or save semantics as applicable. Disabling the option with over-capacity inventory must not silently delete items; define and test a reversible policy before enabling the feature.
5. Only expose a default-off enhancement after live retail tests, original-mode parity checks and GCC/Clang builds pass. Include passive effects while off-page, simultaneous input, HUD page drawing, ammo cheat interactions and original behavior with option disabled.

## Static reference inventory

Generated source SHA-256: `aab493c6c927d485f654da0e177135d2df2a7b77beed909efd53cee5e56f66ca`. Scanned unique annotated Motorola 68000 instruction PCs for `%fp@(decimal displacement)` referencing `$FF1034..$FF1067` with A6 = `$FF8000`. Found 276 distinct address/PC pairs; 276 unique instruction PCs. This does not capture indirect pointer accesses, unannotated code, or prove reachability; it is a lower-bound review list. Calls are direct annotated branch/call targets only. No ROM was available for this audit.

### Direct calls and branches

**`$011084`** — 15 unique annotated sites

- `$000ECE` — `jsr 0x11084`
- `$000EE2` — `jsr 0x11084`
- `$000EF6` — `jsr 0x11084`
- `$000F0A` — `jsr 0x11084`
- `$000F1E` — `jsr 0x11084`
- `$000F50` — `jsr 0x11084`
- `$000F60` — `jsr 0x11084`
- `$0013C0` — `jsr 0x11084`
- `$011B30` — `bsrw 0x11084`
- `$01A068` — `jsr 0x11084`
- `$01A0DA` — `jsr 0x11084`
- `$01AF44` — `jsr 0x11084`
- `$01B738` — `jsr 0x11084`
- `$01B7AA` — `jsr 0x11084`
- `$01C634` — `jsr 0x11084`

**`$01125E`** — 1 unique annotated sites

- `$00DAEA` — `bsrw 0x1125e`

**`$011C02`** — 2 unique annotated sites

- `$0111B0` — `bsrw 0x11c02`
- `$011280` — `bsrw 0x11c02`

**`$010A7A`** — 6 unique annotated sites

- `$010A6A` — `bsrs 0x10a7a`
- `$010A6E` — `bsrs 0x10a7a`
- `$010A72` — `bsrs 0x10a7a`
- `$010A76` — `bsrs 0x10a7a`
- `$011118` — `bsrw 0x10a7a`
- `$0111AC` — `bsrw 0x10a7a`

**`$011286`** — 2 unique annotated sites

- `$001D50` — `jmp 0x11286`
- `$0111D2` — `bsrw 0x11286`

**`$0112F2`** — 1 unique annotated sites

- `$010CBC` — `braw 0x112f2`

### Direct A6-relative references

**`$FF1034`** — 29 unique annotated sites

- `$000EBC` — `clrw %fp@(-28620)`
- `$000EC0` — `moveb %fp@(-22282),%fp@(-28620)`
- `$000ED4` — `moveb %fp@(-22281),%fp@(-28620)`
- `$000EE8` — `moveb %fp@(-22280),%fp@(-28620)`
- `$000EFC` — `moveb %fp@(-22279),%fp@(-28620)`
- `$000F10` — `moveb %fp@(-22278),%fp@(-28620)`
- `$000F24` — `clrw %fp@(-28620)`
- `$000F4A` — `movew %a0@+,%fp@(-28620)`
- `$000F5C` — `movew %a0@+,%fp@(-28620)`
- `$000F66` — `clrw %fp@(-28620)`
- `$0013BC` — `movew %d1,%fp@(-28620)`
- `$0013D2` — `clrw %fp@(-28620)`
- `$0109E6` — `clrw %fp@(-28620)`
- `$0110CC` — `movew %fp@(-28620),%d2`
- `$01117A` — `movew %fp@(-28620),%a0@(2)`
- `$01873E` — `movew %d2,%fp@(-28620)`
- `$01874E` — `clrw %fp@(-28620)`
- `$01A062` — `movew %d2,%fp@(-28620)`
- `$01A070` — `clrw %fp@(-28620)`
- `$01A0D4` — `movew %d2,%fp@(-28620)`
- `$01A0E2` — `clrw %fp@(-28620)`
- `$01AF3A` — `movew %d2,%fp@(-28620)`
- `$01AF4C` — `clrw %fp@(-28620)`
- `$01B732` — `movew %d2,%fp@(-28620)`
- `$01B740` — `clrw %fp@(-28620)`
- `$01B7A4` — `movew %d2,%fp@(-28620)`
- `$01B7B2` — `clrw %fp@(-28620)`
- `$01C62E` — `movew %d2,%fp@(-28620)`
- `$01C63C` — `clrw %fp@(-28620)`

**`$FF1036`** — 20 unique annotated sites

- `$010A3E` — `lea %fp@(-28618),%a0`
- `$010A5C` — `lea %fp@(-28618),%a0`
- `$010B1C` — `lea %fp@(-28618),%a0`
- `$010BF2` — `lea %fp@(-28618),%a0`
- `$010C82` — `lea %fp@(-28618),%a0`
- `$010CE0` — `lea %fp@(-28618),%a0`
- `$010D70` — `lea %fp@(-28618),%a0`
- `$010DDA` — `lea %fp@(-28618),%a0`
- `$010E6A` — `lea %fp@(-28618),%a0`
- `$010EC6` — `lea %fp@(-28618),%a0`
- `$010F56` — `lea %fp@(-28618),%a0`
- `$010FB2` — `lea %fp@(-28618),%a0`
- `$011042` — `lea %fp@(-28618),%a0`
- `$011084` — `lea %fp@(-28618),%a0`
- `$011128` — `lea %fp@(-28618),%a0`
- `$011C02` — `lea %fp@(-28618),%a0`
- `$0124F8` — `lea %fp@(-28618),%a0`
- `$0128DE` — `lea %fp@(-28618),%a0`
- `$057F00` — `lea %fp@(-28618),%a3`
- `$057FBE` — `lea %fp@(-28618),%a3`

**`$FF1037`** — 3 unique annotated sites

- `$000E78` — `moveb %fp@(-28617),%fp@(-22287)`
- `$057EDA` — `moveb %fp@(-28617),%fp@(-22287)`
- `$057F98` — `moveb %fp@(-28617),%fp@(-22287)`

**`$FF1038`** — 1 unique annotated sites

- `$000E7E` — `moveb %fp@(-28616),%fp@(-22282)`

**`$FF103B`** — 3 unique annotated sites

- `$000E84` — `moveb %fp@(-28613),%fp@(-22286)`
- `$057EE0` — `moveb %fp@(-28613),%fp@(-22286)`
- `$057F9E` — `moveb %fp@(-28613),%fp@(-22286)`

**`$FF103C`** — 1 unique annotated sites

- `$000E8A` — `moveb %fp@(-28612),%fp@(-22281)`

**`$FF103F`** — 3 unique annotated sites

- `$000E90` — `moveb %fp@(-28609),%fp@(-22285)`
- `$057EE6` — `moveb %fp@(-28609),%fp@(-22285)`
- `$057FA4` — `moveb %fp@(-28609),%fp@(-22285)`

**`$FF1040`** — 1 unique annotated sites

- `$000E96` — `moveb %fp@(-28608),%fp@(-22280)`

**`$FF1043`** — 3 unique annotated sites

- `$000E9C` — `moveb %fp@(-28605),%fp@(-22284)`
- `$057EEC` — `moveb %fp@(-28605),%fp@(-22284)`
- `$057FAA` — `moveb %fp@(-28605),%fp@(-22284)`

**`$FF1044`** — 1 unique annotated sites

- `$000EA2` — `moveb %fp@(-28604),%fp@(-22279)`

**`$FF1047`** — 3 unique annotated sites

- `$000EA8` — `moveb %fp@(-28601),%fp@(-22283)`
- `$057EF2` — `moveb %fp@(-28601),%fp@(-22283)`
- `$057FB0` — `moveb %fp@(-28601),%fp@(-22283)`

**`$FF1048`** — 1 unique annotated sites

- `$000EAE` — `moveb %fp@(-28600),%fp@(-22278)`

**`$FF104A`** — 10 unique annotated sites

- `$0108D6` — `lea %fp@(-28598),%a0`
- `$010A30` — `lea %fp@(-28598),%a0`
- `$010B08` — `moveb %fp@(-28598),%d0`
- `$010B22` — `moveb %fp@(-28598),%d0`
- `$011268` — `lea %fp@(-28598),%a0`
- `$011C08` — `moveb %fp@(-28598),%d0`
- `$0124E4` — `moveb %fp@(-28598),%d0`
- `$0124FE` — `moveb %fp@(-28598),%d0`
- `$0128CA` — `moveb %fp@(-28598),%d0`
- `$0128E4` — `moveb %fp@(-28598),%d0`

**`$FF104F`** — 10 unique annotated sites

- `$010A2C` — `clrb %fp@(-28593)`
- `$010B9A` — `subqb #1,%fp@(-28593)`
- `$010C4A` — `subqb #1,%fp@(-28593)`
- `$010D38` — `subqb #1,%fp@(-28593)`
- `$010E32` — `subqb #1,%fp@(-28593)`
- `$010F1E` — `subqb #1,%fp@(-28593)`
- `$01100A` — `subqb #1,%fp@(-28593)`
- `$0110AE` — `cmpib #5,%fp@(-28593)`
- `$011124` — `addqb #1,%fp@(-28593)`
- `$01116C` — `moveb #5,%fp@(-28593)`

**`$FF1050`** — 6 unique annotated sites

- `$010A18` — `moveb #-1,%fp@(-28592)`
- `$011C58` — `cmpb %fp@(-28592),%d0`
- `$011C7E` — `moveb %d0,%fp@(-28592)`
- `$011D00` — `moveb %fp@(-28592),%d2`
- `$012A72` — `moveb %fp@(-28592),%d0`
- `$01C4D4` — `tstb %fp@(-28592)`

**`$FF1051`** — 9 unique annotated sites

- `$010A1E` — `clrb %fp@(-28591)`
- `$010B9E` — `clrb %fp@(-28591)`
- `$011C14` — `moveb %pc@(0x11c1c,%d0:w),%fp@(-28591)`
- `$011C50` — `moveb %fp@(-28591),%d0`
- `$011C70` — `moveb #-1,%fp@(-28591)`
- `$011CD4` — `moveb #-1,%fp@(-28591)`
- `$011CDC` — `cmpib #-1,%fp@(-28591)`
- `$012A78` — `cmpib #-1,%fp@(-28591)`
- `$012A80` — `cmpb %fp@(-28591),%d0`

**`$FF1052`** — 4 unique annotated sites

- `$0013DA` — `lea %fp@(-28590),%a0`
- `$0019C2` — `lea %fp@(-28590),%a0`
- `$0108DA` — `lea %fp@(-28590),%a1`
- `$0111B8` — `lea %fp@(-28590),%a1`

**`$FF1058`** — 19 unique annotated sites

- `$010A22` — `movew #32,%fp@(-28584)`
- `$011C5E` — `addqw #8,%fp@(-28584)`
- `$011C62` — `cmpiw #32,%fp@(-28584)`
- `$011C6A` — `movew #32,%fp@(-28584)`
- `$011CE4` — `tstw %fp@(-28584)`
- `$011CEA` — `subqw #8,%fp@(-28584)`
- `$011CEE` — `movew %fp@(-28584),%d0`
- `$011F74` — `subw %fp@(-28584),%d0`
- `$011F7A` — `addw %fp@(-28584),%d0`
- `$012BB2` — `tstw %fp@(-28584)`
- `$012BFE` — `tstw %fp@(-28584)`
- `$012D06` — `tstw %fp@(-28584)`
- `$012E82` — `tstw %fp@(-28584)`
- `$012EAC` — `tstw %fp@(-28584)`
- `$012F62` — `tstw %fp@(-28584)`
- `$012FFA` — `tstw %fp@(-28584)`
- `$01302A` — `tstw %fp@(-28584)`
- `$01303C` — `tstw %fp@(-28584)`
- `$0130DE` — `tstw %fp@(-28584)`

**`$FF105A`** — 73 unique annotated sites

- `$010A28` — `clrw %fp@(-28582)`
- `$011C46` — `tstw %fp@(-28582)`
- `$011D52` — `movew %fp@(-28582),%d3`
- `$011D7E` — `addqw #1,%fp@(-28582)`
- `$011D82` — `cmpiw #6,%fp@(-28582)`
- `$011D8A` — `clrw %fp@(-28582)`
- `$011DB0` — `cmpiw #4,%fp@(-28582)`
- `$011F3C` — `movew %fp@(-28582),%d3`
- `$011FAC` — `addqw #1,%fp@(-28582)`
- `$011FD8` — `clrw %fp@(-28582)`
- `$011FF4` — `cmpiw #4,%fp@(-28582)`
- `$011FFC` — `clrw %fp@(-28582)`
- `$012052` — `cmpiw #3,%fp@(-28582)`
- `$012266` — `movew %fp@(-28582),%d3`
- `$012274` — `addqw #1,%fp@(-28582)`
- `$012278` — `cmpiw #5,%fp@(-28582)`
- `$012280` — `clrw %fp@(-28582)`
- `$0122A2` — `movew %fp@(-28582),%d2`
- `$0122FA` — `movew %fp@(-28582),%d3`
- `$012308` — `addqw #1,%fp@(-28582)`
- `$01230C` — `cmpiw #5,%fp@(-28582)`
- `$012314` — `clrw %fp@(-28582)`
- `$012336` — `cmpiw #2,%fp@(-28582)`
- `$01236E` — `movew %fp@(-28582),%d3`
- `$01237C` — `addqw #1,%fp@(-28582)`
- `$012380` — `cmpiw #5,%fp@(-28582)`
- `$012388` — `clrw %fp@(-28582)`
- `$01238C` — `tstw %fp@(-28582)`
- `$012392` — `cmpiw #4,%fp@(-28582)`
- `$0123D8` — `cmpiw #2,%fp@(-28582)`
- `$012410` — `movew %fp@(-28582),%d3`
- `$01241E` — `addqw #1,%fp@(-28582)`
- `$012422` — `cmpiw #5,%fp@(-28582)`
- `$01242A` — `clrw %fp@(-28582)`
- `$01244C` — `cmpiw #2,%fp@(-28582)`
- `$01248C` — `movew %fp@(-28582),%d3`
- `$0124A0` — `addqw #1,%fp@(-28582)`
- `$0124A8` — `cmpiw #3,%fp@(-28582)`
- `$01251A` — `cmpiw #3,%fp@(-28582)`
- `$012522` — `movew #1,%fp@(-28582)`
- `$0125DA` — `cmpiw #5,%fp@(-28582)`
- `$0125E2` — `clrw %fp@(-28582)`
- `$012608` — `cmpiw #2,%fp@(-28582)`
- `$01269C` — `movew %fp@(-28582),%d3`
- `$0126AC` — `addqw #1,%fp@(-28582)`
- `$0126B0` — `cmpiw #5,%fp@(-28582)`
- `$0126B8` — `clrw %fp@(-28582)`
- `$0126DA` — `cmpiw #2,%fp@(-28582)`
- `$012836` — `movew %fp@(-28582),%d7`
- `$01283E` — `movew %fp@(-28582),%d3`
- `$01284C` — `addqw #1,%fp@(-28582)`
- `$012850` — `cmpiw #5,%fp@(-28582)`
- `$012858` — `clrw %fp@(-28582)`
- `$0128BC` — `movew #3,%fp@(-28582)`
- `$0128F8` — `movew #4,%fp@(-28582)`
- `$012BAC` — `tstw %fp@(-28582)`
- `$012BD0` — `movew #1,%fp@(-28582)`
- `$012CFE` — `tstw %fp@(-28582)`
- `$012D18` — `movew #1,%fp@(-28582)`
- `$012E7C` — `tstw %fp@(-28582)`
- `$012EA0` — `movew #1,%fp@(-28582)`
- `$012ECC` — `movew #1,%fp@(-28582)`
- `$012F82` — `movew #1,%fp@(-28582)`
- `$012FF4` — `tstw %fp@(-28582)`
- `$013018` — `movew #1,%fp@(-28582)`
- `$013024` — `tstw %fp@(-28582)`
- `$013030` — `movew #1,%fp@(-28582)`
- `$01305C` — `movew #1,%fp@(-28582)`
- `$0130FE` — `movew #1,%fp@(-28582)`
- `$01C4DA` — `cmpiw #2,%fp@(-28582)`
- `$01C4E8` — `tstw %fp@(-28582)`
- `$01C4EE` — `cmpiw #4,%fp@(-28582)`
- `$01C518` — `cmpiw #2,%fp@(-28582)`

**`$FF105B`** — 2 unique annotated sites

- `$0122CC` — `btst #0,%fp@(-28581)`
- `$0122D8` — `btst #1,%fp@(-28581)`

**`$FF105C`** — 5 unique annotated sites

- `$011FB0` — `cmpiw #2,%fp@(-28580)`
- `$012004` — `movew %fp@(-28580),%d2`
- `$01202E` — `cmpiw #4,%fp@(-28580)`
- `$012146` — `cmpiw #2,%fp@(-28580)`
- `$012BF8` — `movew %d2,%fp@(-28580)`

**`$FF105D`** — 1 unique annotated sites

- `$0120F8` — `btst #0,%fp@(-28579)`

**`$FF105E`** — 20 unique annotated sites

- `$001C38` — `cmpiw #-1,%fp@(-28578)`
- `$001D46` — `tstw %fp@(-28578)`
- `$0029EE` — `cmpiw #-1,%fp@(-28578)`
- `$00CE1A` — `tstw %fp@(-28578)`
- `$00D10E` — `tstw %fp@(-28578)`
- `$00D18A` — `tstw %fp@(-28578)`
- `$00EF0C` — `tstw %fp@(-28578)`
- `$00F05A` — `tstw %fp@(-28578)`
- `$0109EA` — `movew #-1,%fp@(-28578)`
- `$010BDE` — `movew %fp@(-28578),%d0`
- `$010BF6` — `movew %fp@(-28578),%d0`
- `$010CB6` — `movew #-1,%fp@(-28578)`
- `$010CC0` — `movew %d7,%fp@(-28578)`
- `$0111C8` — `tstw %fp@(-28578)`
- `$0111CE` — `movew %d7,%fp@(-28578)`
- `$01318C` — `tstw %fp@(-28578)`
- `$013196` — `tstw %fp@(-28578)`
- `$057366` — `clrw %fp@(-28578)`
- `$057436` — `clrw %fp@(-28578)`
- `$057528` — `clrw %fp@(-28578)`

**`$FF1060`** — 17 unique annotated sites

- `$001D56` — `tstw %fp@(-28576)`
- `$00CE20` — `tstw %fp@(-28576)`
- `$00D114` — `tstw %fp@(-28576)`
- `$00D190` — `tstw %fp@(-28576)`
- `$00EF12` — `tstw %fp@(-28576)`
- `$00F060` — `tstw %fp@(-28576)`
- `$0109F0` — `movew #-1,%fp@(-28576)`
- `$010CCC` — `movew %fp@(-28576),%d0`
- `$010CE4` — `movew %fp@(-28576),%d0`
- `$010DA4` — `movew #-1,%fp@(-28576)`
- `$010DBA` — `movew %d7,%fp@(-28576)`
- `$0111DE` — `tstw %fp@(-28576)`
- `$0111E4` — `movew %d7,%fp@(-28576)`
- `$01319C` — `tstw %fp@(-28576)`
- `$05736A` — `clrw %fp@(-28576)`
- `$05743A` — `clrw %fp@(-28576)`
- `$05752C` — `clrw %fp@(-28576)`

**`$FF1062`** — 9 unique annotated sites

- `$00E868` — `tstw %fp@(-28574)`
- `$0109F6` — `movew #-1,%fp@(-28574)`
- `$010DC6` — `movew %fp@(-28574),%d0`
- `$010DDE` — `movew %fp@(-28574),%d0`
- `$010E9E` — `movew #-1,%fp@(-28574)`
- `$010EA6` — `movew %d7,%fp@(-28574)`
- `$0111F4` — `tstw %fp@(-28574)`
- `$0111FA` — `movew %d7,%fp@(-28574)`
- `$0131DC` — `tstw %fp@(-28574)`

**`$FF1064`** — 13 unique annotated sites

- `$00D7E2` — `movew %fp@(-28572),%sp@-`
- `$00D7E6` — `movew #-1,%fp@(-28572)`
- `$00D7EE` — `movew %sp@+,%fp@(-28572)`
- `$00D83A` — `tstw %fp@(-28572)`
- `$00D876` — `tstw %fp@(-28572)`
- `$00D8E8` — `tstw %fp@(-28572)`
- `$0109FC` — `movew #-1,%fp@(-28572)`
- `$010EB2` — `movew %fp@(-28572),%d0`
- `$010ECA` — `movew %fp@(-28572),%d0`
- `$010F8A` — `movew #-1,%fp@(-28572)`
- `$010F92` — `movew %d7,%fp@(-28572)`
- `$011204` — `tstw %fp@(-28572)`
- `$01120A` — `movew %d7,%fp@(-28572)`

**`$FF1066`** — 9 unique annotated sites

- `$00D7DC` — `tstw %fp@(-28570)`
- `$00E682` — `tstw %fp@(-28570)`
- `$010A02` — `movew #-1,%fp@(-28570)`
- `$010F9E` — `movew %fp@(-28570),%d0`
- `$010FB6` — `movew %fp@(-28570),%d0`
- `$011076` — `movew #-1,%fp@(-28570)`
- `$01107E` — `movew %d7,%fp@(-28570)`
- `$011214` — `tstw %fp@(-28570)`
- `$01121A` — `movew %d7,%fp@(-28570)`

