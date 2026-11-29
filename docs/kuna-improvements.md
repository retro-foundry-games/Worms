# Possible Kuna improvements

Observed with `kuna 1.1005` on `game/BIN/WRMS.EXE`: a Watcom C/C++32 program in
an `LE` executable (DOS/4GW). Reproduce with `tools/kuna.sh ADDRESS`, which
hands kuna the code object as a raw image. Add an entry when kuna's output cost
time or was wrong: what was seen, the evidence, the workaround, the idea.

## 1. No LE loader

- Seen: `kuna functions game/BIN/WRMS.EXE` says `not in recognized object file
  format: Unknown MS-DOS file`.
- Cost: only `--raw-image` is left: `decompile` needs each address, there is no
  call graph, `xrefs` or `strings`, data prints as bare addresses and the data
  object is absent.
- Workaround: `tools/kuna.sh`.
- Idea: load `MZ`+`LE`: objects at their bases, fixups applied, the entry from
  the header. DOS/4GW games of the 1990s are mostly this format.

## 2. A raw image's cost grows with its size

- Seen: one function of the 3,674,624-byte flat image (mostly zeroes and data,
  `--base 0`) took 12.9-13.1 s and 271 MB; the same function from the
  276,743-byte code object (`--base 0x110000`) took 0.47 s and 68 MB.
- Idea: for `decompile --addr` on a raw image, do not sweep what was not asked.

## 3. A struct copy is split at its tail

- Seen at 0x110437: `mov ecx,0x6d3; rep movsd; movsw` prints as
  `builtin_memcpy((void *)0x33706a,(void *)0x33551c,0x1b4c); dat_338bb6 =
  dat_337068;`. It is one copy of 0x1b4e bytes.
- Cost: reads as a copy plus an unrelated global store, and invents two data
  symbols. Writing it as printed does not match; `a = b` of a 6990-byte struct
  does.
- Idea: fold trailing `movsw`/`movsb` after `rep movs` into the copy's length.

## 4. A counted loop with a strided store keeps its induction temporaries

- Seen at 0x110456: prints `v2 = 0; while (v2 != 0x30) { v1 = v2 + 0xc;
  *(unsigned int *)(v2 + 0x338002) = 0; ... v2 = v1; }`. The source that
  matches is `for (i = 0; i < 4; i++) { a[i*3] = 0; a[i*3+1] = 0; a[i*3+2] = 0; }`.
- Idea: coalesce `v1`/`v2`, and print an index over a 12-byte stride.
