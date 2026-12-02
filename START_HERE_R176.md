# RE #8 R176 — Window-Resolution 3D experimental playable integration

- Based on R175 (`eb1d852`); consult `R176_STATUS.md` before reporting full 3D parity.
- Includes full native GCC/Clang source, Git history, and both Linux binaries.
- Place your own original retail Zero Tolerance Genesis ROM where the native port expects it.
- Open the game, press **F12 → Enhancements → Window-Resolution 3D (experimental walls)** and switch **On**. Setting saved to `zt_enhancements.cfg`.
- Revert to **Off** for the unmodified original R175 renderer at any time.
- Only the world-wall portion is independently drawn at host resolution. Actors/weapons/sky/HUD remain the original VDP image; geometry and depth parity are not proven.
- New native host module: `src/native_window3d_r176.{c,h}`. Standalone tests: `make test-r176-window`.
- If you report an incorrect room/actor rendering, please include a screenshot/video, current level, and whether Smooth Presentation is on. Original game engine/RAM is deliberately unchanged.
