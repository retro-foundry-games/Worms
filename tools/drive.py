#!/usr/bin/env python3
"""Send commands to a running reference's control socket: project tooling.

    drive.py out/ctl.sock "cmd" "sleep 2" "cmd" ...
"""
import socket
import sys
import time

path = sys.argv[1]
for c in sys.argv[2:]:
    if c.startswith("sleep "):
        time.sleep(float(c[6:]))
        continue
    s = socket.socket(socket.AF_UNIX)
    s.connect(path)
    s.sendall((c + "\n").encode())
    print(">", c, "|", s.recv(65536).decode().strip()[:300], flush=True)
    s.close()
