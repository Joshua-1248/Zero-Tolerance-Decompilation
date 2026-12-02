# Zero Tolerance RE #6 — R140 (native C, NOT playable yet)

## What changed from R139

1. Original Motorola 68000 `$001F72..$002020` graphics-transfer routine translated to native C (`src/native_original_bulk.c`). Preserves the two transfer stages: row-by-row word writes to the Genesis VDP command/data ports, then eight-longword-per-group transfer from the ROM source. Translates 16-bit arithmetic, signed descriptor offset, and the represented output register changes. Preflight limits out-of-ROM reads, invalid descriptors and excessive loops before touching the VDP. This is **not** a full VDP or an emulator.
2. Original `0x00E238` `MOVE.B (4,PC,D3.W),D3` tile lookup integrated. This is called during the original 16×16 menu tile painter, so the native startup can pass that recovered callback rather than treating it as unknown.
3. Added 432 synthetic descriptor fixtures **per compiler** and invalid-input rollback checks for the bulk transfer. Added a synthetic ROM-memory startup fixture that now reaches the first other unsupported original callback **`0x05755E`**. This is not a test with the actual retail ROM.
4. Integrated a **standalone SMD DGX debugger capture script**, `scripts/smd_dgx_capture.py`, based on the user's uploaded `gpgx_debugger-debugging(2).zip` and its `smd_dgx_cmake/mcp/smd_dgx_mcp.py` protocol. No debugger/emulator code was put into the native executable. The capture script generates local screenshot PNGs, VDP/68000 register snapshots and the eight-byte original menu graphics descriptor.
5. Tested the capture script against a mock loopback protocol server, including two screenshots and two snapshots. **This does not demonstrate that SMD DGX itself is running on Linux.**

## How to use SMD DGX on Linux (analysis only)

The user's supplied source has a Linux CMake preset. The standalone Qt6 debugger requires Qt6 + SDL2 **development headers**, not just the shared SDL2 runtime. This environment lacks them and cannot build or run the SMD DGX Qt6 frontend, so live cartridge screenshot/trace verification remains outstanding.

On a Linux Mint system with apt (do not run these commands in the native game directory):

```sh
sudo apt install build-essential cmake ninja-build qt6-base-dev libsdl2-dev
cd gpgx_debugger-debugging/smd_dgx_cmake
cmake --preset linux-release
cmake --build ../builds/linux-release -j
```

Run `smd_dgx_qt6` from that build with **your own retail ROM**. The debugger source README explains build output locations and controls. The script in this R140 source does not depend on the `mcp` Python package because it speaks the supplied loopback protocol directly. Use from inside the native source folder:

```sh
python3 scripts/smd_dgx_capture.py                   # plan only; no connection
python3 scripts/smd_dgx_capture.py --port 27042 --capture --frames 60 --out local_smd_dgx_capture
# Optional: --watch-menu (adds execute breakpoints at 002CEC, 001F72, 002FA0, 00E238, 0029DA)
```

The **port must match the running debugger**. Capture files are private local test artifacts and are **not shipped**. SMD DGX's `ping` returns CRC, serial and ROM title, **not** the SHA-256; the native executable separately verifies SHA-256 `02e98d4dbf68c2279bf1471bfc7df4d6b8dc864435582beea92d2915febd0eeb`.

## Verification (R140)

- GCC and Clang native game binaries built successfully.
- GCC and Clang ROM-independent renderer/graphics, input and ROM-discovery regression suites passed.
- `test_native_original_bulk`: 432 synthetic descriptors passed **per compiler**.
- `test_native_original_startup`: VBlank and graphics-transfer path plus original `E238` lookup; reaches `05755E` with synthetic ROM bytes.
- Both graphics-transfer and startup tests passed GCC/Clang AddressSanitizer and UndefinedBehaviorSanitizer.
- SMD DGX capture protocol tested with a local fake debugger (no real cartridge or Qt frontend).
- All 41 imported original R91 C/header files remain SHA-256 byte-identical.
- Automated recovered title/menu callback audit: **7 integrated in startup bridge, 10 outstanding**. Note this is only top-level callback coverage, not gameplay completeness.

## Remains unfinished

The real 1994 cartridge's title/menu still does **NOT** appear when the native binary starts. Next major original startup callback: `0x05755E`; further VDP display/compositor and menu loops remain unfinished. The PC engine is not playable; the original-ROM differential and screenshot tests cannot run here without the verified user-owned cartridge image and a functioning reference debugger. **Do not install this as a playable release.** The standard no-argument launch keeps the original startup path and will report the unsupported native callback instead of faking a replacement PC menu.

The tools are solely for analysis; the final game remains a manually reconstructed native C port, never built around Genesis Plus GX, Unicorn, a static recompilation or another emulator runtime.
