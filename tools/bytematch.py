#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-2.0-or-later
"""Compile reconstructed units and compare each function with WRMS.EXE.

    uv run python tools/bytematch.py [UNIT.c ...] [--only NAME] [--diff] [--json]

With no unit named, every .c in reconstruct/src. A function is found by its
public name: sub_<linear address in hex>, or a name listed in
reconstruct/symbols.txt. Data is named the same way, dat_<address>.

    MATCH       the bytes are equal, the length is the original's, and every
                linker field names what the original's names
    UNVERIFIED  as MATCH, but some linker field could not be checked
    LENGTH      equal as far as ours goes, and ours is not the original's length
    DIFF        bytes or references differ
    ERROR       did not compile, no address for the name, or a banned construct

The exit status is 0 only if every function compared is MATCH.
"""
import argparse
import difflib
import json
import os
import re
import struct
import subprocess
import sys
import tempfile
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import omf          # noqa: E402
import wcc          # noqa: E402
import worms        # noqa: E402

REPO = Path(worms.REPO)
SRC = REPO / "reconstruct" / "src"
INCLUDE = REPO / "reconstruct" / "include"
SYMBOLS = REPO / "reconstruct" / "symbols.txt"
CODEMAP = REPO / "out" / "codemap.json"

# A unit may replace these with a line:  /* wcc-flags: -zq ... */
FLAGS = ["-zq", "-oax", "-s", "-5r"]

# Routines the code map does not list, nothing calling them by address:
# unsplit, their bytes count as the routine before them.
UNLISTED = (0x110e85, 0x111ea0)

# What a compiler or linker puts between functions.
FILLERS = [bytes.fromhex(h) for h in (
    "8d9200000000", "8d8000000000", "8d9b00000000", "8d8900000000",
    "8d542200", "8d442000", "8d5200", "8d4000", "8bc0", "8bd2", "89c0", "90", "00")]

# Source that dictates instructions proves nothing when it matches.
BANNED = (re.compile(r"\b_?_asm\b"), re.compile(r"#\s*pragma\s+aux\b[^\n]*(\\\s*\n[^\n]*)*="))


def symbols():
    table = {}
    if SYMBOLS.exists():
        for n, line in enumerate(SYMBOLS.read_text().splitlines(), 1):
            line = line.split("#")[0].split()
            if line:
                if len(line) != 2:
                    sys.exit(f"{SYMBOLS}:{n}: expected 'name 0xADDRESS'")
                table[line[0]] = int(line[1], 16)
    return table


def undecorate(name):
    """Watcom's register convention: function 'f_', data '_d'."""
    if name.endswith("_"):
        return name[:-1]
    if name.startswith("_"):
        return name[1:]
    return name


def address_of(name, table):
    plain = undecorate(name)
    if plain in table:
        return table[plain]
    m = re.fullmatch(r"(?:sub|dat)_([0-9a-f]{5,6})", plain)
    return int(m.group(1), 16) if m else None


# A table indexed through a scaled register, which the code map does not follow.
UNLISTED_TABLES = {0x111fb0: 6}


def jump_tables():
    """{address: entries} of the jump tables."""
    found = {int(k, 16): n for k, n in json.loads(CODEMAP.read_text())["jump_tables"].items()}
    return {**found, **UNLISTED_TABLES}


def spans():
    """{address: length} of every routine. A jump table lies before the function
    that uses it, so it is no part of the routine it follows."""
    if not CODEMAP.exists():
        sys.exit(f"{CODEMAP} is missing: run codemap.py --json (see CLAUDE.md)")
    found = {r["start"]: r["span"] for r in json.loads(CODEMAP.read_text())["routines"]}
    for start in UNLISTED:
        before = max(a for a in found if a < start)
        if before + found[before] > start:
            found[start] = before + found[before] - start
            found[before] = start - before
    for table, entries in jump_tables().items():
        before = max((a for a in found if a <= table), default=None)
        if before is not None and before + found[before] >= table + 4 * entries:
            found[before] = table - before
    return found


