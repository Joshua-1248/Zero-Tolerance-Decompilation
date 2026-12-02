# Current checkpoint: RE #19 R565

See `R565_BZT_ENEMY_RENDER_MOTION_STATUS.md` and `verification/r565/` for exact scope and tests. The mixed actor renderer supports the two reconstructed wall-enemy sprite banks; live enemy spawning/AI remain guarded.

# Current checkpoint: RE #19 R564

See `R564_BZT_ENEMY_SPRITE_STATUS.md` and `verification/r564/` for exact scope and tests. Live July BZT remains experimental; newly reconstructed enemy sprite draws are detached from the live actor scheduler.

# Current checkpoint: RE #19 R562

See `R562_BZT_WALL_AND_CHECKPOINT_STATUS.md` and `verification/r562/` for exact scope and tests. Live July BZT remains experimental.

# RE #19 R560: BZT global quickload and checkpoint recovery

See `R560_BZT_GLOBAL_QUICKLOAD_STATUS.md`. Fresh GCC and Clang executable links, verified July prototype restore paths, no ROMs.

# RE #19 R559: BZT shared grants, scanner toggle and quicksave/quickload

See `R559_BZT_SHARED_INVENTORY_SAVE_STATUS.md`. Fresh GCC and Clang executables, verified July prototype paths, no ROMs.

# RE #19 R558: BZT shared visual enhancements and No-Clipping

See `R558_BZT_SHARED_VISUAL_CHEATS_STATUS.md` for verified additions and remaining limitations. Fresh GCC and Clang executables included. No ROMs included.

# RE #19 R557: BZT shared presentation and host settings

See `R557_BZT_SHARED_PRESENTATION_STATUS.md` for verified additions and remaining limitations. Fresh GCC and Clang executables included. No ROMs included.

# RE #19 R556 — rapid ordinary BZT BULIGUN firing

Validated impact-only actor pools now permit overlapping shots. Both compiler builds pass rapid and separated firing tests. Real enemy targeting and special-wall activation remain guarded. See `R556_BZT_RAPID_FIRE_STATUS.md`.

---

# RE #19 R555 — live ordinary BZT BULIGUN impacts

Complete dual-compiler release incorporating R553/R554. See `R555_BZT_LIVE_SHOTS_STATUS.md` for verified behavior, remaining guards and reproducible builds. The July prototype now fires ordinary separated shots with impact creation, rendering and expiration. Special-wall mutation and active-actor targeting remain guarded.

---

# RE #19 R552 — BZT impact-actor foundation

Shared native retail allocator and impact update adapters are tested against the July actor layout and detached real starting states. Live wall-impact firing remains guarded pending the actor renderer and special-wall callbacks. See `R552_BZT_IMPACT_ACTOR_STATUS.md`.

# RE #19 R551 — BZT item events and camera-cell rendering

July BZT now collects ordinary supported equipment using the shared retail inventory model, including the BULIGUN pickups that previously stopped mixed walk/turn routes. Full-ammo and full-inventory paths preserve the item and no longer stop at the camera-cell guard in the tested fixtures. See `R551_BZT_PICKUPS_STATUS.md`.

# RE #19 R550 — BZT diagonal-wall freeze and X11 presentation fix

July BZT now renders diagonal wall faces and camera-cell diagonal ray branches. The X11 presenter no longer blacks out the window before frame upload and uses a persistent full-window staging image. Quick Kick animation is available via the existing shared Modern-control enhancement; contact with active actors remains unfinished. Item events, combat, additional wall paths and June gameplay remain guarded. See `R550_BZT_RENDER_PRESENTATION_STATUS.md`.

# RE #19 R549 — BZT Modern controls

Shared Modern bindings, movement, responsive movement, quick turn and previous inventory selection. See `R549_BZT_MODERN_CONTROLS_STATUS.md`.

# RE #19 R548 — July BZT turning freeze fix

Special wall metadata, exposed corner faces, projected tile sprites and empty spans are now handled in the tested starting room. All five characters pass 200 ticks in each turning direction on GCC and Clang. Enemy spawning and active combat remain incomplete. See `R548_BZT_TURNING_RENDERER_STATUS.md`.

# RE #19 R547 — July BZT side attacks and ammunition fidelity

Both side-swing directions and the original ammunition equality/depletion rule are verified. Type 8 recoil and clear-world activation are implemented and fixture-tested, but original starting shots still stop at impact allocation $141EC. See `R547_BZT_WEAPON_CONTROLS_STATUS.md`.

# RE #19 R546 — July BZT weapon activation and HUD

Bounded unarmed and kind-12 activation paths, original ammo debit, shared HUD digit and low-ammo message routines, and depletion are integrated and ROM-backed tested on GCC and Clang. Active hit/projectile paths and full-screen automap remain incomplete. See `R546_BZT_WEAPON_HUD_STATUS.md`.

# RE #19 R545 — July BZT controls and HUD

Inventory cycling, ordinary jump/crouch rendering, weapon switching and periodic equipment debit now run natively in the July prototype. All five characters pass 1,435 combined control/stance ticks per compiler. Firing, map-mode switching, special paths, June gameplay and BZT live multiplayer remain incomplete. See `R545_BZT_CONTROLS_HUD_STATUS.md`.

# RE #19 R544 — recurring July gameplay

The July prototype now runs repeated supported region-zero gameplay ticks, including movement, background scrolling and idle weapon animation. Both compilers pass 64 consecutive ticks per character. Sustained X11 input can still reach an unsupported renderer boundary at `$8B50`; combat, actors, June gameplay and live BZT multiplayer remain incomplete. See `R544_BZT_RECURRING_GAMEPLAY_STATUS.md`.

# RE #19 R543 — first bounded BZT gameplay-loop return

The July prototype now completes its first ordinary native gameplay iteration through HUD, bob restore, empty events and sprite/DMA finalization to `$13E0`. Both prototypes retain the shared F12 and multiplayer setup. Continuous gameplay and prototype live multiplayer remain unavailable. See `R543_BZT_FIRST_LOOP_STATUS.md`.

# RE #19 R542 — shared F12 and multiplayer setup

Retail and both BZT prototypes now share the host configuration loader, F12 lifecycle, original keyboard mapping and multiplayer setup editor. Prototype live matches remain guarded until their gameplay backends are ready. See `R542_SHARED_HOST_STATUS.md`.

# RE #19 R541 — first live BZT view and automap

Recovered the newer R540 baseline; advances the July prototype from `$1744` through the shared wall renderer, original second-half DMA wait, and automap to `$1750` for 45 of 55 tested inputs. BZT is not yet playable. See `R541_BZT_LIVE_VIEW_STATUS.md`.

# RE #18 R533 — shared automap rendering

July BZT writes the original 10×10 automap through shared retail VDP helpers and reaches `$F520`. The player/actor marker calls, complete gameplay execution and audible BZT sound remain outstanding. See `R533_SHARED_ENGINE_STATUS.md`.

# RE #18 R532 — shared automap cell and marker setup

July BZT cold-start advances to `$F3DC` through the original local/persistent cell selection and no-op event paths. Shared retail routines are reused; actual automap drawing and nontrivial event callbacks remain outstanding. See `R532_SHARED_ENGINE_STATUS.md`.

# RE #18 R531 — shared automap centre and Underground reconnaissance

July BZT advances from `$139A` through the shared centre clamp to `$F35A`. Underground was inspected read-only; no integration or separate engine. See `R531_SHARED_ENGINE_STATUS.md`.

# RE #18 R530 — shared post-ray and camera wrapper

Shared implementation remains the highest priority. The July prototype completes its initial empty-actor rendering call and returns to `$139A`, with the corrected temporary camera sampling offset and full 10,240-byte wall raster. BZT-specific code remains in `src/bzt/`. BZT is not playable. See `R530_SHARED_ENGINE_STATUS.md`.

# RE #18 R529 — shared cardinal scan and complete cold-start wall raster

Shared implementation remains the highest priority. The July prototype returns from all 129 rays, populating all 128 depth columns and the 10,240-byte initial wall raster. This is not yet a displayed gameplay frame. BZT-specific production source is confined to `src/bzt/`. See `R529_SHARED_ENGINE_STATUS.md` for details.

# RE #18 R528 — shared ray return and live BZT continuation

Shared implementation remains the highest priority. BZT-specific production source belongs in `src/bzt/`. The July prototype now returns from 64 rays, populating 86 of 128 depth columns before reaching the unsupported cardinal path. See `R528_SHARED_ENGINE_STATUS.md` for the exact scope and validation.

# RE #18 R527 — shared ray enumeration primitives

Shared implementation remains the highest priority. BZT-specific production source belongs in `src/bzt/`. See `R527_SHARED_ENGINE_STATUS.md` for the scope, verification and remaining full-loop integration.

# RE #18 R526 — shared clipping and renderer mode decision

Shared implementation remains the highest priority. All new BZT-specific production code belongs in `src/bzt/`. See `R526_SHARED_ENGINE_STATUS.md` for changes, verification, limitations, and the next shared ray-loop target.

# RE #18 R525 — BZT source layout and shared backdrop resampling

Shared implementation is always the highest priority. All new BZT-specific production source belongs in `src/bzt/`; shared gameplay, rendering, audio and multiplayer logic remains in the common engine. Do not create parallel pipelines. See `R525_SHARED_ENGINE_STATUS.md`.

# RE #18 R523 — shared wall-span setup

Shared implementation takes precedence over feature expansion. Retail and BZT now share normal texture/raster pointer setup and span interpolation, in addition to the R520–R522 common renderer routines. See `R523_SHARED_ENGINE_STATUS.md`. BZT remains at `$D756` and is not playable.

# RE #18 R522 — shared wall-span advancement

Shared implementation takes precedence over feature expansion. Retail and BZT now reuse one native wall-span advancement tail, including depth, texture record carries and interleave lane progression. See `R522_SHARED_ENGINE_STATUS.md`. BZT remains at `$D756` and is not playable.

# RE #18 R521 — shared normal wall callbacks

Shared implementation takes precedence over feature expansion. BZT now invokes the existing retail normal wall-column callbacks; 170 identical retail gameplay/presentation C bodies are maintained once. Both ROMs verified against the shared implementation. BZT remains at `$D756`, with frontend/frame dispatch and remaining renderer still to consolidate. See `R521_SHARED_ENGINE_STATUS.md` and `verification/r521/`.

# RE #18 R520 — shared engine consolidation

Shared implementation is the highest priority. Retail and BZT now share 32 leaf routine bodies, five interior entries, controller/RNG functions and the original wall projection block. The remaining separate frontend and gameplay/render dispatch must be consolidated, not expanded. BZT still stops at `$D756` and is not playable. See `R520_SHARED_ENGINE_STATUS.md` and `verification/r520/`.

# RE #18 R519 — BZT projection and first native wall raster

July BZT cold path reaches `$D756` after the first 44-column ordinary wall span; original raster bytes and depth buffer are populated, but full viewport/game loop and display remain unfinished. See `START_HERE_R519.md`, `R519_STATUS.md`, and `verification/r519/`. Retail R518 multiplayer changes retained.

# RE #18 R518 — BZT ray traversal, bot melee and ammo goals, multiplayer death camera

BZT July cold path reaches `$D276`; original retail grid leaves reused. Retail bots use native fist projection, non-Tony ammo stockpile goals and original death-camera height motion in multiplayer. See `START_HERE_R518.md` and `R518_STATUS.md`. BZT not yet playable.

# RE #18 R516 — July BZT starting equipment and graphics setup

Native cold starts for all five BZT characters now reach `$2B6A` inside the original gameplay graphics initializer. R515 retail enhancements preserved. See `START_HERE_R516.md` and `R516_STATUS.md`. BZT is not yet playable.

# RE #18 R515 — quick turn, in-game audio options and bot improvements

Playable retail path: smooth 180-degree turns with Smooth Presentation, F12 Options for original Music/Voice flags, route-aware bot goals and close-range fists with direct-yaw aiming. Fresh GCC/Clang executables. BZT remains at R514. See `START_HERE_R515.md` and `R515_STATUS.md`.

