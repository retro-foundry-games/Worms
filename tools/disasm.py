#!/usr/bin/env python3
"""Disassemble the flat image.

Addresses are **linear addresses** throughout - offset N in out/WRMS.img is
linear N, because the objects are placed at their LE bases plus 0x100000. The
listing annotates what it can prove: an immediate that lands on the first
byte of a printable string in the data object is shown as that string.

    uv run python tools/disasm.py 0x14a564 -n 80
    uv run python tools/disasm.py 0x13b900 -e 0x13bc00

This file is the project's own tooling; it is not a transcription.
"""
import argparse
import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import worms

from capstone import Cs, CS_ARCH_X86, CS_MODE_32


def dstring(addr, maxlen=72):
    """The string at linear `addr`, if that is what is there."""
    d = worms.image()
    if not (worms.DATA_BASE <= addr < len(d)):
        return None
    # A real reference points at a string's *first* byte; without this the
    # annotator reports the tail of a neighbouring string for any small
    # constant, which makes a listing look informative and is worse than none.
    if d[addr - 1] != 0:
        return None
    out = bytearray()
    a = addr
    while a < len(d) and d[a] and len(out) < maxlen:
        c = d[a]
        if c < 0x20 and c not in (9, 10, 13):
            return None
        out.append(c)
        a += 1
    if len(out) < 4 or a >= len(d) or d[a] != 0:
        return None
    return out.decode("latin1")


def disasm(start, count=None, end=None, annotate=True):
    d = worms.image()
    md = Cs(CS_ARCH_X86, CS_MODE_32)
    md.detail = False
    stop = end if end is not None else len(d)
    lines = []
    n = 0
    for ins in md.disasm(d[start:stop], start):
        txt = "%-8s %s" % (ins.mnemonic, ins.op_str)
        note = ""
        if annotate:
            for tok in ins.op_str.replace(",", " ").replace("[", " ").replace("]", " ").split():
                if tok.startswith("0x"):
                    try:
                        v = int(tok, 16)
                    except ValueError:
                        continue
                    s = dstring(v)
                    if s:
                        note = "  ; %r" % s
                        break
        lines.append("%06x  %-20s %s%s" % (ins.address, ins.bytes.hex(), txt, note))
        n += 1
        if count and n >= count:
            break
    return lines


def main():
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument("addr", help="linear address, e.g. 0x14a564")
    ap.add_argument("-n", "--count", type=int, default=40)
    ap.add_argument("-e", "--end", default=None)
    args = ap.parse_args()
    start = int(args.addr, 0)
    end = int(args.end, 0) if args.end else None
    for line in disasm(start, args.count if not end else None, end):
        print(line)


if __name__ == "__main__":
    main()
