# Translation units

Watcom shares a tail (usually an epilogue) between functions by jumping from
one into the middle of another. It can only do that inside one object file: a
linker knows function starts, not their insides. A module's code is contiguous,
so a jump from function A into the body of function B puts A, B and everything
between them in one translation unit.

## Names

Functions and globals carry names for what they do (`worm_move_all`,
`msg_queue_state`), by area prefix: `game_`, `turn_`, `match_`, `worm_`,
`weapon_`, `crate_`, `rope_`, `ai_`, `menu_`, `panel_`, `msg_`, `view_`, `gfx_`,
`pal_`, `landscape_`, `snd_`, `cd_`, `net_`, `dpmi_`, `input_`, `file_`, `rng_`,
`challenge_`, `opt_`, `replay_`, `rt_` (the C runtime). Each name is listed with its
linear address in `reconstruct/symbols.txt`, which the judge reads; the address stays in the comment above
each function. A name that is not certain says what the code visibly does; the
meaning of a few is inferred (`docs/structures.md`). `game` is the state
at 0x33706a.

## The files and their objects

Each file under `reconstruct/src` is one original object, or the part of one
that is in C, as far as the boundaries below are known. The first column of the
grade is for the boundary ahead of the file.

| file | range | flags | boundary ahead | why |
| --- | --- | --- | --- | --- |
| `main.c` | 0x110010-0x1160a9 | `-ox` | undetermined (start) | jump tables at 0 modulo 4: the object starts at 0x110010 or 0x11017c; nothing ties or parts 0x110010-0x110123 |
| `system.c` | 0x1160a9-0x116d51 | `-ox -bt=dos` | proven different, at 0x11609b or 0x1160a9 | a byte of `CONST` padding at 0x16058b between 0x115e1e's and 0x11614b's texts; 0x112872 and 0x11614b keep equal 9-byte fall-through exits |
| `view.c` | 0x116d51-0x1183b9 | `-oax` | proven different, at 0x116c1f, 0x116cd4 or 0x116d51 | 0x1160a9 and 0x117e20 keep fall-through exits with 6 bytes in common (joined, 0x1160a9 is lost to a jump into 0x117e20's), as 0x11614b and 0x116d51 do; 0x116d51's `_DATA` starts at a dword, 0x16f698, after 2 unreferenced zero bytes behind the `int32_t` at 0x16f692. Weak: 0x16f68a and 0x16f68e, which only 0x116bbf, 0x116c1f and 0x116c8f use, are in the block of 0x116420's table |
| `worm.c` | 0x1183b9-0x1203b1 | `-ox` | proven different, after 0x1180c2 and by 0x118413 | 0x117e20 and 0x118413 keep exits with 7 bytes in common; where between is undetermined |
| `frontend.c` | 0x120417-0x128003 (object from 0x1203b1) | `-ox` | proven different, at 0x1203b1 | initial values of automatic arrays at 0x1203b1-0x120417 start an object |
| `random.c` | 0x128003-0x128183 | `-ox` | proven different, after 0x127ce5 and by 0x128055; put at 0x128003 | 0x128055's exit, entered by jumps only, equals 0x12051a's and others' (joined, 0x128055 is lost). Weak for 0x128003: 0x127dac, 0x127e98, 0x127ebd and 0x127f59 use 0x171cc4-0x171d15, in the `_DATA` of the object from 0x1203b1; 0x128003 sets the state that 0x128021 steps |
| `landscape.c` | 0x128183-0x129dd7 | `-ox` | undetermined | the object of 0x1299c9 starts at 3 modulo 4 (0x1299da's filler) at 0x127dff, 0x128003, 0x12808b or 0x128183; nothing else was found |
| `weapons.c` | 0x129dd7-0x135490 | `-ox` | proven different, at 0x129dd7, 0x129e1b, 0x129eb7 or 0x129ee3; put at 0x129dd7 | 0x128258 and 0x129ee3 keep equal 7-byte exits, 0x128496 and 0x12a1eb 10-byte ones; 0x12bc8f is at 3 modulo 4. Weak for 0x129dd7: its 0x172238-0x172248 lie in the next object's `_DATA`, after 0x172210, which only that object uses |
| `computer_player.c` | 0x1354cc-0x13974d (object from 0x135490) | `-ox` | proven different, at 0x135490 | initial values of automatic arrays at 0x135490-0x1354cc |
| `sound.c` | 0x13976f-0x13b968 (object from 0x13974d) | `-ox -bt=dos` | proven different, at 0x13974d | the 34 bytes at 0x13974d are the initial value of 0x13b326's automatic `char[34]`, which start its object; 0x1362ab and 0x139997 keep equal 7-byte exits |
| `cd_audio.cpp` | 0x13b968-0x13c46d | `-ox`, C++ | proven different, after 0x13b7f1 and by 0x13bc7d; put at 0x13b968 | 0x13a2e1 and 0x13bc7d keep fall-through exits with 6 bytes in common; C++. Weak for 0x13b968: it uses 0x37bc70-0x37bd90, the `_BSS` that 0x13ba92-0x13bc7d use |
| `sound_mixers.S` | 0x13c470-0x13c675 | | | the mixers and their marks: hand-written assembly, not compiled C |
| `network.c` | 0x13c675-0x13fd79 | `-ox` | proven different, after 0x13bc7d | 0x13bc7d and 0x13cc00 keep exits with 6 bytes in common; a `CONST` byte of padding at 0x161a87; 0x13cd6d's table at 1 modulo 4, as 0x13c675 |
| `challenge.c` | 0x13fd79-0x1402c9 | `-ox` | proven different, after 0x13f8b9 and by 0x13fda5; put at 0x13fd79 | 0x13de64 and 0x13fda5 keep exits with 6 bytes in common, 0x13cc00 and 0x14013c 7 (joined, 0x14013c is lost); a `CONST` byte of padding at 0x161fff. Weak for 0x13fd79: 0x13fcba and 0x13fd6a use the network object's data |

Inside the files, the old cuts at 0x139915 and 0x13ded3 are one object each
(0x13974d's initial values; jumps into 0x13cc00's and 0x13e372's ends), and
nothing else found suggests a cut: no file holds two kept exits that one object
would merge, nor a `CONST` padding byte or a jump table out of its alignment.

### What the data segments show

Watcom 10.0a gives each object a `CONST`, `_DATA` and `_BSS` segment aligned to
a dword (`_TEXT` to a byte), and wlink lays each class out object by object in
link order, which is the order of the code. In `CONST` an object's string
literals are packed: those of its initialisers first, in source order, then
those of its functions in function order, with its floating constants among
them. Short equal literals are merged within an object, 30 spaces were not.
A `const` global goes into `_TEXT`, at the object's start (test files). So:

- a text starting at a dword after zero padding, where the text before it ends
  short of the dword, starts another object's `CONST` (0x16058b, 0x161a87,
  0x161fff); a text not at a dword right after another puts both in one object;
- an object's `_DATA` is one run that starts at a dword; a gap of padding before
  a dword starts another object's (0x16f696);
- a datum that only one file's functions use is weak evidence that their object
  defines it, and so of where its block is.

The game's `CONST` runs from 0x160004 (0x160000 holds `01 01 01 00`, inferred to be the start-up code's) to 0x163d00: the objects of `main.c` (to 0x16058a),
`system.c` (0x16058c-0x160653), `frontend.c` (0x160654-0x161977, its
initialisers' texts first), `landscape.c` (0x161978-0x161993),
`weapons.c` (0x161994-0x1619ab), `sound.c` (0x1619ac-0x161a86),
`network.c` (0x161a88-0x161ffe) and the challenge's texts (0x162000-0x163d00,
named by the tables from 0x172940 that `challenge.c` and
`frontend.c` read). The files
`view.c`, `worm.c`, `random.c`, `computer_player.c`,
The code from 0x138ecc and `cd_audio.cpp` have no texts. The game's `_DATA` (from about
0x163f60) and `_BSS` (from about 0x172a0e) show the same order where a file has data of its own.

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

