#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-2.0-or-later
"""Build WRMS.EXE from reconstruct/src and compare it with the game's file.

    uv run python tools/build_exe.py [--out out/WRMS.rebuilt.exe]

tools/rebuild.py lays out the code object from the units. This writes it into
a copy of the game's LE executable: every page of the code object is replaced by
the rebuilt bytes, each address field turned back into what the file holds there
(the offset within the object it points into, which the loader adds the object's
base to), and then the whole file is compared with the original.

What is not rebuilt is the original's: the DOS stub and LE header, the data
object (the game's content, read at run time and never kept), the runtime
library at the end of the code object, and the LE fixup table, which says
which 4-byte fields are addresses. The fixup table is checked, not trusted: its
locations in the units' range are compared with the fields the units' own
objects hold. Hand-written assembly writes the addresses it uses as constants,
so those are counted apart.

The exit status is 0 only if the rebuilt file equals the game's.
"""
import argparse
import hashlib
import struct
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import rebuild as R   # noqa: E402
import worms          # noqa: E402
from dos_emulator.le import LE   # noqa: E402


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--out", default=str(Path(worms.REPO) / "out" / "WRMS.rebuilt.exe"))
    args = ap.parse_args()

    original = Path(worms.EXE).read_bytes()
    le = LE(original)
    delta = worms.LOAD_DELTA
    o1 = le.objects[0]
    if o1.base + delta != worms.CODE_BASE or o1.vsize != worms.CODE_END - worms.CODE_BASE:
        sys.exit("object 1 is not the code object")
    (image, sizes, units, rebuilt, ours, overlaps, gaps, unresolved, skipped, fields,
     original_code) = R.make()
    if unresolved or overlaps:
        sys.exit(f"the rebuild is not clean: {len(unresolved)} unresolved, {len(overlaps)} overlapping")

    fix = {}                                 # object offset -> (width, type)
    for obj, page_off, src, src_type, target in le.fixups():
        if obj is o1:
            fix[page_off + src] = (4 if src_type in (7, 8) else 2, src_type)
    page = le.page_size
    new = bytearray(original)
    problems = []
    obj = bytearray(rebuilt)               # a field may cross a page, so the object is rewritten whole
    old = bytearray()
    for k in range(o1.page_count):
        phys, _ = le.page_map[o1.page_index - 1 + k]
        at = le.h["data_pages_off"] + (phys - 1) * page
        old += original[at:at + min(page, o1.vsize - k * page)]
    for o, (width, st) in fix.items():
        if st == 7:
            lin = struct.unpack_from("<I", rebuilt, o)[0]
            owner = next((x for x in le.objects if x.base <= lin - delta < x.end), None)
            if owner is None:
                problems.append(f"{o + worms.CODE_BASE:#x}: {lin:#x} is in no object")
                continue
            struct.pack_into("<I", obj, o, lin - delta - owner.base)
        else:                                # the 16-bit field, and a self-relative one, are the original's
            obj[o:o + width] = old[o:o + width]
    for k in range(o1.page_count):
        phys, _ = le.page_map[o1.page_index - 1 + k]
        at = le.h["data_pages_off"] + (phys - 1) * page
        want = min(page, o1.vsize - k * page)
        new[at:at + want] = obj[k * page:k * page + want]

    # the fixup table against the units' own
    mine = set()
    for u in units:
        for module, si, f in u.fixups:
            if f.size() == 4 and not f.self_rel:
                mine.add(u.at(f.off) - worms.CODE_BASE)
    spans = [(u.at(0) - worms.CODE_BASE, u.at(0) - worms.CODE_BASE + len(u.data), u) for u in units]
    inside = lambda o: next((u for a, b, u in spans if a <= o < b), None)
    only_le = [o for o, (w, t) in fix.items() if w == 4 and t == 7 and inside(o) is not None and o not in mine]
    only_ours = [o for o in mine if o not in fix]
    asm_only = [o for o in only_le if inside(o).kind == "assembly"]
    other_only = [o for o in only_le if inside(o).kind != "assembly"]

    out = Path(args.out)
    out.parent.mkdir(exist_ok=True)
    out.write_bytes(new)
    differ = [i for i in range(len(original)) if original[i] != new[i]] if len(original) == len(new) else None
    flat_new = LE(bytes(new)).image(delta)
    flat_ok = flat_new == image
    print(f"{out}: {len(new):,} bytes; the game's file {len(original):,}")
    print(f"  sha256 rebuilt {hashlib.sha256(new).hexdigest()[:16]}  game {hashlib.sha256(original).hexdigest()[:16]}")
    print(f"  code object pages rewritten: {o1.page_count}; address fields written from the units' values: "
          f"{sum(1 for o in fix if fix[o][1] == 7):,}")
    print(f"  fixup table vs the units' fields: {len(only_le)} locations only in the table "
          f"({len(asm_only)} in hand-written assembly, written there as constants, {len(other_only)} in compiled code), "
          f"{len(only_ours)} only in the units")
    for o in other_only[:10]:
        print(f"    table only: {o + worms.CODE_BASE:#x} in {Path(inside(o).path).name}")
    for o in only_ours[:10]:
        print(f"    unit only: {o + worms.CODE_BASE:#x}")
    for line in problems[:10]:
        print(f"  problem: {line}")
    if differ is None:
        print("  the files differ in length")
    else:
        print(f"  bytes differing from the game's file: {len(differ):,}")
        for i in differ[:10]:
            print(f"    file offset {i:#x}")
    print(f"  the loader's flat image of the rebuilt file equals the rebuilt layout: {flat_ok}")
    print(f"  the loader's flat image of the rebuilt file equals the game's: {flat_new == image}")
    return 0 if differ == [] and not problems else 1


if __name__ == "__main__":
    sys.exit(main())
