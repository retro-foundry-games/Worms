#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-2.0-or-later
"""Rebuild the code object of WRMS.EXE from reconstruct/src and compare it with
the original, byte for byte.

    uv run python tools/rebuild.py [--write] [--json]

Each unit is built as bytematch.py builds it (C and C++ by Watcom, .S by GNU
as), placed at the address of its first function, and its linker fields are
resolved against the layout of this run: a function of a unit is where its unit
and its offset put it, a name of symbols.txt or dat_/sub_ is where the table
says (the game's data is not rebuilt), a table or label of the unit is its base
plus the field. Nothing is read from the original to resolve a field, but the
constants a unit keeps in CONST, which are found in the original's data by
content.

Bytes no unit produces are the original's, counted apart: the padding between
objects, the initial values and strings of the game that lead an object, and the
runtime library, which is not reconstructed. The comparison is over the bytes the
units produce.

    --pinned  place each function at the address the table gives it, not behind
              the one before: a function of another length then changes its own
              bytes and the references to it, not the whole rest of its unit
    --write   also write out/WRMS.rebuilt.img: the original's image with its code
              object replaced by the rebuilt one
    --json    the result as JSON

The exit status is 0 only if every byte of ours equals the original's and every
field resolved.
"""
import argparse
import bisect
import json
import re
import struct
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import bytematch as B   # noqa: E402
import worms            # noqa: E402

RUNTIME = 0x14a28a      # the Watcom runtime library starts here
OUT = Path(worms.REPO) / "out"


class Unit:
    def __init__(self, path, base, data, kind):
        self.path, self.base, self.data, self.kind = path, base, data, kind
        self.defined = {}      # plain function name -> address of this layout
        self.fixups = []       # (module, fixup), C units only
        self.lead = 0          # bytes of the original's values at the start
        self.consts = {}       # segment index -> bytes, a CONST segment
        self.pins = []         # (offset, address): each function's, for --pinned
        self.pinned = False

    def at(self, off):
        """The address of the byte at offset `off` of the unit."""
        if not self.pinned:
            return self.base + off
        k = bisect.bisect_right(self.pins, (off, 1 << 40)) - 1
        o, a = self.pins[max(k, 0)]
        return a + off - o


def build_c(path, table, image):
    text = Path(path).read_text()
    m = re.search(r"/\*\s*wcc-flags:(.*?)\*/", text)
    flags = m.group(1).split() if m else B.FLAGS
    modules, out = B.compile_unit(path, text, flags)
    if modules is None:
        sys.exit(f"{path}: {out}")
    firsts = [B.address_of(min((p[2], p[0]) for p in mod.publics if p[1] == si)[1], table)
              for mod, si, _ in B.code_segments(modules) if any(p[1] == si for p in mod.publics)]
    lead = next((B.LEADS[a] for a in firsts if a in B.LEADS), None)
    if lead is not None:
        modules, out = B.compile_unit(path, text, flags, B.LEAD_TEXT % B.DATA[lead])
        if modules is None:
            sys.exit(f"{path}: {out}")
    segs = list(B.code_segments(modules))
    if len(segs) != 1 or len(modules) != 1:
        sys.exit(f"{path}: one module with one code segment expected")
    module, si, seg = segs[0]
    publics = sorted((p[2], p[0]) for p in module.publics if p[1] == si)
    end = len(seg.data)
    if lead is not None:
        end = next(o for o, n in publics if B.undecorate(n) == B.LEAD_NAME)
        publics = [(o, n) for o, n in publics if B.undecorate(n) != B.LEAD_NAME]
    first = publics[0]
    base = B.address_of(first[1], table)
    if base is None:
        sys.exit(f"{path}: no address for {first[1]}")
    base -= first[0]
    unit = Unit(path, base, bytearray(seg.data[:end]), "C++" if str(path).endswith(".cpp") else "C")
    unit.lead = B.DATA[lead] if lead is not None else 0
    for o, n in publics:
        unit.defined[B.undecorate(n)] = base + o
        unit.pins.append((o, B.address_of(n, table)))
    unit.fixups = [(module, si, f) for f in module.fixups if f.seg == si and f.off < end]
    for i, s in enumerate(module.segments):
        if s is not None and i != si and s.cls.upper() != "CODE" and s.size:
            unit.consts[i] = bytes(s.data)
    unit.module = module
    return unit


