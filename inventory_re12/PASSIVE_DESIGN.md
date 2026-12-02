# Zero Tolerance RE #12 — passive routing preflight

This is a standalone development component, **not R303, not a replacement for R302, and not live gameplay integration**. The complete R302 source was unavailable. The recovered R297 generated CPU source is the reference; its hash and instruction landmarks are verified by the included script. R302's bank remains authoritative. No prior game source or executable is changed.

## What this implements

The pure C planner accepts a logical passive item, ownership, quantity, five visible page kinds and temporary vest suppression. It distinguishes absent, visible, off-page and suppressed. It never emits a physical slot or VDP write for off-page equipment. An owned item with <=256 remaining units is removed; otherwise debit 256 and compute the original rounded-up visible quantity. The depletion latch corresponds to `$FF2728 = 1`; original game code must apply that latch, reconcile bank and visible inventory counts and perform required side effects. Original VRAM icon base `$9600 + 512*slot` and amount offset `104` are encoded only for visible items. Padding is 255 in this standalone interface; map the actual R302 padding sentinel at integration time.

| Kind | Entry | Depletion path |
|---|---|---|
| 9 night vision | $010BD8 | $0112F2 restores palette through $BAE, saves screen state into D0, writes $FF0EB2=-1, jumps $001D46 |
| 6 flashlight | $010CC6 | $010DAA saves screen state into D0 and clears $FF0EB2 before jumping $001D46 |
| 1 scanner | $010DC0 | clear reference / return |
| 3 vest | $010EAC | clear reference / return |
| 5 suit | $010F98 | clear reference / return |

All five wait on `$FF0002`; planner deliberately does not model that wait, register effects, actual HUD commands, original timer scheduling, IRQ effects or palette changes. A display tail is a required original-code operation, not an already-performed transition. In particular, do NOT jump into `$001D46` for flashlight depletion before preserving D0 and clearing `$FF0EB2` as at `$010DAA..$010DB4`. `$001D46` checks night vision first and flashlight second; off-page ownership must be resolved at both checks. The original damage routine temporarily pushes vest index, sets it to -1 and restores it at `$D7E2..$D7EE`: presence checks must respect this suppression independently of ownership. Original timer routine `$013182..$0131E6` checks night vision, conditional flashlight, and scanner; do not approximate its scheduling in the adapter.

## Integration boundary

Use this planner as an isolated regression reference, not as a replacement for R302's existing debit logic. Once R302 source is recovered, wire original debit entry/call hooks to logical state and preserve physical RAM when off-page; for visible items either use original routine and reconcile or prove equivalent behavior. Do not pass an out-of-page sentinel as an original index. Keep R302's inventory count/page projections and selection unchanged on off-page non-depletion; on depletion update logical ownership and reproject only as required. Handle original display tails and nested calls in the same transaction, including presence checks, register/stack contracts and suppression. Verify with original ROM and live runtime; original-mode parity remains mandatory.

## Reproduce

```
python3 verify_source.py /path/to/src/native_game_r158_gen.c
for cc in gcc clang; do
  $cc -std=c11 -Wall -Wextra -Werror -pedantic -O2 zt_passive_route.c test_passive_route.c -o test_route
  ./test_route
done
```

Actual results: source fingerprint and 56 original-instruction landmarks passed; GCC and Clang strict builds and UBSan runs each passed 2,359,296 debit/suppression cases plus eight input checks. These are exhaustive arithmetic/route tests over all 16-bit quantities for five kinds and six placements (five physical slots and off-page), plus suppressed vest, not retail-ROM differential tests. No ROM, live palette transition, CPU execution or complete R303 build was tested.