0x11041d-0x113216 is inside the first range. Its ties across the file
boundaries the first batches had:

| shared tail | in | jumped to from |
| --- | --- | --- |
| 0x111475, 0x111478, 0x111479 | 0x11138d | 27 routines, 0x110477 to 0x115e1e |
| 0x111587 | 0x11147f | 0x11267e |
| 0x1116e3 | 0x11162c | 0x114f76 |
| 0x11190f | 0x1116ed | 0x111ea0 |
| 0x1128b7, 0x1128ba | 0x112872 | 0x11017c, 0x1128c0, 0x11129c, 0x111dc5, 0x1123b8, 0x1125a1, 0x11561e |

So the unit runs from 0x11017c to 0x115e1e at least. 0x11017c ends in `add
esp, 0xc0; jmp 0x1128ba`, into 0x112872's pops, and matches only in
0x112872's file. `reconstruct/src/main.c` holds 0x110010-0x1160a9.
Where the object begins and ends is not known: 0x110010, 0x110065, 0x110096
and 0x110123 before it, and the routines after 0x115e1e, have no tie either
way. They are in the file for want of evidence against it; all four match
there. Of the flags, `-ox` gives all of 0x110010-0x11041d and 0x110ea5;
`-oax` loses 0x1103a0 and `-oneatx` also 0x110010 (measured on these
functions alone, where 0x11017c lacks the end it jumps to). 0x11017c plays a
film by running `dos4gw` with the CD's player (`spawnlp`, `symbols.txt`).
Ahead of 0x110010 are 16 bytes the code map does not list, `int3`, a `jmp` and
`nop`s: no compiled function.

0x110356, between 0x11017c and 0x1103a0, and so in the unit, has no call, jump
or dword to it; the code map does not list it, and `bytematch.py` needs it in
`UNLISTED`.

## What merging did

Compared function by function with the seven separate files: the same 27 of 50
match, none lost. Every one of the 23 others kept its status; these changed
(bytes differing, before and after): 0x110477 449, 447; 0x11118a 32, 35;
0x11129c 37, 33; 0x11138d 221, 219; 0x111dc5 6, 2; 0x111ea0 32, 25; 0x111fc8
291, 290; 0x1123b8 8, 2; 0x1125a1 8, 2; 0x1126f3 156, 154; 0x112e3c 10, 5.

## Merged files

One file holds each stretch that shared tails tie together, so far as it is
reconstructed:

| file | range | what ties its later part |
| --- | --- | --- |
| `main.c` | 0x110010-0x1160a9 | jumps to 0x111478/9, the last from 0x115e1e |
| `system.c` | 0x1160a9-0x116d51 | jumps back into 0x1160a9, 0x11614b, 0x116210 and 0x116820, the last from 0x116bbf; 0x116c8f jumps into 0x116c1f |
| `view.c` | 0x116d51-0x1183b9 | 0x117cb7 and 0x1180c2 jump into 0x117e20 |
| `frontend.c` | 0x120417-0x128003 | the unit at 0x1203b1 (below) |
| `landscape.c` | 0x128183-0x129dd7 | jumps into 0x128496, 0x12862b, 0x1290fc and 0x1296fe, the last from 0x1299c9; the padding ahead of 0x129a13's jump table (below) |
| `worm.c` | 0x1183b9-0x1203b1 | jumps to 0x118495-0x118499 in 0x118413, the last from 0x11e6d6; also to the call at 0x119781 in 0x11969a, to the epilogue at 0x11917c in 0x118e53, to the one in 0x11b566, and among the routines that choose a weapon; later ones from 0x11e77f to 0x11cfe9, from 0x11eb40, 0x11ef72 and 0x11f2dd to the epilogue in 0x11b566, and from 0x11f2dd on to 0x118498, the last from 0x1202d9 |

The table of bounds above ends that range at 0x120435. That tie came from
0x120417 being unlisted: 0x120435 jumps to its start, so the last tie is
0x1202d9's jump to 0x118495.