def build_asm(path, table):
    built = B.assemble_unit(path, table)
    if isinstance(built, str):
        sys.exit(f"{path}: {built}")
    names, base, code, placed = built
    unit = Unit(path, base, bytearray(code), "assembly")
    unit.defined = {n: placed[n] for _, n in names}
    unit.pins = [(a - base, a) for a, _ in names]
    return unit


def find_const(image, data):
    found, at = [], image.find(data, worms.DATA_BASE, worms.DATA_END)
    while at >= 0 and len(found) < 2:
        found.append(at)
        at = image.find(data, at + 1, worms.DATA_END)
    return found[0] if len(found) == 1 else None


def resolve(units, table, image):
    """Write each field of each C unit; return what could not be resolved."""
    defined = {}
    for u in units:
        for n, a in u.defined.items():
            defined[n] = a
    unresolved, skipped, fields = [], 0, 0
    for u in units:
        const_base = {}
        for module, si, f in u.fixups:
            if f.size() != 4:
                skipped += 1
                continue
            name = module.target_name(f)
            method = f.target[0] & 3
            raw = struct.unpack_from("<i", u.data, f.off)[0]
            if method == 2:
                plain = B.undecorate(name)
                target = defined.get(plain)
                if target is None:
                    target = B.address_of(name, table)
            elif method == 0 and f.target[1] == si:
                target = 0
            elif method == 0 and f.target[1] in u.consts:
                d = f.target[1]
                if d not in const_base:
                    const_base[d] = find_const(image, u.consts[d])
                target = const_base[d]
            else:
                target = None
            if target is None:
                unresolved.append(f"{Path(u.path).name}+{f.off:#x}: {name}")
                continue
            value = target + raw + f.disp
            if method == 0 and f.target[1] == si:
                value = u.at(value)
            if f.self_rel:
                value -= u.at(f.off) + 4
            struct.pack_into("<I", u.data, f.off, value & 0xffffffff)
            fields += 1
    return unresolved, skipped, fields