# RE #18 R514 — Beyond native window relocation and cold campaign setup

July prototype cold single-player now reaches `$1362`, before starting equipment. All 33 floor windows and persistent-map addressing tested, both binaries fresh. See `START_HERE_R514.md` and `R514_STATUS.md`. BZT is not playable; audio remains silent. Underground untouched.

# RE #18 R513 — Beyond native character selection and cold campaign initialization

July prototype Options and character selection now run natively; cold single-player path reaches the BZT floor initialization boundary at $973C4. Fresh GCC/Clang binaries; no ROM. See `START_HERE_R513.md` and `R513_STATUS.md`. Audio is silent and gameplay remains unfinished.

# RE #18 R511 — Beyond rendering helper backport

17 source-backed leaf routines added; prototype byte checks required before execution. The live Beyond menu still stops at Start/Options. See `START_HERE_R511.md`, `R511_STATUS.md` and `verification/r511/`.

# RE #17 R510 — Beyond live native main menu

Both freshly built GCC and Clang executables included. Beyond campaign selection now launches original ROM-derived menu artwork and native cursor/selection logic, through a separate host-driven development runtime. Start/Options stop at original confirmation boundaries; gameplay remains outstanding. See `START_HERE_R510.md`, `R510_STATUS.md` and `verification/r510/`. ROMs excluded.

# RE #17 R509 — Beyond native palette and menu routines

Both freshly built GCC and Clang executables included. See `START_HERE_R509.md`, `R509_STATUS.md` and `verification/r509/`. Native palette fades, menu text, cursor and input routines reconstructed in both Beyond profiles; the actual selector remains diagnostic-only. ROMs excluded.

# RE #17 R508 — Beyond native sound dispatch and menu graphics

Both freshly relinked GCC and Clang executables included. See `START_HERE_R508.md`, `R508_STATUS.md`, and `verification/r508/`. Both Beyond prototypes have native sound dispatch and original initial menu graphics preparation through palette staging. The interactive frontend and gameplay remain outstanding; ROMs excluded.

# RE #17 R507 — Beyond native sound initialization

Both freshly relinked GCC and Clang executables included. See `START_HERE_R507.md`, `R507_STATUS.md`, and `verification/r507/`. The combined native post-reset path now reaches Beyond’s frontend entry boundary; the original title and gameplay remain outstanding. ROMs excluded.

# RE #17 R504 — independent character pools, private death/selection, random bots and saved window size

Both GCC and Clang executables freshly relinked. See `START_HERE_R504.md`, `R504_STATUS.md` and `verification/r504/`. Random is selectable in the bot character selector; Deathmatch human character selection and Random-bot reroll are separate options. Original/generated source untouched; full natural campaign parity remains unverified. ROM excluded.

# RE #17 R503 — native final boss first-defeat recovery on unoccupied floors

Freshly relinked GCC and Clang executables included. See `START_HERE_R503.md`, `R503_STATUS.md` and `verification/r503/`. First Sub-Basement boss defeat and 25-tick recovery now advance on unoccupied floors; original terminal death progression retained. Full natural campaign parity remains unverified. ROM excluded.

# RE #17 R502 — native boss progression on unoccupied floors

Fresh GCC and Clang executables included. See `START_HERE_R502.md`, `R502_STATUS.md` and `verification/r502/`. All three native boss transition paths tested through direct native damage callbacks and complete checkpoint/ending sequences. Original source unchanged; full natural campaign parity remains unverified. ROM excluded.

# RE #17 R501 — visible native multiplayer checkpoints

Fresh GCC and Clang executables included. See `START_HERE_R501.md`, `R501_STATUS.md` and `verification/r501/`. Both intermediate campaign transitions now display the original native checkpoint and wait for human acknowledgement. The existing multiplayer session and inventories survive the handoff. Full campaign parity remains unverified. ROM excluded.

# RE #17 R500 — native multiplayer radio speech

Fresh GCC and Clang executables included. See `START_HERE_R500.md`, `R500_STATUS.md` and `verification/r500/`. Original radio speech, per-participant timing and priority interruption restored. Full campaign parity remains unfinished. ROM excluded.

# RE #17 R499 — native environmental fire contact

Fresh GCC and Clang executables included. See `START_HERE_R499.md`, `R499_STATUS.md` and `verification/r499/`. Native fire-contact injury, fire-protection depletion and lethal contact succession now operate in multiplayer. Full campaign parity remains unfinished. ROM excluded.

# RE #17 R498 — native co-op character succession

Fresh GCC and Clang executables included. See `START_HERE_R498.md`, `R498_STATUS.md` and `verification/r498/`. Native succession, shared reserve roster and inventory inheritance now operate in co-op. Full campaign parity remains unfinished. ROM excluded.

# RE #17 R497 — native co-op team defeat

Freshly relinked GCC and Clang executables included. See `START_HERE_R497.md`, `R497_STATUS.md` and `verification/r497/`. The original game-over sequence now closes a fully defeated co-op team; character succession remains outstanding. ROM excluded.

# RE #17 R496 — native multiplayer campaign completion

Freshly relinked GCC and Clang executables included. See `START_HERE_R496.md`, `R496_STATUS.md` and `verification/r496/`. Original ending tested in directed co-op cases; full campaign parity remains unfinished. ROM excluded.

# RE #17 R495 — native co-op region transitions

Freshly relinked GCC and Clang executables included. See `START_HERE_R495.md`, `R495_STATUS.md` and `verification/r495/`. Both next-region advances tested with directed triggers; full campaign parity remains unfinished. ROM excluded.

# RE #17 R494 — multiplayer gameplay parity sweep

Fresh GCC and Clang executables included. See `START_HERE_R494.md`, `R494_STATUS.md` and `verification/r494/`. Original ROM excluded. Full co-op campaign completion remains unfinished.

# RE #17 R493 — single-player rendering snapshot consistency

Fresh GCC and Clang executables included. See `START_HERE_R493.md`, `R493_STATUS.md` and `verification/r493/`. Original ROM excluded.

# RE #17 R491 — single-player damage flash and Remove Checkerboarding compatibility

Fresh GCC and Clang executables included. See `START_HERE_R491.md`, `R491_STATUS.md` and `verification/r491/`. Original ROM excluded.

# RE #17 R490 — multiplayer damage flash and Remove Checkerboarding compatibility

Fresh GCC and Clang executables included. See `START_HERE_R490.md`, `R490_STATUS.md` and `verification/r490/`. Original ROM excluded.

# RE #17 R489 — multiplayer HD HUD flash coverage

Fresh GCC and Clang executables included. See `START_HERE_R489.md`, `R489_STATUS.md` and `verification/r489/`. Original ROM excluded.

# RE #17 R488 — death presentation and Spycam regression

Fresh GCC and Clang executables included. See `START_HERE_R488.md`, `R488_STATUS.md` and `verification/r488/`. Original ROM excluded.

# RE #17 R487 — multiplayer inventory cycling and damage/death feedback

Fresh GCC and Clang executables included. See `START_HERE_R487.md`, `R487_STATUS.md` and `verification/r487/`. Original ROM excluded.

# RE #17 R486 — Modern multiplayer weapon selection arbitration

Fresh GCC and Clang executables included. See `START_HERE_R486.md`, `R486_STATUS.md` and `verification/r486/`. Original ROM excluded.

# RE #17 R485 — Modern multiplayer short jump buffering

Fresh GCC and Clang executables included. See `START_HERE_R485.md`, `R485_STATUS.md` and `verification/r485/`. Original ROM excluded.

# RE #17 R484 — committed analog/digital turn ownership

Fresh GCC and Clang executables included. See `START_HERE_R484.md`, `R484_STATUS.md` and `verification/r484/`. Original ROM excluded.

# RE #17 R483 — multiplayer analog turning release fix

Fresh GCC and Clang executables included. See `START_HERE_R483.md`, `R483_STATUS.md` and `verification/r483/`. Original ROM excluded.

# RE #17 R482 — native-lane wall texel reuse

Fresh GCC and Clang executables included. See `START_HERE_R482.md`, `R482_STATUS.md` and `verification/r482/`. Original ROM excluded.

# RE #17 R481 — parallel wall rendering within a single multiplayer viewport

Fresh GCC and Clang executables included. See `START_HERE_R481.md`, `R481_STATUS.md` and `verification/r481/`. Original ROM excluded.

# RE #16 R465 — native NPC-owned cross-floor patrol alerts

Fresh GCC and Clang executables included. See `START_HERE_R465.md`, `R465_STATUS.md` and `verification/r465/`. Original ROM excluded; live region transitions and full engine unification remain unfinished.

# RE #16 R447 — committed native actor transition journal

Fresh GCC and Clang executables included. See `START_HERE_R447.md`, `R447_STATUS.md` and `verification/r447/`. Original ROM excluded; live region transitions and full engine unification remain unfinished.

# RE #15 R438 — ground-contact ordering

Fresh GCC and Clang executables included. See `START_HERE_R438.md`, `R438_STATUS.md` and `verification/r438/`. Original ROM excluded; unified coordinator remains unfinished.

# RE #15 R436 — native off-floor explosions and audio priority

Fresh GCC and Clang executables included. See `START_HERE_R436.md`, `R436_STATUS.md` and `verification/r436/`. Original ROM excluded; unified coordinator remains unfinished.

# RE #15 R434 — native actor-triggered High-Rise effects

Fresh GCC and Clang executables included. See `START_HERE_R434.md`, `R434_STATUS.md` and `verification/r434/`. Original ROM excluded; unified coordinator and full actor scheduling remain unfinished.

# RE #15 R433 — native active High-Rise effects

Fresh GCC and Clang executables included. See `START_HERE_R433.md`, `R433_STATUS.md` and `verification/r433/`. Original ROM excluded; unified coordinator remains unfinished.

# RE #15 R432 — ordinary native High-Rise sprite tail

Fresh GCC and Clang executables included. See `START_HERE_R432.md`, `R432_STATUS.md` and `verification/r432/` for scope and limitations.

---

# RE #15 R431 — Native ECE2 sprite and weapon prefix

Fresh GCC and Clang executables included. See `START_HERE_R431.md`, `R431_STATUS.md` and `verification/r431/` for scope and limitations.

---

# RE #15 R430 — Native inventory sprite timing

Fresh GCC and Clang executables included. See `START_HERE_R430.md`, `R430_STATUS.md` and `verification/r430/` for scope and limitations.

---

# RE #15 R429 — Native Deathmatch target selection

Fresh GCC and Clang executables included. See `START_HERE_R429.md`, `R429_STATUS.md` and `verification/r429/` for verification and limitations.

# RE #15 R428 — Native weapon world effects

Fresh GCC and Clang executables included. See `START_HERE_R428.md`, `R428_STATUS.md` and `verification/r428/` for scope, tests and unresolved architecture.

# RE #15 R427 — Original weapon geometry depth

Fresh GCC and Clang executables included. See `START_HERE_R427.md`, `R427_STATUS.md` and `verification/r427/` for scope, tests and unresolved architecture.

---

# RE #15 R421 — native engine stage migration

Fresh GCC and Clang executables included. Read `START_HERE_R421.md` and `R421_STATUS.md` for scope and unresolved architecture work.

---

# RE #15 R420 — Shared state, event journal and native inventory sweep

Fresh GCC and Clang executables. See `START_HERE_R420.md` and `R420_STATUS.md`.

---

# RE #15 R419 — Native floor metatextures and independent radar

Fresh GCC and Clang executables included. See `START_HERE_R419.md` and `R419_STATUS.md` for details.

---

# RE #15 R418 — Shared texture animation and rendering phase

Fresh GCC and Clang executables included. See `START_HERE_R418.md` and `R418_STATUS.md` for details.

# RE #15 R417 — Native multiplayer spawn geometry

Fresh GCC and Clang Linux executables included. Underground startup fixed; see `START_HERE_R417.md` and `R417_STATUS.md` for verification and limitations.

# RE #15 R416 — Shared dynamic door lifecycle