The code object holds data at 0x1203b1-0x120417, between 0x1202d9 and the
retrace waits: initial values of automatic arrays, strings among them (below).
The code map lists neither 0x11eae5 (which nothing calls: it is the 91 bytes
the map does not reach in the span of 0x11e77f), 0x120417 (reached by
0x120435's jump) nor 0x12043c (no caller found). `bytematch.py` needs them,
and the extent of that data in `DATA`.

A file also holds the routines after its last tie, to where the next file
starts; nothing shows that they are in the same unit, or that they are not:
after 0x115e1e, after 0x116bbf (0x116c1f and 0x116c8f are tied only to each
other), before 0x117cb7, after 0x1180c2 and before 0x118413.

`system.c` is compiled with `-bt=dos` as a whole, which costs no match.

`main.c`, `worm.c`, `frontend.c` and the files from 0x128003
on are compiled with `-ox`,
`system.c` with `-ox -bt=dos` (0x116c1f and 0x116c8f store a global
ahead of the next pointer load, which `-oa` lets the scheduler move; the
file's other functions match either way), `view.c` with the default
`-oax` (`-ox` changes none of its functions)
(docs/bytematching.md). The counts and byte differences under "What merging
did" and below were measured with the flags the files had then, `-oax` for all
but `frontend.c`.
`input_timer_ticks`, which the timer interrupt advances, is `volatile` for every unit.

Compared function by function with the separate files, the first merges (to
0x11a431) lost no match and gained seven: 0x11561e, 0x11666b, 0x116a7f,
0x116bbf, 0x1180c2, 0x11849f and 0x11941c (107 to 114 of 184). No other status
changed. These changed (bytes differing, before and after): 0x114f76 149, 161;
0x115b99 8, 3; 0x1169c7 60, 59; 0x118413 31, 26; 0x118a3e 81, 80; 0x118bed
61, 59; 0x119182 368, 367; 0x11969a 134, 135; 0x1197ed 294, 293; 0x11994a
898, 811.

Merging the five files from 0x11a431 into `worm.c` at first lost
0x11849f and 0x11941c (below). With the order of the stores in 0x11bafe,
0x11bd19 and 0x11b1ae corrected it loses none and gains ten: 0x11a5bc,
0x11a61c, 0x11a6c8, 0x11a6f7, 0x11a919, 0x11a93d, 0x11a961, 0x11a9bf, 0x11aa26
and 0x11b6b2 (135 to 145 of 221). These changed too (bytes differing, before
and after): 0x11b1ae 164, 1; 0x11ba43 166, 168; 0x11bafe 215, 34; 0x11bd19
166, 131.

Merging the three batches 0x11bfa1-0x11e77f into `worm.c` loses no
match and gains three, which differed only in their jumps to 0x118413's
epilogue: 0x11c78b, 0x11d67a and 0x11d980 (151 to 154 of 238). These changed
too (bytes differing, before and after): 0x11bfa1 986, 987; 0x11cfe9 966, 964;
0x11da8d 155, 153; 0x11dddb 908, 890; 0x11e490 252, 251; 0x11e6d6 9, 7.

An earlier merge, of the batches 0x113216-0x114de0 into `main.c`,
changed no status either (45 of 80 matched).

Merging the batches 0x11e77f-0x1202d9 into `worm.c` loses no match and
gains three: 0x11ef72, 0x11f6a8 and 0x1202d9. With 0x1202d9 out of their file,
0x120435 matches too, in `frontend.c`. Of the rest, 0x11eb40 went from 27
bytes differing to 21 (7 after reordering three declarations), and these
changed besides: 0x11e77f 492, 489; 0x11f2dd 90, 84; 0x11f765 46, 47; 0x11f8c7
42, 40; 0x11fc4a 107, 105; 0x1200d1 2, 5, which now differs only in sharing
`add esp, 0xc` and the jump with 0x11e77f, whose own end the original does not
have.

A call of a function the same file defines may have no linker field either,
the compiler having resolved it itself. `bytematch.py` masks its distance, as it does a
jump's, only where both calls reach the start of the same function by address.
What is left of 0x115b99 is its final jump (below). The jump check does not
accept a shared tail that itself makes a call: a function ending in such a jump
matches only if the layout gives the original's distance, byte for byte, as in
0x11a5bc (checked by hand: it reaches 0x11a6a8+0x17 in both, whose call names
0x11a431).

## The unit at 0x1203b1

**The object begins at 0x1203b1.** Watcom keeps the initial values of a
function's automatic arrays and structs at the start of the object's code, ahead
of every function (a two function test file shows it). The bytes at
0x1203b1-0x120417 are such values: 0x1252b5 copies 0x1203b1, 0x1203c9 and
0x1203e1 (24, 24 and 28 bytes) into its frame, 0x125821 copies 0x1203fd (7
bytes), 0x127338 0x120404 and 0x1276dd 0x120414. No dword in the code object
outside those four functions points into the range. So the four are in one
object whose code starts at 0x1203b1, and with the shared tails this puts
everything from 0x1203b1 to at least 0x127ce5 in one translation unit.
Watcom aligns a jump table to 4 from the start of the object's code, whose
segment is byte aligned: the jump tables of this stretch (0x1224fd to 0x1241c1,
and 0x126959 further on) are at 1 modulo 4, as 0x1203b1 is. (Those of the unit
at 0x11017c are at 0 modulo 4, as its start is.) Our object starts at 0x120417,
without those values, so each of our tables gets 2 bytes of filler more or
less than the original's, and no jump across one has the original's distance
whatever the lengths of the functions between.

`frontend.c` holds 0x120417-0x128003 of it. 0x126f6c, 0x127616 and the
routines after them jump to its epilogues (0x127ce5 to 0x1207a4). The code map
lists none of 0x125ff1 (reached by a jump from 0x126bac), 0x126141, 0x12639c
and 0x1275e1 (no caller found). The file is compiled with `-ox`, without `-oa`:
0x120a30, 0x120aa3, 0x120c75 and 0x121ca1 match only so, and the retrace and
palette routines of 0x120417-0x1204e4 match under it as they do under `-oax`.
0x120842 first matched only with `-oax`, in a form that multiplied `menu_font_sheet`
by a sheet's size before the loop. With the sheet's number in the local and the
product in the loop's expression, `-ox` hoists the product into the same stack
slot and matches. Besides 0x1205b1's jumps forward to 0x12118d, 0x123e51 and
0x127ce5 jump back into 0x12074d. The functions from 0x123607 on jump among the
unit's epilogues too, back as far as that (0x123e51's to 0x1207a4). Their jump
tables at 0x123729, 0x1239b1, 0x123e25, 0x123fe9, 0x123ffd and 0x1241c1 are
indexed through a scaled register or follow one another, and the code map does
not list them (`UNLISTED_TABLES`).

The original keeps the epilogue that most of the unit's jumps reach at
0x12118d, in 0x121069, and so does ours. **Where the copy is depends on the
whole file**, and a later function can move it either way: while the file ended
at 0x126f6c it was in 0x126423, right after the stores that 0x126783, the main
menu's tick, jumps back to, and 0x121069 and its neighbours matched only with
0x126783 reduced to a declaration. With the functions to 0x127dac in the file it
is at 0x121069 with nothing left out, and 0x126783 matches. Joining them gained
29 matches, every function of 0x126f12-0x127ce5 among them. 0x12261c keeps the
last call that 0x122aa6, 0x1238e2, 0x124127 and 0x124300 share, which the
original has in 0x122aa6 (0x12261c itself ends in a jump to 0x1220a0's).

0x12789e calls 0x124dea with an argument that it does not read (`mov eax, ebx`
at 0x127a3e). Watcom refuses that call in one file with a definition without
parameters ahead of it, so 0x124dea takes an unused `int`.

The padding ahead of a jump table depends on the lengths of everything before
it in the object, so ours need not be the original's: ahead of the tables after
0x1257b7 and 0x126905 ours has been 3 bytes where the original's is 2.
`bytematch.py` compares such a function up to the original's last return or
jump, and takes what follows in both, up to the table, as padding
(`table_padding`). Ours cannot have the original's offsets from the object's
start until every earlier function has its length and the object's 102 bytes of
initial values come first.

Joining `unit_125ff1.c`, `unit_1263bd.c` and `unit_126bac.c` into
`frontend.c` changed no status (112 of 177 matched). The own epilogues those
files ended in are gone: 0x125ff1 (17 bytes differing, now 1), 0x1263bd (8, 1)
and 0x126cee (7, 2) differ only in jumps.

Joining the files of 0x120417-0x124bba, 0x124bba-0x12503f, 0x12503f-0x125821
and 0x125821-0x125f35 and adding 0x125f35-0x125fa7 gained five matches
(0x124cac, 0x124f09, 0x1252b5, 0x125636 and 0x125cb4). 0x125edd keeps its own
last call and epilogue only with 0x125fa7 in the file, which jumps to them:
without it ours jumps back to the copy in 0x125370, where the original's
0x125370 jumps forward.

## Jumps into another function

`bytematch.py` masks the distance of a jump out of a function and checks that
ours reaches the same code as the original's: the same epilogue in the same
function, or the start of the same function. 0x11129c and 0x11118a have such
jumps too, besides other differences. The jumps of 0x112904 and 0x112e3c to
0x111478/9 do not reach it in ours, because 0x11138d, which holds that tail,
does not match.

## Which copy of the shared tail is kept

The original has the epilogue `pop ebp; pop edi; pop esi; pop edx; pop ecx;
pop ebx; ret` of the unit in 0x11138d, and functions before and after jump to
it. Ours keeps one copy too, but where depends on what else the file holds. For
a time 0x114847 decided it: ours saves ESI and EBP besides, merges its final sound
call and exits into 0x114737's, and the copy goes with that longer tail.

0x114847 was compiled apart for a time, which put the copy back in 0x11138d
and let 14 functions of the file match. Since later matches it stands in its
place again with no match lost. It matches now, with the original's four saves
and an epilogue of its own.

In `worm.c` the copy to keep, in 0x118413, moved to 0x11a21b once
0x11bafe or 0x11bd19 followed. The original's two functions do not save EDI
and use the other epilogue (0x11917c); ours stored their constants in another
order, needed EDI, and so wanted the first one. With their stores in an order
that does without EDI the copy stays in 0x118413. So where a merge loses a
match this way, look for a function of the file that saves a register its
original does not. What is left of 0x11bafe and 0x11bd19 is that ours keeps
their epilogue in 0x11bafe instead of in 0x118e53, which does not match and
saves EDI.

After 0x127ce5 no tie was found to 0x128496, where the next range starts: no
jump of 0x127dac-0x128258 leaves its function, so none is a short jump to
another function's start (which only the compiler of one object could make);
their calls into the unit before (0x127ebd's of 0x126a11, 0x126bac, 0x127a63 and
0x127ce5) read the same either way; the original pads nothing between these
functions; and no data of automatic arrays, which would mark an object's start,
lies among them. But **an object starts after 0x127ce5 and by 0x128055**:
0x128055 leaves its loop by `je` and `jae` to pops of its own (`5e5a595bc3`)
that nothing falls into, and the same five bytes end 0x12051a, 0x1207aa,
0x121ca1, 0x1220a0 and others of the object from 0x1203b1. Within one object
the compiler retargets such jumps to an earlier function's equal exit
(docs/bytematching.md): joined after `frontend.c` ours does so and 0x128055
no longer matches. Which of 0x127dac to 0x128055 starts it is not shown.
`frontend.c` runs to 0x128003 and `random.c` holds 0x128003-0x128183:
0x127dac, 0x127e98, 0x127ebd and 0x127f59 use 0x171cc4-0x171d15, which lie in
the `_DATA` of the object from 0x1203b1 (weak), and 0x128003 sets the random
numbers' state that 0x128021 steps. Both are compiled with `-ox`, and every
function of 0x127dac-0x128183 matches so. The code map lists neither 0x127ddc
nor 0x127dff (`UNLISTED`).

## From 0x128258

0x128496 starts the next tied range (to 0x1299c9). Jumps into its epilogue come
from 0x128517 (0x128593), 0x12871f (0x128a76), 0x128a7b (0x128cb9), 0x129062
(0x1290f7), 0x1290fc (0x1292a3), 0x129419 (0x12946c), 0x1295a1 (0x1296f9, to
0x128510) and 0x129753 (0x1297bd, 0x1299ab, 0x1299b8, 0x1299c4, to 0x12850d);
0x129471 (0x1294dc) and 0x1294e1 (0x12956f) jump into the epilogue of 0x12862b,
0x1292a8 (0x1293fc) into the end of 0x1290fc, and 0x1299c9 (0x1299d5) into the
store and return of 0x1296fe (0x12974d). So 0x128496-0x1299c9 at least is one
unit. It is compiled with `-ox`, under which the forms that match read as the
program.

**The unit reaches further both ways**, by the alignment of 0x129a13's jump
table (above: from the start of the object's code). The table is at 0x1299db,
and the byte ahead of it, at 0x1299da, is a `nop` after 0x1299c9's final jump:
padding that only the compiler of one object puts there, as the segment is byte
aligned and nothing else is padded between functions here. So 0x129a13 is in the
unit of 0x1299c9. The object's code then starts at an address that is 3 modulo
4: 0x128258 (0) and 0x128496 (2) are not, and the nearest routines that are, are
0x128183 and 0x128003. So the unit begins at 0x128183 or before, and 0x128183
and 0x128258 are in it. `landscape.c` holds 0x128183-0x129dd7; whether
0x12808b, or 0x128003 and 0x127dff with what lies between, are in it too is not
shown: joined to it they change no status, and no exit of theirs equals an
earlier one of the object.

**The unit ends after 0x129a13 and by 0x129ee3.** 0x129ee3 ends in `add esp,
0x24`, three pops and `ret` after a loop's `jl`, as 0x128258 does, and keeps its
own copy; 0x12a1eb keeps its own of 0x128496's `add esp, 4`, six pops and
`ret`, into which 0x128517 and others jump. Within one object a fall-through
exit of more than 5 bytes equal to another becomes a jump into it, and ours
does exactly that in a join: with 0x128258-0x129a13 and 0x129ee3 in one file
0x129ee3 jumps into 0x128258's copy, and with the unit of 0x12a0c2 in it too
0x12a1eb jumps into 0x128496's and 35 more of that unit's matches are lost. So
0x129ee3 lies in another object, which by the alignment of 0x12bc8f (below)
starts at 3 modulo 4: at 0x129dd7, 0x129e1b, 0x129eb7 or 0x129ee3. Cut at any
of the four, no status or byte count changes. None of the four routines
0x129dd7-0x129ee3 has an exit that tells, and they use no constant of either
object's `CONST`; but 0x129dd7 uses 0x172238-0x172248, in the second object's
`_DATA`, and 0x129eb7 0x19634e and 0x1fce80, beside 0x129ee3's 0x196350 and
0x1fce90 (weak), so `weapons.c` starts the second object at 0x129dd7. Those of the
two objects are 0x161978-0x161993 (0x1295a1's and 0x129753's texts) and from
0x161994 (0x12dc2b's six dwords), each starting at a dword as Watcom's `CONST`
does; no routine from 0x127dac to 0x128258 has any.

## From 0x12a0c2

0x12a0c2 (0x12a1e6) jumps to the pops of 0x12a1eb's epilogue (0x12a32d), as
0x12a5b3 (0x12a657) does, and 0x12a44a (0x12a45b, 0x12a589) to the `add esp, 4`
ahead of them. 0x12acc2 (0x12ae6b-0x12ae7d) jumps to 0x12a32e too.
0x12b02a ends in a jump to the pops of 0x12a65c (0x12a741, with its `ret 8`),
0x12b62c, 0x12b6be (0x12b766 too) and 0x12b76b jump to the pops of 0x12a1eb
(0x12a32d, 0x12a32e), and so do routines on to 0x12fc28 at least.
0x12c038 jumps to the end of 0x12b335 (0x12b4cc, its pops and `ret 4`) and
0x12c9dc to the pops of 0x12a1eb, as 0x12ca71 and 0x12d136 do; 0x12d03b jumps
there and to the call of 0x118076 at 0x12b761, in 0x12b6be. `weapons.c`
holds the whole unit from 0x129dd7 (above) to its end (below), compiled with `-ox`,
under which its matches read as the program; 0x12acc2 matches only with
0x12a1eb in the same file. The code map does not list 0x12a44a, which nothing
calls by address (no call, jump or dword names it); `bytematch.py` has it in
`UNLISTED`, without which its bytes count as 0x12a406's. Nor does it list 0x12bc9f, for which no
call, jump or dword was found: its bytes count as 0x12ba66's. The 16 bytes
ahead of it, at 0x12bc8f, are its jump table (the `jmp` at 0x12be73 indexes it:
0x12be7a, 0x12bedf, 0x12bf42, 0x12bfb5), which `bytematch.py` needs in
`UNLISTED_TABLES`, 0x12bc9f going in `UNLISTED`.

Further on, 0x12d987 jumps to the end of
0x12d870 (0x12d980); 0x12df80 and 0x12e692 jump to 0x12a32d, in 0x12a1eb's
epilogue, and 0x12e78f (0x12ec89) and 0x12ec91 (0x12f208) to 0x12b4cc, the end
of 0x12b335, which pops their one stack argument. 0x12d870-0x12e620 and
0x12e620-0x12f20d were files of their own while matched; apart, 0x12df80,
0x12e692, 0x12e78f and 0x12ec91 each ended in an epilogue of its own, and all
four match in the one file. `-ot` is not an option of this part either: with it
0x12db38 no longer matched.

0x12f760 jumps to 0x12a32a and 0x12f8e5 to 0x12a32e, in 0x12a1eb's epilogue;
0x12fa63 jumps there too and 0x12fc28 to 0x12a32d. 0x12fd0c and 0x12fdeb jump
to the call that ends 0x12fc28 (0x12fd02), 0x12feca to 0x12a1e3, in 0x12a0c2,
and 0x13009b and 0x13020c to 0x12b4cc, the end of 0x12b335. 0x1303cb jumps to
0x12a32d and 0x130914 to 0x12a32e, 0x130989 to 0x12a1e3 and 0x1304ea to
0x12e618, in 0x12df80's epilogue; 0x130da9 and 0x131253 jump to 0x12a32e,
0x130fef to 0x12e618, 0x13131b to 0x12b4cc and 0x13148f to 0x12f625, the pops
and `ret 0x10` of 0x12f526. 0x13182d jumps to 0x12a32e, 0x131958 to
0x12a32d, 0x131aa2 to 0x12a32a, 0x131b10 to 0x12a32d, 0x131c49 to 0x12a32a, 0x132537 to 0x12a32d, 0x13262c to 0x12a32e,
0x1326e5 to 0x12a741, 0x1327ba to 0x12a32a, 0x132993 to 0x12a32d, 0x132ba8 to
0x12a32e and 0x132e09 to 0x12a32d, in 0x12a1eb's epilogue and 0x12a65c's end;
0x131677 to 0x12f6bc, in the epilogue of 0x12f62b, and 0x131f32 to 0x12d033, in
0x12ca71's end. 0x131bed ends in a jump to 0x131b8c's end. 0x1327ba's `sqrt`
needs `<math.h>` to be the x87's instruction.

The code map does not list 0x13262c, which nothing calls by address (no call,
jump or dword names it); `bytematch.py` has it in `UNLISTED`, without which its
bytes count as 0x132537's.

0x133007 to 0x134f12 are the unit's end. 0x133007 jumps to 0x12a1e3, 0x133793
to 0x12a32d, 0x1339da to 0x12a654 (the `add esp, 0x14` of 0x12a5b3), 0x1345ae
to 0x12e787 (in 0x12e692), 0x1348c4 to 0x12a32d, 0x134a2f to 0x12a32a,
0x134b2e to 0x12a32e and 0x134f12 to 0x12a32a.

**It was ten files**, cut because with 0x12fd0c and others after
0x12a0c2-0x12fd0c in one file ours moved the shared epilogue. With every file
appended, none left out, no match is lost: the joined file first had
22 more than the files apart (68 to 90 of 114), without a change to any
function. A function left out of a partial copy as a blocker may be harmless
once the whole unit is there, so measure the whole before working on one.

**Some distances matched by cancelling.** A jump into another routine has the
original's distance only if the lengths of everything between add up right.
0x1304ea read `MATCH` in the first joined copy because 0x12f62b (2 bytes
short), 0x12feca (3 long) and 0x13020c (1 short) cancelled; with 0x13020c and
0x12f62b matched it is 1 byte off until 0x12feca ends, as the original does, in
a jump into 0x12a0c2's `add esp, 0xc`. 0x12feca, 0x130989 and 0x133007 all end
there; with 0x12a0c2's frame of 12 bytes 0x12feca and 0x130989 match.

0x12a0c2 was compiled apart for a time, with which 0x1345ae's jumps into
0x12e692's exit landed at the original's offset. It stands in its place again
with no match lost: 0x1345ae counts by its jumps' offsets (`relies_on`,
`docs/bytematching.md`). 0x12a0c2 matches.

## The unit at 0x135490

**An object's code begins at 0x135490.** The 60 bytes there, after 0x134f12's
last jump (0x13548b) and ahead of 0x1354cc, are five groups of three dwords:
17, 25, 500; 4, 64, 256; 16384, 4096, 1024; 65536, 16384, 4096; 4096, 2304,
1024. The only dwords in the code object that point into them are at 0x136c36
and 0x136c40 (in 0x136c28: 0x135490 and 0x13549c), 0x13866a (0x1354a8) and
0x1389be and 0x1389ca (0x1354b4, 0x1354c0). They are initial values of
automatic arrays, which Watcom puts ahead of an object's first function, as at
0x1203b1. So the unit of 0x12a0c2 ends at 0x135490: no jump of 0x1354cc and
after was found to reach back over it. 0x1354cc jumps forward to 0x138449
(its epilogue), as 0x1365b1, 0x136c28 and 0x1378bf do and 0x137d29 does, so the
new unit runs to there at least.

`computer_player.c` holds 0x1354cc-0x138e11. 0x135572 ends in a jump into the
epilogue of 0x1356bd, 0x1355d6 into the end of 0x135572, 0x135635 to the end of
0x1357f1, 0x13575a into 0x1356bd's and 0x135887 into 0x1357f1's; 0x135d8e and
0x135e51 jump into 0x1356bd's too, 0x1360c6 to 0x13587d and 0x13587f, in
0x135887's, and 0x13631d to 0x135754, in 0x1356bd's. It is compiled with `-ox`:
under `-oax` 0x1357f1 and 0x135887 differ in 4 bytes each, and more of the later
ones differ. It was five files. Joining the first two gained 0x1360c6 and
0x13631d; joining the files from 0x136c28, 0x1378bf and 0x13865e to them gained
0x1354cc, 0x136c28 and 0x1378bf, which need all of them. Neither lost a match.

The code from 0x138ecc is the same object. 0x1354cc, 0x1365b1, 0x136c28,
0x1378bf and 0x137d29 jump to 0x138449, the pops of 0x1383eb's epilogue. What
ties the code after it: 0x13865e, 0x1389af, 0x138bee and 0x138ecc end in jumps
there too (to 0x1383ba, 0x138441, 0x138446, 0x138449 and 0x138657, all in
0x137d29's and 0x1383eb's ends), and 0x13865e and 0x1389af copy their
automatic arrays from 0x1354a8, 0x1354b4 and 0x1354c0, the last of the 60
bytes.

**The unit ends at 0x13974d.** 0x139653, its last routine, which the game's
tick calls (0x115c7e), has its own epilogue. After it the 34 bytes at 0x13974d
are a path's text, `c:\wormsams\english0\12345678.raw`, which the dword at
0x13b33c names, and the code from 0x13976f is of another kind: no jump from
there back into this unit was found in 0x13976f-0x139f00.

Ahead of 0x138ecc lie 3 bytes of padding, the 30 words that its `repne scasw`
searches (0x138e14) and its 31 dwords of targets (0x138e50). The code map has
the second table and not the first, so `bytematch.py` ends 0x138d93 where the
original's `DATA` follows it and ours runs on with the same bytes, and leaves
0x138ecc's reference to the words by distance (below). 0x138ecc has the original's length
and code; entry 0 of its jump table reaches 0x1383eb's epilogue at the
original's offset (0x1383eb matches). The table is aligned from the object's
start, so the entry is the original's when the code ahead of it is the
original's length or off by a multiple of 4: 0x1365b1 is 4 bytes short
(0x137d29, 0x1388df and 0x1389af match). The reference to the words is a
reference to the unit outside the function: `bytematch.py` accepts it when it
lies at the function's own distance from the table as the original's does,
and counts the match only while the function holding the table's place in the
layout, 0x138d93, matches. 0x138ecc is MATCH.

`bytematch.py` has the 60 bytes in `DATA`, without which 0x134f12's length
reads 1466 for 1406, and 0x1356bd, 0x13575a, 0x135887, 0x135974, 0x13615e and
0x1383c2 in `UNLISTED`: no call, jump or dword was found that names any of the
six. The later files need 0x13896e in `UNLISTED` too (again nothing names it)
and, in `DATA`, the 63 bytes from 0x138e11 (up to the table of dwords) and the
34 from 0x13974d.

## The unit from 0x13976f

**The object begins at 0x13974d.** 0x13b326 copies the 34 bytes there,
`c:\wormsams\english0\12345678.raw`, into its frame (`rep movsd; movsw` from
0x13974d): the initial value of an automatic array, which Watcom puts ahead of
the object's functions. So 0x13976f to 0x13b326 and on are one object, and
`sound.c` (0x13976f-0x13b968) holds it; the source takes the value from
an `extern const` (docs/bytematching.md), so the text is not in it. Its first
part is inferred a Gravis UltraSound driver in C.
0x1397b5 jumps to 0x13976f's pops (0x1397b0), 0x13983c into 0x1397f2's end
(0x13981e, 0x139836) and 0x139873 to 0x139836. Its first ten functions match
with `-ox` and with `-oax` alike, `<conio.h>`'s `inp`, `inpw`, `outp` and `outpw` as intrinsics and
`<i86.h>`'s `int386`. The code map lists neither 0x1397d8, 0x13983c, 0x1398d8
nor 0x1398f7 (nor 0x139a2a, further on), for which no call, jump or dword was
found; `bytematch.py` has them in `UNLISTED`.

Joined from two files (0x13976f-0x139915 and 0x139915-0x13b968), the object
changes no status and no byte count, under `-ox -bt=dos`.

It is the sound driver: more of the UltraSound's to 0x13a0d5, a Sound
Blaster's from there and the voices, buffers and sound effect banks above both
from 0x13ac38. What makes it one object: 0x13ab64, 0x13b326 and 0x13b7f1 end
in jumps into 0x13a2e1's pops (0x13a4f9), 0x13b51e in one into 0x13b13f's end
(0x13b1b1), and 0x13b093 in `jne 0x139ed2`, a conditional tail call, which
our code has only with 0x139ed2 in the same file (in three files, 0x13b093,
0x13b326 and 0x13b7f1 read `DIFF`; in one, `MATCH`). 0x13b0cd is that `jne`.
It also needs `-bt=dos` for `<direct.h>`'s `struct dirent`, which changes no
function's bytes. `-oax` loses 0x13a728 and 0x13a813.

**Assembly in it.** 0x13a0d5, 0x13a138, 0x13a207, 0x13a500, 0x13a594,
0x13aa9a and 0x13adca wait on the DSP with `mov ecx,0xffff; in al,dx; test
al,0x80; loopne` (or `loope`), which Watcom's C does not emit; a byte to
write passes through AH. 0x13aa9a and 0x13adca also have `pushfd; cli` and
`popfd` around their bodies. The code around the waits reads as compiled (0x13a138
sets and clears the reset port as `outp` does, 0x13a594 keeps a local on the
stack), so these are C with assembly macros (inferred), and they are kept as
C with `asm.h`'s `asm_dsp_write`, `asm_dsp_wait`, `asm_out`, `asm_pushf_cli`
and `asm_popf` (docs/bytematching.md, Rules). The DSP's wait and write load
their ports, snd_dsp_write_port and snd_dsp_ack_port, inside: the original sets AH, or keeps
the byte read, before it loads the port, which 10.0a does not with the port
as a parameter. `asm_out` loads its port ahead of the value, where `outp`
loads the value first. 0x13a0d5, 0x13a138, 0x13a500, 0x13a594 and 0x13aa9a
match. 0x13a207 stores a 0 through ESI, ours through
ECX, two bytes shorter. 0x13adca matches with `asm_out`, `asm_out_w` (two
bytes through one load, `mov al, ah`), `asm_in` (a read with EAX not cleared)
and, for the shifted count, `asm_pass_eax`, `asm_pass_ecx` and `asm_shl_cl`.
0x13a900, the interrupt handler, has the ordinary `__interrupt` frame and no
loop; with the same macros, `asm_xor_ah_1` for the toggle of snd_buffer_index and
`snd_irq_count` `volatile` (the increment in memory) it reads `SHAPE`, the
counter's load and the constant 1 in other registers. The mixers 0x13c473 and
0x13c586 are hand-written: `pushfd; pushad`, and they write their addresses and
increments into their own instructions. 0x13b7f1 locks 0x13c470 to 0x13c672
for them.

**No third-party library was recognised**: no copyright or version text was
found in or referenced by 0x139915-0x13be93, its strings (0x1619ac-0x161a6e)
are the two environment variables' names and the game's own messages and file
names, and its calls into the runtime match 10.0a's `CLIB3R.LIB`
(`symbols.txt`).

## The unit from 0x13b968

`cd_audio.cpp` (0x13b968-0x13c46d) is the CD drive's audio, through MSCDEX,
up to the mixers. 0x13c019 ends in a jump to 0x13be86, in 0x13be2c's end, so
they are one object. No jump was found from here into the sound driver, none
out of 0x13be93-0x13c459 to what follows. `-ox`: with `-oax`, 0x13bc7d and
0x13be2c are lost. No call, jump or dword was found for 0x13c237, 0x13c23d,
0x13c28d and 0x13c370, which the code map does not list (`UNLISTED`). 

**It is C++ (inferred).** Built by wcc386, four functions' chains of zeros and
0x13c23d's byte compares were not had; built by WPP386 all five match and no
match is lost, 28 of 29 in all. The functions have C linkage here, as the C
units call them; how the original named them is not known. Of the other units
none gains a match as C++, and the network and serial units lose some, so they
are C. 0x13976f-0x139915 matches whole either way.

Behind it: two zeros, then 0x13c470 and 0x13c672, each `pushfd; popfd; ret`,
around the two mixers 0x13c473 and 0x13c586 (hand-written, above). 0x13b7f1
locks from the first to the second, so they are the mixers' start and end
marks. They are `reconstruct/src/sound_mixers.S`, GNU as linked at 0x13c470;
the judge counts the marks as routines of 3 bytes, 0x13c672 split off
0x13c586 (`UNLISTED`) and 0x13c470 added in `spans()`.

## The unit from 0x13c675

The serial driver and the network game are one object, from 0x13c675 to at
least 0x13fcb9: functions as far as 0x13f8b9 end in jumps into 0x13cc00's pops
(0x13cd60, 0x13cd63, 0x13cd64), 0x13c9fb among them; 0x13d526 and 0x13d566
into 0x13d062's (0x13d0fc); 0x13da2b, 0x13daf9 and 0x13e7b1 into 0x13e372's
(0x13e548, 0x13e54d). No such jump was found to tie it to 0x13c459 or earlier.
Its flags are `-ox` from its own evidence: in the joined copy below, `-oax`
loses 0x13d102, 0x13dc31, 0x13ee11, 0x13f225 and 0x13fcba, and `-4r` eight
matches, 0x13d566 and 0x13e283 among them.

`network.c` holds it, 0x13c675-0x13fd79. Joined from two files
(0x13c675-0x13ded3 and 0x13ded3-0x13fd79), it gained no `MATCH` and lost none,
but the jumps of 0x13da2b into 0x13e372's end agree (it matches since 0x13daf9
has its length).

**What jumps into 0x13cc00's end** reaches its C: with 0x13cc00 in place
(below), the 13 functions that end in jumps into its pops (0x13c9fb,
0x13d68f, 0x13dc93, 0x13ded3, 0x13df69, 0x13e1ca, 0x13e372, 0x13e555,
0x13e7b1, 0x13eeca, 0x13efe5, 0x13f3e3 and 0x13f8b9) match, and each jump
reaches 0x13cc00 at the original's offset (0x13cd60, 0x13cd63, 0x13cd64).
Until then `bytematch.py` compiled a placeholder in its place.

The 0x13fcba and 0x13fd6a after 0x13f8b9 are the network game's (they use its
globals: 0x172931, 0x37fb2c-0x37fb32, 0x37fcc8) and end in their own `ret`;
they are kept in this object, which is not shown, and what follows from
0x13fd79 (copies of the settings) is not (below).

**Assembly in it**: 0x13c8d3, 0x13c926, 0x13caee and 0x13cc00 disable
interrupts with `pushfd; cli` and restore them with `popfd`, which no
function or intrinsic of 10.0a's headers gives (`<i86.h>` has `_disable` and
`_enable`, which do not restore), as 0x1161e6 does. The rest of them reads as
compiled; 0x13caee and 0x13cc00 rotate a checksum byte with `rol al,1`, which
C does not give (`(v << 1 | v >> 7)` on a byte compiles to shifts and an or,
`_rotl` rotates the dword). So they are C with assembly macros (inferred),
kept with `asm.h`'s `asm_pushf_cli`, `asm_popf` and `asm_rolb`: 0x13c8d3,
0x13c926 and 0x13caee match, and 0x13cc00 with `asm_and_f_eax` for the
checksum's low nibble (counted apart). That test reads
`(first & 0xf) == (check & 0xf) ^ (check >> 4 & 0xf)` as C's precedence
gives it, the comparison xored with the high nibble, where the sender
(0x13caee) puts the two nibbles xored. 0x13c675, 0x13c6e0 and the
handler 0x13c770 are compiled C, and match.

