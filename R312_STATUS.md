# R312 — centered inventory carousel and safer HUD rendering

Parent R311. User reported fixed-group/page-like cycling and a crash when moving beyond the first five slots. R312 changes the window to a centered carousel: the selected physical slot is always 2 (third on screen), and each next/previous action advances both the logical selection and the window origin exactly one slot in a 15-slot ring, including empty cells. All starting items and the reserved empty fists cell are preserved. The original $108D6 sprite order is now sufficient and the redundant SAT rewrite and its artificial fault path are removed.

The original R311 host redraw injected extra $10A7A VDP uploads and timing waits as the window shifted. R312 instead snapshots committed item kinds and quantities, and generates the original 512-byte tiles from the retail art and digit table in a private presentation copy. No added game-thread VDP upload or wait is needed. The HD inventory matching path uses that same rendered VDP copy. The normal original gameplay pickup and debit routines retain their own VDP writes. The exact reported crash has not been reproduced; these are changes to potential failure paths, not proof of the crash's root cause.

R312 also reconciles selected weapon consumption immediately after the original $10B00 call, including removal on the final round. No ammo replenishment is introduced.

## Verified with original external ROM
- SHA-256 02e98d4dbf68c2279bf1471bfc7df4d6b8dc864435582beea92d2915febd0eeb.
- GCC and Clang candidate executables built successfully; both report R312 experimental.
- Each compiler: 3,855 complete 512-byte original icon/quantity tile comparisons (15 kinds including empty, 257 quantity cases); 300 live next/previous transitions across five characters, both starting and injected fully populated banks; one-slot origin movement asserted at every transition; 300 production grid/copy comparisons and 1,500 actual linked SAT sprite position checks; 70 injected pickup calls. No fault during these tests.
- Each compiler: 26 original weapon debits and five complete depletions with controller-triggered firing; a full inventory circuit does not resurrect consumed ammunition.
- Each compiler: disabled-mode comparison to R301 reference across 1,500 gameplay VBlanks, matching recorded RAM/VDP/register/cycle hashes. Xvfb F12 toggle, save and exit smoke checks passed.
- All 59 original C/header SHA-256 checks passed.

## Limits
This is an experimental candidate. No exact reproduction of the user's crash, complete manual campaign, physical controller run, real X11 gameplay scrolling stress test, or fresh integrated sanitizer run. X11 test covers the F12 setting, not gameplay. HD inventory uses the corrected presentation copy, but full replacement packs have not been visually tested. Extended password restoration is still incomplete. The game uses the existing diagnostic CPU build profile. Prior diagnostic executables are historical. Use the R312 binaries, not R311. The original five-slot fallback executables remain R301. No retail ROM is bundled.