Fresh GCC and Clang Linux executables included. See `START_HERE_R416.md` and `R416_STATUS.md` for tests and unresolved multiplayer engine parity.

# RE #15 R414 — Live elevator retargeting

Fresh integrated GCC and Clang Linux executables included. See `START_HERE_R414.md` and `R414_STATUS.md`.

# RE #15 R408 — Stateful bot navigation

Per-bot waypoint centering, temporary blocked-route avoidance and retry. See `R408_STATUS.md` for source-only verification and remaining door/retail limitations.

# RE #15 R407 — Spycam arrow bindings

Spy Next/Previous accepts all four arrow keys. During a match, assigned arrows take priority over movement while Spycam is enabled; unbind them to restore movement. See `R407_STATUS.md` for source-only build and verification limits.

# RE #15 R406 — source-only bot goal correction

See `R406_STATUS.md`. R405 host executables are intentionally omitted; full native rebuild and retail gameplay validation are pending.

# R405 — Multiplayer timing, combat, split-screen, profiles, bot navigation and spawning

Launch `zt_pc` (GCC) or `zt_pc_clang` (Clang). Both executables use the existing game host and window for multiplayer. In a match, press F12; use Page Up/Page Down on the main settings, control editor, or Preferences page to select a local player. The control editor also has an Edit player row. Each player has a persistent control scheme, keyboard/Modern bindings, Original controller bindings, device choice, analog configuration, and pain-sound preference. Co-Op bots now follow reachable human teammates on the same floor; match starts and Deathmatch respawns use a shared connected-cell spawn policy. Co-op bots follow reachable human teammates on the same floor when idle; Deathmatch starts and respawns use separated reachable cells. See `R405_STATUS.md` for verification and remaining limitations.

# R397 — Native link sprites, ground pickups and live expanded inventory

Original system-link player art, shared ground receipts and optional 15-slot multiplayer inventory. See `R397_STATUS.md` for verification, launch instructions and remaining limitations.

# R389 — experimental armed multiplayer and native viewport

Native weapon input (four kinds), PvP and autonomous bot combat connected to shared movement/combat; a real saved-level native split-screen viewport prototype and corrected DMA guard. GUI launch and complete multiplayer are not finished. Production executables remain R388. See `R389_STATUS.md` and `verification/r389/`.

# R388 — Whole-floor automap and shared movement/combat

Zoom the automap out one additional step to show all 32×32 cells of the current floor, with a fixed map origin and moving player marker. Both Linux production builds updated. The experimental coordinator now connects input, movement, shared tiles and combat; GUI match launch is still disabled. See `R388_STATUS.md` and `verification/r388/`.

# R370 — Extended menu and multiplayer foundation

Enable F12 > Enhancements > Extended Main Menu / Multiplayer for F2 setup entries at the retail title and Options screens. The setup persists Co-op/Deathmatch, level, local participants, character choices, bots, limits and spycam. The host coordinator, compositor and route primitives have isolated tests; multiplayer match launch is disabled until the real shared-world native gameplay adapter exists. See `R370_STATUS.md` and `verification/r370/`.

# R369 — Flamethrower Infinite Ammo

Protect the original flamethrower whole-unit and fractional fuel consumption under Infinite Ammo, independently of Infinite Item Usage. See `R369_STATUS.md`.

# R368 — Equipment toggle bindings

Modern Controls: L flashlight, N night vision, B Bio-Scanner, T selected item. All rebindable with keyboard/gamepad. Existing R367 equipment and cheat functions retained. See `R368_STATUS.md`.

# R367 — Equipment toggles and item cheats

New production build: F12 > Enhancements > Toggle Equipment (flashlight, night vision, Bio-Scanner); F12 > Cheats > Give All Weapons (extended inventory), Give Weapon (original inventory), Give Item, Infinite Item Usage. See `R367_STATUS.md` for usage, verification and limitations.

# R362 — Indirect transfer stack reserve and observed targets

Adds a host-only reserve check and recent transfer history at every verified computed JMP/JSR site, plus a test-only runtime target census. Existing R359/R360/R361 fixes retained. See `R362_STATUS.md` and `verification/r362/`.

# R361 — Native stack reserve and indirect control-flow audit

Adds a gameplay-worker timing-boundary stack sentinel and a retail-verified inventory of 179 computed JMP/JSR sites. See `R361_STATUS.md` and `verification/r361/`. Existing R359/R360 fixes retained.

# R360 — Window-Resolution 3D: elevators and spiral stairs

The original $D6A8 span clipper no longer discards surviving wall provenance. Actual upper/lower clip writes invalidate only their destination rows; the high-resolution edge pass respects those original openings. Tested across all 48 map slots, 432 traversal poses, and representative live inside/outside captures. See `R360_STATUS.md`.

# R359 — Full explicit-tail-flow stability sweep

All 20 remaining annotated tail-flow cyclic groups were consolidated (64 bodies, 72 transfers). The expanded static audit reports zero remaining annotated cyclic groups, not a complete dynamic-call proof. Both compiler builds pass direct-entry, stress, and retail-ROM lifecycle/soak regressions. See `R359_STATUS.md`.

# R358 — Bounded native memory transfer loops

VDP word-copy and longword-fill DBF loops no longer accumulate native host stack frames. Twenty explicit-tail-flow candidates remain. See `R358_STATUS.md`.

# R357 — Bounded native text and animation loops

Two further generated tail-flow groups no longer grow the host stack; 22 static candidates remain. Both GCC and Clang pass linked stress fixtures and retail-ROM lifecycle/soak parity. See `R357_STATUS.md`.

# R351 — Perfect-centered automap origin fast path

Exact centered matches bypass the remaining candidate searches. Original score and tie-breaking, all five zoom levels, visual fidelity and 30 Hz cadence are preserved. See `R351_STATUS.md`.

# R348 — Pixel-identical automap final scaling optimization

Expanded maps now reuse horizontal sample spans and identical output rows, with contiguous RGB32 row copies. R347 visual fidelity, five zoom levels and 30 Hz cadence are preserved. See `R348_STATUS.md`.

# R343 — Expanded Automap Markers

Modern Controls 20×20 zoom now includes original flag/floor-eligible actor markers and mode-eligible map-cell markers outside the native 10×10 view. Existing bindings, zoom steps and Original Controls unchanged. See `R343_STATUS.md`.

# R342 — Modern Controls: Automap Zoom

F12 > Modern Controls has Automap Zoom In (`=` / `+`) and Automap Zoom Out (`-`), with separate rebindable keyboard and gamepad slots. The yellow HUD map steps between 5×5, original 10×10 and expanded 20×20 cells. Original Controls are unchanged. Existing save format and key indices are retained. See `R342_STATUS.md` for verification and limits.

# R341 — X11 close-event validation

Unrelated or malformed X11 close messages are rejected. See `R341_STATUS.md`.

# R340 - Crash reporter console backpressure fix

The built-in supervisor no longer blocks when an external launcher stops reading its stderr pipe/socket. Recent stderr and the final flight recorder remain available in `zt_process_*.log` beside the executable. A dropped-console-byte counter documents best-effort forwarding. See `R340_STATUS.md`; run `make test-r340-console` for ROM-free regression tests.

# R339 - Instant closure crash diagnostics

Launch normally. The supervisor detects unexpected exits including status zero, retains recent stderr and every completed VBlank, and captures X11 failures. All reports remain beside the executable. See `R339_STATUS.md`.

# R338 - Live stall watchdog and richer crash diagnostics

Launch normally. The process log now captures periodic resource checkpoints, possible host stalls and resumed progress while the game is still running. All reports remain beside the executable. See `R338_STATUS.md`.

# R337 - Built-in crash reporting and flight recorder

Launch the game normally. Every log is created beside the executable; no Python launcher required. On a crash send the newest `zt_process_*.log`, `zt_session_*.log`, and any `zt_crash_*` from the same session. See `R337_STATUS.md`.

# Zero Tolerance RE #12 R328 — Return to Main Menu

Run `zt_pc` (GCC) or `zt_pc_clang` (Clang) using the unchanged retail ROM. Open F12, choose **Return to Main Menu...**, then choose **Return to Main Menu** on the confirmation screen. Cancel is the default; Esc returns to host settings. From the first F12 row, press Up twice to reach the new action. Keyboard and the existing gamepad host-menu navigation are supported. Confirmation ends the current runtime, without automatically saving or deleting any saved game. F9 (or the configured Quickload binding) remains available at the original main menu.

The native runtime is prepared at the original interactive menu, with startup splashes bypassed for this operation only. The current enhancement, preference, controls and audio configurations are kept. If preparation fails the current runtime remains active and the F12 menu shows a failure message. Normal startup and the original password system are unchanged. See `R328_STATUS.md`.

# RE #12 R315 — Responsive Movement

Optional standing movement acceleration and braking, default Off. F12 > Enhancements > Responsive Movement; applies immediately. Extended Inventory combined regression tests passed. See START_HERE_R315.md and R315_STATUS.md. Standard executable names unchanged.

# RE #12 R313 — Standard executable names and live inventory carousel regression

Run `zt_pc` (GCC) or `zt_pc_clang` (Clang). `make all` now builds the current inventory-enabled game under these exact names in `build/`. Extended Inventory is still optional, defaults Off, and takes effect at next launch. See `R313_STATUS.md` and `START_HERE_R313.md` for the verified scope. The R312 centered carousel and ammunition fixes remain unchanged. The historical notes below refer to older builds; their revision-suffixed executables are no longer shipped at the release root.

# RE #12 R311 experimental candidate

Read `START_HERE_R311.md` for the new playable candidate with optional Extended Inventory. Old R301 executables retained. See `R311_STATUS.md` for verification and password limitations.

# RE #11 R301 — Sprite-edge background restoration

Correct verified gradient background around transparent actors and preserve original signature ink during de-dithering. See `R301_STATUS.md`.

# RE #11 R300 — Immediate proportional analog turning

Modern Controls look-stick turning sets native current yaw speed directly, including immediate stop and reversal. Digital turning retains original acceleration. The deadzone and native maximum are unchanged. See `R300_STATUS.md`.

# RE #11 R299 — Expanded checkerboard reconstruction

Remove Checkerboarding now recognizes corroborated narrow and diagonally overlapping patterns on original VDP artwork, in addition to the R298 4x4 detector. Original source colors and rendering-layer checks are preserved. See `R299_STATUS.md`. The expanded inventory remains experimental.

# RE #11 R298 — Remove Checkerboarding

Optional F12 > Enhancements > Remove Checkerboarding replaces verified two-color alternating patterns with their midpoint before HD replacement artwork. Off by default; no blur filter. Expanded inventory is an isolated development model only, not enabled in the game. See `R298_STATUS.md`.

# RE #11 R297 — Centered Quick Kick behind equipped weapon

Independent Quick Kick centers the original boot artwork in the gameplay viewport and preserves visible native and HD weapon pixels in front of it. Existing settings, original unarmed directional attack and replacement PNGs are unchanged. See `R297_STATUS.md`.

# RE #11 R296 — Intro logos and original menu font

High-Resolution Textures → Title, logos and menu font controls the existing title artwork, complete stable SEGA/Accolade/Technopop logos, copyright page, 75-glyph original menu font and the Options cursor. Edit whole PNGs in `hi_res_textures/title/`; keep `reference/` untouched. Intro geometry animations and unrecognized layouts remain native. The font atlas has 15 columns × 5 rows of 8×16 glyphs, in original ROM order; arbitrary replacement dimensions are supported. See `R296_STATUS.md`.

# RE #11 R295 — Complete title soldier and main menu artwork

Five complete original title objects (soldier, animated light layer, cursor, START and OPTIONS) are replaceable under High-Resolution Textures → Title Screen. Edit the PNGs in `hi_res_textures/title/` and keep `reference/` untouched. The original scroll strip remains supported. See `R295_STATUS.md`.

# RE #11 R294 — Original Quick Kick damage parity

Validation revision: `make test-r294 ROM="/path/to/Zero Tolerance.bin"` checks the original kick and independent Quick Kick on identical controlled snapshots of original enemy records spawned by the retail game. No gameplay or artwork changes from R293. See `R294_STATUS.md`.

