#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-2.0-or-later
"""Compile reconstructed units and compare each function with WRMS.EXE.

    uv run python tools/bytematch.py [UNIT ...] [--only NAME] [--diff] [--json]

With no unit named, every .c, .cpp and .S in reconstruct/src: C++ units are built by
WPP386, their functions declared extern "C". A .S is hand-written assembly
(GNU as, Intel syntax), linked at the address of its first routine: each global
label named in reconstruct/symbols.txt is a routine, compared with the bytes
of the original from its address to the next label. A function is found by its
public name: sub_<linear address in hex>, or a name listed in
reconstruct/symbols.txt. Data is named the same way, dat_<address>.

    MATCH       the bytes are equal, the length is the original's, and every
                linker field names what the original's names
                (the compiler's own constant, read by an x87 instruction, is
                checked by value)
    UNVERIFIED  as MATCH, but some linker field could not be checked
    SHAPE       not MATCH, and every linker field names what the original's
                names, and the instructions agree in order once copies between
                registers, register spills to frame slots and push/pop of
                registers are left out: the same mnemonics, widths,
                immediates, memory operand forms and jump structure, only
                registers and frame slots differ. The project's relaxed rule,
                an interim stage; never counted as MATCH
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
            0x110356, 0x14a28a, 0x13c672)

# Data in the code object, {address: bytes}: no part of the routine it follows.
DATA = {0x1203b1: 0x120417 - 0x1203b1,      # initial values of automatic arrays
        0x135490: 0x1354cc - 0x135490,
        0x138e11: 0x138e50 - 0x138e11,      # padding and a switch's table of words
        0x13974d: 0x13976f - 0x13974d,      # a string in the code object
        0x13c46d: 0x13c473 - 0x13c46d}      # zeros and a hand-written lock marker

# An object whose code starts with the initial values of automatic arrays (an
# entry of DATA) ahead of the function at the key. The values are the game's,
# so the judge compiles the unit with as many bytes of placeholder values
# (LEAD_TEXT), and Watcom aligns the unit's jump tables from the object's start
# as it did the original's. The placeholder must change nothing but offsets.
LEADS = {0x120417: 0x1203b1}
LEAD_NAME = "bytematch_lead"
LEAD_TEXT = """
void bytematch_sink(char *lead);
void bytematch_lead(void)
{
    char lead[%d] = { 1 };
    bytematch_sink(lead);
}
"""

# Routines with no C (docs/units.md) whose exits compiled code of the same
# object jumps into: {address: (the function whose definition it goes before,
# the text)}. The judge compiles a content-free placeholder of the routine's
# length in its place, so that those jumps can be compared, and does not
# compare the placeholder. It must have the routine's length, refer to nothing
# but bytematch_ externals, and change nothing in the unit but jumps into its
# own exit and calls to its start (placeholder_check).
PLACEHOLDERS = {}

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
    found[0x13c470] = 3                # the mixers' start mark, in no code map routine
    for data, length in DATA.items():
        before = max(a for a in found if a <= data)
        if before + found[before] >= data + length:
            found[before] = data - before
    return found


def same_table(module, seg_index, offset, start, end, addr, original, image, tables, outside=None):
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
        if addr + ours - start != theirs or not (
                start <= ours < end or (outside is not None and outside(ours, theirs))):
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


def shared_jumps(module, seg_index, publics, start, end, addr, span, image, table, sizes, relied):
    """Offsets, in the function, of the distances of its jumps and calls into
    another function that reach what the original's reach. The distance is right
    only when every function in between has the original's length. A call must
    reach a function's start. A jump that reaches neither a start nor an
    identical exit, but the original's offset in the original's function, adds
    that function to `relied`: it counts only while that function matches."""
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
            base = address_of(owner[1], table)
            here = at + i.size - (1 if i.size == 2 else 4)
            if not same and target - owner[0] == theirs - base \
                    and bytes(seg.data[start + here:start + at + i.size]) != bytes(image[addr + here:addr + at + i.size]):
                same = True
                relied.add(base)
        if same:
            distance = 1 if i.size == 2 else 4         # what follows the opcode
            found.update(range(at + i.size - distance, at + i.size))
    return found


def same_code(module, seg_index, publics, target, theirs, image, table, sizes, depth=0):
    """Whether our `target` and the original's `theirs` are the same code: in
    the same function, at the same offset, or at the same distance from its end
    with equal bytes up to it (an exit after code of another length). A last
    jump of such a tail must reach the same code too."""
    from capstone import Cs, CS_ARCH_X86, CS_MODE_32
    starts = sorted(s for s, _ in publics)
    owner = max(((s, n) for s, n in publics if s <= target), default=None)
    base = max((a for a in sizes if a <= theirs), default=None)
    if owner is None or base is None or address_of(owner[1], table) != base:
        return False
    if target - owner[0] == theirs - base:
        return True
    seg = module.segments[seg_index]
    end = next((s for s in starts if s > owner[0]), seg.size)
    ours = trim(bytes(seg.data[target:end]), None)
    orig = bytes(image[theirs:base + sizes[base]])
    if depth or not ours or len(ours) != len(orig) or len(ours) > 32:
        return False
    relocated = {f.off - target for f in module.fixups if f.seg == seg_index and target <= f.off < end}
    last = list(Cs(CS_ARCH_X86, CS_MODE_32).disasm(ours, 0))
    if not last or sum(i.size for i in last) != len(ours) or not last[-1].mnemonic.startswith(("jmp", "ret")):
        return False
    tail = last[-1]
    for k in range(len(ours)):
        if k in relocated or tail.mnemonic == "jmp" and k > tail.address:
            continue
        if ours[k] != orig[k]:
            return False
    if tail.mnemonic == "jmp" and not any(tail.address + k in relocated for k in range(tail.size)):
        o = next(Cs(CS_ARCH_X86, CS_MODE_32).disasm(orig[tail.address:], theirs + tail.address), None)
        if o is None or o.size != tail.size:
            return False
        return same_code(module, seg_index, publics, (target + int(tail.op_str, 0)) & 0xffffffff,
                         int(o.op_str, 0), image, table, sizes, depth + 1)
    return True


def wrong_reach(module, seg_index, publics, start, end, addr, image, table, sizes, shared):
    """The jumps and calls of ours into another function of the segment that do
    not reach the code the original's reach: the same function, at the same
    offset in it. A distance can agree while the target is another function's
    code. Distances that shared_jumps masked were compared there."""
    from capstone import Cs, CS_ARCH_X86, CS_MODE_32
    seg = module.segments[seg_index]
    relocated = {f.off for f in module.fixups if f.seg == seg_index}
    bad = []
    for i in Cs(CS_ARCH_X86, CS_MODE_32).disasm(bytes(seg.data[start:end]), 0):
        if not (i.mnemonic.startswith("j") or i.mnemonic == "call") \
                or not re.fullmatch(r"0x[0-9a-f]+|\d+", i.op_str):
            continue
        target = (start + int(i.op_str, 0)) & 0xffffffff
        if start <= target < end or any(start + i.address + k in relocated for k in range(i.size)) \
                or i.address + i.size - 1 in shared:
            continue                                    # shared_jumps compared it
        o = next(Cs(CS_ARCH_X86, CS_MODE_32).disasm(bytes(image[addr + i.address:addr + i.address + 8]),
                                                   addr + i.address), None)
        if o is None or o.mnemonic != i.mnemonic or o.size != i.size:
            continue                                    # a difference compare() reports
        theirs = int(o.op_str, 0)
        if not same_code(module, seg_index, publics, target, theirs, image, table, sizes):
            owner = max(((s, n) for s, n in publics if s <= target), default=None)
            where = f"{undecorate(owner[1])}+{target - owner[0]:#x}" if owner else f"{target:#x}"
            bad.append(f"+{i.address:#x}: reaches {where}, original {theirs:#x}")
    return bad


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


def shape_pair(ours, theirs, masked):
    """Compare two codes by shape: registers are ignored, and so are the
    instructions that only move a value between registers or to and from a
    frame slot (a copy between registers, a load or store of a register at an
    ESP or EBP slot, push and pop of a register), and the displacements of
    frame slots. What is left must agree one for one, in order: mnemonics,
    widths, immediates, memory operand forms, jump targets (by the instruction
    they reach). An instruction that carries a linker field of ours is
    compared apart from that field, which the caller checks.
    Returns (why not or None, one renaming explains it, where each field of
    ours is in the original, instructions dropped in ours and in theirs)."""
    from capstone import Cs, CS_ARCH_X86, CS_MODE_32, CS_OP_IMM, CS_OP_MEM, CS_OP_REG, CS_GRP_JUMP, CS_GRP_CALL
    from capstone import x86_const as x
    md = Cs(CS_ARCH_X86, CS_MODE_32)
    md.detail = True
    def decode(code):
        """The instructions, less the padding after the last one."""
        ins = list(md.disasm(code, 0))
        if sum(i.size for i in ins) != len(code):
            return None
        k = len(ins)
        while k and only_filler(code[ins[k - 1].address:]):
            k -= 1
        return ins[:k]
    a, b = decode(ours), decode(theirs)
    if a is None or b is None:
        return "does not decode to the end", False, None, None
    ours = ours[:a[-1].address + a[-1].size] if a else ours
    theirs = theirs[:b[-1].address + b[-1].size] if b else theirs
    frame = (x.X86_REG_ESP, x.X86_REG_EBP)

    def spare(i):
        kinds = [o.type for o in i.operands]
        slot = any(o.type == CS_OP_MEM and o.mem.base in frame and not o.mem.index for o in i.operands)
        if i.mnemonic == "mov" and kinds == [CS_OP_REG, CS_OP_REG]:
            return True
        if i.mnemonic in ("push", "pop") and kinds == [CS_OP_REG]:
            return True
        return i.mnemonic == "mov" and slot and CS_OP_REG in kinds and CS_OP_IMM not in kinds

    def keep(code):
        kept, index, n = [], {}, 0
        for i in code:
            index[i.address] = n
            if not spare(i):
                kept.append(i)
                n += 1
        index[len(ours) if code is a else len(theirs)] = n
        return kept, index
    ka, index_a = keep(a)
    kb, index_b = keep(b)
    dropped = (len(a) - len(ka), len(b) - len(kb))
    if len(ka) != len(kb):
        return f"{len(ka)} instructions against {len(kb)} once copies and spills are left out", False, None, dropped
    forward, back, consistent, where = {}, {}, True, {}
    for n, (u, v) in enumerate(zip(ka, kb)):
        at = f"instruction {n} at +{u.address:#x}"
        if u.mnemonic != v.mnemonic or len(u.operands) != len(v.operands):
            return f"{at}: {u.mnemonic} {u.op_str} against {v.mnemonic} {v.op_str}", False, None, dropped
        linked = any(m in masked for m in range(u.address, u.address + u.size))
        branch = u.group(CS_GRP_JUMP) or u.group(CS_GRP_CALL)
        for p, q in zip(u.operands, v.operands):
            if p.type != q.type or p.size != q.size:
                return f"{at}: operand kinds or widths differ", False, None, dropped
            if p.type == CS_OP_REG:
                if forward.setdefault(p.reg, q.reg) != q.reg or back.setdefault(q.reg, p.reg) != p.reg:
                    consistent = False
            elif p.type == CS_OP_IMM:
                if branch:
                    if linked:
                        continue
                    ta, tb = p.imm, q.imm
                    ia, ib = index_a.get(ta), index_b.get(tb)
                    if ia is not None or ib is not None:
                        if ia != ib:
                            return f"{at}: jumps to a different instruction", False, None, dropped
                    elif ta - u.address != tb - v.address and ta != tb:
                        return f"{at}: jumps out to {ta:#x}, original {tb:#x}", False, None, dropped
                elif not linked and p.imm != q.imm:
                    return f"{at}: immediate {p.imm:#x}, original {q.imm:#x}", False, None, dropped
            elif p.type == CS_OP_MEM:
                m, o = p.mem, q.mem
                if m.segment != o.segment or (m.base == 0) != (o.base == 0) or (m.index == 0) != (o.index == 0) \
                        or (m.index and m.scale != o.scale):
                    return f"{at}: memory operand differs in form", False, None, dropped
                if not linked and m.disp != o.disp and not (m.base in frame and o.base in frame):
                    return f"{at}: displacement {m.disp:#x}, original {o.disp:#x}", False, None, dropped
                for r, t in ((m.base, o.base), (m.index, o.index)):
                    if r and (forward.setdefault(r, t) != t or back.setdefault(t, r) != r):
                        consistent = False
        for kind in ("disp", "imm"):
            if getattr(u, f"{kind}_size") == 4 and getattr(v, f"{kind}_size") == 4:
                where[u.address + getattr(u, f"{kind}_offset")] = v.address + getattr(v, f"{kind}_offset")
        if branch and u.size >= 5 and v.size >= 5:
            where.setdefault(u.address + u.size - 4, v.address + v.size - 4)
    return None, consistent, where, dropped


def compare(module, seg_index, start, end, addr, span, image, table, tables, shared, publics=None, sizes=None,
            relied=None):
    seg = module.segments[seg_index]
    if span is not None and data_follows(bytes(module.segments[seg_index].data[start:end]), addr, span, image):
        end = start + span
    ours = trim(bytes(seg.data[start:end]), span)
    if span is not None and addr + span in tables:
        cut = table_padding(bytes(seg.data[start:end]), addr, span, image)
        if cut is not None:
            ours = cut
    theirs = image[addr:addr + len(ours)]
    masked = set(shared)
    fixups = []
    for f in module.fixups:
        if f.seg != seg_index or not start <= f.off < start + len(ours):
            continue
        fixups.append((f, f.off - start))
        masked.update(range(f.off - start, f.off - start + f.size()))

    def verify(oats):
        """Each linker field against the original's at the place oats gives
        for it (the same offset unless the instructions were paired)."""
        bad, unchecked = [], []
        for f, at in fixups:
            oat, size = oats.get(at, at), f.size()
            name = module.target_name(f)
            if size != 4:
                unchecked.append(f"+{at:#x}: {f.kind()} field to {name}")
                continue
            field = struct.unpack_from("<i", seg.data, f.off)[0] + f.disp
            orig = struct.unpack_from("<I", image, addr + oat)[0]
            points_at = (addr + oat + 4 + orig) & 0xffffffff if f.self_rel else orig
            method = f.target[0] & 3
            if method == 2:
                base = address_of(name, table)
                if base is None:
                    unchecked.append(f"+{at:#x}: no address for {name} (original: {points_at:#x})")
                elif (base + field) & 0xffffffff != points_at:
                    bad.append(f"+{at:#x}: {name}{field:+#x} is {base + field:#x}, original {points_at:#x}")
            elif method == 0 and f.target[1] == seg_index and not f.self_rel and not start <= field < end \
                    and points_at in tables:
                outside = None if publics is None else (
                    lambda o, t: same_code(module, seg_index, publics, o, t, image, table, sizes))
                why = same_table(module, seg_index, field, start, end, addr, points_at, image, tables, outside)
                if why:
                    bad.append(f"+{at:#x}: jump table at {points_at:#x}: {why}")
            elif method == 0 and f.target[1] == seg_index and start <= field < start + len(ours):
                if addr + field - start != points_at:      # a table or label of this function
                    bad.append(f"+{at:#x}: local target {addr + field - start:#x}, original {points_at:#x}")
            elif method == 0 and not f.self_rel and name in ("seg:CONST", "seg:CONST2") \
                    and (width := constant_width(image, addr, len(ours), oat, points_at)):
                # The compiler's own constant has no address of ours: its value is checked.
                mine = bytes(module.segments[f.target[1]].data[field:field + width])
                original = bytes(image[points_at:points_at + width])
                if len(mine) != width or mine != original:
                    bad.append(f"+{at:#x}: constant {mine.hex()}, original {original.hex()} at {points_at:#x}")
            elif method == 0 and f.target[1] == seg_index and not f.self_rel and 0 <= field < len(seg.data) \
                    and not start <= field < end and sizes is not None and relied is not None:
                # A table or label of the unit outside this function: at the function's own distance
                # from it, if the functions from the one holding it up to this one match.
                if addr + field - start != points_at:
                    bad.append(f"+{at:#x}: unit offset {field:#x} is {addr + field - start:#x}, original {points_at:#x}")
                else:
                    lo = max((a for a in sizes if a <= min(points_at, addr)), default=addr)
                    relied.update(a for a in sizes if lo <= a < addr)
            else:
                unchecked.append(f"+{at:#x}: {name}+{field:#x} (original: {points_at:#x})")
        return bad, unchecked

    bad, unchecked = verify({})
    differing = [i for i in range(len(ours))
                 if i not in masked and (i >= len(theirs) or ours[i] != theirs[i])]
    shaped = None
    if differing or bad:
        status = "DIFF"
        if span is not None:
            shaped = shape_pair(ours, image[addr:addr + span], masked)
            if shaped[0] is None:
                bad2, unchecked2 = verify(shaped[2])
                if not bad2:
                    status, unchecked, bad = "SHAPE", unchecked2, []
    elif span is None:
        status = "UNVERIFIED"
        unchecked.append("the code map has no routine at this address: length not checked")
    elif len(ours) != span and not (len(ours) < span and only_filler(image[addr + len(ours):addr + span])):
        status = "LENGTH"
    else:
        status = "UNVERIFIED" if unchecked else "MATCH"
    result = {"status": status, "size": len(ours), "original_size": span, "differing": len(differing),
              "bad_refs": bad, "unchecked": unchecked, "code": ours}
    if status == "SHAPE":
        result["registers_consistent"] = shaped[1]
        result["dropped"] = shaped[3]
    elif shaped is not None and shaped[0] is not None:
        result["shape_why"] = shaped[0]
        result["dropped"] = shaped[3]
    return result


def code_segments(modules):
    for module in modules:
        for si, seg in enumerate(module.segments):
            if seg is not None and seg.cls.upper() == "CODE" and seg.size:
                yield module, si, seg


def shape(module, si, publics):
    """{function: its instructions}, each branch target and each field into
    the segment written as (function, offset), and the filler after it left
    out: what must not change when only offsets in the segment do."""
    from capstone import Cs, CS_ARCH_X86, CS_MODE_32
    seg = module.segments[si]
    starts = [s for s, _ in publics]
    cuts = table_starts(module, si, publics)
    fields = {f.off: f for f in module.fixups if f.seg == si}

    tables = sorted(cuts)

    def where(off):
        owner = max(((s, n) for s, n in publics if s <= off), default=(0, "-"))
        table = max((t for t in tables if owner[0] < t <= off), default=None)
        if table is not None:
            return f"table{tables.index(table)}+{off - table:#x}"
        return f"{undecorate(owner[1])}+{off - owner[0]:#x}"

    found = {}
    for k, (start, public) in enumerate(publics):
        end = starts[k + 1] if k + 1 < len(starts) else seg.size
        end = min([c for c in cuts if start < c < end] + [end])
        code = trim(bytes(seg.data[start:end]), None)
        lines = []
        for i in Cs(CS_ARCH_X86, CS_MODE_32).disasm(code, start):
            text = f"{i.mnemonic} {i.op_str}"
            rel = [fields[o] for o in range(i.address, i.address + i.size) if o in fields]
            if rel:
                f = rel[0]
                value = struct.unpack_from("<i", seg.data, f.off)[0] + f.disp
                inside = f.target[0] & 3 == 0 and f.target[1] == si
                text = f"{i.mnemonic} +{f.off - i.address}:" + (f"@{where(value)}" if inside else f"{module.target_name(f)}{value:+#x}")
            elif (i.mnemonic.startswith("j") or i.mnemonic == "call") and re.fullmatch(r"0x[0-9a-f]+|\d+", i.op_str):
                text = f"{i.mnemonic} @{where(int(i.op_str, 0))}"
            lines.append(text)
        found[undecorate(public)] = lines
    for n, t in enumerate(tables):
        entries = []
        while t + 4 * len(entries) in fields and fields[t + 4 * len(entries)].target[1] == si:
            f = fields[t + 4 * len(entries)]
            entries.append(where(struct.unpack_from("<i", seg.data, f.off)[0] + f.disp))
        found[f"table{n}"] = entries
    return found


def lead_check(plain, leaded, length):
    """Why the unit compiled with `length` bytes of placeholder values is not the
    plain unit shifted by them, or None."""
    a, b = list(code_segments(plain)), list(code_segments(leaded))
    if len(a) != 1 or len(b) != 1:
        return "a unit with a lead must have one code segment"
    (ma, sa, _), (mb, sb, segb) = a[0], b[0]
    pa = sorted((p[2], p[0]) for p in ma.publics if p[1] == sa)
    pb = sorted((p[2], p[0]) for p in mb.publics if p[1] == sb)
    if [undecorate(n) for _, n in pb] != [undecorate(n) for _, n in pa] + [LEAD_NAME]:
        return "the placeholder function is not the last of the segment"
    if pb[0][0] != length or bytes(segb.data[:length]) != b"\x01" + bytes(length - 1):
        return f"the placeholder values are not the first {length} bytes of the code"
    lead_start = pb[-1][0]
    for f in mb.fixups:
        if f.seg != sb or f.off >= lead_start or f.target[0] & 3 or f.target[1] != sb:
            continue
        value = struct.unpack_from("<i", segb.data, f.off)[0] + f.disp
        if value < length or value >= lead_start:
            return f"code at {f.off:#x} refers to the placeholder"
    sa_, sb_ = shape(ma, sa, pa), shape(mb, sb, pb)
    for name in sa_:
        if sa_[name] != sb_.get(name):
            return f"the placeholder changes {name}"
    for line in sb_[LEAD_NAME]:
        for target in re.findall(r"@(\S+)\+0x", line):
            if target not in (LEAD_NAME, "-"):
                return f"the placeholder function reaches into the unit: {line}"
    return None


def flat(module, si, publics):
    """{function: its instructions}: each jump into code that runs to a `ret`
    without a branch or call written out as that code, each branch target as
    (function, index of the instruction), a call to an external function as one
    to its name, and the filler after it left out."""
    from capstone import Cs, CS_ARCH_X86, CS_MODE_32
    seg = module.segments[si]
    starts = [s for s, _ in publics]
    cuts = table_starts(module, si, publics)
    fields = {f.off: f for f in module.fixups if f.seg == si}
    tables = sorted(cuts)
    code = {}
    for k, (start, public) in enumerate(publics):
        end = starts[k + 1] if k + 1 < len(starts) else seg.size
        end = min([c for c in cuts if start < c < end] + [end])
        code[public] = list(Cs(CS_ARCH_X86, CS_MODE_32).disasm(trim(bytes(seg.data[start:end]), None), start))

    def owner(off):
        return max(((s, n) for s, n in publics if s <= off), default=(0, "-"))[1]

    def target(i):
        if (i.mnemonic.startswith("j") or i.mnemonic == "call") and re.fullmatch(r"0x[0-9a-f]+|\d+", i.op_str) \
                and not any(o in fields for o in range(i.address, i.address + i.size)):
            return int(i.op_str, 0)
        return None

    def text(i):
        rel = [fields[o] for o in range(i.address, i.address + i.size) if o in fields]
        if not rel:
            return f"{i.mnemonic} {i.op_str}"
        f = rel[0]
        value = struct.unpack_from("<i", seg.data, f.off)[0] + f.disp
        if f.target[0] & 3 == 0 and f.target[1] == si:
            table = max((t for t in tables if t <= value), default=None)
            if table is not None and not any(table < s_ <= value for s_ in starts):
                return f"{i.mnemonic} +{f.off - i.address}:@table{tables.index(table)}+{value - table:#x}"
            return f"{i.mnemonic} +{f.off - i.address}:@{undecorate(owner(value))}+{value - max(s_ for s_ in starts if s_ <= value):#x}"
        if i.mnemonic == "call" and value == -4:
            return f"call @{undecorate(module.target_name(f))}#0"
        return f"{i.mnemonic} +{f.off - i.address}:{module.target_name(f)}{value:+#x}"

    expanded, index = {}, {}
    for public, ins in code.items():
        lines, where = [], {}
        for i in ins:
            where[i.address] = len(lines)
            t = target(i)
            tail = epilogue(seg.data, t) if t is not None and i.mnemonic == "jmp" else None
            if tail is not None and any(t + k in fields for k in range(len(tail))):
                tail = None
            if t is not None and tail is None and i.mnemonic.startswith("j"):
                tail = epilogue(seg.data, t)
                if tail is not None and not any(t + k in fields for k in range(len(tail))):
                    lines.append(("", i.mnemonic + " {" + "; ".join(f"{x.mnemonic} {x.op_str}"
                                  for x in Cs(CS_ARCH_X86, CS_MODE_32).disasm(tail, 0)) + "}"))
                    continue
                tail = None
            if tail is not None:
                lines += [("", f"{x.mnemonic} {x.op_str}") for x in Cs(CS_ARCH_X86, CS_MODE_32).disasm(tail, 0)]
            else:
                lines.append((t, text(i)) if t is not None else ("", text(i)))
        expanded[public], index[public] = lines, where
    found = {}
    for public, lines in expanded.items():
        out = []
        for t, line in lines:
            if t not in ("", None):
                o = owner(t)
                line = f"{line.split()[0]} @{undecorate(o)}#{index[o].get(t, hex(t))}"
            out.append(line)
        found[undecorate(public)] = out
    return found


def placeholder_exits(data, publics, cuts, names, image):
    """Why a jump from another function into a placeholder does not reach the
    instructions that the original has at the same offset, through to a `ret`,
    or None."""
    from capstone import Cs, CS_ARCH_X86, CS_MODE_32
    md = Cs(CS_ARCH_X86, CS_MODE_32)
    starts = [s for s, _ in publics]
    spans_ = {}
    for k, (start, public) in enumerate(publics):
        end = starts[k + 1] if k + 1 < len(starts) else len(data)
        spans_[start] = (min([c for c in cuts if start < c < end] + [end]), undecorate(public))
    held = [(s, e, names[n]) for s, (e, n) in spans_.items() if n in names]
    for start, (end, name) in spans_.items():
        if name in names:
            continue
        for i in md.disasm(trim(bytes(data[start:end]), None), start):
            if not i.mnemonic.startswith("j") or not re.fullmatch(r"0x[0-9a-f]+|\d+", i.op_str):
                continue
            t = int(i.op_str, 0)
            for s, e, addr in held:
                if s <= t < e:
                    tail = epilogue(data, t)
                    there = addr + t - s
                    if tail is None or bytes(image[there:there + len(tail)]) != tail:
                        return f"{name} jumps into the placeholder of {addr:#x} at {there:#x}, where its exit differs"
    return None


def placeholder_check(plain, placed, names, sizes, image, table):
    """Why the unit compiled with placeholders is not the plain unit with jumps
    into their exits and calls to their starts, or None."""
    a, b = list(code_segments(plain)), list(code_segments(placed))
    if len(a) != 1 or len(b) != 1:
        return "a unit with a placeholder must have one code segment"
    (ma, sa, _), (mb, sb, segb) = a[0], b[0]
    pa = sorted((p[2], p[0]) for p in ma.publics if p[1] == sa)
    pb = sorted((p[2], p[0]) for p in mb.publics if p[1] == sb)
    if [undecorate(n) for _, n in pb if undecorate(n) not in names] != [undecorate(n) for _, n in pa]:
        return "the placeholders change the order of the functions"
    for k, (_, public) in enumerate(pb):
        if undecorate(public) in names:
            a_ = names[undecorate(public)]
            before = [address_of(n, table) for _, n in pb[:k]]
            after = [address_of(n, table) for _, n in pb[k + 1:]]
            if any(x is not None and x > a_ for x in before) or any(x is not None and x < a_ for x in after):
                return f"the placeholder of {a_:#x} is not at its address"
    cuts = table_starts(mb, sb, pb)
    starts = [s for s, _ in pb]
    for k, (start, public) in enumerate(pb):
        name = undecorate(public)
        if name not in names:
            continue
        addr = names[name]
        end = starts[k + 1] if k + 1 < len(starts) else segb.size
        end = min([c for c in cuts if start < c < end] + [end])
        ours = len(trim(bytes(segb.data[start:end]), None))
        theirs = len(trim(bytes(image[addr:addr + sizes[addr]]), None))
        if ours != theirs:
            return f"the placeholder of {addr:#x} has {ours} bytes of code, the original {theirs}"
        for f in mb.fixups:
            if f.seg == sb and start <= f.off < end and not (f.target[0] & 3 == 0 and f.target[1] == sb) \
                    and not mb.target_name(f).lstrip("_").startswith("bytematch_"):
                return f"the placeholder of {addr:#x} refers to {mb.target_name(f)}"
            if f.seg == sb and start <= f.off < end and f.target[0] & 3 == 0 and f.target[1] == sb:
                value = struct.unpack_from("<i", segb.data, f.off)[0] + f.disp
                if not start <= value < end:
                    return f"the placeholder of {addr:#x} reaches into the unit"
    why = placeholder_exits(segb.data, pb, cuts, names, image)
    if why:
        return why
    fa, fb = flat(ma, sa, pa), flat(mb, sb, pb)
    for name in fa:
        if fa[name] != fb.get(name):
            return f"the placeholders change {name}"
    return None


def compile_unit(path, text, flags, extra=""):
    with tempfile.TemporaryDirectory(prefix="bm") as tmp:
        src = Path(tmp) / Path(path).name
        src.write_text(text + extra)
        obj = Path(tmp) / "unit.obj"
        rc, out = wcc.compile_c(src, obj, flags, include=[Path(path).resolve().parent, INCLUDE])
        if rc:
            return None, out.strip()
        return omf.load(obj), None


def assemble_unit(path, table):
    """A hand-written assembly unit built: (names, base, code, placed) with the
    global labels of symbols.txt as [(address, name)], the address the unit is
    linked at, its bytes and where the linker put each label; or an error text."""
    with tempfile.TemporaryDirectory(prefix="bm") as tmp:
        obj, elf, flat = (str(Path(tmp) / n) for n in ("unit.o", "unit.elf", "unit.bin"))
        rc = subprocess.run(["as", "--32", "-msyntax=intel", "-mnaked-reg", "-mx86-used-note=no", "-o", obj, str(path)],
                            capture_output=True, text=True)
        if rc.returncode:
            return rc.stderr.strip()
        names = [(table[n], n) for n in re.findall(r"^\s*\.globl\s+(\w+)", Path(path).read_text(), re.M) if n in table]
        if not names:
            return "no global label is in symbols.txt"
        names.sort()
        base = names[0][0]
        ld = ["ld", "-m", "elf_i386", "-e", "0", f"-Ttext={base:#x}"]
        for cmd in (ld + ["-o", elf, obj], ld + ["--oformat", "binary", "-o", flat, obj]):
            rc = subprocess.run(cmd, capture_output=True, text=True)
            if rc.returncode:
                return rc.stderr.strip()
        code = Path(flat).read_bytes()
        nm = subprocess.run(["nm", elf], capture_output=True, text=True).stdout
        placed = {m.group(2): int(m.group(1), 16) for m in re.finditer(r"^([0-9a-f]+) [TtDd] (\S+)$", nm, re.M)}
    return names, base, code, placed


def check_asm_unit(path, only, image, table, sizes):
    """A hand-written assembly unit: bytes only. Its routines are its global
    labels, placed where the table says; each is compared with the original
    over the routine's length."""
    built = assemble_unit(path, table)
    if isinstance(built, str):
        return [{"unit": str(path), "name": "*", "status": "ERROR", "why": built}]
    names, base, code, placed = built
    results = []
    for k, (addr, name) in enumerate(names):
        if placed.get(name) != addr:
            r = {"status": "ERROR", "why": f"{name} is at {placed.get(name, 0):#x}, not {addr:#x}"}
        else:
            want = sizes.get(addr)
            end = names[k + 1][0] if k + 1 < len(names) else base + len(code)
            ours = code[addr - base:end - base]
            theirs = bytes(image[addr:addr + (want or len(ours))])
            differing = sum(a != b for a, b in zip(ours, theirs)) + abs(len(ours) - len(theirs))
            r = {"status": "MATCH" if not differing else ("LENGTH" if ours == theirs[:len(ours)] else "DIFF"),
                 "size": len(ours), "original_size": len(theirs), "differing": differing, "code": ours}
        results.append({"unit": str(path), "name": name, "address": addr, **r})
    return [r for r in results if not only or r["name"] in only]