The code map lists neither 0x13c770 (the handler, whose address 0x13c7c4
takes), 0x13d062 nor 0x13d526 (no call, jump or dword was found for the last
two); `bytematch.py` has all three in `UNLISTED`. The jump table of 0x13cd7d (0x13cd6d) is
listed.

**No third-party library was recognised** in 0x13c675-0x13fd79: no copyright
or author's text was found in or referenced by it. Its strings
(0x161a88-0x161fe8) are the serial set-up's, the IPX calls' and the network
game's messages, among them `Version:170396.1251`, which 0x13ea65 prints on
both its paths (a build stamp of 17 March 1996, inferred from its form). The
frames it sends hold the game's keys by scan code (0x13d337), from 0x13eeca on
it works on the game's state, teams and screen, and its calls into the runtime
match 10.0a's `CLIB3R.LIB` (`fflush` at 0x14b8e0 too), so the layer from
0x13d102 is the game's own (inferred); whether the serial driver under it was
taken from elsewhere is not known.

## Joins of neighbouring files tested

Each joined copy holds the files' texts after their includes, includes merged,
compared function by function with the files apart. A join that loses no match
shows nothing by itself; one that loses a match where the bytes show why is
evidence of two objects:

| files joined | flags | result |
| --- | --- | --- |
| `main.c`, `system.c` (and `view.c`) | `-ox -bt=dos` | 0x11666b and 0x116bbf lost (and 0x117e20, 0x1180c2) |
| `system.c`, `view.c` | `-oax -bt=dos` | 0x1160a9 lost, its exit a jump into 0x117e20's; 0x1169c7 lost (4 bytes) |
| `view.c`, `worm.c` (and `system.c`) | `-oax` or `-ox` | 9 or more lost, 0x117e20, 0x1180c2, 0x11b566 and 0x11cfe9 among them |
| `frontend.c` with 0x127dac-0x128003 | `-ox` | no status changes (now one file); with 0x128003-0x128183 too, 0x128055 lost |
| 0x128258-0x129ee3 with 0x129ee3 (and with 0x127dac-0x128258, or the unit of 0x12a0c2) | `-ox` | 0x129ee3 lost, 2 bytes short, into 0x128258's copy; with the unit of 0x12a0c2, 0x12a1eb's copy goes to 0x128496 and 35 of that unit's matches are lost: two objects (above) |
| 0x129a13-0x12a0c2 with the unit of 0x12a0c2 | `-ox` | no status changes; the padding ahead of 0x12bc8f becomes the original's (above) |
| 0x127dac-0x128183 and 0x128258-0x129dd7, cut to start at 0x127dac, 0x127dff, 0x128003, 0x12808b or 0x128183 | `-ox` | no status changes |
| 0x129a13 with the files before it, and 0x129dd7-0x12a0c2 with the unit after, cut at 0x129dd7, 0x129e1b, 0x129eb7 or 0x129ee3 | `-ox` | no status changes |
| `network.c`, `challenge.c` | `-ox` | 0x13fda5 and 0x14013c lost; 0x13ded3-0x13fd79 and `challenge.c` alone lose 0x14013c |
| 0x13c675-0x13ded3, 0x13ded3-0x13fd79 | `-ox` | no status changes (now one file); 0x13da2b then differs only in the distance of its jump into 0x13e372, which does not match |
| 0x1354cc-0x138e11, 0x138ecc-0x13974d | `-ox` | no status changes (now one file); 0x138ecc then differs only in one jump table entry |
| 0x13976f-0x139915, 0x139915-0x13b968 | `-ox -bt=dos` | no status changes (now one file) |
| 0x129dd7-0x129ee3, 0x129ee3-0x135490 | `-ox` | no status changes (now one file) |

