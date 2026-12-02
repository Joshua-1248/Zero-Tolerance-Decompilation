# R369 — Flamethrower Infinite Ammo

Baseline R368. The R165 ammo write filter used the ROM capacity table as a weapon classifier. Retail kind 13 (flamethrower) has cap 0x0a00, not 0x6300. R369 classifies by the existing R367 weapon IDs and protects flamethrower debits at $12528/$12900 (quarter-unit), with $10B32 as defensive whole-unit write protection. The existing op23 debit hook also bypasses the whole-unit consumption for a fueled flamethrower under Infinite Ammo; this avoids the original $10B2A/$10B30 low-quantity removal path. R367's fractional comparison hook allows a positive residual amount to remain usable, with the filter preventing wraparound. No empty weapon is replenished by this new path. Existing regular weapon last-round safety behavior remains. Fire extinguisher kind 4 retains Infinite Item Usage, not Infinite Ammo. No original or generated CPU source, inventory bank implementation, or save schema modified. Update host revision labels to R369.

## Evidence
- Retail ROM SHA-256: 02e98d4dbf68c2279bf1471bfc7df4d6b8dc864435582beea92d2915febd0eeb.
- R368 reproduced in both compilers and both inventory modes: holding fire for 90 VBlanks with Infinite Ammo enabled reduced fuel 0x0a00 -> 0x0640. Normal fire 0x0a00 -> 0x0600. The initial attempted correction only caught fractional writes: 0x0a00 -> 0x0900; that failure is retained in initial logs. The final correction addresses the whole-unit selected debit as well.
- Final tests using real retail controller input and pickup grants: all four compiler/inventory combinations hold 0x0a00 under Infinite Ammo, 11 of 11 fractional debit attempts blocked; synthetic low fuel 0x0040 retains that quantity through 11 attempted debits; residual 0x0001 also preserved. Infinite Item Usage alone does not protect flame fuel; Infinite Ammo alone does not protect extinguisher; Infinite Item Usage protects extinguisher. Normal consumption matches baseline. GCC and Clang logs identical.
- R165 ROM-free cheat regression and R368 equipment selection/dedicated toggle tests passed with both compilers. Production builds pass, version reports R369. No fresh X11 or physical hardware tests, no new long idle soak. Low fuel setup is synthetic; actual firing uses original controller input. No ROM or save bundled.

## Reproduction
```
make build/zt_pc build/zt_pc_clang
make test-r165-cheats
make build/test_r369_flamethrower_gcc build/test_r369_flamethrower_clang
ZT_AUDIO_DEVICE=null build/test_r369_flamethrower_gcc '/path/to/Zero Tolerance.bin'
ZT_AUDIO_DEVICE=null build/test_r369_flamethrower_clang '/path/to/Zero Tolerance.bin'
```
