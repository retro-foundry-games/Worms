#!/usr/bin/env python3
"""Run WRMS.EXE under the emulator: the reference.

    uv run python tools/run.py                       # a window
    uv run python tools/run.py --shots 3 --shot-every 2 --shot-dir out/shots

The machine is dos_emulator's flat-mode 386 with DOS/4GW's services; what is
specific to Worms goes in `WormsMachine`.

This file is the project's own tooling; it is not a transcription.
"""
import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import mscdex
import sb16
import worms

import dos_emulator
from dos_emulator import FlatMachine


class WormsMachine(FlatMachine):
    """C: is game/, D: is the CD's data track at game/cd, and the environment
    is the one WORMS.BAT builds."""

    def __init__(self, exe, **kw):
        kw.setdefault("vsync_hz", 70.0)
        kw.setdefault("sb_irq", 7)
        kw.setdefault("sb_dma", 1)
        kw.setdefault("sb_version", (4, 5))
        super().__init__(exe, **kw)
        if self.sb is not None:
            self.sb.__class__ = sb16.SoundBlaster16
        self.cd = mscdex.Mscdex(mscdex.Disc(worms.CD_SHEET), drive=3, log=self._fop)

    def rm_interrupt(self, intno, regs):
        if intno == 0x2F:
            read = lambda a, n: bytes(self.uc.mem_read(a, n))
            if self.cd.int2f(regs, read, self.uc.mem_write):
                self.int_counts[intno] += 1
                return True
        return super().rm_interrupt(intno, regs)

    def _mouse(self):
        # INT 33h takes and returns 16-bit registers. The shim reads the whole
        # of ECX and EDX under a flat machine, and the position the game warps
        # the pointer to came back with its upper half.
        before = self.mouse_pos
        super()._mouse()
        if self.mouse_pos is not before:
            self.mouse_pos = (self.mouse_pos[0] & 0xFFFF, self.mouse_pos[1] & 0xFFFF)

    def report(self, out=print):
        super().report(out)
        out(f"=== MSCDEX calls: {self.cd.counts} ===")

    def _env_setup(self, blaster):
        env = b"".join(s.encode("ascii") + b"\x00" for s in worms.ENVIRONMENT)
        env += b"\x00\x01\x00" + worms.PROGRAM_PATH.encode("ascii") + b"\x00"
        self.uc.mem_write(self.env_seg * 16, env)

    def _str(self, seg, off, *a, **kw):
        s = super()._str(seg, off, *a, **kw)
        if s[:2].upper() == "D:":
            s = "C:\\" + worms.CD_SUBDIR + "\\" + s[2:].lstrip("\\/")
        return s


def make_machine(args):
    return WormsMachine(args.program, blaster=True, max_insns=1 << 62,
                        cmdline=args.cmdline, load_delta=worms.LOAD_DELTA,
                        trace_blocks=int(os.environ.get("WORMS_TRACE", "0")))


def main():
    argv = sys.argv[1:]
    if not argv or argv[0].startswith("-"):
        argv = [worms.EXE, "--game-dir", worms.GAME_DIR, "--blaster"] + argv
    dos_emulator.main(argv, make_machine=make_machine)


if __name__ == "__main__":
    main()