def same_table(module, seg_index, offset, start, end, addr, original, image, tables):
    """Why our jump table at `offset` is not the original's at `original`, or
    None: entry by entry, each must reach the same place in the function."""
    if original not in tables:
        return f"the code map has no jump table at {original:#x}"
    entries = {f.off: f for f in module.fixups if f.seg == seg_index}
    seg = module.segments[seg_index]
    for i in range(tables[original]):
        f = entries.get(offset + 4 * i)
        if f is None or f.target[0] & 3 or f.target[1] != seg_index:
            return f"our table ends after {i} of {tables[original]} entries"
        ours = struct.unpack_from("<i", seg.data, f.off)[0] + f.disp
        theirs = struct.unpack_from("<I", image, original + 4 * i)[0]
        if not start <= ours < end or addr + ours - start != theirs:
            return f"entry {i} reaches {addr + ours - start:#x}, original {theirs:#x}"
    after = entries.get(offset + 4 * tables[original])
    if after is not None and after.target[0] & 3 == 0 and after.target[1] == seg_index:
        return f"our table is longer than {tables[original]} entries"
    return None


def table_starts(module, seg_index, publics):
    """Offsets of our jump tables that a later function uses: each ends the
    function it follows."""
    relocated = {f.off for f in module.fixups if f.seg == seg_index}
    starts = set()
    for f in module.fixups:
        if f.seg != seg_index or f.target[0] & 3 or f.target[1] != seg_index or f.self_rel:
            continue
        target = struct.unpack_from("<i", module.segments[seg_index].data, f.off)[0] + f.disp
        owner = lambda at: max((s for s, _ in publics if s <= at), default=None)
        if target in relocated and owner(target) != owner(f.off):
            starts.add(target)
    return starts


def only_filler(data):
    while data:
        for f in FILLERS:
            if data.endswith(f):
                data = data[:-len(f)]
                break
        else:
            return False
    return True


def trim(data, want):
    """Our function without the padding after it, preferring the length `want`."""
    if want and len(data) >= want and only_filler(data[want:]):
        return data[:want]
    for f in FILLERS[:-1]:
        if data.endswith(f):
            return trim(data[:-len(f)], want)
    return data


def compare(module, seg_index, start, end, addr, span, image, table, tables):
    seg = module.segments[seg_index]
    ours = trim(bytes(seg.data[start:end]), span)
    theirs = image[addr:addr + len(ours)]
    masked, bad, unchecked = set(), [], []
    for f in module.fixups:
        if f.seg != seg_index or not start <= f.off < start + len(ours):
            continue
        at, size = f.off - start, f.size()
        masked.update(range(at, at + size))
        name = module.target_name(f)
        if size != 4:
            unchecked.append(f"+{at:#x}: {f.kind()} field to {name}")
            continue
        field = struct.unpack_from("<i", seg.data, f.off)[0] + f.disp
        orig = struct.unpack_from("<I", image, addr + at)[0]
        points_at = (addr + at + 4 + orig) & 0xffffffff if f.self_rel else orig
        method = f.target[0] & 3
        if method == 2:
            base = address_of(name, table)
            if base is None:
                unchecked.append(f"+{at:#x}: no address for {name} (original: {points_at:#x})")
            elif (base + field) & 0xffffffff != points_at:
                bad.append(f"+{at:#x}: {name}{field:+#x} is {base + field:#x}, original {points_at:#x}")
        elif method == 0 and f.target[1] == seg_index and not f.self_rel and not start <= field < end \
                and points_at in tables:
            why = same_table(module, seg_index, field, start, end, addr, points_at, image, tables)
            if why:
                bad.append(f"+{at:#x}: jump table at {points_at:#x}: {why}")
        elif method == 0 and f.target[1] == seg_index and start <= field < start + len(ours):
            if addr + field - start != points_at:      # a table or label of this function
                bad.append(f"+{at:#x}: local target {addr + field - start:#x}, original {points_at:#x}")
        else:
            unchecked.append(f"+{at:#x}: {name}+{field:#x} (original: {points_at:#x})")
    differing = [i for i in range(len(ours))
                 if i not in masked and (i >= len(theirs) or ours[i] != theirs[i])]
    if differing or bad:
        status = "DIFF"
    elif span is None:
        status = "UNVERIFIED"
        unchecked.append("the code map has no routine at this address: length not checked")
    elif len(ours) != span and not (len(ours) < span and only_filler(image[addr + len(ours):addr + span])):
        status = "LENGTH"
    else:
        status = "UNVERIFIED" if unchecked else "MATCH"
    return {"status": status, "size": len(ours), "original_size": span, "differing": len(differing),
            "bad_refs": bad, "unchecked": unchecked, "code": ours}


