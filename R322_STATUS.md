# R322 — inventory fault isolation and bounds hardening

Parent R321. User report: runtime fault at $011284, info $30520000, level selector decimal 32, player coordinates $1880/$1C80, frame stabilization and Modern Controls on, input $20. The original inventory cycle reached its return instruction; the old code collapsed failures into a single value. Exact failed check cannot be recovered from the old log. No unsupported I/O or Z80 fault reported.

## Changes
- `zt_native_sync` previously indexed `bank.items` using the cached mapping without verifying that the indices were in range or matched the canonical cursor. It now derives a canonical projection, validates the cached map and complete native selection permutation, and returns explicit validation errors before touching the bank. No out-of-range access, no silent repair of a corrupt inventory.
- Inventory-cycle dispatch now distinguishes entry, pre-sync, original call, stack, post-sync, cursor step, publish and HUD checks (fault codes 32200001 through 32200008; any earlier CPU fault is preserved). Sync-result detail distinguishes bad arguments (-1), logical bank (-2), cached mapping (-3), selection (-4), unexpected item kind (-5), occupied count (-6), resulting projection (-7), or native permutation (-8).
- On the game thread, capture the latest cycle's entry stack/PC, all 15 logical items, cursor/mapping/active mask, native RAM $FF1036..$FF1067 before the cycle, immediately after the original routine, after adapter processing and at fault report. `stage=9 result=0` denotes a successful prior cycle; it does not imply any subsequent unrelated fault was caused by inventory. These fields are copied, not TLS dereferences from the host thread. Original CPU faults are not suppressed. Fatal-signal logs still use the R321 signal-safe sampled fields only.
- Standard names and opt-in inventory configuration unchanged. Existing original cycle sound, carousel and HUD route retained. Legacy R160 report heading corrected.

## New verification (GCC and Clang independently)
- Verified retail SHA-256 02e98d4dbf68c2279bf1471bfc7df4d6b8dc864435582beea92d2915febd0eeb.
- 11 targeted cycle/failure fixtures plus 1,205 invalid mapping index cases per compiler under ASan/UBSan. All pass, including no change to bank on rejected mapping.
- Enter a generated password through the original password keyboard and reach selector 32 at exactly $1880,$1C80. Stabilization and Modern Controls enabled. 30 next and 30 previous selections per compiler, starting and full banks (full bank populated by injected original pickup dispatch). No recurrence of user crash; final stack return and report stage checked. This recreates reported location/settings, not the unknown exact inventory/input history.
- 300 carousel transitions, 3,855 original icon/digit byte comparisons, 1,500 linked sprite positions per compiler across five characters. PASS.
- Disabled-mode 1,500 VBlank hashes per compiler match previous R318/R319 reference. PASS.
- Normal exit, two unique detailed runtime reports containing synthetic inventory failure context, and seven controlled fatal signal reports per compiler. PASS. These are injected faults, not organic failures.
- Both release builds report R322. Existing generated CPU objects reused unchanged from R321; host code rebuilt with GCC and Clang. Original C and generated source byte integrity checked. No original retail ROM included.

## Limits
The user's exact spontaneous crash remains unreproduced. This revision narrows future failure reports and removes a real out-of-bounds access risk, but is not a confirmed fix of the reported crash. No full campaign replay, physical controller test or live X11 carousel regression in this pass. Quicksave/Quickload remain at R320 development status.
