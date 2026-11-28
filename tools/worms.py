"""The one local door to the shared emulator and to the game's files.

Every tool here reaches `dos_emulator` through this module. It carries what is
specific to Worms: where the files are, which executable is reconstructed,
where its objects sit, and what WORMS.BAT set up around it.

This file is the project's own; it is not a transcription of anything.
"""
import os
import sys

REPO = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
GAME_DIR = os.path.join(REPO, "game")          # the guest's C:
CD_SUBDIR = "cd"                               # the guest's D:, inside C:'s host directory
EXE = os.path.join(GAME_DIR, "BIN", "WRMS.EXE")
# The disc as GOG ships it: a cue sheet naming the data track and 17 Ogg files.
CD_SHEET = os.path.join(GAME_DIR, "WORMS.DAT")

# The flat image: the two LE objects at their LE bases plus LOAD_DELTA, every
# fixup applied. Offset N in it is linear address N. See docs/executable.md.
IMAGE = os.path.join(REPO, "out", "WRMS.img")
LOAD_DELTA = 0x100000

# From the LE header.
CODE_BASE, CODE_END = 0x110000, 0x153907       # object 1, R|X
DATA_BASE, DATA_END = 0x160000, 0x381200       # object 2, R|W; stack at its top
ENTRY = 0x14A564
STACK_TOP = 0x381200

# What WORMS.BAT sets before `C:\bin\wrms`, and the card GOG's DOSBox
# configuration describes (sbbase 220, irq 7, dma 1, hdma 5, sb16).
ENVIRONMENT = (
    "COMSPEC=C:\\COMMAND.COM",
    "PATH=C:\\",
    "DOS4G=quiet",
    "WORMSCFG=C:\\WORMS.CFG",
    "WORMSCD=D:",
    "BLASTER=A220 I7 D1 H5 T6",
)
PROGRAM_PATH = "C:\\BIN\\WRMS.EXE"

_img = None


def image():
    """The flat image, built if it is not there yet."""
    global _img
    if _img is None:
        if not os.path.exists(IMAGE):
            from dos_emulator.le import LE
            os.makedirs(os.path.dirname(IMAGE), exist_ok=True)
            with open(IMAGE, "wb") as f:
                f.write(LE(open(EXE, "rb").read()).image(LOAD_DELTA))
        _img = open(IMAGE, "rb").read()
    return _img