def check_unit(path, only, image, table, sizes):
    if str(path).endswith(".S"):
        return check_asm_unit(path, only, image, table, sizes)
    tables = jump_tables()
    text = Path(path).read_text()
    for pattern in BANNED:
        if pattern.search(text):
            return [{"unit": str(path), "name": "*", "status": "ERROR",
                     "why": "inline assembly or #pragma aux code bytes"}]
    m = re.search(r"/\*\s*wcc-flags:(.*?)\*/", text)
    flags = m.group(1).split() if m else FLAGS
    modules, out = compile_unit(path, text, flags)
    if modules is None:
        return [{"unit": str(path), "name": "*", "status": "ERROR", "why": out}]
    firsts = [address_of(min((p[2], p[0]) for p in mod.publics if p[1] == si)[1], table)
              for mod, si, _ in code_segments(modules) if any(p[1] == si for p in mod.publics)]
    present = {address_of(p[0], table) for mod, si, _ in code_segments(modules) for p in mod.publics if p[1] == si}
    placed = {f"sub_{a:x}": a for a, (before, _) in PLACEHOLDERS.items() if before in present}
    if placed:
        spliced = text
        for name, a in placed.items():
            before, body = PLACEHOLDERS[a]
            m = re.search(r"\n/\* %#x:" % before, spliced)
            if m is None:
                return [{"unit": str(path), "name": "*", "status": "ERROR", "why": f"no comment at {before:#x} for the placeholder of {a:#x}"}]
            spliced = spliced[:m.start() + 1] + body.lstrip("\n") + "\n" + spliced[m.start() + 1:]
        withph, out = compile_unit(path, spliced, flags)
        why = out if withph is None else placeholder_check(modules, withph, placed, sizes, image, table)
        if why:
            return [{"unit": str(path), "name": "*", "status": "ERROR", "why": f"placeholder: {why}"}]
        modules = withph
    lead = next((LEADS[a] for a in firsts if a in LEADS), None)
    if lead is not None and placed:
        return [{"unit": str(path), "name": "*", "status": "ERROR", "why": "a unit with a lead cannot have a placeholder"}]
    if lead is not None:
        leaded, out = compile_unit(path, text, flags, LEAD_TEXT % DATA[lead])
        why = out if leaded is None else lead_check(modules, leaded, DATA[lead])
        if why:
            return [{"unit": str(path), "name": "*", "status": "ERROR", "why": f"lead of {lead:#x}: {why}"}]
        modules = leaded
    results = []
    for module in modules:
        for si, seg in enumerate(module.segments):
            if seg is None or seg.cls.upper() != "CODE" or not seg.size:
                continue
            publics = sorted((p[2], p[0]) for p in module.publics if p[1] == si)
            cuts = table_starts(module, si, publics)
            for k, (start, public) in enumerate(publics):
                name = undecorate(public)
                if lead is not None and name == LEAD_NAME or name in placed:
                    continue
                end = publics[k + 1][0] if k + 1 < len(publics) else seg.size
                end = min([c for c in cuts if start < c < end] + [end])
                addr = address_of(public, table)
                if addr is None or not worms.CODE_BASE <= addr < worms.CODE_END:
                    r = {"status": "ERROR", "why": f"no code address for {public}"}
                else:
                    relied = set()
                    shared = shared_jumps(module, si, publics, start, end, addr, sizes.get(addr), image, table, sizes,
                                          relied)
                    r = compare(module, si, start, end, addr, sizes.get(addr), image, table, tables, shared, publics, sizes, relied)
                    if r["status"] in ("MATCH", "UNVERIFIED"):
                        wrong = wrong_reach(module, si, publics, start, start + r["size"], addr, image, table, sizes, shared)
                        if wrong:
                            r["status"], r["bad_refs"] = "DIFF", r["bad_refs"] + wrong
                    r["address"] = addr
                    if relied:
                        r["relies_on"] = sorted(relied)
                results.append({"unit": str(path), "name": name, **r})
    require_targets(results)
    return [r for r in results if not only or r["name"] in only]


def require_targets(results):
    """A jump accepted by its offset alone counts only while the function it
    reaches is MATCH: demotes until no MATCH relies on another status."""
    changed = True
    while changed:
        changed = False
        matched = {r.get("address") for r in results if r["status"] == "MATCH"}
        for r in results:
            missing = [a for a in r.get("relies_on", []) if a not in matched]
            if missing and r["status"] in ("MATCH", "UNVERIFIED"):
                r["status"] = "DIFF"
                r["bad_refs"] = r["bad_refs"] + [f"jump distance into {a:#x}, which does not match" for a in missing]
                changed = True


def all_units():
    """Every unit: C in .c files, C++ in .cpp ones, assembly in .S ones."""
    return sorted(str(p) for pattern in ("*.c", "*.cpp", "*.S") for p in SRC.glob(pattern))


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
            if r["status"] == "SHAPE":
                print(f"             shape: instructions left out (ours, original) {r['dropped']}; "
                      f"one register renaming explains it: {r['registers_consistent']}")
            elif r.get("shape_why"):
                print(f"             not SHAPE: {r['shape_why']} (instructions left out: ours, original {r['dropped']})")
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