# RE #11 R293 — HD original Quick Kick

Independent Quick Kick now uses the existing full boot replacement assets (`unarmed_punch.png`, `unarmed_punch_transition.png` in `hi_res_textures/hud/whole/weapons_full/`) when First-Person Weapon Sprites is enabled. The original reference, ROM bank, sprite shape and current palette must agree. Missing or invalid artwork falls back to the original boot. No weapon state, animation timing, damage or sound code changed from R292.

# RE #11 R292 — Original Quick Kick

Modern Controls Quick Kick (default V, configurable keyboard/gamepad) uses the original Down+Attack unarmed kicking animation from ROM $16C038 and descriptors $121B2–$121C9, with the original unarmed contact routine. The equipped weapon remains selected and its VRAM bank is not overwritten. The original boot is clipped to the 256×80 gameplay viewport. The legacy filenames `unarmed_punch.png` and `unarmed_punch_transition.png` in the full weapon asset pack actually contain the original kick sprites. These names remain for compatibility. See `R292_STATUS.md`.

# RE #11 R290 — Native gradient smoothing and Modern Controls

Smooth Floor/Ceiling Gradients is a standalone presentation enhancement. It interpolates the current native background tables with verified raster ownership; no replacement PNG is loaded for floors/ceilings. The standalone enhancement uses the original rendering trace but does not enable high-resolution wall or sprite reconstruction. Old plane PNGs are historical reference data under `asset_archive/legacy_plane_patterns/`, outside the active texture directory. Six HD categories remain; saved legacy bit 16 is ignored while all other bits retain their meanings.

R289 changes are included: Previous Item/Weapon and optional Quick Kick (original unarmed melee for now, not a new kick animation), both rebindable in Modern Controls; complete weapon replacement takes precedence over legacy cropped art. See `R290_STATUS.md`.

# RE #11 R288 — Independent HD textures and floor replacement fix

F12 → Enhancements → High-Resolution Textures opens six independently saved categories: HUD and inventory, first-person weapon sprites, world sprites, walls, scenery and title. Enable/disable all or reload artwork without restarting. Legacy `high_resolution_hud=1` migrates to all six on; `high_resolution_textures=0..127` explicitly selects the categories. World options automatically activate the necessary high-resolution 3D path. Smooth Floor/Ceiling Gradients is independent; legacy plane bit 16 is ignored. Keep the original reference images and your edited replacements. See `R288_STATUS.md`.

# RE #11 R287 — Complete scrolling title artwork replacement

Edit `hi_res_textures/title/title_scroll.png` with arbitrary-resolution PNG artwork. The original authored 1024x96 strip is preserved in `reference/`. Enable High-Resolution HUD (PNG); see `R287_STATUS.md`. Both Linux executables included.

# RE #11 R286 — Complete scrolling scenery replacements

Two authored 1024x128 panoramas reconstructed directly from original ROM data: city skyline and starfield with planet. Edit whole PNGs under `hi_res_textures/world/scenery/`; see `R286_STATUS.md`. Both Linux executables included.

# RE #11 R285 — Floor and ceiling pattern replacements

Five original source pattern pairs recovered across 48 map slots, five floor and four nontransparent ceiling editing assets. Historical only: see `asset_archive/legacy_plane_patterns/` and `R285_STATUS.md`. Plane PNG loading retired in R290. Original screen-space mapping retained; independent world-space projection and scenery remain open. Both freshly linked Linux executables included.

# RE #11 R284 — Complete walls and composite world sprites

178 complete wall faces, 82 individual world sprite records, and 163 complete original sprite descriptor/bank frames. Edit whole PNGs under `hi_res_textures/world/walls/` and `hi_res_textures/world/composites/`; the game handles cell placement, mirroring, and clipping. Enable Window-Resolution 3D and High-Resolution HUD (PNG). See `R284_STATUS.md` and the per-pack README. Both freshly linked GCC and Clang executables included.

# RE #11 R283 — Weapon action world-art audit

R283 adds eight verified 32x32 original world-space artwork records under `hi_res_textures/world/sprites/` (43 total), with corrected sustained weapon capture. See `R283_STATUS.md`.

Use `hi_res_textures/hud/whole/weapons_full/` for 19 full source sprite records, decoded from the original ROM banks rather than cropped gameplay images. Original sprite placement, clipping, mirrors and animation are handled internally. Arbitrary PNG dimensions remain supported. Legacy `weapons/` replacements still work. See `R282_STATUS.md` and the new weapon folder README.

# RE #11 R280 — expanded first-person weapon assets

49 complete captured weapon frames, including the 13 unchanged R279 frames. All ten original held-state IDs sampled; the mine has no visible held sprite in the sample. Both fresh GCC and Clang executables included. See `R280_STATUS.md` and `hi_res_textures/hud/whole/weapons/README.md`.

# RE #11 R278 — Resolution-independent HUD textures and radio text

Replacement PNG dimensions are no longer tied to the native size or aspect ratio. Arbitrary-size artwork maps onto the original asset bounds, including all three font atlases. Each atlas retains its original glyph order and grid layout. The 512 MiB decoded-memory budget per loader is a safety guard, not a scale or axis restriction. Keep original reference PNGs unchanged. Edit `hi_res_textures/hud/whole/portraits/04_thomas_gjoerup.png` directly, then toggle High-Resolution HUD off/on or restart. See `R278_STATUS.md`. Both Linux executables included.

# RE #11 R277 — Independent large HUD number atlas

Edit `hi_res_textures/hud/whole/fonts/status_numbers.png` (320×192 at 4×). Both native readouts use the actual original ROM glyph data and the right display retains five original color states. See `R277_STATUS.md`. Both freshly compiled GCC and Clang Linux executables included.

# RE #11 R276 — Independent inventory quantity font

Edit one complete 0–9 font atlas at `hi_res_textures/hud/whole/fonts/inventory_quantity.png` (160×24 at 4×). The renderer identifies live glyphs by their original ROM data and follows all five inventory slots. All other R275 assets remain independently replaceable. See `R276_STATUS.md`.

# RE #11 R275 — Whole HUD artwork and item-ID replacement

Edit complete named PNG assets in `hi_res_textures/hud/whole/`, not the R274 diagnostic crops. 14 item sprites, five complete portraits, five complete ID cards, chassis, radio and automap bezel. Each item follows its original ROM identity to all inventory slots. Live quantity remains native. See `R275_STATUS.md` and `hi_res_textures/hud/whole/README.md`. Both Linux executables included.

# RE #11 R274 — Independent high-resolution HUD components

Optional individual PNG HUD components (40 separate regions, independent state variants) and F12 component capture; see `hi_res_textures/hud/README.md` and `R274_STATUS.md`. Both current Linux executables are included. R272 3D rendering remains unchanged.

# RE #11 R272 — continuous wall source coordinate ramp

Optional Remove Vertical Striping (3D) uses the verified fractional 8.8 source-pair phase across connected opaque wall runs. This is a projection-fidelity candidate, not a proven fix for every vertical strip. Both fresh Linux GCC and Clang executables included. See `R272_STATUS.md`.

# RE #11 R271 — coherent wall texture-pair sampling across finer rows

Optional Remove Vertical Striping (3D) uses consistent source-pair intervals throughout verified opaque walls, including refined texture rows. Retail comparison across all 48 map slots showed reduced horizontal transitions; complete elimination is not proven. Both freshly built Linux x86-64 GCC and Clang executables included. See `R271_STATUS.md`.

# RE #11 R270 — verified partial sprite pairs and restored release builds

Both fresh GCC and Clang native Linux x86-64 executables are bundled at the archive root. Optional partial-pair correction verified in synthetic fixtures; no eligible retail sample was observed in the campaign replay. See `R270_STATUS.md`. ROM supplied separately.

# RE #11 R269 — source-aware opaque wall repeat-pair correction

Remove Vertical Striping (3D) now also consolidates verified repeated opaque wall texture pairs into contiguous original-color spans. The default wall sampler remains byte-exact in the R269 differential fixture. See `R269_STATUS.md` for validation and limitations. Retail ROM supplied separately.

# RE #11 R268 — cached opaque sprite repeat-run boundaries

Cache verified packed sprite repeat-run endpoints for the current native row, sharing them across both lanes and all eligible columns. R267 output is unchanged in the differential fixture. See `R268_STATUS.md` for reconstruction and validation limits. Retail ROM supplied separately.

# RE #10 R267 — source-aware packed sprite stripe reduction

Remove Vertical Striping (3D) now consolidates verified repeated opaque packed sprite texel pairs into contiguous color spans before the existing presentation filter. Default original behavior, 9 Hz optional AI and stabilization are preserved. See `R267_STATUS.md` for validation and limitations. Retail ROM supplied separately.

---

# RE #10 R266 — variable-width vertical stripe filtering

The optional Remove Vertical Striping (3D) enhancement now detects vertically corroborated unequal-width alternating bands and skips provably uniform run interiors. Original rendering, 9 Hz optional enemy cadence, cheats and stabilized timing are unchanged. See `R266_STATUS.md` for measured performance, validation and limitations. Retail ROM supplied separately.

---

# RE #10 R265 — 9 Hz enemy AI and viewport stripe reduction

Smooth Presentation now schedules enemy AI at nominal 9 Hz. The existing F12 → Enhancements → Remove Vertical Striping (3D) option now applies to the completed window-resolution viewport and the verified native view. Default original behavior remains available. See `R265_STATUS.md` for validation and limitations. Retail ROM supplied separately.

---

# RE #10 R264 — X11 visual-native color conversion

RGB565, RGB555, BGR888 and 30-bit TrueColor presentation use the display channel masks, preserving the normal XRGB row-copy path. Both the native frame and optional enhanced viewport are converted consistently; host menu colors follow the same masks. See `R264_STATUS.md` for verification and limits. Retail ROM supplied separately.

# RE #10 R263 — complete high-resolution viewport row copies

Optional Window-Resolution 3D now publishes complete RGB viewport images and uses row-wise copies on compatible X11 visuals. Original gameplay, sampling, existing enhancements and scheduling guards are unchanged. See `R263_STATUS.md` for verification and benchmark limits. Retail ROM supplied separately.

# RE #10 R261 — high-resolution worker recovery and repaint continuity

Retry previously rejected nonempty overlay jobs if their verified input returns. Gameplay repaint events force X11 upload without dropping the coherent 3D cache. Scene, palette, and age guards remain unchanged. See `R261_STATUS.md`. Retail ROM supplied separately.

---

# RE #10 R260 — verified wall detail behind sprite edges

Allow a fine wall texel to appear behind a transparent sprite sample even when the native pre-actor wall lane was zero, provided the captured wall geometry independently reproduces that zero at its native pixel center. No added persistent trace memory. See `R260_STATUS.md` for tests and limits. Retail ROM supplied separately.

---

# RE #10 R259 — three-layer opaque sprite reconstruction

Retain and resample a third verified opaque sprite layer when two nearer sprites become transparent at a finer host sample. See `R259_STATUS.md` for tests and limits. Retail ROM supplied separately.

---

# RE #10 R258 — observed sprite discontinuities

Reject one-sided extrapolation across observed cross-axis texture discontinuities; preserve genuinely missing-edge reconstruction. See `R258_STATUS.md` for verification and limits. Retail ROM supplied separately.

---

# RE #10 R257 — monotonic sprite texture anchors

Window-Resolution 3D rejects backwards sprite texture-coordinate transitions while preserving mirrored/repeated pairs and original pixel centers. See `R257_STATUS.md` for verification and limits. Retail ROM supplied separately.

---

# RE #10 R256 — axis-consistent sprite texture anchors

Window-Resolution 3D rejects neighboring texture anchors that cross source rows horizontally or packed texture pairs vertically. Native pixel centers and earlier edge corrections are preserved. See `R256_STATUS.md` for verification and limits. Retail ROM supplied separately.

---

# RE #10 R255 — one-sided horizontal sprite edge sampling

