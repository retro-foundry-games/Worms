# Byte matching

A reconstructed function is C that Watcom compiles to the bytes `WRMS.EXE` has
at its address. `tools/bytematch.py` is the judge:

```sh
uv run python tools/bytematch.py reconstruct/src/UNIT.c --diff
```

Only `MATCH` counts. It masks the linker's fields and then checks that each one
names what the original's names; `UNVERIFIED` means one could not be checked.

## Rules for whoever matches

- **Never commit, stage or run git.** The one who queued the unit verifies and
  commits.
- **Edit only** the unit in the job, `reconstruct/symbols.txt` (add names, never
  change an address to make a reference pass) and this file. Not `tools/`, not
  `reconstruct/include/`: say what is needed there in your reply instead.
- **The C stays a program.** No inline assembly, no `#pragma aux` with code
  bytes, no `volatile`, dead statement or cast whose only job is to move a
  byte. A function that does not match stays as readable, correct C, with the
  closest form kept and a comment saying what differs.
- **Behaviour first.** A form that is nearer in bytes and does something else
  is wrong.
- **Nothing of the game's content in source**: no string tables, palettes,
  bitmaps or other data lifted from the binary. Declare it `extern` at its
  address.
- Keep each function's address comment above it, and the functions in address
  order.

## Names

A function is `sub_<address>`, data is `dat_<address>`, in hex linear
addresses. Any other name needs a line in `reconstruct/symbols.txt`. Watcom
decorates them itself (`name_` for code, `_name` for data under its register
convention); the source says `sub_110437`.

## What is known about the compiler

`tools/bytematch.py` compiles with Watcom 10.0a and `-zq -oaxt -s -4r`. A unit
overrides that with a `/* wcc-flags: ... */` line.

| finding | evidence |
| --- | --- |
| Three functions match with 10.0a and the flags above | `reconstruct/src/unit_11041d.c`. They do not tell `-4r` from `-3r` or `-5r` |
| No stack-check calls (`-s`) | none of the 781 routines before the runtime block begins `push imm; call` |
| Struct assignment is `mov ecx, dwords; rep movsd; movsw` (`F3`) | 0x11041d. An intrinsic `memcpy` is `F2` with `shr ecx, 2` instead |
| The original pads nothing between 0x11041d, 0x110437 and 0x110456; every flag set tried that gives these bytes aligns the next function | open. The comparison is per function, so padding does not enter it |
