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
  byte. `volatile` is for what an interrupt handler shares with other code,
  shown by both sides' accesses; setting a variable up before the handler is
  installed is not sharing it. No subscript runs past its declared bounds: if
  one would match, the declared type is suspect, so change it and rematch every
  unit. A function that does not match stays as
  readable, correct C, with the
  closest form kept and a comment saying what differs. The closest form means
  the closest that still reads as the program: a rewrite tried for its bytes
  that did not reach `MATCH` is undone, however many bytes it gained (a
  multiplication split in two, a symbol invented inside a buffer, a parameter
  reused as a byte offset).
- **Behaviour first.** A form that is nearer in bytes and does something else
  is wrong.
- **Nothing of the game's content in source**: no string tables, palettes,
  bitmaps or other data lifted from the binary. Declare it `extern` at its
  address.
- Keep each function's address comment above it, and the functions in address
  order.

## Types

Structs and globals are typed, not left as loose `int32_t` and byte offsets.

- **One declaration each.** Struct types and the globals more than one unit
  uses are declared in `reconstruct/src/worms.h`, with the address above each.
  A unit does not declare them again.
- **A record is a struct.** A stride (`index * N`), a block copied whole, or a
  base with constant offsets is a struct or an array of structs. Its size and
  field offsets are asserted, so a wrong layout does not compile. Globals that
  lie inside such a block are its fields, not globals.
- **Width and signedness come from the instructions** that read and write the
  address, all of them, not the first one seen. A pointer is declared as a
  pointer to what it points at.
- **A name says no more than is known.** `dat_<address>`, `sub_<address>` and
  `field_<offset>` (hex) until the code shows the use. A type or name that is
  inferred rather than shown says so in its comment.
- **Typing never costs a match.** Run `bytematch.py` over every unit before and
  after.

The matcher does not edit `worms.h`: it uses it, and says in its reply what is
wrong or missing there.

## Names

A function is `sub_<address>`, data is `dat_<address>`, in hex linear
addresses. Any other name needs a line in `reconstruct/symbols.txt`. Watcom
decorates them itself (`name_` for code, `_name` for data under its register
convention); the source says `sub_110437`.

## What is known about the compiler

`tools/bytematch.py` compiles with Watcom 10.0a and `-zq -oax -s -5r`. A unit
overrides that with a `/* wcc-flags: ... */` line.
A unit that needs a DOS-only type from `<dos.h>` adds `-bt=dos`: without it
`struct find_t` has a 256-byte name, and 0x116cd4's frame is 0x2c bytes
(`unit_1160a9.c`).

