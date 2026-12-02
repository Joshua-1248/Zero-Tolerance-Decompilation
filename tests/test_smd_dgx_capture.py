#!/usr/bin/env python3
"""ROM-free protocol fixture, not proof the Qt6 debugger runs on Linux."""
from __future__ import annotations
import base64
import json
import socket
import subprocess
import sys
import tempfile
import threading
from pathlib import Path

SCRIPT = Path(__file__).resolve().parents[1] / "scripts" / "smd_dgx_capture.py"


def fake_server(server, commands):
    try:
        conn, _ = server.accept()
        with conn:
            stream = conn.makefile("rb")
            pixels = base64.b64encode(bytes([0, 248, 224, 7])).decode("ascii")
            responses = {
                "ping": "ok smd_dgx name=Zero_Tolerance serial=TEST crc=1234",
                "status": "ok paused=1 pc=001F72 running=1",
                "regs68k": "ok pc=001F72 d0=2820 d1=E000",
                "vdp": "ok reg=00000000",
                "read 12D43E 8": "ok 0000010000030002",
                "frame full": f"ok 2 1 0 0 2 1 2 1 {pixels}",
                "stepframe 2": "ok pc=001F72 stops=2 frames=2",
            }
            while True:
                line = stream.readline()
                if not line:
                    break
                request = line.decode().strip()
                commands.append(request)
                response = responses.get(request)
                conn.sendall(((response or "err unexpected-command") + "\n").encode())
    finally:
        server.close()


def main():
    with socket.socket(socket.AF_INET, socket.SOCK_STREAM) as listener:
        listener.bind(("127.0.0.1", 0))
        listener.listen(1)
        port = listener.getsockname()[1]
        calls = []
        worker = threading.Thread(target=fake_server, args=(listener, calls), daemon=True)
        worker.start()
        with tempfile.TemporaryDirectory(prefix="zt_dgx_test_") as folder:
            result = subprocess.run(
                [sys.executable, str(SCRIPT), "--port", str(port), "--capture",
                 "--frames", "2", "--out", folder],
                capture_output=True, text=True, timeout=25,
            )
            assert result.returncode == 0, (result.stdout, result.stderr)
            info = json.loads((Path(folder) / "capture.json").read_text())
            assert "name=Zero_Tolerance" in info["identity"]
            assert info["before"]["rom_asset_descriptor_12D43E_hex"] == "0000010000030002"
            assert info["stepframe"] == "pc=001F72 stops=2 frames=2"
            assert (Path(folder) / "before.png").read_bytes().startswith(b"\x89PNG\r\n\x1a\n")
            assert (Path(folder) / "after.png").read_bytes().startswith(b"\x89PNG\r\n\x1a\n")
        worker.join(4)
        assert not worker.is_alive()
        assert calls == ["ping", "status", "regs68k", "vdp",
                         "read 12D43E 8", "frame full", "stepframe 2",
                         "status", "regs68k", "vdp", "read 12D43E 8", "frame full"]
        print("PASS R140 SMD DGX capture protocol, two snapshots and PNG generation")


if __name__ == "__main__":
    main()