def make(pinned=False):
    """Build every unit and lay out the code object: (image, sizes, units, rebuilt,
    ours, overlaps, gaps, unresolved, skipped, fields, original)."""
    image, table, sizes = worms.image(), B.symbols(), B.spans()
    units = [build_asm(u, table) if u.endswith(".S") else build_c(u, table, image) for u in B.all_units()]
    units.sort(key=lambda u: u.base)
    if pinned:
        for u in units:
            u.pinned = True
            u.defined = {n: a for n, a in ((n, B.address_of(n, table)) for n in u.defined) if a is not None} \
                if u.kind != "assembly" else u.defined
    unresolved, skipped, fields = resolve(units, table, image)

    size = worms.CODE_END - worms.CODE_BASE
    rebuilt = bytearray(size)
    ours = bytearray(size)          # 1 where a unit made the byte, 2 where it copied the game's values
    overlaps = []
    for u in units:
        pieces = [(0, len(u.data))]
        if u.pinned:
            cuts = [o for o, _ in u.pins] + [len(u.data)]
            pieces = [(a, b) for a, b in zip(cuts, cuts[1:]) if b > a]
            if u.pins[0][0] > 0:
                pieces.insert(0, (0, u.pins[0][0]))
        for a, b in pieces:
            at = u.at(a) - worms.CODE_BASE
            if at < 0 or at + (b - a) > size:
                sys.exit(f"{u.path}: outside the code object")
            for k in range(b - a):
                if ours[at + k] == 1:
                    overlaps.append(u.at(a) + k)
                rebuilt[at + k] = u.data[a + k]
                ours[at + k] = 1
        if u.lead:
            at = u.at(0) - worms.CODE_BASE
            rebuilt[at:at + u.lead] = image[u.at(0):u.at(0) + u.lead]
            ours[at:at + u.lead] = bytes([2]) * u.lead
    original = bytes(image[worms.CODE_BASE:worms.CODE_END])
    gaps = {"between": 0, "runtime": 0}
    for k in range(size):
        if not ours[k]:
            rebuilt[k] = original[k]
            gaps["runtime" if worms.CODE_BASE + k >= RUNTIME else "between"] += 1
    return image, sizes, units, rebuilt, ours, overlaps, gaps, unresolved, skipped, fields, original


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--pinned", action="store_true")
    ap.add_argument("--write", action="store_true")
    ap.add_argument("--json", action="store_true")
    args = ap.parse_args()
    (image, sizes, units, rebuilt, ours, overlaps, gaps, unresolved, skipped, fields,
     original) = make(args.pinned)
    size = len(rebuilt)
    made = sum(1 for k in range(size) if ours[k] == 1)
    values = sum(1 for k in range(size) if ours[k] == 2)
    differ = [k for k in range(size) if ours[k] == 1 and rebuilt[k] != original[k]]

    starts = sorted(sizes)
    def owner(addr):
        i = bisect.bisect_right(starts, addr) - 1
        return starts[i] if i >= 0 else None
    runs = []
    for k in differ:
        if runs and k - runs[-1][1] <= 8:
            runs[-1][1] = k
        else:
            runs.append([k, k])
    per_unit = []
    for u in units:
        lo, hi = u.at(0) - worms.CODE_BASE, u.at(0) - worms.CODE_BASE + len(u.data)
        bad = [k for k in differ if lo <= k < hi]
        per_unit.append({"unit": Path(u.path).name, "kind": u.kind, "base": u.at(0), "bytes": len(u.data),
                         "differing": len(bad), "first": worms.CODE_BASE + bad[0] if bad else None})
    report = {
        "units": per_unit,
        "code_object_bytes": size, "made_by_units": made, "game_values_copied": values,
        "between_objects_from_original": gaps["between"], "runtime_from_original": gaps["runtime"],
        "fields_resolved": fields, "fields_skipped_not_32_bit": skipped, "unresolved": unresolved,
        "overlaps": len(overlaps), "differing_bytes": len(differ),
        "differing_runs": [(worms.CODE_BASE + a, worms.CODE_BASE + b,
                            f"{owner(worms.CODE_BASE + a):#x}" if owner(worms.CODE_BASE + a) else "-") for a, b in runs],
    }
    if args.write:
        OUT.mkdir(exist_ok=True)
        flat = bytearray(image)
        flat[worms.CODE_BASE:worms.CODE_END] = rebuilt
        (OUT / "WRMS.rebuilt.img").write_bytes(flat)
    if args.json:
        print(json.dumps(report, indent=1))
    else:
        print(f"code object {worms.CODE_BASE:#x}-{worms.CODE_END:#x}: {size:,} bytes")
        print(f"  made by the units          {made:>9,}  {100 * made / size:5.1f}%")
        print(f"  game's values at an object's start, copied {values:,}")
        print(f"  from the original: between objects {gaps['between']:,}, runtime library {gaps['runtime']:,}")
        print(f"  linker fields resolved {fields:,}; not 32-bit, skipped {skipped}; unresolved {len(unresolved)}")
        for line in unresolved[:10]:
            print(f"    unresolved {line}")
        if overlaps:
            print(f"  overlapping units at {len(overlaps)} bytes, first {overlaps[0]:#x}")
        print(f"  of the bytes made, differing from the original: {len(differ):,}")
        for r in per_unit:
            state = "identical" if not r["differing"] else f"{r['differing']:,} differ, from {r['first']:#x}"
            print(f"    {r['unit']:18} {r['kind']:9} {r['base']:#x} {r['bytes']:>7,} B  {state}")
        for a, b, fn in report["differing_runs"][:40]:
            print(f"    {a:#x}-{b:#x} in the function at {fn}")
        if len(runs) > 40:
            print(f"    ... {len(runs) - 40} more runs")
    return 0 if not differ and not unresolved and not overlaps else 1


if __name__ == "__main__":
    sys.exit(main())
