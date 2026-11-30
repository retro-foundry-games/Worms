#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-2.0-or-later
"""Compile reconstructed units and compare each function with WRMS.EXE.

    uv run python tools/bytematch.py [UNIT ...] [--only NAME] [--diff] [--json]

With no unit named, every .c and .cpp in reconstruct/src: C++ units are built by
WPP386, their functions declared extern "C". A function is found by its
public name: sub_<linear address in hex>, or a name listed in
reconstruct/symbols.txt. Data is named the same way, dat_<address>.

    MATCH       the bytes are equal, the length is the original's, and every
                linker field names what the original's names
                (the compiler's own constant, read by an x87 instruction, is
                checked by value)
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
UNLISTED = (0x110e85, 0x111ea0, 0x113d25, 0x115477, 0x115502, 0x115591, 0x115a95, 0x115ab4,
            0x11609b, 0x116210, 0x116420, 0x116aa0, 0x116b1e, 0x11eae5, 0x120417, 0x12043c,
            0x1222e1, 0x125e33, 0x125e5f, 0x125eb1,
            0x125ff1, 0x126141, 0x12639c,
            0x1275e1, 0x127ddc, 0x127dff, 0x12a44a,
            0x12bc9f, 0x13262c,
            0x1356bd, 0x13575a, 0x135887, 0x135974,
            0x13615e, 0x1383c2,
            0x13896e, 0x1397d8, 0x13983c, 0x1398d8, 0x1398f7, 0x139a2a,
            0x13a591, 0x13a900, 0x13b13f, 0x13b1b7, 0x13b326, 0x13b94f,
            0x13c237, 0x13c23d, 0x13c28d, 0x13c370,
            0x13c770, 0x13d062, 0x13d526,
            0x110356)

# Data in the code object, {address: bytes}: no part of the routine it follows.
DATA = {0x1203b1: 0x120417 - 0x1203b1,      # initial values of automatic arrays
        0x135490: 0x1354cc - 0x135490,
        0x138e11: 0x138e50 - 0x138e11,      # padding and a switch's table of words
        0x13974d: 0x13976f - 0x13974d,      # a string in the code object
        0x13c46d: 0x13c473 - 0x13c46d}      # zeros and a hand-written lock marker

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
UNLISTED_TABLES = {0x111fb0: 6, 0x1224fd: 7, 0x1226e5: 7, 0x123729: 11, 0x1239b1: 11,
                   0x123e25: 11, 0x123fe9: 5, 0x123ffd: 5, 0x1241c1: 5, 0x1257f1: 4,
                   0x125801: 4, 0x125811: 4,
                   0x12bc8f: 4}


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
    for data, length in DATA.items():
        before = max(a for a in found if a <= data)
        if before + found[before] >= data + length:
            found[before] = data - before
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
        # unless the next table starts here in both: this function uses it, and
        # it is then compared in its own right
        follows = original + 4 * tables[original]
        used = follows in tables and any(
            f.seg == seg_index and start <= f.off < end and not f.self_rel and f.target[1] == seg_index
            and struct.unpack_from("<i", seg.data, f.off)[0] + f.disp == offset + 4 * tables[original]
            and struct.unpack_from("<I", image, addr + f.off - start)[0] == follows
            for f in module.fixups)
        if not used:
            return f"our table is longer than {tables[original]} entries"
    return None


def epilogue(code, at):
    """The bytes from `at` through the first `ret`, if nothing on the way
    branches or calls; else None."""
    from capstone import Cs, CS_ARCH_X86, CS_MODE_32
    size = 0
    for i in Cs(CS_ARCH_X86, CS_MODE_32).disasm(bytes(code[at:at + 32]), 0):
        size += i.size
        if i.mnemonic.startswith("ret"):
            return bytes(code[at:at + size])
        if i.mnemonic not in ("pop", "add", "mov", "lea", "leave", "xor"):
            return None
    return None


def shared_jumps(module, seg_index, publics, start, end, addr, span, image, table, sizes):
    """Offsets, in the function, of the distances of its jumps and calls into
    another function that reach what the original's reach. The distance is right
    only when every function in between has the original's length. A call must
    reach a function's start."""
    from capstone import Cs, CS_ARCH_X86, CS_MODE_32
    seg = module.segments[seg_index]
    relocated = {f.off for f in module.fixups if f.seg == seg_index}
    ours = {i.address: i for i in Cs(CS_ARCH_X86, CS_MODE_32).disasm(bytes(seg.data[start:end]), 0)}
    found = set()
    for at, i in ours.items():
        if not (i.mnemonic.startswith("j") or i.mnemonic == "call") \
                or not i.op_str.startswith("0x") and not i.op_str.isdigit():
            continue
        target = (start + int(i.op_str, 0)) & 0xffffffff
        if start <= target < end or any(start + at + k in relocated for k in range(i.size)):
            continue
        o = next(Cs(CS_ARCH_X86, CS_MODE_32).disasm(bytes(image[addr + at:addr + at + 8]), addr + at), None)
        if o is None or o.mnemonic != i.mnemonic or o.size != i.size or not o.op_str.startswith("0x"):
            continue
        theirs = int(o.op_str, 16)
        if span is not None and addr <= theirs < addr + span:
            continue
        owner = max(((s, n) for s, n in publics if s <= target), default=None)
        if owner is None or i.mnemonic == "call" and owner[0] != target:
            continue
        if address_of(owner[1], table) != max((a for a in sizes if a <= theirs), default=None):
            continue                                    # another function
        if owner[0] == target:                          # a tail call
            same = address_of(owner[1], table) == theirs
        else:
            a, b = epilogue(seg.data, target), epilogue(image, theirs)
            same = a is not None and a == b and not any(target + k in relocated for k in range(len(a)))
        if same:
            distance = 1 if i.size == 2 else 4         # what follows the opcode
            found.update(range(at + i.size - distance, at + i.size))
    return found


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