## Order and offsets in each object

Watcom emits a file's functions in source order, except that a function whose
last block is a tail call to another function of the file gets that
function's code from its entry to its first unconditional jump placed behind
it (docs/bytematching.md). Every file's emitted order equals address order;
the one function whose place in the source differs from its address is
0x1222e1, by that rule. In the original no function but 0x120435 (to 0x120417,
the first function of its object) ends in a jump to the start of a function of
its own object, and only 0x122299 runs on into the next function's entry, so
no other file's source order can differ from address order. The tail jumps of
0x112a53 (to 0x11a21b), 0x13dc89 (to 0x139873) and 0x110065 (to 0x13d13e)
reach functions that do not follow them: each pair lies in two objects.

Compiling each file and comparing each function's offset in the object, plus
the file's first address, with its address in the original, the offsets step
only after a function that does not match, except where routines with no C lie
between (0x1161e6; 0x13a0d5 to 0x13adca; 0x13c8d3 and 0x13c926, before
they had C) and ahead of jump tables, where the padding depends on the object's start modulo 4. So no
other routine or data is missing from the middle of a file.

Jump tables are aligned to 4 from the start of the object: those of
`main.c` are at 0 modulo 4 as 0x110010 is, those of `frontend.c` at
1 as 0x1203b1 is, 0x138e50 at 0 as 0x135490 is, 0x13cd6d at 1 as 0x13c675 is.
0x12bc8f is at 3, so that object does not start at 0x12a0c2; `weapons.c`
starts at 0x129dd7 (3 modulo 4) and its padding ahead of 0x12bc8f is the
original's. The 1-byte filler at 0x1299da ahead of 0x129a13's table at 0x1299db
puts that table in an object that starts at 3 modulo 4 before 0x128496:
`landscape.c` starts at 0x128183, and with its functions of the original's
lengths the filler is the original's (ours is 6 bytes longer ahead of it,
0x128258 and 0x12871f not matching, and pads with 3). Where exactly each of the
two objects starts is open (above).