def check_unit(path, only, image, table, sizes):
    tables = jump_tables()
    text = Path(path).read_text()
    for pattern in BANNED:
        if pattern.search(text):
            return [{"unit": str(path), "name": "*", "status": "ERROR",
                     "why": "inline assembly or #pragma aux code bytes"}]
    m = re.search(r"/\*\s*wcc-flags:(.*?)\*/", text)
    flags = m.group(1).split() if m else FLAGS
    with tempfile.TemporaryDirectory(prefix="bm") as tmp:
        obj = Path(tmp) / "unit.obj"
        rc, out = wcc.compile_c(path, obj, flags, include=[INCLUDE])
        if rc:
            return [{"unit": str(path), "name": "*", "status": "ERROR", "why": out.strip()}]
        modules = omf.load(obj)
    results = []
    for module in modules:
        for si, seg in enumerate(module.segments):
            if seg is None or seg.cls.upper() != "CODE" or not seg.size:
                continue
            publics = sorted((p[2], p[0]) for p in module.publics if p[1] == si)
            cuts = table_starts(module, si, publics)
            for k, (start, public) in enumerate(publics):
                name = undecorate(public)
                if only and name not in only:
                    continue
                end = publics[k + 1][0] if k + 1 < len(publics) else seg.size
                end = min([c for c in cuts if start < c < end] + [end])
                addr = address_of(public, table)
                if addr is None or not worms.CODE_BASE <= addr < worms.CODE_END:
                    r = {"status": "ERROR", "why": f"no code address for {public}"}
                else:
                    r = compare(module, si, start, end, addr, sizes.get(addr), image, table, tables)
                    r["address"] = addr
                results.append({"unit": str(path), "name": name, **r})
    return results


def listing(code, base):
    from capstone import Cs, CS_ARCH_X86, CS_MODE_32
    return [f"{i.mnemonic} {i.op_str}".strip()
            for i in Cs(CS_ARCH_X86, CS_MODE_32).disasm(code, base)]


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("units", nargs="*")
    ap.add_argument("--only", action="append", default=[], help="compare only this function (repeatable)")
    ap.add_argument("--diff", action="store_true", help="show an instruction diff for what does not match")
    ap.add_argument("--json", action="store_true")
    args = ap.parse_args()
    units = args.units or sorted(str(p) for p in SRC.glob("*.c"))
    image, table, sizes = worms.image(), symbols(), spans()
    results = [r for u in units for r in check_unit(u, set(args.only), image, table, sizes)]
    found = {r["name"] for r in results}
    results += [{"unit": "-", "name": n, "status": "ERROR", "why": "not found in the units compiled"}
                for n in args.only if n not in found and not any(r["name"] == "*" for r in results)]
    if args.json:
        print(json.dumps([{k: v for k, v in r.items() if k != "code"} for r in results], indent=1))
    else:
        for r in results:
            where = f"{r['address']:#x}" if "address" in r else "-"
            detail = r.get("why") or (f"{r['size']}/{r['original_size']} B"
                                      + (f", {r['differing']} differ" if r["differing"] else ""))
            print(f"{r['status']:10} {where:9} {r['name']:24} {detail}")
            for line in r.get("bad_refs", []) + r.get("unchecked", []):
                print(f"             {line}")
            if args.diff and r["status"] in ("DIFF", "LENGTH"):
                a = listing(image[r["address"]:r["address"] + (r["original_size"] or r["size"])], r["address"])
                b = listing(r["code"], r["address"])
                print("\n".join(difflib.unified_diff(a, b, "original", "ours", lineterm="", n=3)))
        counts = {}
        for r in results:
            counts[r["status"]] = counts.get(r["status"], 0) + 1
        print("  ".join(f"{k} {v}" for k, v in sorted(counts.items())) or "nothing compared")
    return 0 if results and all(r["status"] == "MATCH" for r in results) else 1


if __name__ == "__main__":
    sys.exit(main())