Window-Resolution 3D estimates missing horizontal outer-lane slopes using verified same-actor, same-shade, same-source-row opposite packed-column steps. Native pixel centers and original ownership remain intact. See `R255_STATUS.md` for verification and limitations. Retail ROM supplied separately.

---

# RE #10 R254 — one-sided sprite edge sampling

Window-Resolution 3D uses an observed same-pair monotonic vertical step for missing neighboring sprite anchors, within already depth-approved cells. See `R254_STATUS.md` for retail verification and limitations. Retail ROM supplied separately.

---

# RE #10 R253 — cached separable sprite texture coordinates

Window-Resolution 3D caches horizontal texture coordinates per host x and vertical coordinates per host row and native actor lane. Exact R252 differential and benchmark details in `R253_STATUS.md`. Retail ROM supplied separately.

---

# RE #10 R252 — cached native actor-lane provenance

Window-Resolution 3D caches native-lane ownership, ROM validation and transparent-layer metadata once per native row. Direct R251 differential, retail verification and isolated benchmark details in `R252_STATUS.md`. Retail ROM supplied separately.

---

# RE #10 R251 — cached sprite interpolation anchors

Window-Resolution 3D caches immutable texture-coordinate deltas per native row, layer and lane. Pixel-identical R250 comparisons, retail diagnostics and benchmark details are in `R251_STATUS.md`. Original retail ROM supplied separately.

---

# RE #10 R250 — sparse sprite row spans

Window-Resolution 3D avoids scanning empty space between actors by constructing occupied native row spans. Verified transparent-only traces can contribute finer sprite edges. See `R250_STATUS.md` for the R249 differential, benchmarks, and retail regression scope. Retail ROM supplied separately.

---

# RE #10 R249 — two depth-approved transparent sprite layers

Window-Resolution 3D retains one additional verified skipped sprite sample per packed byte, and evaluates both skipped layers in original draw order. All 48 diagnostic retail map routes re-tested under GCC and Clang. See `R249_STATUS.md`. Original ROM supplied separately.

---

# RE #10 R248 — occluded neighboring sprite texture anchors

Window-Resolution 3D now uses a verified earlier actor sample as a neighboring interpolation anchor even when a later actor overwrote that cell. Original ownership and depth ordering remain intact. See `R248_STATUS.md`. Retail ROM supplied separately.

---

# RE #10 R247 — transparent front-actor overlap and campaign-wide sprite audit

Window-Resolution 3D now retains depth-approved transparent reads over verified earlier actor writes. All 48 diagnostic map slots tested on GCC and Clang; see `R247_STATUS.md` and the campaign sprite log. Retail ROM supplied separately.

---

# RE #10 R246 — verified transparent sprite-edge sampling

Window-Resolution 3D now uses depth-approved skipped zero-source reads as additional sprite texture anchors. Original native raster and R245 cheats are preserved. See `R246_STATUS.md` for tests and limitations.

---

# RE #10 R245 — No-Clipping and current-level Kill All Enemies

F12 → Cheats includes a persisted No-Clipping toggle (off by default) and a one-shot Kill All Enemies action scoped to the selected character’s actual floor. Both native Linux builds tested with the retail ROM. See `R245_STATUS.md`. Retail ROM supplied separately.

# RE #10 R244 — independently resampled overlapping actors

Window-Resolution 3D now retains one verified previous actor source record per overwritten packed byte. If a finer foreground sample opens a hole, the underlying actor can be resampled from its own source coordinates and shade mapping. Verified background restoration and conservative unknown-layer fallbacks remain. 8 Hz optional AI scheduling and 15 Hz stabilized gameplay unchanged. See `R244_STATUS.md`. Retail ROM supplied separately.

---

# RE #10 R243 — verified overlapping sprite transparency

Window-Resolution 3D restores a verified earlier actor lane through finer transparent foreground sprite samples without substituting wall art. 8 Hz optional AI scheduling and 15 Hz stabilized gameplay are unchanged. See `R243_STATUS.md`. Retail ROM supplied separately.

---

# RE #10 R242 — sprite sampling and 8 Hz enemy AI

Window-Resolution 3D anchors actor samples to original packed texture writes. Smooth Presentation changes its selective enemy AI schedule to 8 Hz. Stabilize Frame Rate stays opt-in at 15 Hz. Includes R241 changed-rectangle optimization and campaign pacing sweep. See `R242_STATUS.md` and `R241_STATUS.md`. Retail ROM supplied separately.

---

# RE #10 R240 — locked gameplay cadence

Stabilize Frame Rate defaults Off. Enabled mode reserves CPU throughput and paces original gameplay at one pass per four 60 Hz VBlanks; saved settings now apply on normal startup. Retail pacing tests verify the actual original loop and render snapshots. See `R240_STATUS.md`. Retail ROM supplied separately.

---

# RE #10 R239 — paired native-pixel vertical projection anchors

Both native pixel centers now use the original packed-column scaler height. The retail lane audit matches all 2,771,010 source coordinates and palette samples per compiler, with 60/60 byte-exact live raster replays. See `R239_STATUS.md`. Retail ROM supplied separately.

---

# RE #10 R238 — complete sampled table-scaler texture-row anchors

Original store addressing now covers the table scalers as well as the R237 direct loops. All 1,385,505 tested native packed wall-row selections and palette samples match per compiler (60 live and 120 private vertical poses); all 60 live raster replays remain byte-exact. Source and optimization profiles preserved. See `R238_STATUS.md`. Retail ROM supplied separately.

---

# RE #10 R237 — observed near-wall and pitched direct-scaler texture rows

R237 anchors high-resolution vertical sampling to source rows actually loaded by original direct wall scalers. The 60 retail live poses and 120 scratch vertical variants per compiler match all 1,115,834 observed direct-scaler packed rows. Unknown/table paths are unchanged. Source and optimization profiles preserved; see `R237_STATUS.md`. Retail ROM supplied separately.

---

# RE #10 R236 — verified original packed wall texture lane anchors

R236 corrects the enhanced renderer horizontal sampling: both native lane centers use the observed original packed texture pair, with interpolation only across verified neighboring columns. Retail native-lane audit matches 238,944/238,944 source coordinates and palette samples per compiler. Build profiles unchanged; concurrent stamp writes fixed. See `R236_STATUS.md`. Retail ROM supplied separately.

---

# RE #10 R235 — audited build provenance and optimization-profile parity

R230/R231 used an unoptimized (`-O0`) generated view-renderer object. R232–R235 use the Makefile's optimized (`-O1`) view object. The original source inventory is unchanged. R235 pins and records the production view build profile, compiles independent `-O0` reference objects under separate names, checks compiled routine coverage, and compares 40 retail scenes across both compiler/optimization combinations. See `R235_STATUS.md`. No new rendering algorithm change in this audit revision.

---

# RE #10 R234 — verified original table-scaler projection anchors

The shared enhanced wall projection now anchors to verified original even-height table-scaler footprints. Retail audit: 119,472/119,472 exact packed wall samples vs 105,797/119,472 with the R233 continuous-height formula, per compiler over 40 scenes. Smooth Presentation and original game source preserved. See `R234_STATUS.md`. Retail ROM required separately.

---

# RE #10 R233 — retail-verified transparent wall-lane compositing

Fine transparent wall samples restore the proven underlying VDP color rather than retaining an obsolete opaque wall sample. Retail A/B tests verify 8,105 corrected samples over 40 captured scenes per compiler. All original code and R232 smooth replay are preserved. See `R233_STATUS.md` and the focused logs. Not a complete fog/lighting fix. Retail ROM required separately.

---

# RE #10 R232 — retail-verified scratch replay and high-resolution presentation

Smooth Presentation now releases the original DMA-raster lock (`$FF0002`) in the **private scratch RAM only**. This avoids the original `$CD00/$CD04` busy-wait for a VBlank that cannot occur inside scratch rendering. Live original and scratch frame sources have separate cache keys, and transient high-resolution worker failures retry after four VBlanks. The R231 direct startup-splash bypass is unchanged.

Both GCC/Clang Linux builds have been rebuilt and tested with the verified privately supplied retail ROM. Actual X11 gameplay at a 2560×1440 window/240 Hz setting observed enhanced 3D output and smooth replay in all 12 sampled frames per compiler. Six same-pose original raster replays per compiler were byte-exact; no scratch timeout was reported in those sampled gameplay runs. Not a full campaign or hardware-refresh/FPS guarantee. See `R232_STATUS.md` and `R232_*_LOG.txt`. The retail ROM is required separately; it is not bundled.

---

# RE #9 R231 — direct startup intro skip

F12 → Enhancements → **Skip Startup Intro (next launch)** bypasses the four startup splash screens when enabled before launch. The original title and New Game path are not skipped, and no controller input is intercepted. See `R231_STATUS.md` for verification and the optional retail-ROM test.

---

# RE #9 R230 — observed wall shading and smooth presentation source continuity

Original wall-store instructions now determine the captured shade table. Independent presentation selects the newest verified completed snapshot and uses consistent completion timestamps across DMA visibility transitions. The title includes Smooth Presentation replay/fallback and timeout counters. See `R230_STATUS.md`; retail ROM supplied separately.

---

# RE #9 R229 — live original-render trace

Window-Resolution 3D can now use wall/actor projection data captured from the actual gameplay render, independently of scratch replay. The window title reports the compositor status, accepted columns, changed pixels, and live/scratch source. Smooth Presentation still uses asynchronous replay when available. See `R229_STATUS.md` for verification and limitations. Retail ROM required separately.

---

# RE #9 R224 — captured background and wall contraction

R224 captures original scaler background columns and restores verified opaque floor/ceiling samples outside finer projected wall boundaries. Both optimized Linux executables included. See `R224_STATUS.md` for validation and limitations. Retail ROM required separately.

---

# RE #9 R223 — continuous wall projection

R223 interpolates verified adjacent original wall anchors and expands steep wall edges across multiple native rows while protecting foreground layers. Both optimized Linux executables are included. See `R223_STATUS.md` for verification and limitations. Retail ROM required separately.

---

# RE #9 R222 — transparent wall and actor coverage

R222 recovers finer opaque texture samples inside verified transparent native wall/actor lanes, uses the actual VDP tile palette, and evaluates edge eligibility once per native texel. Both optimized Linux binaries are included; see `R222_STATUS.md` for tests and remaining limitations. Retail ROM required separately.

---

# RE #9 R221 — presentation geometry and cache provenance

R221 preserves asynchronous performance recovery, checks camera continuity and snapshot generation, and extends subpixel wall edges into verified transparent lower-priority background. See `R221_STATUS.md` for verification and limitations. Both optimized Linux binaries included; retail ROM required separately.

---

# RE #9 R220 — Smooth Presentation and Window-Resolution 3D output recovery

R220 preserves R219 performance work and replaces strict asynchronous scene rejection with bounded coherent presentation. The high-resolution worker now publishes complete playfield images, with independent snapshot selection when the original visible raster is between completed outputs. See `R220_STATUS.md` for verification and limitations. Both optimized Linux binaries included; retail ROM required separately.

---

# RE #9 R210 — Independent automap player marker and retained AI deadlines

Smooth Presentation adds independent 15 nominal Hz map player marker/heading updates and retains overdue mobile-actor 10 Hz scheduling opportunities at safe original traversals. Window-Resolution 3D remains experimental. See `R210_STATUS.md` for verification and limitations.

---

# RE #9 R209 — Independent map tiles and displayed-raster presentation

Smooth Presentation anchors interpolation to the first visible matching raster, generates automap tiles at 15 nominal Hz, and replays animated textures on scratch state at 15 nominal Hz. The identified mobile-actor callback gate still targets 10 Hz at safe dispatch boundaries. Window-Resolution 3D also detects the original viewport from its full tile layout. See `R209_STATUS.md` for verification and remaining limitations.

---

# RE #9 R208 — Dynamic viewport and independent clocks

Window-Resolution 3D detects the original viewport from VDP tile ownership. Smooth Presentation uses the camera state associated with the displayed raster. With Smooth Presentation on, the HUD map display and animated metatexture updates target 15 Hz, and the identified mobile-actor callback family targets 10 Hz at safe dispatch points. These are partial implementations: the map discovery routine and complete enemy-only timing separation are not yet finished. See `R208_STATUS.md` for limitations and verification.