def table_padding(data, addr, span, image):
    """Our function cut where the original's last instruction ends, when a jump
    table follows and all after that point, in both, is padding up to it; None
    otherwise. The padding's length follows from everything earlier in the
    object, so it need not be the original's. The cut is the end of a return or
    jump of the original, never inside an instruction."""
    from capstone import Cs, CS_ARCH_X86, CS_MODE_32
    for i in Cs(CS_ARCH_X86, CS_MODE_32).disasm(image[addr:addr + span], addr):
        at = i.address - addr + i.size
        if i.mnemonic in ("ret", "jmp") and only_filler(image[addr + at:addr + span]):
            if len(data) >= at and only_filler(data[at:]):
                return data[:at]
    return None


def constant_width(image, addr, length, at, target):
    """The width of the operand through which the original's x87 instruction
    holding the field at `at` reads `target`, or None for any other use."""
    from capstone import Cs, CS_ARCH_X86, CS_MODE_32
    from capstone.x86 import X86_OP_MEM
    dis = Cs(CS_ARCH_X86, CS_MODE_32)
    dis.detail = True
    for i in dis.disasm(image[addr:addr + length], addr):
        if i.address + i.size <= addr + at:
            continue
        if not i.mnemonic.startswith("f"):
            return None
        for op in i.operands:
            if op.type == X86_OP_MEM and op.mem.disp & 0xffffffff == target:
                return op.size
        return None
    return None


def after_filler(data):
    """The bytes with one piece of filler taken off their front, if there is one."""
    for f in FILLERS[:-1]:
        if data.startswith(f):
            return data[len(f):]
    return data


def data_follows(data, addr, span, image):
    """Whether what follows `span` bytes of ours is the original's DATA there,
    each after its own padding: ours then is no part of the function."""
    if addr + span not in DATA or len(data) <= span:
        return False
    ours = after_filler(data[span:])
    theirs = after_filler(bytes(image[addr + span:addr + span + DATA[addr + span]]))
    return bool(ours) and theirs.startswith(ours)


def compare(module, seg_index, start, end, addr, span, image, table, tables, shared):
    seg = module.segments[seg_index]
    if span is not None and data_follows(bytes(module.segments[seg_index].data[start:end]), addr, span, image):
        end = start + span
    ours = trim(bytes(seg.data[start:end]), span)
    if span is not None and addr + span in tables:
        cut = table_padding(bytes(seg.data[start:end]), addr, span, image)
        if cut is not None:
            ours = cut
    theirs = image[addr:addr + len(ours)]
    masked, bad, unchecked = set(shared), [], []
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
        elif method == 0 and not f.self_rel and name in ("seg:CONST", "seg:CONST2") \
                and (width := constant_width(image, addr, len(ours), at, points_at)):
            # The compiler's own constant has no address of ours: its value is checked.
            mine = bytes(module.segments[f.target[1]].data[field:field + width])
            original = bytes(image[points_at:points_at + width])
            if len(mine) != width or mine != original:
                bad.append(f"+{at:#x}: constant {mine.hex()}, original {original.hex()} at {points_at:#x}")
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
                    shared = shared_jumps(module, si, publics, start, end, addr, sizes.get(addr), image, table, sizes)
                    r = compare(module, si, start, end, addr, sizes.get(addr), image, table, tables, shared)
                    r["address"] = addr
                results.append({"unit": str(path), "name": name, **r})
    return results


def all_units():
    """Every unit: C in .c files, C++ in .cpp ones."""
    return sorted(str(p) for pattern in ("*.c", "*.cpp") for p in SRC.glob(pattern))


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
    units = args.units or all_units()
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
