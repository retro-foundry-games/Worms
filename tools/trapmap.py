#!/usr/bin/env python3
"""Place the runner's addresses in the routines that contain them.

    WORMS_BREAK=0x13adca runner/worms > out/log        # or any run that faulted
    uv run python tools/trapmap.py log out/log

    WORMS_SITES=out/sites.txt runner/wormsn            # every trap site
    uv run python tools/trapmap.py sites out/sites.txt

    uv run python tools/trapmap.py at 0x13af8d ...

Routines are the code map's (out/codemap.json, from tools/codemap.py --json).
`log` follows each [break], [dump] and [cpu] report with a backtrace: the
reported address, then every stack word that has a `call` just before it.
The code keeps no frame chain, so a stale return address left on the stack
can appear among the live ones. Names are this project's reading, not the
binary's, and a guess says so. This file is the project's own tooling; it is
not a transcription.
"""
import bisect
import collections
import json
import os
import re
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import worms

NAMES = {
    0x11691b: "unchain to Mode X and clear the planes",
    0x116210: "timer ISR (INT 08h)",
    0x116420: "keyboard ISR (INT 09h)",
    0x13a900: "sound ISR (INT 0Fh): repoint DMA, acknowledge, mix",
    0x13adca: "start the sound DMA (guess)",
    0x13b968: "MSCDEX request through DPMI 0300h",
    0x13ea65: "network setup; stores getenv(\"WORMSCFG\")",
    0x14a42c: "getenv (Watcom)",
    0x14a830: "load DS from a word in the code segment (Watcom)",
    0x14a85f: "get a vector (Watcom: INT 21h AH=35h / AX=2502h)",
    0x14a893: "set a vector (Watcom: INT 21h AH=25h / AX=2504h)",
}


# Entered by address, never called: the code map folds each into the routine
# before it.
HANDLERS = (0x116210, 0x116420, 0x13a900)


class Map:
    def __init__(self):
        path = os.path.join(worms.REPO, "out", "codemap.json")
        if not os.path.exists(path):
            sys.exit("out/codemap.json is missing: run tools/codemap.py --json out/codemap.json")
        spans = {r["start"]: r["span"] for r in json.load(open(path))["routines"]}
        for h in HANDLERS:
            for start, span in list(spans.items()):
                if start < h < start + span:
                    spans[start], spans[h] = h - start, start + span - h
        self.routines = sorted(spans.items())
        self.starts = [s for s, _ in self.routines]
        self.image = worms.image()

    def routine_of(self, a):
        i = bisect.bisect_right(self.starts, a) - 1
        if i >= 0 and a < self.starts[i] + self.routines[i][1]:
            return self.starts[i]
        return None

    def describe(self, a):
        r = self.routine_of(a)
        if r is None:
            where = "in no mapped routine" if worms.CODE_BASE <= a < worms.CODE_END else "outside the code"
            return f"{a:#08x}  {where}"
        name = NAMES.get(r, "")
        return f"{a:#08x}  sub_{r:x}+{a - r:#x}" + (f"  {name}" if name else "")

    def is_return_address(self, a):
        """True if the bytes before `a` are a call: rel32, or FF /2."""
        if not worms.CODE_BASE + 7 <= a < worms.CODE_END:
            return False
        b = lambda back: self.image[a - back]
        if b(5) == 0xE8:
            target = (a + int.from_bytes(self.image[a - 4:a], "little", signed=True)) & 0xFFFFFFFF
            if worms.CODE_BASE <= target < worms.CODE_END:
                return True
        if b(2) == 0xFF and (b(1) & 0xF8) in (0xD0, 0x10) and b(1) & 7 not in (4, 5):
            return True
        if b(3) == 0xFF and (b(2) & 0xF8) == 0x50 and b(2) & 7 != 4:
            return True
        if b(6) == 0xFF and (b(5) == 0x15 or ((b(5) & 0xF8) == 0x90 and b(5) & 7 != 4)):
            return True
        return b(7) == 0xFF and b(6) == 0x14


def annotate_log(m, path):
    # A breakpoint names its address first; the other reports end with it.
    pc = re.compile(r"\[break\] (0x[0-9a-f]+)|\[(?:dump|cpu|watch)\].*\bat (0x[0-9a-f]+)")
    for line in open(path, errors="replace"):
        line = line.rstrip("\n")
        print(line)
        hit = pc.search(line)
        if hit:
            print("      pc   " + m.describe(int(hit.group(1) or hit.group(2), 16)))
        if re.search(r"\[(?:break|cpu)\] stack:", line):
            for word in line.split("stack:", 1)[1].split():
                a = int(word, 16)
                if m.is_return_address(a):
                    print("      from " + m.describe(a))


def table(m, path):
    per = collections.defaultdict(collections.Counter)
    for line in open(path):
        eip, kind, n = line.split()
        eip = int(eip, 16)
        r = m.routine_of(eip)
        per[r if r is not None else eip][f"{kind}@{eip:#x}"] += int(n)
    for start, kinds in sorted(per.items(), key=lambda kv: -sum(kv[1].values())):
        print(f"{start:#08x}  {sum(kinds.values()):9d}  {NAMES.get(start, '')}")
        print(" " * 19 + ", ".join(f"{k} x{v}" for k, v in kinds.most_common(4)))


def main():
    if len(sys.argv) < 3 or sys.argv[1] not in ("log", "sites", "at"):
        sys.exit(__doc__)
    m = Map()
    if sys.argv[1] == "at":
        for a in sys.argv[2:]:
            print(m.describe(int(a, 16)))
    elif sys.argv[1] == "log":
        annotate_log(m, sys.argv[2])
    else:
        table(m, sys.argv[2])


if __name__ == "__main__":
    main()