---

# RE #9 R207 — Original actor projection and window-resolution sampling

F12 → Enhancements → **Window-Resolution 3D (experimental)** now resamples depth-approved original actor textures in addition to R206 walls. The full original scratch renderer fixes the missing large-actor scaler. See `R207_STATUS.md` for verification and limitations.

---

# RE #9 R206 — Original projected wall-column enhancement

Window-Resolution 3D now observes the native original renderer’s accepted wall columns and texture pointers on scratch state, rather than using collision-grid DDA for the live overlay. Unsupported columns remain original resolution. See `R206_STATUS.md`.

---

# RE #9 R205 — Window-Resolution 3D rendering focus

F12 → Enhancements → **Window-Resolution 3D (experimental)**. R205 adds original-camera correction, VDP pixel ownership, conservative original actor-write protection and exact fitted-window alignment, including Smooth Presentation cache integration. This remains an experimental hybrid wall renderer, off by default. Actors and backgrounds are not independently rendered at host resolution. See `R205_STATUS.md` for tests, limitations and next steps.

---

# RE #9 R204 — VDP read bus history

CRAM, VSRAM and byte VRAM reads now combine the physical memory bits with the next FIFO write entry. Timed 68000-source DMA updates the retained bus history. See `R204_STATUS.md` for verification and limitations.

---

# RE #9 R203 — Clocked VDP DATA-port read prefetch

Timed CPU reads now wait behind earlier FIFO/DMA operations, consume a latched word, and request the next word using the existing VDP access-slot calendar. See `R203_STATUS.md` for coverage and hardware-model limitations. Both freshly linked executables identify as R203.

---

# RE #9 R202 — Dynamic VDP access-slot retiming

Pending FIFO and DMA access reservations now follow display-enable, height and horizontal-mode changes without allowing later CPU writes to overtake the original transfer. Both freshly linked Linux executables report R202. See `R202_STATUS.md` for regression coverage and remaining limitations.

---

# RE #9 R201 — Chronological FIFO-full waits during internal DMA

The native CPU now uses the incremental raster/VBlank wait clock when DATA-port backpressure stalls it behind DMA Fill or VRAM Copy. Smooth Presentation and the experimental Window-Resolution 3D overlay defer to the actual VDP snapshot during internal DMA. Both freshly linked executables report R201. See `R201_STATUS.md`.

---

# RE #9 R200 — Align playable FIFO/DMA with the H/V raster origin

The FIFO and all scheduled DMA modes now share the playable synthetic raster phase. Standalone VDP timing fixtures remain compatible. Both fresh Linux executables report R200. See `R200_STATUS.md` for validation and remaining fidelity limits.

---

# RE #9 R199 — Preserve modeled frame phase across instruction overshoot

Scheduled video-frame deadlines no longer drift with late CPU instruction boundaries. Residual cycles carry into the next frame, and the VDP/Z80 schedule uses the modeled boundary. Both freshly linked Linux binaries report R199. See `R199_STATUS.md` and the regression logs.

---

# RE #9 R198 — Masked VBlank and late VINT enable

Hardware frame events now continue when ordinary original 68000 instructions mask level 6 or an ISR is in progress. VINT enable can deliver an already latched event without advancing another frame. Both freshly linked x86-64 Linux executables report R198. See `R198_STATUS.md` and the regression logs.

---

# RE #9 R197 — Multi-frame DMA and VBlank scheduling

Long 68000-source DMA stalls now advance the modeled VDP raster, hardware VBlank and Z80/audio clock before a deferred CPU interrupt. Both newly linked Linux executables are included; `--version` reports R197. See `R197_STATUS.md` for verification and limitations.

---

# RE #9 R196 — Internal DMA bus mapping

DMA source reads in the Z80/I/O region use a dedicated internal-bus model. See `R196_STATUS.md` for test coverage and limitations. Both freshly linked Linux executables are included in the binary release; use `--version` to confirm R196.

---

# RE #9 R195 — External DMA refresh bandwidth

Blanked 68000-source CRAM/VSRAM DMA now models 161/198 effective words per line. See `R195_STATUS.md` for provenance, tests and remaining limits. This source-only release does not include rebuilt game executables.

---

## RE #8 — R192 (incremental DMA Fill transfer-slot timing)

The timed native Genesis VDP now commits **each DMA Fill byte/word on its own VDP access slot** after the FIFO seed. DMA Busy, source/count progress, SAT cache and later queued CPU FIFO writes observe the transfer order. See `R192_STATUS.md`, `START_HERE_R192.md`, and `make test-r192-fifo test-r192-game`. DMA Copy/68000 bus DMA, accurate blanking-slot and dynamic mode changes, retail-ROM comparison and original level-4 handler remain unfinished. The original recovered game code and all PC enhancements are preserved.

## RE #8 — R191 (FIFO-ordered Genesis DMA Fill seeds)

The native CPU FIFO now delays the **DMA Fill seed** until its scheduled VDP access slot, preserving earlier queued VRAM/CRAM/VSRAM writes and busy status. The fill burst still executes atomically at seed drain: full DMA/FIFO arbitration is **not** yet emulated. See `R191_STATUS.md`, `START_HERE_R191.md`, and `make test-r191-fifo test-r191-game`. Original recovered code, sound/cheats, Smooth Presentation and the experimental Window-Resolution 3D option are preserved. No retail ROM is included.

## RE #8 — R190 (VDP FIFO commits when scheduled)

The reconstructed 68000's Mode-5 FIFO now holds each CPU data word's command, address and value until its scheduled drain slot, then updates VRAM/CRAM/VSRAM and the SAT write-through cache. CPU reads see the old contents until the commit. Original code, DMA compatibility and PC enhancements remain intact. Refer to `R190_STATUS.md`, `START_HERE_R190.md`, and `make test-r190-fifo test-r190-game`. DMA contention, blanking-slot accuracy, and retail-ROM differential testing remain outstanding.

## RE #8 — R189 (CPU-connected Genesis VDP FIFO)

The latest original-hardware correction clocks a 4-entry FIFO on the playable reconstructed 68000 master-clock timeline. FULL/EMPTY status tracks occupancy, and the fifth undrained DATA write adds 68000 CPU wait time. Active H32/H40 slots follow hardware references; blanking access positions and actual memory-commit/DMA timing are not yet cycle exact. See `R189_STATUS.md`, `START_HERE_R189.md`, and `make test-r189-fifo test-r189-game`. Existing enhancements remain intact.

## RE8 R188 — Genesis Mode-5 DMA logical reimplementation

R188 fixes DMA Copy CD4 aliasing, DMA Fill seed/address ordering, and CRAM/VSRAM Fill using the four-word FIFO **data latch** (not FIFO bus timing). See [R188_STATUS.md](R188_STATUS.md) and [START_HERE_R188.md](START_HERE_R188.md). No ROM included. Original reconstructed routines and PC enhancement options are preserved.

**R187:** Correct Genesis Mode-5 sprite X=0 mask carry from a preceding scanline whose sprite pixel budget was exhausted by a nonzero-X sprite. Both native normal/shadow rendering and playable CPU-time sprite collision status use the corrected scanner. See `R187_STATUS.md` and `START_HERE_R187.md`. Original recovered game code is unchanged.

**R185:** Correct Genesis sprite X=0 pixel-budget accounting in both H32 and H40, ordinary and Mode 2 scanlines. Source, tests and Linux GCC/Clang builds; see `R185_STATUS.md` and `START_HERE_R185.md`. Original game code unchanged.

**R184:** Original Genesis Mode-5 Interlace Mode 2 8×16 tile and sprite sampling now uses alternating fields in both native compositors. See `R184_STATUS.md` and `START_HERE_R184.md`. Original game code unchanged.

**R180:** Native Mode-5 VDP display-enable blanking and leftmost-eight-pixel backdrop mask are implemented (original gameplay unaffected); see `START_HERE_R180.md` and `R180_STATUS.md`.

# RE #8 R178 — CPU-Time Genesis Sprite Status Fidelity

The native reconstructed 68000 now drives the original Mode-5 sprite collision
and overflow status along the CPU-time scanline schedule; VRAM edits cannot
retroactively rewrite earlier status. No original game routines changed.
All PC enhancements (including R176 experimental Window-Resolution 3D),
controls, and sound remain available. See `R178_STATUS.md` and
`START_HERE_R178.md` for verification and remaining hardware limitations.

---

# RE #8 R176 — Live Window-Resolution 3D (Experimental Walls)

F12 → Enhancements → **Window-Resolution 3D (experimental walls)** now enables
independent ROM-textured wall rays at the PC viewport resolution. It is Off by
default and leaves the original 68000 gameplay/VDP state untouched. The HUD,
actors, weapons and background remain original-resolution; full scene-depth
fidelity is NOT yet verified. See `R176_STATUS.md` and `START_HERE_R176.md`.

---

# RE #7 R164: the complete original game runs natively, with original audio

`zt_pc` / `zt_pc_clang` now run **the whole original Zero Tolerance program**
from its reset vector as native C:

* The original intro, the title with its own START / OPTIONS menu, the
  original OPTIONS screen (password, players, music, voice, sound test), the
  briefing, the character dossier, the map, gameplay and game over.
* **Music and sound effects.** The original Z80 sound driver is
  reconstructed as register-level C (`tools/z80tc`, not an emulator). It
  drives native YM2612 (FM + DAC) and SN76489 PSG models on the Genesis master
  clock, output at 48 kHz through ALSA, loaded at run time. Native register
  writes match original execution write-for-write.
* F12 → Audio volume (Left/Right; Enter mutes).
* Modern Quick Turn now redraws the 3D view correctly.

Environment options:

* `ZT_AUDIO_DEVICE=<alsa pcm>`: output device.
* `ZT_NO_AUDIO=1`: no audio output.
* `ZT_AUDIO_WAV=out.wav`: capture the audio.
* `ZT_R163_STAGED_FRONTEND=1`: old staged frontend, for regression only.

Read `STATUS_R164.md` for the method, verification and limits.

---

# RE #7 R158: the original game runs natively

After the original intro and character selection, `zt_pc` / `zt_pc_clang`
now run **the original Zero Tolerance play routine** as native C. That covers
the `$102C` level start, the `$1442` main loop and the `$0AA2` VBlank
handler: the original raycast/wall/actor renderer, HUD, enemies, pickups,
weapons, the in-game map and level progression. The screen is composed from
the VDP state written by that code (planes, sprites, CRAM, DMA).

* The view renderer is byte-exact against original-ROM execution in 476
  scenes across all 48 levels. Game state matches the original tick for tick
  (see `STATUS_R158.md`).
* Pace comes from the original code's own CPU cost through a 68000 cycle
  model. There is no fixed 15 Hz assumption.
* F12 host menu, gamepad bindings and Smooth Presentation are preserved.
  Smooth Presentation re-runs the original renderer at interpolated camera
  poses on scratch RAM, with no extra game ticks.
* Not yet (R158): audio output, the post-game-over title loop, HBlank IRQ.
  (Audio and the complete original frontend arrived in R164.)
* Native C only. The executables contain no emulator, no JIT and no ROM
  instruction fetch. Supply your own retail ROM beside the binaries.

Keys in game: arrow keys (or W/S) move and turn, `C` = Genesis B (fire),
`X` = Genesis C, `Z` = Genesis A, `Return` = Start (map), `F12` = PC options,
`Escape` = quit.

Read `STATUS_R158.md` for the reconstruction method, verification results
and remaining limits.

---

# RE #7 R157 — current renderer checkpoint

The native development first-person viewport now stages ROM-authored wall
texture indices and provisional floor/ceiling colors in the recovered original
128×80 four-way interleaved sample layout. The original 68000 inverse-depth
projection arithmetic and +64 horizontal center are connected to the **still
provisional** ray-based geometry. Smooth Presentation and host/gameplay timing
separation from R156 remain unchanged. The Genesis runtime, VDP/CRAM gameplay
palette, actor/sprite/HUD compositor and complete gameplay are **NOT ready**.

