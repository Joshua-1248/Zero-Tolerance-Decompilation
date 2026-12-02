# Zero Tolerance RE #12 R328 — Return to Main Menu

Run `zt_pc` (GCC) or `zt_pc_clang` (Clang) using the unchanged retail ROM. Open F12, choose **Return to Main Menu...**, then choose **Return to Main Menu** on the confirmation screen. Cancel is the default; Esc returns to host settings. From the first F12 row, press Up twice to reach the new action. Keyboard and the existing gamepad host-menu navigation are supported. Confirmation ends the current runtime, without automatically saving or deleting any saved game. F9 (or the configured Quickload binding) remains available at the original main menu.

The native runtime is prepared at the original interactive menu, with startup splashes bypassed for this operation only. The current enhancement, preference, controls and audio configurations are kept. If preparation fails the current runtime remains active and the F12 menu shows a failure message. Normal startup and the original password system are unchanged. See `R328_STATUS.md`.
