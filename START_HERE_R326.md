# Zero Tolerance RE #12 R326 — cross-compiler Quickload

Run `zt_pc` or `zt_pc_clang` with your original verified retail ROM beside the executable. F5 quicksaves in active gameplay; F9 quickloads from startup, title, menus or gameplay. Bindings remain configurable in F12 > Preferences. The existing `zt_quicksave.dat` is retained.

R326 permits saves from either shipped Linux x86-64 compiler build (GCC 14.2.0 or the exact Clang 17.0.0 build identified in the source). R324/R325 save format and writer tags are unchanged. Other compiler versions are not newly supported. Compatible gameplay settings and matching ROM are still required. Quicksave is not available outside gameplay, and binding capture still has priority over Quickload. Do not load untrusted saves.

See R326_STATUS.md for verification and limitations.