Read `R157_RENDERER_STATUS.md` for exact testing scope and known limitations.

---

# RE #7 R152 — current handoff

Latest native development build: `R152_RE7_STATUS.md`. The original campaign
`$00128E -> $0133A4` actor-list/reset helper and omitted `$126C..$1278`
RAM clears are integrated. The next unresolved original call is `$001298 ->
$00B8FC`; full gameplay and authentic original title/Options are unfinished.
GCC and Clang Linux builds; the original 2 MiB retail Genesis ROM is REQUIRED
at runtime and is NOT included. F12 host gamepad bindings remain available.

---

# Current status: Zero Tolerance RE #7 R151 — native development build

**R151 adds host-only F12 gamepad bindings** to the R150 native intro,
character selection, and provisional campaign view. It follows the AVP Jaguar
PC binding-token scheme on Linux `/dev/input/js*` without replacing the
Genesis ROM-derived screens. Open F12, choose a Genesis button, press Enter,
then press a gamepad button or move an axis. Save file: `zt_controls.cfg`
(in the current working directory). Device rescan and cycling are included.

**The port is still NOT fully playable**: the cartridge's authentic power-on
title/New Game/Options dispatcher and in-game actor/weapon/sound/frame loop are
missing. Read `R151_RE7_STATUS.md` for verification scope and blockers.

## Previous R150 baseline


**Normal launch requires no development flag:** with the verified retail ROM
in the executable directory, start `./zt_pc` or `./zt_pc_clang`. The original
ROM briefing graphics run, Start proceeds to the original character-selection
screen, confirming an available character loads the original level, and the
window switches to an interactive **provisional, untextured first-person scene**.
The authentic power-on title/New Game/Options screens, actors, weapons, combat,
and complete original renderer are **NOT complete**. The new-game roster init
and campaign startup translations have been verified as documented in
`R150_BOOTSTRAP_STATUS.md`. No emulator is linked to the game.

---

**Historical revision: R146.** See `R146_FULL_SWEEP_STATUS.md`. The original power-on title and game remain unfinished.

**LATEST RE #6 R145:** See `START_HERE_RE6_R145.md` and `R145_FULL_SWEEP_STATUS.md`. Native VDP now displays ROM-derived Marine selection graphics in an optional preview. The authentic power-on title/menu and gameplay are still NOT playable.

**LATEST RE #6 R142 full-sweep status:** See `START_HERE_RE6_R142.md` and `reports/R142_REAL_TITLE_CALLBACKS.md`. The authentic 1994 main menu is not yet displayed; current startup truthfully blocks at original `$001D46`.

# R141 update — original main-menu selection renderer and retail ROM differential verification

The authentic 1994 Genesis title/main menu is still **NOT displayed**. R141 recovers the original `$5755E` menu-selection text path and advances startup to `$00079A`. Tests now compare native C directly against retail-ROM M68000 execution, matching the VDP writes, text RAM, and D0/D1/D2/D7/A0/A1 across 120 cases per compiler. All 41 original R91 C/header files remain identical. **Do not install as a playable build.** Start with `START_HERE_RE6_R141.md` for the current status.

---

# R138 update — Original title startup boundary and native menu VDP bridge

The correct default target is the actual *Zero Tolerance* Genesis title/main menu,
not a custom PC menu. The previous R137 executable **did not start the game**:
it initialized the first debug level and exited. R138 attempts the original
startup path and now **fails explicitly at original callback `0x001A34`**.
A native VRAM/CRAM/VSRAM port/plane-A implementation is added as a prerequisite,
but the original title and main menu are still NOT rendered. Use `--debug-init`
for the former diagnostic and `--play` for the movement test view.
Read `R138_STARTUP_AND_VDP_STATUS.md` before testing. No ROM is bundled.

---

# RE #6 R135 update (native C, still not playable)

R135 integrates original Motorola 68000 raster-column setup ($D61E) through
loop completion ($D73E), scanning the real $FF3926..$FF6125 interleaved
10,240-byte destination in caller-provided original-addressed Genesis RAM.
It reads original BE depth-table words, chooses original ROM or alternating
RAM source banks and applies recovered per-column clipping/copy/advance.
This is a **native C renderer component**, not yet hooked up to a complete
first-person viewport, VDP frame scheduler or game. R133 SHA-256 ROM
self-directory discovery stays intact. See `R135_RECOVERY_STATUS.md`.

---

# RE #6 R134 update (native C, not playable)

R134 integrates the previously recovered original $D69E–$D71B raster-column span plans and $4766–$48A6 callback byte writes into one bounded source-backed C operation. Exact original R91 callback order and original A0/A5 save/restore semantics are preserved. This is NOT a finished viewport. R133 SHA-256 ROM autodetection in the executable directory remains intact. See `R134_RECOVERY_STATUS.md` and `START_HERE_RE6_R134.md`.

# RE #6 R133 update — automatic retail-ROM discovery

Both native Linux executables now **automatically search their own executable
folder** for the exact unchanged 1994 *Zero Tolerance* ROM. No filename or
extension is prescribed. The candidate must be **2,097,152 bytes** and match
SHA-256 `02e98d4dbf68c2279bf1471bfc7df4d6b8dc864435582beea92d2915febd0eeb`.
The executable uses `/proc/self/exe` (not the current working directory) and
accepts symlinks to files. If several copies match, the filename-sorted first
match is chosen. A bad or missing ROM is rejected with a clear error.

Put your **own** original ROM beside the binary and run, for example:

```bash
./build/zt_pc                  # GCC
./build/zt_pc_clang            # Clang
./build/zt_pc --world 1 --level 0 --gui
```

The optional `--rom /any/location/anyfilename` flag **still works** and takes
precedence over automatic discovery. This is a **native diagnostic development
build, NOT a playable game**. Only the ROM-finding behavior is updated; no ROM
or proprietary assets are redistributed. Run `make test-rom-discovery` for
ROM-free fixture tests of the discovery implementation.

---

# Zero Tolerance (Sega Genesis, 1994) — RE #5 R100 native Linux foundation

## What this IS

An **original-ROM-verified, native C Linux vertical slice** built on the recovered RE #4 source. It boots as a Linux executable, verifies the privately supplied retail ROM, runs recovered C logic for level initialization, original 22,800-byte staged level copying, map selection and player spawn search, and optionally displays the recovered 32x32 level grid in an X11 development viewer. All these operations run natively, with **no Genesis emulator inside the executable**.

There are two native builds in the ZIP:

- `build/zt_pc` (GCC 14.2.0)
- `build/zt_pc_clang` (Clang 17.0.0)

**This is not a playable game.** It deliberately does not implement the first-person renderer, original HUD, complete game/actor loop, collision/event callbacks, cartridge-mapped hardware side effects, Z80/YM2612/PSG playback, or controller support. These cannot be approximated without losing behavioral fidelity. The `--gui` window is an internal **map/tile inspector**, not a game viewport. The 22 outstanding indirect sites have not become verified just because the native subset now compiles.

## Build on Linux

Install development dependencies for C compiler(s), GNU Make, pkg-config, OpenSSL/libcrypto development headers, and optionally X11 development headers.

On Debian-like Linux:

```bash
sudo apt install build-essential clang pkg-config libssl-dev libx11-dev libpng-dev
make clean all
```

Without X11 headers, the program builds in CLI-only mode automatically. The built binaries require the matching Linux runtime libraries; when in doubt rebuild from the bundled source on your distribution.

## Run

Obtain **your own, unchanged 1994 2 MiB retail ROM** (not supplied here). SHA-256 MUST be:

`02e98d4dbf68c2279bf1471bfc7df4d6b8dc864435582beea92d2915febd0eeb`

```bash
./build/zt_pc --rom '/path/to/Zero Tolerance.bin' --world 1 --level 0
./build/zt_pc_clang --rom '/path/to/Zero Tolerance.bin' --world 1 --level 0 --dump-grid
./build/zt_pc --rom '/path/to/Zero Tolerance.bin' --world 1 --level 0 --gui
make test ROM='/path/to/Zero Tolerance.bin'
```

`--world 1 --level 0` selects the High Rise rooftop map and reconstructs the original start at map `(8,21)`. The X11 map view draws **diagnostic colors**, not original Sega Genesis artwork. Press Esc/Q to close the window. No emulated gameplay occurs.

## Fidelity test performed

- Two separately compiled native targets: GCC and Clang.
- 48/48 world+level combinations in each compiler build reconstruct **all 1,024 bytes** of the corresponding original ROM level grid exactly, based on the recovered original data layout.
- `world 1, level 0` matches all 32 rows of the RE #4 R98 High Rise rooftop static extraction; its original spawn cell is `(8,21)`, C source returns `(0x0880,0x1580)` (8.8 fixed-point cell centers).
- 22,800-byte staged copy produced for each tested level with no unimplemented hardware reads/writes in these isolated routines.
- A deliberately corrupted ROM fails the SHA-256 validation, as required.
- Five recovered ASM-to-native-C modules are compiled into separate static libraries with each compiler. Only level loader and level post-init routines are entered by this vertical slice; engine boot, player controls and collision modules are staged for future integration.

**IMPORTANT:** Running isolated C functions on a native bus model is not a substitute for unmodified-ROM execution traces or whole-game timing verification. The R100 tests establish the narrow behaviors above only.

## Source organization

`src/` is **new**, Linux-specific adapter/host code; `original_c/` contains byte-for-byte unchanged recovered C modules from RE #4 R91; `data/` contains the 22-site watchlist and associated metadata; `scripts/` generates debugger breakpoint commands. The separately recovered R91 full-source reference and R98/R99 handoff archives remain separate research files; this R135 ZIP contains the active native C project and Git history.

Retail ROMs, cartridge assets and save states are excluded from redistribution. The earlier byte-for-byte ROM **data** baseline is not a completed 68000-source rebuild. Original game logic remains proprietary to its rightsholders; upstream emulator sources and licenses remain separate.

## Next engineering stages

- Wire verified player input, smoothing and collision models into an authentic native tick loop with matched state ordering.
- Reconstruct renderer and palette/VDP behavior, sprite actors, HUD and map changes using verified original routines and scene captures.
- Port original Z80 sound driver/data dispatch and verify PCM/FM/PSG timing against reference hardware/emulators.
- Reproduce event callbacks and actor AI only as traced; do not invent destinations for the 22 unobserved indirect sites.
- Build playable Linux GCC/Clang targets only after the required game-loop subsystems are integrated and tested.

See `DEBUGGER_PLAYBOOK.md` for the exact emulator workflow.

## R182 original Genesis horizontal-scroll fidelity

The Mode-5 native VDP compositor now correctly decodes all four horizontal-scroll settings in register 11, including `01b` (the first eight H-scroll values repeat every eight lines), for both normal and shadow/highlight output. See `R182_STATUS.md`. ROM-free regression: `make test-r182-hscroll`.

## R183 original Mode-5 blank-scanline sprite progression

Disabled-display sprite scanlines are now consumed by the shared VDP model without
generating collisions or overflow. The playable 68000 adapter uses the same logic
instead of a special-case workaround. See `R183_STATUS.md`; test with
`make test-r183-blank test-r178-sprite test-r174-sprite`.

## R186 — cyclic Sprite Attribute Table links

Original Sega Genesis Mode-5 sprite links may repeat entries. The native VDP now
follows them until a link-0/out-of-range terminator or the original H32/H40
64/80-entry bound; software cycle detection no longer suppresses original sprite
collision/overflow behavior. See `R186_STATUS.md`; run `make test-r186-sat-cycles`.

## R193 FULL SWEEP — scheduled Genesis VRAM Copy DMA

