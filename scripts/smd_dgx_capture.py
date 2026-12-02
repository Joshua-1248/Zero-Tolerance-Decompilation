#!/usr/bin/env python3
"""R140: repeatable, read-only-default SMD DGX Genesis reference capture.

Requires the USER'S own original ROM loaded in SMD DGX standalone on Linux.
No part of the emulator is linked into Zero Tolerance's native PC binaries.
Network connection is loopback only; must specify the SMD DGX bridge port.
No ROM image is collected or included in releases. Captures stay local.
"""
import argparse
import base64
import json
import socket
import struct
import zlib
from pathlib import Path

STARTUP_PCS = (0x002CEC, 0x001F72, 0x002FA0, 0x000E238, 0x0029DA, 0x05755E, 0x00079A)

class Bridge:
    def __init__(self, port):
        self.sock = socket.create_connection(("127.0.0.1", port), timeout=8)
        self.sock.settimeout(30)
        self.buffer = b""

    def command(self, line):
        self.sock.sendall(line.encode("ascii") + b"\n")
        while b"\n" not in self.buffer:
            data = self.sock.recv(65536)
            if not data:
                raise RuntimeError("SMD DGX closed the connection")
            self.buffer += data
            if len(self.buffer) > 8_000_000:
                raise RuntimeError("SMD DGX response exceeded 8 MiB")
        response, self.buffer = self.buffer.split(b"\n", 1)
        if response.startswith(b"err"):
            raise RuntimeError(response.decode(errors="replace"))
        if not response.startswith(b"ok"):
            raise RuntimeError("unexpected SMD DGX reply")
        return response[2:].strip().decode("ascii", errors="replace")

    def close(self):
        self.sock.close()

def capture_png(b64, width, height):
    raw = base64.b64decode(b64, validate=True)
    if width <= 0 or height <= 0 or width * height > 1024 * 1024:
        raise ValueError("unexpected SMD DGX framebuffer size")
    if len(raw) != width * height * 2:
        raise ValueError("invalid framebuffer size")
    rows = bytearray()
    for y in range(height):
        rows.append(0)
        for x in range(width):
            i = 2 * (y * width + x)
            p = raw[i] | raw[i + 1] << 8
            rows.extend((((p >> 11) & 31) * 255 // 31,
                         ((p >> 5) & 63) * 255 // 63,
                         (p & 31) * 255 // 31))
    def chunk(name, payload):
        return (struct.pack(">I", len(payload)) + name + payload +
                struct.pack(">I", zlib.crc32(name + payload) & 0xFFFFFFFF))
    return (b"\x89PNG\r\n\x1a\n" +
            chunk(b"IHDR", struct.pack(">IIBBBBB", width, height, 8, 2, 0, 0, 0)) +
            chunk(b"IDAT", zlib.compress(rows, 6)) + chunk(b"IEND", b""))

def sample(bridge, directory, suffix):
    record = {
        "status": bridge.command("status"),
        "registers_68000": bridge.command("regs68k"),
        "vdp": bridge.command("vdp"),
        "rom_asset_descriptor_12D43E_hex": bridge.command("read 12D43E 8"),
    }
    frame = bridge.command("frame full").split(" ", 8)
    if len(frame) == 9:
        width, height, *other = (int(s) for s in frame[:8])
        record["frame_geometry"] = [width, height, *other]
        (directory / f"{suffix}.png").write_bytes(capture_png(frame[8], width, height))
    else:
        record["screenshot_warning"] = "Unexpected debugger framebuffer format"
    return record

def main():
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument("--port", type=int, help="SMD DGX loopback bridge port (usually 27042)")
    ap.add_argument("--capture", action="store_true", help="Actually collect live reference state")
    ap.add_argument("--frames", type=int, default=1, help="Frames to advance after initial capture (0-600)")
    ap.add_argument("--watch-menu", action="store_true", help="Install original menu execute breakpoints")
    ap.add_argument("--out", default="local_smd_dgx_capture", help="Local output directory, never packaged")
    args = ap.parse_args()
    if not args.capture:
        print("SMD DGX capture plan (no emulator connection or ROM needed):")
        print("  Boot the user's exact retail Zero Tolerance ROM in smd_dgx_qt6.")
        print("  python3 scripts/smd_dgx_capture.py --port 27042 --capture --frames 60")
        print("  Optional --watch-menu installs execute breakpoints at:")
        print("  " + ", ".join(f"0x{pc:06X}" for pc in STARTUP_PCS))
        print("  Output includes 68000 registers, VDP registers, descriptor header and screenshots.")
        return
    if args.port is None or not 1 <= args.port <= 65535:
        ap.error("--capture requires an explicit valid --port; never guess a running session")
    if not 0 <= args.frames <= 600:
        ap.error("--frames must be in range 0..600")
    out = Path(args.out)
    bridge = Bridge(args.port)
    try:
        ident = bridge.command("ping")
        if not ident.startswith("smd_dgx "):
            raise RuntimeError("not an SMD DGX bridge")
        # No ROM hash is exposed by this debugger endpoint: record identity,
        # but never claim this has verified the user's retail SHA-256.
        if args.watch_menu:
            for pc in STARTUP_PCS:
                bridge.command(f"bpadd x {pc:x} {pc:x} cpu=m68k vdp=0")
        out.mkdir(parents=True, exist_ok=True)
        record = {"identity": ident,
                  "limitations": "Debugger identifies ROM by title/CRC, not SHA-256; confirm retail ROM separately."}
        record["before"] = sample(bridge, out, "before")
        if args.frames:
            record["stepframe"] = bridge.command(f"stepframe {args.frames}")
            record["after"] = sample(bridge, out, "after")
        (out / "capture.json").write_text(json.dumps(record, indent=2) + "\n")
        print(f"SMD DGX local capture saved: {out.resolve()}")
    finally:
        bridge.close()

if __name__ == "__main__":
    main()
