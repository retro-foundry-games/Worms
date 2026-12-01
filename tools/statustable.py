#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-2.0-or-later
"""The matching table at the top of STATUS.md, measured with bytematch.py.

    uv run python tools/statustable.py            # print it
    uv run python tools/statustable.py --write    # replace it in STATUS.md
    uv run python tools/statustable.py [--write] UNIT.c ...   # these units only
"""
import re
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import bytematch
import worms

STATUS = bytematch.REPO / "STATUS.md"
RUNTIME = 0x14a28a              # the Watcom runtime library starts here
HEADING = "## Matching"
END = "<!-- end of the generated table -->"


def table(units):
    image, names, sizes = worms.image(), bytematch.symbols(), bytematch.spans()
    game = {a: n for a, n in sizes.items() if a < RUNTIME}
    results = [r for u in units for r in bytematch.check_unit(u, set(), image, names, sizes)]
    broken = [r for r in results if r["status"] == "ERROR"]
    if broken:
        sys.exit("not measured, these do not compile or compare: "
                 + ", ".join(sorted({r["unit"] for r in broken})))
    status = {}
    for r in results:
        if r["address"] not in game or r["address"] in status:
            sys.exit(f"{r['name']}: not a game function of the code map, or reconstructed twice")
        status[r["address"]] = r["status"]
    groups = {key: [a for a, s in status.items() if s in wanted] for key, wanted in
              (("match", {"MATCH"}), ("unverified", {"UNVERIFIED"}), ("shape", {"SHAPE"}),
               ("differ", {"DIFF", "LENGTH"}))}
    groups["none"] = [a for a in game if a not in status]
    total_bytes = sum(game.values())

    def row(label, addresses):
        n, size = len(addresses), sum(game[a] for a in addresses)
        return (f"| {label} | **{n:,}** | {size:,} | {100 * n / len(game):.1f}% "
                f"| {100 * size / total_bytes:.1f}% |")

    return "\n".join([
        f"{HEADING} (`uv run python tools/statustable.py --write`; keep it current)",
        "",
        "| | Functions | Bytes | Share of functions | Share of bytes |",
        "|---|---:|---:|---:|---:|",
        row("Game functions in total (runtime library excluded)", list(game)),
        row("Byte-matched (identical to the original)", groups["match"]),
        row("Bytes agree, some references unchecked", groups["unverified"]),
        row("Same shape and size, registers or frame slots differ", groups["shape"]),
        row("Reconstructed, not matched", groups["differ"]),
        row("Not reconstructed yet", groups["none"]),
        "",
        "- A function's bytes are its span in the code map, up to any jump table of the function after it.",
        "- No reconstructed C is part of either machine: the game runs on its original code. "
        "No reconstructed function has been run against the original.",
        "- A match shows bytes, not that names, types or prototypes are right.",
        "", END, "", ""])


def main(argv):
    write = "--write" in argv
    units = [a for a in argv if a != "--write"] or bytematch.all_units()
    text = table(units)
    if not write:
        print(text, end="")
        return 0
    status = STATUS.read_text()
    # Only the generated block: what follows it need not be under a heading.
    found = re.search(rf"^{HEADING} .*?^{re.escape(END)}\n+", status, re.M | re.S)
    if found:
        status = status[:found.start()] + status[found.end():]
    at = status.index("\n") + 1             # right under the title
    STATUS.write_text(status[:at] + "\n" + text + status[at:].lstrip("\n"))
    print(f"wrote the table to {STATUS.name}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