R193 follows R192 and clocks the Mode-5 VRAM Copy DMA source read and destination write as **two separate bus-access slots per byte**. The original reconstructed 68000 now observes partial Copy progress and DMA Busy rather than an instantaneous copy, with CPU FIFO ordering, SAT-cache updates and read-latched overlap behavior. The full 46-target ROM-independent test sweep passes under GCC and Clang, as do new standalone/playable 68000 sanitizer checks. **Source DMA from ROM/RAM and exact blanking slots remain unfinished.** See [`R193_STATUS.md`](R193_STATUS.md) and [`START_HERE_R193.md`](START_HERE_R193.md). The retail ROM is neither included nor required for the unit tests.

## R194 FULL SWEEP — 68000-source DMA bus scheduling

R194 follows R193 and schedules ROM/RAM-to-VDP DMA through H32/H40 VDP access slots. The original reconstructed 68000 now waits for source DMA to release its bus; source words are sampled and VRAM/CRAM/VSRAM destinations committed at their respective slots, preserving FIFO order. The VDP DMA source's `$800000`–`$FFFFFF` work-RAM aliases are modeled with the Z80/I/O region left for future arbitration work. A 48-target ROM-independent full regression sweep (101 PASS lines) passed on GCC/Clang, plus four ASan/UBSan checks. **Exact blanking refresh slots, extended VBlank/IRQ scheduling and retail-ROM parity are still incomplete.** See [`R194_STATUS.md`](R194_STATUS.md) and [`START_HERE_R194.md`](START_HERE_R194.md).

### R279 — first-person weapon replacements
Whole transparent weapon-frame PNGs under `hi_res_textures/hud/whole/weapons/`. Arbitrary dimensions accepted. Original animation, placement and source masks preserved; missing or unrecognized frames fall back. See `R279_STATUS.md` and the weapon folder README.

## R281 — first world-space HD sprite replacements

See `R281_STATUS.md` and `hi_res_textures/world/sprites/README.md`. 35 original ROM art records have independent arbitrary-resolution PNG replacements. Enable Window-Resolution 3D and High-Resolution HUD (PNG). Existing HUD/weapon replacements are unchanged. This is initial sampled world sprite coverage, not a complete enemy animation pack.

## R344 — expanded automap rendering optimization

Frame-local tile reduction cache for 20×20 Modern Controls map; R343 output is pixel-identical in 2,000 differential tests per compiler. See `R344_STATUS.md`.

## R345 — 30 Hz yellow automap

Enhanced native map and zoomed views sample every two nominal 60 Hz virtual VBlanks. Original-mode unzoomed presentation is retained with Smooth Presentation off. Marker blink and all non-map timing are unchanged. See `R345_STATUS.md`.

## R346 zoomed automap cache validity

The 30 Hz zoom cache now rejects unsafe or inactive display states before the presentation fast path can reuse its pixels. A valid display returning after an interruption is sampled immediately. See `R346_STATUS.md` and `verification/r346/` for the focused tests and actual quicksave regression.

## R347 — full-resolution Modern Controls automap

Default 10x10, then 15x15, 20x20, 25x25 and 30x30; no zoom closer than default. `=` / `+` returns toward the default, `-` expands the view; F12 bindings retained. Expanded tiles and markers keep all original 8x8 texels until the final window scaling. The 30 Hz sampling and safe cache invalidation are preserved. See `R347_STATUS.md` and `verification/r347/` for tests and live map screenshots.

## R349 — automap origin search

Predecode the union of candidate native map regions once per expanded-map sample. Identical origin scoring, tie-breaking, visual output and cadence. See `R349_STATUS.md` and `verification/r349/`.

## R350 — automap palette and packed tile decoding

Decode CRAM once per expanded automap sample and expand packed VRAM bytes directly, preserving every original texel and the 30 Hz clock. See `R350_STATUS.md` and `verification/r350/`.

## R352 — Smooth Automap

F12 -> Enhancements -> Smooth Automap (default Off). Independent player-following sub-tile scrolling at all five zoom levels, 30 Hz map sampling with fractional presentation interpolation. Uses original map texels, palette, marker data and eligibility checks; clamps at world edges. Original behavior retained when Off. See R352_STATUS.md and verification/r352 for test scope and limitations.

## R353 — Player blip tracking

Expanded automap modes now use a common absolute world cache and a separate player glyph, eliminating stale native-map stitching at cell boundaries. See R353_STATUS.md for regression tests and limitations.

## R354 — native gameplay loop stack exhaustion fix

The original $1442 gameplay loop no longer accumulates native C stack frames on its backward branches. Old builds reproduce SIGSEGV on a deliberately reduced thread stack; corrected GCC/Clang builds pass 8192 loop heads each with zero measured stack growth. See R354_STATUS.md for the original crash-log evidence, test scope and remaining uncertainty.

## R355 — worker-thread crash reporting

All game-owned worker threads now register separate emergency signal stacks, allowing native stack-overflow faults to be reported with a host PC and worker role. R354's bounded gameplay CPU loop is retained. Both compiler builds pass worker-fault fixtures, console-supervisor regressions, and live recovered-save tests. See R355_STATUS.md and the static tail-flow audit for remaining candidates.

## R356 — bounded native frontend

Replaces 32 recursive explicit tail transfers in the 23-entry native frontend cycle with direct local control flow. Reproduced VDP-busy polling stack exhaustion in R355, eliminated stack growth in R356 across 100000 polls per compiler; retail title/roster/gameplay soak checksums identical. R354 gameplay loop fix and R355 worker crash reporting retained. See R356_STATUS.md and verification/r356; 24 remaining static candidate groups.

## R363 verification-only sweep

All 48 original map slots and five full-intro character selections passed new restricted-stack test fixtures under GCC and Clang. The cumulative indirect-dispatch census covers 137 of 179 sites, with 1468 distinct observed source-to-target pairs. See `R363_STATUS.md` and `verification/r363/`. The production binaries remain R362 and are byte-identical to the previous release. No production changes were necessary in this verification sweep.

## R364 — extended all-level verification

See `R364_STATUS.md` and `verification/r364/`. Both inventory modes tested in all 48 slots on GCC and Clang; 140/179 indirect sites observed cumulatively. Production binaries remain R362.

## R365 — targeted combat and traversal verification

See `R365_STATUS.md` and `verification/r365/`. 92 deterministic replay sequences and 72 scratch/10 controlled live traversal poses per compiler; cumulative 141/179 indirect sites and 2,641 pairs. Production binaries remain R362.

### R366 verification-only update

See `R366_STATUS.md`: retail password continuation, five actor-rendering fixtures, and three ROM-backed dispatch tables. Production remains R362. Worker-observed census: 141/179 sites, 2,643 distinct pairs; 188 ROM-table candidates kept separate from runtime evidence.

### R371 — Spycam bindings

The optional extended multiplayer setup now includes `Spycam Bindings...` with per-player `Spy Next Player` / `Spy Previous Player` keyboard and controller-token assignments for P1–P4. Both default unbound. Tab switches columns, Enter binds, Delete clears and Escape returns. See `R371_STATUS.md` for verified coordinator behavior, actual independent native-frame tests and limitations. Multiplayer match launch remains disabled pending the native shared-world gameplay backend.

### R372 — native multiplayer movement bridge (experimental)

Added a read-only native player/world observation adapter, command-only walking pilot and detached shared-geometry movement stage. The original movement routines remain unmodified; the adapter accounts for original airborne residual yaw. See `R372_STATUS.md` for scoped retail differential tests and limitations. No playable multiplayer yet; included production binaries remain R371.

### R373 — shared mutable tile events (experimental)

Added a detached per-level tile-event owner and per-participant boundary/movement context, reusing all twelve existing original R13/R14 handlers. Shared geometry mutations and the original bounded record queue are retained; no live rendering, link transport or sound playback is wired to the adapter. See `R373_STATUS.md` for scoped reference tests and remaining multiplayer limitations. Included production executables remain R371; match launch remains disabled.

### R374 — shared pickup ownership (experimental)

Detached original five-slot inventory receipt and serial per-level pickup ownership with stale-generation rejection, plus read-only capture of validated 76-byte native actor records. See `R374_STATUS.md` for original routine differential tests and limitations. No live shared pickups or extended inventory adapter yet; production executables remain R371 and match launch remains disabled.

### R375 — shared inventory, actor lifecycle and native injury (experimental)

Adds per-level native slot generations, explicit retirement, original `$D7C0` distance arithmetic and contact gating for the audited `$186B8` pickup family. Adds expanded-bank receipt transactions and original `$D800`/`$D7DC` injury/debit transactions using private scratch RAM and the existing inventory projection. These are detached backend stages, not a complete native match implementation. See `R375_STATUS.md` and `verification/r375/`. Original source and playable R371 binaries remain unchanged; match launch remains disabled.

### R376 — native actor pool and link-mode hit routing (experimental)

Adds detached native `$13466` allocation and `$13526` unlink with atomic generation updates, original eight-byte hit packet decoding/encoding (opcodes 6/7), and generation-safe native target lookup modeled on `$1C8F4`/`$1C8A2`. The ID-zero path routes authorized hits to the R375 injury transaction for the selected recipient. It does not implement weapon hit detection, NPC callback execution, actor scheduling, link transport, or playable multiplayer. See `R376_STATUS.md` and `verification/r376/`. The original R371 executables remain unchanged, and match launch stays disabled.

### R377 — native record-local damage and corrected link hit modes (experimental)

Corrects the R376 experimental codec using the retail dispatch table: opcode 6 is ordinary damage, 7 is link-marked ordinary damage, and 26 is fire damage. Adds original `$16B02` sender flag-priority encoding and mode-aware player injury delivery. Fifteen native actor hit callback addresses now have bounded record-local implementations; three active-actor callbacks are partly supported, with complete transaction deferral for branches that require spawns, neighboring actors or sound. Shared actor scheduling, complete hit generation, external callback effects and live multiplayer remain pending. See `R377_STATUS.md` and `verification/r377/`. Original source and R371 playable binaries remain unchanged; match launch stays disabled.

### R378 — shared enemy reactions and native actor list scheduling (experimental)

Completes scoped external effects for three active enemy hit callbacks, including original debris allocation, RNG, neighboring actor reactions, and a staged sound request; uses atomic shared RAM/lifecycle transactions. Adds the native list countdown/removal stage after the original single-player proxy preamble with monotonic level tick protection. Nontrivial due callbacks still defer the whole pass. See `R378_STATUS.md` and `verification/r378/`. The original game code and R371 executables remain unchanged; match launch stays disabled.

### R379 — scoped native enemy behavior and multiplayer participant selection (experimental)

Adds the nonterminal `$01A92A` hit-reaction path with original `$0145AA` collision and momentum decay, plus the stationary/settled `$0158CC` debris paths and expiration. The extended atomic actor scheduler selects the nearest living active same-level/same-floor participant for the reaction collision proxy, independent of the camera. Unsupported branches still defer the whole pass. The previous no-op-only gate API remains compatible. See `R379_STATUS.md` and `verification/r379/`. No live multiplayer matches, original-code changes or production rebuild; included executables remain R371.

### R380 — moving debris, living hit-stun recovery and bounded pursuit (experimental)

Adds the native `$0158CC` horizontal collision sweep, diagonal point collision and environment-specific impacts, `$01ABD8/$01ABE0` living recovery and the ordinary state-8 pursuit branch of `$01A92A`. The optional velocity-aware peer projection is independent of the camera. Unsupported attacks, target rescans and death transitions still defer atomically. See `R380_STATUS.md` and `verification/r380/`. Original code and R371 production executables unchanged; live multiplayer remains disabled.

## R435 checkpoint

See `START_HERE_R435.md` and `R435_STATUS.md` for native off-floor transient actor scheduling, verified tests and limitations. Both fresh Linux executables are included.

---

## R505: campaign selector and Beyond native foundation

See `START_HERE_R505.md` and `R505_STATUS.md`. Beyond Zero Tolerance is recognized but not yet playable; native backports and source research are in `beyond_zero_tolerance/`. Original Zero Tolerance gameplay is retained.

## R506: Beyond startup and map-loader reconstruction

See `START_HERE_R506.md` and `R506_STATUS.md`. Beyond now has native post-reset, VBlank prefix, region loading and floor/window reconstruction with two profile-specific layouts. The diagnostic selector remains gated until native frontend and gameplay are ready.