A copy of `frontend.c` with a function appended whose automatic `char[102]`
has placeholder initial values gets the object's 102 bytes of initial values
at the start of its code without their content, and every function up to
0x12128d then lies at its original address. `bytematch.py` does so for this
unit (`LEADS`; docs/bytematching.md: it checks that the placeholder changes nothing but
offsets) reads 23 more `MATCH` in `frontend.c` (157 to 180 of 196): the
functions from 0x122b0e to 0x12577d whose jumps cross the table at 0x1224fd,
which with the 102 bytes and 0x12128d at its length lies at the original's
offset modulo 4 (0x121a9b's -16 being a multiple of 4).

## Routines with no C

Of the routines from 0x110010 to 0x1402c9 these alone have no C compared;
each was checked against its disassembly.

| routines | why |
| --- | --- |
| 0x13c473, 0x13c586 | the mixers, hand-written: `pushfd; pushad`, and they write into their own instructions |

Beside them, 0x13c470 and 0x13c672 are `pushfd; popfd; ret`, the mixers' start
and end marks (`snd_mixer_code_start`, `snd_mixer_code_end`).

The routines that save the flags around a `cli`, wait on the DSP or rotate a
byte (0x1161e6; 0x13a0d5, 0x13a138, 0x13a207, 0x13a500, 0x13a594, 0x13aa9a,
0x13adca; 0x13c8d3, 0x13c926, 0x13caee, 0x13cc00) are C with `asm.h`'s
macros (above, and docs/bytematching.md, Rules): `pushfd` and `popfd` have
no C form, no header of 10.0a names them, and `<i86.h>`'s `_disable` and
`_enable` do not restore the flags. 0x1161e6, 0x13a0d5, 0x13a138, 0x13a500,
0x13aa9a, 0x13c8d3, 0x13c926 and 0x13caee match with them (0x13cc00 with `asm_and_f_eax`). The keyboard interrupt 0x116420 also has `pushfd;
cli` and `popfd`, and matches with them and with `asm_kbd_read`, one macro for
its whole port read (ten instructions; the user's decision of 2026-12-02): its
port numbers are constants in the instructions, as that of the timer interrupt
0x116210 is, which matches with `asm_out_20`.

## The unit at 0x13fd79, and the end of the game's C

`challenge.c` (0x13fd79-0x1402c9) puts the saved settings away and brings
them back around the challenge mode, sets a mission up and keeps that mode's
points and rankings: eight functions, all `MATCH`. 0x13fd91 ends in a jump
into 0x13fd79's `rep movsd` and pops, so the two are one object. No other jump
was found between this code and anything else, in either direction.

**Its later part is not the network object's.** 0x13fda5 ends in `add esp,
4` and five pops, whose last 6 bytes (`pop ebp` to `ret`) end 0x13de64 too, and
0x14013c in six pops and `ret`, the last 7 bytes of 0x13cc00's exit, into which
the network object's functions jump; both keep their own copies, which one
object does not (docs/bytematching.md), and joined after `network.c` ours
makes 0x14013c jump into the earlier copy. So an object starts after 0x13f8b9
and by 0x13fda5. Whether 0x13fcba, 0x13fd6a and 0x13fd79 with 0x13fd91 are on
the network object's side is not shown: the network game's last functions,
0x13fcba and 0x13fd6a, end in their own `ret`, and 0x13fd79 follows at once
with nothing to do with the network. Three zeros follow 0x1402c8, up to
0x1402cc. Its flags do not tell either: `-ox`, as the network object's, and
`-oax` both match all eight. `-oneatx` loses six.

**0x1402cc-0x14a28a is hand-written assembly** (inferred), in `reconstruct/src/gfx.S`.
Cut after each `ret`, every piece but one starts a routine with `pushad`
(0x1402cc, 0x142cf0, 0x1474d9, 0x1475a1 and 0x14748d after a `push ebp; mov
ebp, esp` frame); the one, 0x147555, is the rest of 0x1474d9. 0x1402cc and
those with it write into their own instructions (0x140313 stores into the
displacement of the `mov` at 0x140398), take an `addr16 lea`, and set their
loops off with `jmp`s to the next instruction; none of it is Watcom's output.
They are the blitters and screen copies that units declare `extern`, two of
them `__cdecl`. 0x1474d9 is not in the code map. A linear disassembly of the
range has no call or jump that leaves it, and it holds no run of 12 or more
printable bytes, so no text names who wrote it. The runtime starts at
0x14a28a, so **no compiled code of the game follows 0x1402c9**.

`gfx.S` is one file for the whole run: the 12 routines are back to back, with
no padding or alignment between them, so no object boundary shows. It is GNU
as (Intel syntax) linked at 0x1402cc; the judge compares each global label with
the original (`tools/bytematch.py`). The code map folds the 19 bytes at
0x14a28a, a runtime routine, into 0x14a1db; `UNLISTED` splits them. Where gas has
two encodings, `{load}`, `{disp32}` and `{disp8}` select the original's; three
instructions are bytes (`a16 lea` at 0x14030a, a cs-prefixed `mov eax, eax`,
an `add esi, 0x66` with a 32-bit immediate). The stores of 0x1402cc and
0x142cf0 into their own instructions name the instruction (`three_layer0_load+2`);
the early exits are `three_done` and `scaled_done`; stack parameters and locals are
`.equ` names (`three_pitch0`); three pieces nothing refers to lie inside the spans
of the routines before them: 0x146e20 (a mirrored copy of 16-byte rows), 0x1474d9
(a rectangle copy to the planes) and 0x147555 (the tail of a variant of it); every other branch target is
a numeric local label.

