# Translation units

Watcom shares a tail (usually an epilogue) between functions by jumping from
one into the middle of another. It can only do that inside one object file: a
linker knows function starts, not their insides. A module's code is contiguous,
so a jump from function A into the body of function B puts A, B and everything
between them in one translation unit.

## Method

Every `jmp` and conditional jump of the code object's instructions (recursive
descent) whose target is inside another routine and is not that routine's
start. Routines are `bytematch.py`'s spans, so a routine nobody lists would
show up as a false tie. The spans of the ties are then joined where they
overlap. 628 such jumps.

## Bounds

These are lower bounds: each range lies in one unit, and nothing here says two
neighbouring ranges are separate. The last address of a range is the start of
its last function. Ranges below 0x140000 of two functions or more:

| first | last | routines |
| --- | --- | --- |
| 0x11017c | 0x115e1e | 97 |
| 0x1160a9 | 0x116bbf | 32 |
| 0x116c1f | 0x116c8f | 2 |
| 0x117cb7 | 0x1180c2 | 7 |
| 0x118413 | 0x120435 | 97 |
| 0x1204f8 | 0x12056c | 4 |
| 0x120579 | 0x127ce5 | 170 |
| 0x128496 | 0x1299c9 | 23 |
| 0x12a0c2 | 0x134f12 | 111 |
| 0x1354cc | 0x138ecc | 41 |
| 0x13976f | 0x1397b5 | 2 |
| 0x1397f2 | 0x139873 | 2 |
| 0x13a2e1 | 0x13b7f1 | 23 |
| 0x13be2c | 0x13c019 | 7 |
| 0x13c9fb | 0x13f8b9 | 52 |
| 0x13fd79 | 0x13fd91 | 2 |

## The unit at 0x11017c

Everything reconstructed so far, 0x11041d-0x113216, is inside the first range.
Its ties across the file boundaries the batches had:

| shared tail | in | jumped to from |
| --- | --- | --- |
| 0x111475, 0x111478, 0x111479 | 0x11138d | 27 routines, 0x110477 to 0x115e1e |
| 0x111587 | 0x11147f | 0x11267e |
| 0x1116e3 | 0x11162c | 0x114f76 |
| 0x11190f | 0x1116ed | 0x111ea0 |
| 0x1128b7, 0x1128ba | 0x112872 | 0x11017c, 0x1128c0, 0x11129c, 0x111dc5, 0x1123b8, 0x1125a1, 0x11561e |

So `reconstruct/src/unit_11041d.c` holds all of 0x11041d-0x113216. The unit
also has 0x11017c-0x11041d before it and runs on to 0x115e1e at least. Where
it begins and ends is not known: 0x110010 and 0x110096 before it, and the
routines from there to 0x1160a9 after it, have no tie either way.

## What merging did

Compared function by function with the seven separate files: the same 27 of 50
match, none lost. Every one of the 23 others kept its status; these changed
(bytes differing, before and after): 0x110477 449, 447; 0x11118a 32, 35;
0x11129c 37, 33; 0x11138d 221, 219; 0x111dc5 6, 2; 0x111ea0 32, 25; 0x111fc8
291, 290; 0x1123b8 8, 2; 0x1125a1 8, 2; 0x1126f3 156, 154; 0x112e3c 10, 5.

## What the comparison cannot see yet

0x111dc5, 0x1123b8 and 0x1125a1 now differ in nothing but the displacement of
their jumps to 0x1128ba (checked instruction by instruction: same jump, and the
code at our target equals the code at the original's). The displacement is the
sum of the lengths of the functions between, so it comes right only when all of
those have the original's length. `bytematch.py` compares those bytes
literally. It would have to treat a jump out of a function as it treats a
linker field: mask it, and check that the code reached is the original's.
Until it does, a matcher cannot finish these three alone.

0x11129c and 0x11118a have such jumps too, besides other differences. The
jumps of 0x112904 and 0x112e3c to 0x111478/9 do not yet reach equal code,
because 0x11138d, which holds that tail, does not match.

## Merged files

`unit_11041d.c` holds 0x11041d-0x114de0: the batches 0x113216-0x114de0 were
decompiled into files of their own while it was queued and merged afterwards.
Compared function by function, the merge changed no status (45 of 80 match).
These changed (bytes differing, before and after): 0x11158f 117, 114; 0x11162c
104, 105; 0x111fc8 290, 291; 0x112282 174, 172; 0x1126f3 154, 152; 0x112904 2,
4; 0x112e3c 5, 7; 0x113216 224, 221; 0x113896 50, 51; 0x113b8e 15, 12;
0x113daa 89, 102. 0x111ea0, 0x112282, 0x113896, 0x113934 and 0x113b8e now have
the original's length.

A later batch gets its own file again while it is queued: `unit_114de0.c`,
`unit_1152d1.c` and `unit_115b19.c` continue this unit, to 0x116054 at least
(`unit_115b19.c` runs on to 0x1160a9, past the last tie). `unit_1160a9.c`
starts the next range. When merging them: `dat_3435e4` is `volatile` in
`unit_115b19.c` and not in `unit_1152d1.c`, and they repeat `dat_3575bc` and a
few externs.

`unit_116379.c`, `unit_11666b.c` and `unit_1169c7.c` continue the range at
0x1160a9, to 0x116d51.

From 0x116d51 the batches are `unit_116d51.c` (to 0x118053), `unit_118053.c`,
`unit_1183b9.c`, `unit_118b57.c`, `unit_119612.c` and `unit_11994a.c` (to
0x11a431). Ties they cross: 0x1180c2 ends in a jump into 0x117e20, and
routines up to 0x11a21b end in jumps to the epilogue at 0x118495-0x118499 in
0x118413 (0x11849f, 0x118a3e, 0x118ac6, 0x118bed, 0x119182, 0x11941c,
0x11969a, 0x1197ed, 0x11994a, 0x11a21b), so the files from `unit_1183b9.c` on
have to be merged before those can match.

## Which copy of the shared tail is kept

The original has the epilogue `pop ebp; pop edi; pop esi; pop edx; pop ecx;
pop ebx; ret` of the unit in 0x11138d, and functions before and after jump to
it. Ours keeps one copy too, but where depends on what else the file holds:
with 0x11041d-0x113216, or with any prefix of the merged file ending at or
before 0x114817, the jumps reach the copy in 0x11158f; with all of
0x11041d-0x114de0 they reach one in 0x114737. So 0x112904 and 0x113b8e, which
differ only in those jumps, cannot match while the copy is elsewhere. What
chooses the copy is not known; 0x11138d and 0x11158f do not match yet.
