#!/usr/bin/env python3
"""A control-socket `screen` dump (SCRN) to PNG, scaled 3x: project tooling.

    scrn.py IN.scrn OUT.png
"""
import struct
import sys

import pygame

d = open(sys.argv[1], "rb").read()
w, h = struct.unpack_from("<HH", d, 4)
pal = [tuple(d[8 + 3 * i: 11 + 3 * i]) for i in range(256)]
idx = d[776: 776 + w * h]
s = pygame.image.frombuffer(b"".join(bytes(pal[i]) for i in idx), (w, h), "RGB")
pygame.image.save(pygame.transform.scale(s, (w * 3, h * 3)), sys.argv[2])
