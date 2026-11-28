#!/usr/bin/env python3
"""Tile images into one contact sheet: sheet.py OUT.png IN.png... (project tooling)"""
import sys
import pygame

ims = [pygame.image.load(f) for f in sys.argv[2:]]
w = max(i.get_width() for i in ims)
h = max(i.get_height() for i in ims)
s = pygame.Surface((w * 2 + 8, (h + 8) * ((len(ims) + 1) // 2)))
s.fill((255, 0, 255))
for n, i in enumerate(ims):
    s.blit(i, ((n % 2) * (w + 8), (n // 2) * (h + 8)))
pygame.image.save(s, sys.argv[1])