| finding | evidence |
| --- | --- |
| Three functions match with 10.0a and the flags above | `reconstruct/src/unit_11041d.c`. They do not tell `-4r` from `-3r` or `-5r` |
| `-ot` is off in 0x110a38-0x110b94: `-oax -s -5r` (or `-4r`, `-ox`) gives these bytes and `-oaxt` does not; `-or` (reordering) is on | `unit_11041d.c`: 0x110a38 and 0x110b0a differ in nothing and 0x110b94's 753 bytes of code agree; without `-or` (`-oa`, `-ol`) 0x110b94 does not |
| A call repeated in both arms of an `if` and merged by the compiler is not the same as one call after it | 0x110b94: the second argument is built in EDX in one arm and `jmp`s to the shared call |
| Jump tables lie before their function. `bytematch.py` leaves one out of the function it follows and checks its entries from the function that uses it; `UNLISTED_TABLES` names those the code map misses | 0x110a20, 0x110b58; 0x111fb0 is indexed through a scaled register |
| 0x110477 ends in `jmp 0x111478`, the epilogue of a later function: both are in one translation unit | 0x110999 |
| 0x110477's store targets/order/values and 0x11099e's arithmetic agree, but their register allocation differs; declaration types, temporaries, pointer forms, optimization subsets and 10.0a-10.6 did not resolve it | open: 447 and 90 differing bytes respectively; adding the later unit supplies 0x110477's shared epilogue but not its register allocation |
| 0x1110f9, 0x11115c and 0x111245 match with both `-oax` and `-ox`; 0x111245 does not with `-oaxt` | `reconstruct/src/unit_11041d.c` |
| Globals that are members of one object compile unlike loose globals: with the game state typed as one struct, 0x110fe9 recomputes `index * 0xac` for every access, and 0x11103b keeps its redundant store and reloads, under the default flags | `unit_11041d.c`: both match; as loose globals neither did |
| What a unit's later function says can change the bytes of an earlier one | `unit_11041d.c`: taking a `worm_t *` in 0x11138d changed 0x11118a, which comes before it (187 bytes, 32 differing, became 185, 90) |
| Source statement order can change register allocation | 0x11129c: the 24 orders of its four initialisations give 37 to 212 differing bytes (open) |
| A plain byte fill loop compiles to a call to `__STOSB`; the original has the loop. `a[i++]` with an empty loop step keeps the loop, but the function still differs, so the plain form stays | open: 0x11147f |
| 0x111915 matches with `-oax -s -5r` | `reconstruct/src/unit_11041d.c` |
| A postincrement in the subscript of the last queue-field access reproduces the old-index store, increment and following reload | 0x111989 matches with the queue state typed as one 20-byte struct; the same pattern alone does not resolve 0x1119dd |
| The cell map is a 2D array of 480 `uint16_t` columns, not a flat array | 0x1116ed: the 2D type gives the original `y / 2 * 960` addressing; mask operands and output/loop allocation remain open |
| 0x1124be matches with `-oax -s -5r` | `reconstruct/src/unit_11041d.c` |
| Initializing each derived source pointer immediately before the loop that consumes it gives the original strength-reduced source base and two derived pointers | 0x11250a matches; initializing both before the first loop leaves an extra pointer copy |
| Local declaration order can select source/destination registers without changing the loop | `int y, x` makes 0x111dc5's body agree; `int x, y` swaps the second loop's pointers |
| Reversing both the sign branch and the zero-divisor branch reproduces the original layout | 0x1125a1 matches, including its jumps to the shared epilogue at 0x1128ba; 0x111dc5 and 0x1123b8 match with the same unit layout |
| The code map lists no routine at 0x110e85 or 0x111ea0; `bytematch.py` splits those spans itself (`UNLISTED`) | `push ebx; push ecx` at 0x110e85, `push esi` at 0x111ea0 |
| `-oax -s -5r` also gives 0x112857, 0x1129b6, 0x112a53, 0x112a5e (650 bytes), 0x112d10, 0x112d8f and 0x1131b2 | `unit_11041d.c` |
| In the six-row copy loops, advancing `dst` before `src` reproduces the original increment order | 0x112872 and 0x1128c0 match; advancing `src` first differs in three bytes |
| A postincrement fill with an empty loop step can reproduce the original exactly | 0x113137 and 0x11319f match with `for (i = 0; i < 14;) a[i++] = ' '` |
| An explicit local can reproduce a global flag kept live across a call | 0x112e3c: caching `dat_16dd7b` for its two tests reduces the diff from 187 to 5 bytes; the shared 0x3a0 register and external epilogue remain open |
| `#pragma intrinsic(strcat)` gives the inline `repne scasb` and pairwise copy | 0x1131b2 |
| 0x14a29d and 0x14a2e3 are called as variadic functions (arguments on the stack, popped by the caller) | `int f(char *, const char *, ...)` matches at 0x112d10, 0x112d8f, 0x1131b2 |
| No stack-check calls (`-s`) | none of the 781 routines before the runtime block begins `push imm; call` |
| Struct assignment is `mov ecx, dwords; rep movsd; movsw` (`F3`) | 0x11041d. An intrinsic `memcpy` is `F2` with `shr ecx, 2` instead |
| The original pads nothing between 0x11041d, 0x110437 and 0x110456; every flag set tried that gives these bytes aligns the next function | open. The comparison is per function, so padding does not enter it |
| Reordering two independent stores can prevent a backward tail merge | 0x113216: putting `dat_16f3a8 = 3` before `dat_16dd37 = 1` makes the body agree and leaves 11 differing bytes; the original order stays because the unavailable 0x111478 epilogue still prevents a match |
| Cross-function tail merging can reuse the preceding function's stores | 0x11383f jumps to 0x113829 in 0x1137fb for its final four stores; a four-team loop keeps the value in EDX but remains a loop, so the plain stores stay |
| Caching a repeated global can change its final value register without fixing the loop | 0x113896: a local `n` reduces the diff from 50 to 28 bytes and changes the final value from EBP to EAX; the loop and external epilogue remain open, so the direct form stays |
| Reversing the operands of the first inequality can reproduce the original global load and comparison order | 0x113b27 matches with `target != current` before the current/target branches |
| Assigning the graphics array base to a local pointer in each branch preserves the original base-plus-offset addressing | 0x113c99 matches; direct constant array subscripts fold to one immediate address |
| A separate `while` condition can preserve top-tested exits and division-constant hoisting where the equivalent `for` rotates the loop | 0x113f98 matches; `for (;;)` with a top `break` fixes the layout but not constant placement |
| Declaration order does not always affect allocation | All 120 orders of 0x114080's five locals give the same 107 bytes; postincrement loops fix the fill and layouts but swap the name/count registers, so the plain form stays |
| The weapon stock is one array indexed `team * 22 + weapon`, not `[4][22]`: the 2D type scales the team's row first | 0x119661 and 0x1197ab match; 0x118bed, 0x118e53 and 0x11994a come much closer, a few other DIFFs differ in a byte or so more (0x114847 in 18), and no match is lost |
| Caching a global used after calls may shorten a large routine without resolving its allocation | 0x1140ee: caching `dat_16dcc3` removes 12 bytes but chooses EDX rather than ESI and leaves widespread allocation differences; the direct form stays |
| Extra saved registers can enable unwanted cross-function epilogue merging | 0x114847 tail-merges into 0x114817 and loses its own final sound call/returns; local order does not remove ESI/EBP, so the direct form stays |
| The order of an `if`'s arms is the order of the code: the arm the original falls into is the first one | 0x1152d1 matches with `dat_172929 == 0` as the condition |
| `(abs(x) & ~0x1ff) != 0` gives `test eax, 0xfffffe00`; `abs(x) >> 9` gives `sar; test` | 0x1157b1 (open for other reasons) |
| `(int)sqrt(x)` with `<math.h>` gives `fild; fsqrt; call __CHP; fistp` under the default flags | 0x115ab4 (open: registers) |
| A counter the timer interrupt advances matches when declared `volatile`, which the program needs for its wait loop; with the early `return` written as an `if`/`else` | 0x115da3 |
| `void __interrupt __far` gives Watcom's handler frame, and `_dos_getvect`, `_dos_setvect` and `_chain_intr` of `<dos.h>` the far-pointer calls (named in `symbols.txt`). The interrupt's counters declared `volatile` keep their stores in source order and are updated in memory | 0x11628d matches; 0x116210 differs only in `out 0x20, al`, where `#pragma intrinsic(outp)` gives `out dx, al` |
| Reading `**p` and advancing `*p` in two statements loads the pointer once; `*(*p)++` gives a `lea` and a second register | 0x1160ed matches; 0x1160a9 still swaps two registers |
| A call of the function that follows, in tail position, becomes running on into it | 0x11632f matches as a call of `sub_116339` |
| Reversing the checksum's XOR operands and using an empty-step `for` fix its body and loop entry, but not end-pointer initialization | 0x116122 remains DIFF, so the original form stays |
| A typed packed-header pointer keeps the source live for its length read | 0x11614b loses the reload, but the original's early `dst` copy is still optimized away; the direct form stays |
| An alias's position among local declarations can control both preserved argument registers and call-setup scheduling | 0x1167a4 matches with `int size` before `FILE *file` and `size = length` before `fopen`; after `file`, the mode-string load splits the saved arguments |
| Reusing an explicit temporary for global-to-global copies can select EAX and its short absolute forms | 0x11686a matches with `value` loaded from and stored to each mouse global; direct assignments use EDX and add 16 bytes |
| Typing the three contiguous PCX globals as one record preserves the row-width reload and reproduces the row decoder's frame and body | 0x116bbf; its external epilogue at 0x1161dd remains DIFF |
| A fixed-size fill can match as a `do ... while` over a cursor and end pointer | 0x116cd4 matches with `p = name`, `end = p + sizeof(dat_342dd8)` and `*p++ = ' '`; its counted loop does not |
| A table of fixed-width lines is one 2D array: `dat_164374[10] + 28` gives the original's addresses, with no symbol per line | 0x11a52e, 0x11a70b, 0x11a768, 0x11a7b0 match |
| Where flags, zeros and computed values are stored together, the order of the statements decides the registers; the flags first matched | 0x11a638 and 0x11a8b2 match with `field_18de = 1` before the zeros and the computed positions |
| `x += n` compiles to one `add` on memory; `x = x + n` loads, adds and stores | 0x11b8a1 matches with the second |
| Merged files give matches the parts could not: tails shared with a neighbour appear only when both are compiled together | 0x11561e, 0x11666b, 0x116a7f, 0x116bbf, 0x1180c2, 0x11849f, 0x11941c (docs/units.md) |
| A byte compared and then copied is read twice in the source: `if (*s != 128) *d = *s;` | 0x1181f6 matches; through an `int` local it spills |
| A queue's top entry read through the global count in every subscript gives displacement addressing; a pointer to the entry adds the base | 0x1180c2: only its jump to another unit's epilogue differs |
| `>= 0x801` and `> 0x800` do not compile alike: `cmp 0x801; jl` against `cmp 0x800; jle` | 0x11941c |
| A shift count that four separate `if`s set is an `int`; as a `char` the stores are 8-bit | 0x117e20 matches with `int shift` |
| The cases of a sparse `switch` lie in source order, so the order of the code gives it | 0x11994a: with that order 2254 of 2257 bytes in length, not matched |
| A separate result local can preserve the input register and the original division/subtraction schedule | 0x1183b9 matches with `column` and `result`; reusing the parameter keeps its quotient in EBX and allocates the rest differently |
| An explicit end index can let a signed indexed loop strength-reduce its index away | 0x118897 matches with `end = team * 4 + 4`; repeating `team * 4 + 4` in the loop keeps both the index and a pointer |
| Explicit condition labels can reproduce loop-entry jumps, but cross-function suffix sharing can still select the wrong owner | 0x118413, 0x118a3e and 0x118ac6: under `-ox` their bodies agree, but 0x118413 jumps forward to 0x118ac6's suffix instead of owning the epilogue the others share, so the plain forms stay |
| Computing a final value before intervening flag stores can fix the whole body without fixing suffix ownership | 0x11862a: a `y` local gives every body instruction and only the shared-jump displacement differs; the direct form stays because the function remains DIFF |
| Moving a repeated `1` before two zero stores, and storing a call's result in its true branch can jointly fix a large routine except for one register | 0x118e53: these forms leave only `xor ebp, ebp` where the original has `xor edx, edx`; declaration order, scope, `register` and `-ox` do not change it, so the direct form stays |
| Passing an equality-tested parameter instead of rereading the equal global can select the result register | 0x11b566 matches with `sub_11b2bb(result, worm)` inside `worm == field_1876`; the global argument keeps the result in ECX instead of EDX |
| Source order across six independent stores selects their constants and division schedule | 0x11be4d matches with `field_188a = 16`, `field_1932 = 1`, the X and Y stores, `field_189e = 500`, then `field_18de = 0` |
| A function that saves one register more than its original can move which copy of another epilogue the whole file keeps, and so lose matches far away | `unit_1183b9.c`: 0x11bafe and 0x11bd19 saved EDI, and 0x11849f and 0x11941c stopped matching; reordering their independent stores removed it (docs/units.md) |
| Storing the product of a field just copied before two constant stores loads the field once and keeps each constant in its own register | 0x11b1ae: `field_34`, then `field_10 = field_30 * 486`, then `field_14` and `field_40` leaves only the final jump |
| Four loads ANDed with one global and ORed in one expression match through a row pointer and a column local; a mask local, or the AND factored out, does not | 0x11c78b: only the final jump differs |
| A returned value computed before the stores that follow it is a local set ahead of them; the order of two stores of constants shows which gets the zero register | 0x11d980: only the jumps to the shared epilogue differ |
| The value an index is loaded into before a table access can be the variable the function returns later | 0x11d67a: `n = field_04` before `dat_16e1dc[n]` puts it in ESI |
| `if (a != b || (a == b && c))` leaves a `cmp edx, edx` where the second comparison was: without the repeated test the compare is not there | 0x11ef72: 5 bytes differ with it, only the cross-file jump |
| `x % 16 == 0` of a signed value gives `idiv`; the original's `test byte, 0xf` is `(x & 15) == 0` | 0x11eb40 |
| With the cell mask cleared just before, `SOLID` loses its cell half and leaves `setne al; and eax, 0xff; test eax, eax` | 0x11f4d7 matches |
| `<conio.h>` with `#pragma intrinsic(inp, outp)` gives `sub eax, eax; in al, dx` and the `out`s of the VGA routines, which look hand-written; `palette[i]` and not `*palette++` gives their registers | `unit_1202d9.c`: 0x120417, 0x120426, 0x12043c and 0x120453 match |
| `-ox` reloads a global between the arms of the fade step where `-oax` keeps it in a register | 0x1205b1: 211 bytes differ with `-oax`, 43 with `-ox`; the file of the unit from 0x120579 takes the flag (docs/units.md) |
| A short-lived facing local can make the compiler rematerialize and spill a record offset that it otherwise keeps in a register | 0x11e77f: the local gives the original 12-byte frame, EDI/EBP allocation and saved `worm * 0xac`; assigning it before the picture load reduces the diff from 492 to 140 bytes, but expression schedules and registers still differ, so the direct form stays |
| Declaration order can independently place three step/slope locals in their original stack slots | 0x11eb40: `step_y, step_x, slope` reduces the diff from 27 to 13 bytes; the current worm's `field_70` multiply/load order and cross-file epilogue remain, so the direct form stays |
| A `goto` into a `do` loop, past its body to its test, gives an initial test without moving the increment, but is not kept: it is there for the bytes | 0x11f765 would match with it; `for`, `while`, `break`, `continue` and `!=` forms do not under four flag sets, so it stays a `while` |
| Where Watcom folds a tail call into fall-through it moves the callee after the caller; what else the file holds decides it. The jump back to a function defined earlier needs no flag | 0x120435 (call, `jmp short` to 0x120417) matches in `unit_120417.c`. With 0x1202d9 first in the same file, 0x120417 was emitted after 0x120435 and only the call remained |
| Loading a global into a temporary before an intervening store can keep it in EDX, with EDX saved and restored, rather than folding the copy through EAX | 0x1204e4 matches with `time = field_1b1a`, then the target store, then `dat_171ce0 = time`; storing the target first loses the temporary |
| `-ox` can select the original register allocation for centred-text arithmetic and an indexed count update where `-oax` does not | `unit_120417.c`: 0x120a30, 0x120aa3 and 0x120c75 match, and 0x120b1c's body agrees; the other routines keep their previous bytes |
| The translation unit from 0x120579 was compiled without `-oa`: `-ox` (the same here as `-oilmr`) gives forms that read as the program where `-oax` does not | 0x121ca1 (`unit_120417.c`, which takes the flag) matches all 340 bytes only with it; with `-ox`, 0x120a30, 0x120aa3 and 0x120c75 match as written and 0x120b1c goes from 15 differing bytes to 6; 0x121a2b (reads `dat_171d21` again in its loop) from 107 to 8 with `int length, j, i`; 0x1205b1 from 211 to 43. 0x120842 matches too, with the form in the next row |
| A stack slot set before a loop to a global times a constant may be the compiler's, not the source's: with the local holding the factor and the product inside the loop, `-ox` hoists the product into that slot | 0x120842: `sheet = dat_171d11` with `sheet * (20 * 320)` in the call's argument matches; `sheet = dat_171d11 * (20 * 320)` matches only with `-oax` and differs by 40 with `-ox`, in every order and grouping of the four terms tried |
| Giving each pointer its array's base and then adding the offset, before a loop from 0, keeps base and offset apart and the end computed from the source pointer | 0x121c0d matches with `src = dat_1dcf50; dst = dat_34a3bc; src += 156 * 320; dst += 156 * 320;`; indexing from `dat + offset` folds them |
| A `for` that steps a record pointer beside its index, the pointer first in the increment, gives the original's two outer induction variables | 0x12194a matches with `for (i = 0, record = dat_1709e0; i < 16; record++, i++)`; `dat_1709e0[i].name[j]` computes the first offset in every round |
| A code-segment boundary can relocate shared-tail ownership, but it also blocks older suffix sharing; body forms that then match are not kept if the boundary costs another match | In the file then holding 0x120d73-0x12145d: a segment for 0x121069 and 0x121194, with `value` for the second subtraction operand and `current` for the swap, matched both but lost the previously matching 0x1213e0; all three rewrites were undone |
| A tail call that runs on into its callee moves the callee's code from the entry to its first unconditional jump behind the caller; the rest of the callee stays where the source has the function. So a routine can lie in two pieces, and its place in the source is where the remaining piece is | 0x1222e1: its entry follows 0x122299, its other arm and end are at 0x122186; with the function written between 0x122153 and 0x122211 all of 0x122153-0x1222e1 match (`unit_120417.c`) |
| In a two-column loop, `a[i++]` in a call's argument and `a[i]` followed by `i++;` place the increment on either side of the call; a `while` keeps the test at the top | 0x1220a0 matches with `a[i++]` in the first call and a separate `i++` after the second |
| Two `jle` on one `cmp` with a store between them is the same test twice in the source, the store changing nothing it reads: a difference kept in a local, `if (elapsed > 35) last = now;` and then `if (elapsed > 35)` | 0x1223c2 and 0x122701 agree but for their jumps out of the function; one `if` for both gives one branch |
| `x >= 69` and `x > 68` are told apart here too (`cmp 0x45; jl` against `cmp 0x44; jle`) | 0x122701 |
| A pointer computed ahead of a test that only one arm needs is a local set before the `if`, with each arm calling for itself | 0x122519 matches with `name = dat_342dd8[n]` ahead of an `if` whose arms both call 0x121c51; a conditional expression, a reassigned local and two calls without the local do not |
| After `for (i = 0; i < 8; i++)` with `i * 12 + 48` at each use, in the loop and behind it, the compiler steps one register by 12, ends the loop on `!= 144` and passes that register on; a second variable `y` stepped beside `i` keeps both | 0x122c34 matches with the product spelled out; `for (y = 48; y < 144; y += 12)` differs in the loop's jump |
| A function without a prototype takes the argument a caller passes in EAX though its body reads none | 0x122b48 matches with `sub_1129b6(dat_335510)`; the callee overwrites EAX |
| A copy of `0x4b6` dwords by `rep movsd` with nothing after it is a struct assignment of 0x12d8 bytes | 0x123037, 0x12307c |
| `dat_3590ac = 0;` ahead of a call whose argument is 0 lets that 0 serve both, the store before the call | 0x12356b: with the store after the first call, 52 bytes differ against 15, all in jumps |
| A `while` with the increment in its body can allocate registers unlike the `for` of the same loop | 0x12460d: with `while` for the second loop over the records only the final jump differs. 0x1238e2: with `while (i < 11)` only the final jump differs. 0x123099: with `while (i < 3)` only the jumps out of it differ; the `for` puts the loop's constant in EDI, not ECX. In 0x12334b (open) `while` for the team or worm loop and for the name copy gives the original's 20-byte frame and name copy, but two calls' argument registers still differ, so the `for`s stay |
| Several files joined in a scratch copy, flags taken from the first, show what is left once their jumps can meet | 0x1204e4-0x124bba joined: 0x123212, 0x123e51 and 0x124456 match; in 0x122b0e-0x122f06, 0x123099, 0x1231b4, 0x12356b, 0x1235c8, 0x12364a, 0x1238e2-0x123deb, 0x124127-0x1243ec, 0x124499, 0x12460d, 0x124711, 0x1247b3-0x124808, 0x1248fe-0x124986 and 0x124aec only jump distances differ, their targets lying in functions that do not match. In the one file ours keeps the unit's shared epilogue in 0x122366 (the original in 0x121069), and 0x122aa6 jumps to the last call in 0x12261c; the later files of the unit joined the same way, 0x124cac, 0x124f09, 0x1252b5, 0x125636 and 0x125cb4 match (docs/units.md) |
| Watcom aligns a jump table to 4 from the start of the object's code, so the tables' addresses modulo 4 give the object's start modulo 4 | all tables from 0x1224fd to 0x1241c1 are at 1 modulo 4, those of the unit at 0x11017c at 0 (docs/units.md) |
| Jump tables indexed through a scaled register are missed by the code map; `UNLISTED_TABLES` names them. Two of ours may lie end to end, as the original's do: `same_table` accepts that where the function also uses the second at the original's address | 0x123755 and 0x124011 (tables at 0x123fe9 and 0x123ffd) match |
| A search loop whose index steps before the result is tested matches as a `while` with `i++;` between the call and the `if` using `i - 1` | 0x124456: only the final jump differs; the `for` with `if (result == 0) found = i;` lays the loop out another way |
| A limit held in a register through a function can be a local set once and used in both tests | 0x124499: with `uint8_t c` and `int length = 8` only the jumps out of it differ; with the literal and an `int c`, 109 bytes do |
| A remainder kept in its own `int` before the character is added gives `idiv; add dl, 0x30`; `value % 10 + '0'` in the store adds in EDX and takes other registers | 0x121013 matches with `digit = value % 10;` then `dst[width--] = digit + '0';` |
| `while` loops stay top-tested where `for` loops of the same bodies are laid out otherwise, and one variable reused for the next count selects its registers | 0x121c51 matches with three `while`s and `n = 8 - n`; with any of the second and third loops as a `for`, or a second variable for the padding, it differs |
| An inner `while` in an outer `for` keeps the outer counter, with the inner one reduced to an offset and an end; an inner `for` or `do` removes the outer counter instead | 0x121df5: with the inner `while` only the final jump differs |
| The initial values of automatic arrays and structs lie at the start of the object's CODE segment, ahead of every function, and are copied by `rep movs`; an initialisation from an `extern const` struct gives the same copy | a two-function test file; 0x1252b5's three copies from 0x1203b1 (docs/units.md) |
| A quotient used for a second quotient and remainder is three variables: `total = x / 50; minutes = total / 60; seconds = total % 60;`. With `seconds` reused for the total, the registers differ | 0x124cac then matches, and 0x124bba differs only in its end |
| Where a field is cleared by a call and an earlier value added back, `+=` standing right after the call, ahead of the stores that follow it, gives the original's register | 0x124e5a matches; further down, the sum takes EBP and the function saves it |
| A loop around a call with a conditional body can need the `while` to keep its mask test in EDX and its counter in ECX | 0x1252b5 matches with the outer loop a `while` (`unit_120417.c`); the `for` swaps EBX in, in every order of the locals and form of the mask tried |
| A condition for doing nothing is written as one negated `or` of its cases (or as `if`/`else if` with empty arms); `!a && !b && !c` of the same cases compiles each to a value that is tested again | 0x126a11 matches with `if (!((...) \|\| (...) \|\| (...)))`, 411 bytes; with the three negations joined by `&&` ours is 454 |
| `*p %= 8` on a global and `*p = *p % 8` differ in the registers that follow | 0x126423: 29 bytes differ with `%=`, all in jumps, against 330 |
| An index known to be 0 is still computed where the source has it in a local: `line = n - 1; if (line == 0 && f(a[line]))` gives `dec eax; jne` and `a[eax*4]` | 0x126141 matches; with `n == 1` and `a[0]` ours saves other registers |
| A `for` that is to keep its index and its derived pointers apart may need to be a `while`, in more loops than one, with the declaration order choosing the registers on top: try the loops in every combination | `unit_120417.c`: 0x121069's body matches with only its outer loop a `while`; 0x12334b went from 300 differing bytes to its final jump with the team loop and the second section's four loops `while`s and `int team, i, j, worm, n` |
| The order the locals are declared in can swap the two registers of a copy loop's cursors | 0x120bd1: with `x` declared first, `int x, row, skew, width`, only the final jump differs |
| A swap through a temporary has two forms, and the original's loads show which element the temporary takes | 0x121194: with `swap = a[i]` first all its instructions match |
| Which of two equal epilogues a file keeps also depends on later functions that jump into a longer tail ahead of it. To see whether a function is right but for that, judge it in a scratch copy cut off, or with those functions reduced to declarations | `unit_120417.c`: cut after 0x12460d, 0x1205b1, 0x120bd1, 0x121069, 0x121194, 0x12145d, 0x121df5, 0x121fb1 and 0x122366 match; 0x124711 alone added after the cut moves the copy from 0x121069 to 0x122366. The same functions match in the whole file with 0x124711, 0x12494c, 0x124986, 0x124cac, 0x12503f, 0x125572, 0x12577d and 0x125f35 reduced to declarations |
| A source pointer declared before the destination can swap the two registers a nested copy loop steps them in | 0x1263bd: with `const uint8_t *src;` ahead of `uint8_t *dst;`, only its final jump differs when compiled with `unit_120417.c`'s text ahead of it |
| A later unit's function can be checked for what only a shared tail keeps from matching by appending it to a scratch copy of the earlier file, cut where that file keeps the original's epilogue | 0x126423 matches (864 bytes) appended to `unit_120417.c` cut after 0x12460d; 0x126cee, 0x126d38 and 0x126def of `unit_126bac.c` match the same way |
