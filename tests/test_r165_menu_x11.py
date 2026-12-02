#!/usr/bin/env python3
"""R165 real-X11 F12 configuration and original intro skip smoke test.

No ROM data is stored or distributed. The original reset/startup and audio
continue running while the host menu controls the opt-in settings.
"""
import ctypes
import os
from pathlib import Path
import re
import subprocess
import sys
import tempfile
import time


def main():
    if len(sys.argv) < 3:
        raise SystemExit("usage: test_r165_menu_x11.py RETAIL_ROM BINARY...")
    rom, *programs = sys.argv[1:]
    for program in programs:
        with tempfile.TemporaryDirectory(prefix="zt_r165_menu_") as tmp:
            name = next((f":{n}" for n in range(210, 250)
                         if not Path(f"/tmp/.X11-unix/X{n}").exists()), None)
            if not name:
                raise RuntimeError("No unused X display")
            env = {**os.environ, "DISPLAY": name, "ZT_AUDIO_DEVICE": "null"}
            server = subprocess.Popen(["Xvfb", name, "-screen", "0", "800x600x24",
                                       "-nolisten", "tcp"], env=env,
                                      stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
            proc = None
            try:
                time.sleep(.45)
                x11 = ctypes.CDLL("libX11.so.6")
                xtst = ctypes.CDLL("libXtst.so.6")
                x11.XOpenDisplay.restype = ctypes.c_void_p
                x11.XOpenDisplay.argtypes = [ctypes.c_char_p]
                x11.XKeysymToKeycode.argtypes = [ctypes.c_void_p, ctypes.c_ulong]
                x11.XKeysymToKeycode.restype = ctypes.c_uint
                x11.XSetInputFocus.argtypes = [ctypes.c_void_p, ctypes.c_ulong,
                                                ctypes.c_int, ctypes.c_ulong]
                x11.XFlush.argtypes = [ctypes.c_void_p]
                x11.XSync.argtypes = [ctypes.c_void_p, ctypes.c_int]
                xtst.XTestFakeKeyEvent.argtypes = [ctypes.c_void_p, ctypes.c_uint,
                                                    ctypes.c_int, ctypes.c_ulong]
                display = x11.XOpenDisplay(name.encode())
                assert display
                err = Path(tmp, "game.log")
                with err.open("w") as log:
                    proc = subprocess.Popen([str(Path(program).resolve()), "--rom", str(Path(rom).resolve())],
                                            cwd=tmp, env=env, stderr=log,
                                            stdout=subprocess.DEVNULL)
                window = None
                for _ in range(100):
                    time.sleep(.10)
                    if proc.poll() is not None:
                        break
                    out = subprocess.run(["xwininfo", "-root", "-tree"], env=env,
                                         capture_output=True, text=True, check=True).stdout
                    line = next((x for x in out.splitlines() if "original game (native R165)" in x), None)
                    if line:
                        window = int(re.search(r"0x[0-9a-f]+", line).group(), 16)
                        break
                assert window, f"R165 game window missing: {err.read_text()[-2000:]}"
                x11.XSetInputFocus(display, window, 2, 0)
                x11.XSync(display, 0)

                def press(keysym):
                    keycode = x11.XKeysymToKeycode(display, keysym)
                    xtst.XTestFakeKeyEvent(display, keycode, 1, 0)
                    x11.XFlush(display)
                    time.sleep(.025)
                    xtst.XTestFakeKeyEvent(display, keycode, 0, 0)
                    x11.XFlush(display)
                    time.sleep(.045)

                down, ret, esc, f12 = 0xFF54, 0xFF0D, 0xFF1B, 0xFFc9
                press(f12)
                for _ in range(15): press(down)
                press(ret)  # Cheats page
                press(ret)  # health
                press(down); press(ret)  # ammo
                press(down); press(ret)  # invincibility
                press(esc)
                press(down); press(ret)  # enhancements
                for _ in range(4): press(down)
                press(ret)  # no knockback
                press(down); press(ret)  # skip startup intro on next launch
                press(esc); press(f12)
                cheats = Path(tmp, "zt_cheats.cfg").read_text()
                enh = Path(tmp, "zt_enhancements.cfg").read_text()
                for key in ("infinite_health", "infinite_ammo", "invincibility"):
                    assert f"{key}=1" in cheats, (key, cheats)
                for key in ("disable_player_knockback", "skip_intro_parts"):
                    assert f"{key}=1" in enh, (key, enh)
                # Ordinary keys are no longer intercepted by the intro-skip option.
                for _ in range(4): press(0x0020)
                assert proc.poll() is None, err.read_text()[-1500:]
                press(esc)
                proc.wait(timeout=10)
                assert proc.returncode == 0, err.read_text()[-2000:]
                assert "native game stopped" not in err.read_text()
                print(f"PASS R165 live F12 cheats, knockback, intro skipping, and exit: {program}")
                x11.XCloseDisplay(display)
            finally:
                if proc is not None and proc.poll() is None:
                    proc.terminate(); proc.wait(timeout=10)
                server.terminate(); server.wait(timeout=5)


if __name__ == "__main__":
    main()
