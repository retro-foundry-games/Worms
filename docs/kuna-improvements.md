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

## 5. Watcom's register convention is not known

- Seen at 0x110a38: the argument arrives in EAX (`mov ebx, eax; cmp eax,
  [0x16dd83]`), and kuna prints two parameters `a0, a1` (neither is it) and an
  unassigned `v1; // eax | ebx | ram`. All twelve calls `mov edx, DEST; mov eax,
  NAME; call 0x11666b` print as the same `file_load(a1)`, so every case of the
  switch looks alike and both operands are gone. At 0x110b94 the calls to
  0x110a38, 0x110b0a and 0x110010 lose all arguments, and the result of 0x13c459
  (`call; mov ebx, eax`, later `mov edx, ebx`) disappears with them, although
  callee and caller are in the same image.
- Cost: the worst of these. The C compiles in the head as plausible code that
  does nothing like the original.
- Workaround: one `--assert 'param 0xFN::N REG TYPE name'` per register
  argument, for the callees and for the function itself (`return 0xFN::EAX int`
  for a result), kept in a file passed as `--assert @FILE`. With them 0x110a38
  and all 15 cases of 0x110b94 come out right, constants included. Read each
  callee's entry to find which of EAX, EDX, EBX, ECX it reads.
- Idea: a `watcall` compiler spec (EAX, EDX, EBX, ECX, then stack; every other
  register preserved by the callee), selectable for a raw image.

## 6. Signed division by a power of two prints as a shift

- Seen at 0x11099e: `imul edx,edx,0xc0; mov eax,edx; sar edx,0x1f; shl edx,8;
  sbb eax,edx; sar eax,8` prints as `... * 0xc0 >> 8`. The value is the same
  here (a zero-extended byte is not negative), but the source says `/ 256`:
  `>> 8` compiles to the shift alone.
- Workaround: read the `sar 31; shl; sbb; sar` idiom in the disassembly.
- Idea: keep the division when the compiler emitted the division idiom.

## 7. A global's width does not show

- Seen at 0x110477: 199 stores are 32-bit and the one at 0x1105ff is `mov word
  ptr [0x3388ce], dx`; all 200 print as `dat_X = N;`, and with no declaration
  for a global in the text the 16-bit one cannot be told apart. Values and order
  of all 200 agreed with the disassembly, constants kept in registers included
  (0x110632 makes zero as `0x10 ^ 0x10`).
- Workaround: list the store widths from the disassembly.
- Idea: declare the globals above the function, or mark a narrow access
  (`*(uint16_t *)&dat_3388ce`).

## Also seen

- Entry 4 recurs at 0x11099e and at 0x110e13 in 0x110b94 (`for (i = 0; i <
  0x400; i++) a[i] = b[i];` prints with `v1`/`v2` and raw pointer sums).

## 8. The default x86 model kills ECX and EDX at a call (extends 5)

- Seen at 0x11129c and 0x11138d, with the assertions of entry 5 in place: ECX
  holds a loop's divisor across `call 0x111245`. kuna merges it with the
  character in EAX into one `v1; // eax | ecx`, so the loop divides by the
  previous character, and `v1 = v2 / 10` reads a `v2` that nothing assigns. At
  0x11147f the string index in ECX likewise comes back as `v5 = v2;`, never
  assigned, as does the loop's exit test.
- Cost: silently wrong loops. Assertions cannot repair it: they give a callee
  its arguments, not the registers it preserves.
- Workaround, which also does away with most assertions: a compiler spec. Copy
  the spec tree (`~/.cache/kuna/specs-*`), copy `x86gcc.cspec` to
  `x86watcom.cspec` with one default prototype (input `pentry` EAX, EDX, EBX,
  ECX, then stack; `extrapop="unknown"`; output EAX; `unaffected` ESP EBP ESI
  EDI EBX ECX EDX; no `killedbycall` beside the output), add `<compiler
  name="Watcom" spec="x86watcom.cspec" id="watcom"/>` first under
  `x86:LE:32:default` in `x86.ldefs`, then pass `--sleighpath COPY --target
  x86:LE:32:default:watcom`. Listing every register as preserved is safe on
  compiled code, which never reads one a callee clobbered. With no assertion at
  all 0x110a38, 0x11118a, 0x111245 (argument order) and 0x11147f come out right.
  What remains: a caller can be shown passing registers the callee does not take
  (`landscape_load_back_layers(1,0x1ea290,v1)` at 0x110b94, `input_tick_restore(cd_pause(),0,v1)`).
- Idea: ship that spec and take it by `--target ...:watcom`; settle a callee's
  arity from the callee, which is in the image.

## 9. An unknown compiler id in `--target` is accepted

- Seen: with the stock specs, `--target x86:LE:32:default:watcom` ran and gave
  output identical to `x86:LE:32:default` (0x11147f), without a word.
- Cost: looks as if Watcom were supported.
- Idea: reject an id the language does not declare, as a misspelt calling
  convention in `--assert` already is.

## 10. Watcom's signed division idioms stay expanded

- Seen at 0x1110f9: `x / 512` (`mov edx,eax; sar edx,0x1f; shl edx,9; sbb
  eax,edx; sar eax,9`) prints as `(int)((v1 + v2 * -0x200) - (unsigned int)(v2
  << 8 < 0)) >> 9`; `n / 4` at 0x11129c the same way. (Extends 6: where the
  operand may be negative nothing folds.)
- Seen at 0x11129c: `value / divisor % 10`, whose second `idiv` takes its high
  half from `mov edx,eax; sar edx,0x1f`, prints as `(int)((long long)((unsigned
  long long)(unsigned int)((int)((long long)a1 / v2) >> 0x1f) << 0x20 | (long
  long)a1 / v2 & 0xffffffffU) % 10)`. Watcom's 486/Pentium code writes the sign
  extension this way instead of `cdq`.
- Workaround: read the division off the disassembly.
- Idea: fold the `shl; sbb; sar` form, and a concatenation of `x >> 31` with
  `x`, into `/` and a sign extension.

## 11. A leftover in EAX becomes a return value

- Seen at 0x111989, with the Watcom spec of entry 8: it prints `int
  msg_enqueue(...)` returning the quotient `idiv` left in EAX, in a function
  that only fills a four-entry ring.
- Workaround: look at whether any caller reads EAX.
- Idea: infer a return from the callers, which are in the image.

## 12. A register's known value is printed by another name

- Seen at 0x111c5c: `mov [0x33550c], ecx`, reached only where `ecx =
  [0x3354fc]` has tested as zero, prints `msg_scroll = msg_time_left;`. At
  0x11191b-0x111954, `xor ebx, esi` where the loop leaves only when the two are
  equal prints `msg_unread_value = v3 ^ a1 + 0x140;`. Both store 0, and the source
  wrote 0.
- Cost: reads as a dependence between globals, or as arithmetic.
- Idea: print the constant where the path or the loop exit proves it.

## 13. A jump table indexed by a scaled induction register is lost

- Seen at 0x112060 in 0x111fc8: `cmp ebx,5; ja 0x112090; ... jmp
  cs:[ecx+0x111fb0]`, where ECX is not computed from EBX at the jump but is a
  second induction variable stepped by 4 (`[esp+0xc]`) beside the index. kuna
  prints `(**(void (**)(...))(v3 + 0x111fb0))(...); return; // jump-as-call`:
  all six cases, their twelve calls and the rest of the loop are gone. Asked
  for 0x11209f, a label inside it, it prints the loop's tail with the same
  call through `0x111fb4`. The guard before the jump names the table's size.
  With the stock cspec and with that of entry 8 alike.
- Workaround: read the table from the image and the cases from the
  disassembly.
- Idea: take the bound from the dominating compare and relate the two
  induction variables (`ecx == 4 * i`); or at least read the table up to the
  first entry that is not code in the function and say the switch was not
  recovered.

## 14. Stack-argument runtime calls under the register convention (extends 5, 8)

- Seen at 0x112d10 and 0x112e3c: `push ...; call 0x14a29d; add esp,0xc` (a
  variadic runtime function) prints with no argument, `rt_sprintf();`, or with
  whatever registers are live (`rt_sprintf(0x280,a0,0x10)`), with the stock
  cspec and with that of entry 8.
- Workaround: add a second prototype to the spec of entry 8, `<prototype
  name="__cdecl" extrapop="4" stackshift="4">` with a stack-only input `pentry`,
  output EAX and the same `unaffected` list, and assert per callee:
  `--assert 'prototype 0x14a29d int __cdecl f(char *buf, char *fmt, ...)'`.
  All five calls at 0x112d10 and 0x1131b2 then show their arguments.
- Idea: where the caller pops after the call (`add esp, N`), take N/4 stack
  arguments.

## 15. An inlined `strcat` is half recognised

- Seen at 0x1131b2: `repne scasb` followed by Watcom's two-bytes-a-turn copy
  prints as `v3 = (char *)(strlen(dst) + dst); do { v1 = *v2; *v3 = v1; if
  (!v1) break; ... } while (v1);`. The source is `strcat(dst, src)` under
  `#pragma intrinsic(strcat)`, which matches all 100 bytes.
- Cost: small once known; the same shape is Watcom's `strcpy`.
- Idea: fold the pairwise copy loop to `strcpy`, and `strlen` plus `strcpy` at
  its end to `strcat`.

## 16. Call arguments invented from, and lost in, leftover registers (extends 5)

At 0x113934 kuna passes two values to 0x110456, which takes none, and chains
its "result" into 0x129dd7 and 0x129eb7: the registers just hold what earlier
instructions left. At 0x114737 the other way round: 0x13b472 reads ECX, which
was loaded to reach EAX before the call to 0x118357 and survives it, and kuna
prints two arguments instead of four. An argument list should be cut to what
the callee reads before writing, which needs the callee's body.

## 17. Two routines printed as one when the second has no caller

0x113d25 (a loop counting up to EAX, 14 bytes after 0x113c99's `ret`; first
read as a string length, which it is not: it touches no memory) is in no code map
and nothing calls it by address. Not a kuna fault; recorded because only the
disassembly past the `ret` shows it.

## 18. A callee that passes EAX through loses the value (extends 5, 16)

- Seen at 0x115b73: `xor eax,eax; call 0x14a3ff; call 0x13fd6a; mov edx,eax`
  prints `rt_time(0); v1 = net_seed_or();`. 0x13fd6a is `cmp [flag],0; je L;
  mov eax,[value]; L: ret`: its argument is its result on one path, so the
  first call's result reaches the seed through it.
- Cost: reads as if the first call's result were thrown away; written so, the
  program would seed from nothing whenever no recording plays.
- Idea: a register live through a callee to its `ret` and read by the caller
  is both argument and result; that needs the callee's body.

## 19. A far function pointer argument makes parameters out of nothing

- Seen at 0x115e1e: `mov eax,0x11609b; mov edx,cs; call 0x14a486` prints
  `v4 = (a1 & 0xffff0000) | (v6 & 0xffff); rt_harderr(0x11609b,v4);`, and the
  function, which takes nothing, gets three parameters `a0, a1, a2`: the
  upper half of EDX counts as input, then travels as `v4`, `v5` into the later
  calls (`input_mouse_require(v4,v5)`, `input_install_timer(v4,v5,a2)`).
- Workaround: read `mov edx, cs` as the segment of a `__far` pointer
  (`_harderr`).
- Idea: take a 32-bit `mov` from a segment register as writing all of the
  register; print an offset with CS as a far code pointer.

## 20. `retf` goes unremarked

- Seen at 0x11609b, which ends both paths in `retf`: prints as an ordinary
  `unsigned int game_critical_error_handler(unsigned short a0)`.
- Cost: nothing says the function must be `__far`; compiled as printed it
  returns with `ret`.
- Idea: mark the function far in its prototype.

## 21. Watcom's `__CHP` prints as a call taking the integer

- Seen at 0x115ab4: `fild; fsqrt; call 0x14a3e2; fistp` (an inline `sqrt`, the
  call being the runtime's rounding toward zero before the store) prints `v6 =
  SQRT((long double)v2); sub_14a3e2(v2); v7 =
  x87_float_to_int32(v6,v5);`, with `fpucontrolword v5`.
- Workaround: read it as `(int)sqrt(v2)`; with `<math.h>` that is what compiles
  to these instructions.
- Idea: recognise `__CHP` (it rounds ST0 to an integer, no argument) and fold
  the three into a conversion.

## 22. An interrupt handler's frame is not recognised

- Seen at 0x116210, Watcom's `__interrupt` function (`pushal; push ds; push es;
  push fs; push gs; mov ebp,esp; cld; call __GETDS` ... `pop gs` ... `popal;
  iretd`): prints `unsigned int input_timer_isr(unsigned int a0,unsigned int a1)`
  with `sub_14a830();` for `__GETDS`, `return a0;`, and
  `sub_14a846(input_timer_old_handler, (a1 & 0xffff0000) | (uint16_t)dat_343610)` for
  `_chain_intr` of a 6-byte far pointer.
- Cost: two parameters, a return value and half of a pointer that are not
  there. The same at 0x11628d, where the far pointer `_dos_getvect` returns in
  DX:EAX prints as `input_timer_old_handler = sub_14a85f(8); dat_343610 =
  (unsigned short)a1;`, `a1` being a parameter invented for DX.
- Workaround: write `void __interrupt __far f(void)` with `<dos.h>`; 0x11628d
  then matches.
- Idea: recognise `iretd` after `popal` as an interrupt frame, and print DX:EAX
  stored as dword and word as one far pointer.

## 23. Parameters passed straight through are dropped from caller and callee (extends 5, 18)

- 0x116b3b takes three arguments (EAX, EDX, EBX: `lea ecx,[eax+ebx]` at
  0x116b3e). It prints with two, and the third as a local `v9` that is read and
  never set: `v3 = (char *)(a0 + v9);`.
- Its caller 0x116c1f moves its own third and fourth arguments into those
  registers (`mov edx,ebx; mov ebx,ecx`, 0x116c25) and prints
  `file_pcx_palette(a0);`, with two parameters of its own instead of four. 0x116c8f
  the same.
- Workaround: take the signature from the callee's reads and the moves before
  each call.
- Idea: a register the callee reads before writing is a parameter, and the
  moves that fill it in a caller are uses.

## 24. What a loop's exit condition proves is not used

- 0x116b8c, `xor eax,ecx` after a loop left on `cmp eax,ecx; jne`: EAX is the
  index of the next loop and is 0. It prints as
  `v4 = (unsigned int)v6 ^ (unsigned int)v3;`.
- Workaround: read it as `i = 0`.
- Idea: after an exit on equality, fold the two registers' `xor` to 0.

## 25. Parameter names of an asserted callee land on the caller's locals

- Seen at 0x116d51, with `--assert 'prototype 0x1402cc int __cdecl f(int a,
  int b, ..., int l)'` (needed by entry 14; with it all seven calls and their
  12 arguments agree with the pushes): the caller's output has locals called
  `a` (the first layer pointer, `edi | stack`) and `j` (a scroll column),
  names that exist only in the callee's prototype.
- Cost: they read as if chosen for the caller.
- Idea: do not carry a callee's parameter names to a value that is not only
  that argument.

## 26. Two stores to globals are printed in the other order

- Seen at 0x117f64-0x117f96 in 0x117e20: `mov [0x338b9c],ebp; mov
  [0x338ba0],ebx` prints as `dat_338ba0 += ...;` before `dat_338b9c += ...;`.
- Cost: none here, the two being independent; the order is wrong all the same
  and matters for a shared or overlapping target.
- Workaround: take the store order from the disassembly.
- Idea: keep the order of memory stores.

## 27. A parameter in EBX is lost wherever the function does not save EBX (extends 23)

- A `watcall` callee does not save a register it takes a parameter in. With the
  spec of entry 8, such an EBX parameter becomes an unset local: at 0x118076
  (`mov [eax*4+0x1cfb58],ebx` prints the store of `v3; // ebx`, and four
  parameters of five), at 0x118117 (`x`, in the clipping tests), at 0x1181f6
  (the inner loop's width) and at 0x117290 (the zoom it divides by). 0x116b3b
  (entry 23) is the same. EAX, EDX and ECX parameters came out in all of them.
- Cost: loop bounds and stored values that nothing sets; callers drop the
  argument too.
- Workaround: `--assert 'prototype 0x118076 void f(int src, int x, int y, int
  w, int h)'`, which brings the parameter back.
- Idea: find why EBX, listed both as an input and as unaffected like ECX, is
  not taken as an input.

## 28. A global stored just before is propagated until an access vanishes

- Seen at 0x1197ed: it stores 0 in the 16-bit mask `[0x3388ce]` and then, twice
  a turn of its loop, tests `pixel != 128 | cell[y/2][x/2] & mask`, loading the
  mask each time (0x11988d-0x1198be reads `[ebp+eax*2+0x196350]` and
  `[0x3388ce]`). Kuna prints the pixel test alone: the read of the cell map at
  0x196350 is nowhere in the output, nor is the mask after its store.
- Cost: right in value and wrong as a reconstruction: the source tests the map
  (the same macro as elsewhere), and C written from the output lacks a table
  access the program makes.
- Workaround: compare the data addresses in the output with those in the
  disassembly.
- Idea: an option to keep loads of globals, or a note where an expression with
  a memory operand folds away.

## 29. A sparse switch stays a tree of comparisons, and loses what it leaves in EAX

- Seen at 0x11994a: a `switch` over 19 values of a worm's field (Watcom's binary
  tree of `cmp eax,N; jb; jbe`, no table) prints as nested `if`s several deep
  with `<` and `<=` pairs, in which a single case is hard to find; the cases'
  source order, which the order of the code gives, is lost.
- In the case for 11, `call 0x12ba66` at 0x119d54 follows only compares of EAX:
  EAX holds 11, and 0x12ba66 reads it (`mov edx,eax` at 0x12ba6c, `mov
  [0x338196],eax` at 0x12ba84). It prints as `v4 = weapon_fire_timed();`.
- Cost: the argument is a constant the program passes and the output does not
  show; case 56 passes its value with an explicit `mov eax,0x38`, which does
  come out.
- Workaround: list the compare tree's targets from the disassembly, sort the
  cases by target, and read each callee's entry.
- Idea: rebuild the switch from the compare tree; on each leaf the switch value
  is known, in registers passed to calls too.

## 30. A jump into another function's call loses that call's arguments (extends 5, 16)

- Seen at 0x11b1ae: it loads EBX 255, ECX the worm and EDX the result of
  0x118357, adds 32 to 0x128021's result and ends in `jmp 0x119781`, the `call
  0x13b472` of 0x11969a. kuna prints
  `snd_play(random_range(0,1,0xff,a0) + 0x20,v3)`: two arguments of four, EBX
  and ECX handed to 0x128021, and `snd_pan_for_worm(a0,1,0xff)` for a function of
  one.
- The other side, at 0x11a51b, 0x11a56f and 0x11a588 (`push ebx; push ecx; push
  edx; mov ...; jmp` into a `call 0x11a431; pop; pop; pop; ret` shared by the
  routines that choose a weapon): each takes nothing, and prints as
  `weapon_choose_bazooka(unsigned int a0,unsigned int a1,unsigned int a2)` calling
  `weapon_choose(0x32,0,0,0x164374,a1,a2)`, six arguments for a callee of four.
- Workaround: follow every `jmp` out of the function to its `call` in the
  disassembly.
- Idea: decompile a tail jump into another function as that function's code from
  the target to the `ret`, with this function's registers.

## 31. A store of a global is invented on paths that have none

- Seen at 0x11b6b2: kuna reads `v2 = dat_338900;` near the top and ends the
  function, outside every `if`, in `dat_338900 = v2;`. Every early exit is a
  `jne 0x118499` to an epilogue with no store, and each store of 0x338900 in the
  disassembly is inside the two arms for weapons 16 and 31.
- Cost: reads as if the function always writes the global, and in an arm that
  neither reloads `v2` after the increments the printed code would undo them.
- Workaround: list the instructions that write the address.
- Idea: do not merge the arms' stores into one after the branches when a path
  without a store reaches it.

## 32. `abs` stays three operations

- Seen at 0x11c2f6 in 0x11bfa1: `cdq; xor eax,edx; sub eax,edx; cmp eax,0x100;
  jge` prints as `v5 = (int)*(unsigned int *)(v2 + 0x337556) >> 0x1f, (int)((
  *(unsigned int *)(v2 + 0x337556) ^ v5) - v5) <= 0xff`, with the load written
  twice and a temporary in the condition.
- Workaround: read `cdq; xor; sub` as `abs()`.
- Idea: recognise the idiom, as the intrinsic of this and other compilers.

## 33. Four masked loads are factored into one

- Seen at 0x11c82f-0x11c854 in 0x11c78b: four 16-bit cells are each ANDed with
  the mask in EDX and the results ORed. Kuna prints `dat_3388ce & (v1[2] |
  v1[-0x780] | v1[-2] | *v1)`.
- Cost: the same value, but Watcom does not factor it: written as printed the
  function does not compile to these ANDs; the four ANDs written out leave only
  the final jump.
- Workaround: count the `and`s.
- Idea: do not apply distributivity where it removes operations the program
  performs.

## 34. Arguments loaded ahead of an earlier call are given to it (extends 5, 16)

- Seen at 0x11e664-0x11e679 in 0x11e490: `mov eax,esi; lea ebx,[ebp+0xa]; lea
  edx,[edi+8]; mov [0x33896c],ecx; call 0x11e41c; mov eax,esi; call 0x12a374`.
  0x11e41c reads EAX alone and preserves EDX and EBX, which are for 0x12a374.
  Kuna prints `weapon_drill_carve(a0,v3 + 8,v4 + 10); ... worm_pixel_solid_for(a0)`.
- Cost: both signatures wrong at once, and plausibly so.
- Workaround: read both callees' entries; a register a callee saves and
  overwrites is not its parameter.
- Idea: with callee-saved registers known per call, carry a register through a
  call that does not read it to the next one that does.

## 35. A callee that pops its arguments shifts every later stack slot (extends 14)

- Seen at 0x11eb40: 0x12f526 takes four arguments on the stack and ends in
  `ret 0x10`. After the call at 0x11ef23 the code adds the locals at
  `[esp+0x20]` and `[esp+0x18]` to the position and tests the one at
  `[esp+0x1c]` (0x11ef28-0x11ef42). kuna prints `v12 += v10; if (!a1) v12 +=
  4; ... worm_pixel_solid_for(a0,v8 + v7,v12)`: it reads each slot 0x10 lower, so a
  local added to the position is the sheet pointer, and the test of the slope
  is a test of the second parameter. `v8` is a slot never set to that.
- Cost: the worst kind. The expression is plausible and names a real
  parameter; only the offsets in the disassembly show it is another variable.
- Workaround: after every call of a function that ends in `ret N`, take the
  stack slots from the disassembly.
- Idea: for a callee in the image, read the `ret N` that ends it and apply that
  as its extra pop at each call, without an assertion.

## Recurrences of 13

- 0x122701: `jmp dword ptr cs:[ebp+0x1226e5]` (0x12277d), EBP stepping by 4
  beside the loop's counter, prints as `(**(void (**)(void))(v3 * 4 +
  0x1226e5))(); // jump-as-call` followed by `return`. All seven cases, 570 of
  the function's 816 bytes, are absent from the output; only the loop's frame
  and the code after it are printed, and that as unreachable from the switch.
  0x122519's table, indexed through a plain register, comes out whole.
- 0x1239dd, 0x123e51 and 0x1241d5: the ticks of the three option pages, each
  `jmp dword ptr cs:[ecx or esi + TABLE]` with the register stepping by 4
  beside the loop's counter (0x123a69, 0x123ecc, 0x124252). Each prints
  `(**(void (**)(void))(v1 * 4 + TABLE))(); // jump-as-call` and a `return`:
  11, 11 and 5 cases, every setting the pages change, are missing.
  0x123755, 0x123d01 and 0x124011, whose tables are indexed through EAX or
  EDX scaled in the instruction or by `shl`, come out whole.

- 0x125821: three tables of four, the first two indexed `cs:[ebp + TABLE]` and
  `cs:[eax + TABLE]` with a register stepping by 4 (0x125a82, 0x125b08):
  nothing after the second is printed, and the first loop's `switch` ends in a
  `return` inside it. 342 bytes of the 1078, from 0x125a89 to the tables'
  cases and the drawing after them, are missing.

## Recurrences of 16

- 0x11a3d5 (of entry 27): EBX, where the 12 bytes are written, is an unset
  `v3` and the function prints with two parameters of three.
- 0x11969a: `snd_play(50, snd_pan_for_worm(worm), 255, worm)` prints as
  `snd_play(0x32,snd_pan_for_worm(dat_3388e0,v3,0xff))`.
- 0x11941c: the two `snd_play` calls print as one `snd_play(v2,v1)` after
  the `if`, with EBX and ECX gone. ECX is where the arms differ: the current
  worm in one (`mov ecx,[0x3388e0]` at 0x11945b), `match_last_team * 4` left there
  from the array index in the other. At 0x118e53 `snd_play(66, pan, 64,
  worm)` prints as `snd_play(0x42,snd_pan_for_worm(dat_3388e0,v2,0x40,v1))`; its
  `msg_queue` call there loses the third argument (EBX, entry 27); and
  0x118b57, which takes nothing, gets three parameters.
- 0x11849f: each of the four `snd_pan_for_worm(worm)` calls gets four arguments,
  `(a0,a1,0xff,a0)`, which are what `snd_play` takes after it (EBX 255, ECX
  the worm); `snd_play` itself prints with two, and the function gets a
  second parameter.
- 0x114de0: `panel_take_entry(v3,v1,v4);` for a call of a function without
  arguments.
- 0x115477: `gfx_copy_screen(a1,0xa0000,a1,a0,a2);` for a two-argument copy, which
  also gives 0x115477 a third parameter it does not have.
- 0x1152d1: `gfx_flip_page(v1);` for the argumentless page flip.
- 0x116aa0: nearly every call gets leftover registers as arguments, among them
  `input_tick_restore(input_mouse_drop_motion(),v1,0x100);`. Its `xor ah,1` on the byte
  `gfx_planar_mode` prints as a `CONCAT11` of the previous call's result `^ 0x100`.
- 0x116cd4: `sub_14b263(v6,v5)` for `_dos_findnext(&found)`.
- 0x11bafe: `snd_play(0x12,snd_pan_for_worm(dat_3388e0,v1,0xff))`, three times,
  for `snd_play(18, snd_pan_for_worm(worm), 255, worm)`; its `msg_show(dat_3389ec,
  v2,0)` passes two leftovers to a function of one argument.
- 0x11a431 (four register arguments) prints with three and an unassigned
  `v1; // ebx`.
- 0x11bfa1: the calls of 0x11bafe, 0x11bd19 and 0x11be4d, which take nothing,
  print nested, `v3 = weapon_homing_take_target(weapon_airstrike_tick(),a1,v9);`; the sound after the
  one-of-three choice prints as `snd_play(v11);` after a
  `snd_pan_for_worm(dat_3388e0,2,0xff);` whose result is dropped.
- 0x11ca4c (of entry 27, four register parameters): EBX, the worm's column, is
  an unset `v7`, and the function prints with three parameters. The `abs()` of
  the comparison `field_14 > 64` at 0x11cade-0x11caeb (`setg al; and; cdq; xor;
  sub; test`) prints as the comparison alone: the same value, but the source has
  the call (entry 32).
- 0x11dbf1 (of entry 27): EBX, the vertical direction, is an unset `v2`, while
  ECX, which the function only computes in, prints as a third parameter.
- 0x11dddb: its call of 0x119612, which takes nothing, prints as
  `view_aim_at_current_worm_free(v4,0x32)`, 0x32 being what EDX holds for the store after it; the
  switch of 25 values is a tree (entry 29).
- 0x11e77f: `weapon_box_hits_other_worm`, which takes four register arguments, prints with
  three, the height in ECX lost; the sound after it is
  `snd_play(0xb,snd_pan_for_worm(dat_3388e0,0x1e,0x80))`. 0x11eb40 and 0x11f4d7
  lose the same ECX.
- 0x11f6a8 (of entry 23): `weapon_fire_punch_hit(v1 field_18)` loses the second argument,
  `field_1c`, which `mov edx` loaded for the store to `field_24` before it and
  which is still there at the call at 0x11f6ff.
- 0x11f7e4: `random_range(0,1,v2)` for a function of two arguments, `v2` being
  what the function keeps in EBX.

- 0x11fc4a (of entry 34): `mov edx, edi` or `ebp` at 0x11fc71/0x11fc82 sets
  the second argument of `worm_draw_damage_label` before the call of `worm_draw_energy_label`, which
  takes one and preserves EDX. kuna prints `worm_draw_energy_label(v3,v4);
  *(...) = 0x9600; worm_draw_damage_label(v3);`: the amount goes to the wrong call.
- 0x11f943: two parameters invented for a function without arguments;
  `turn_clear_event_flags(v1,a1)` for a call without arguments. The ECX of three
  `snd_play` calls, loaded ahead of `snd_pan_for_worm` (0x11fb4e), is that call's
  fourth argument: `snd_pan_for_worm(dat_3388e0,a1,0xff,worm_remark_last_victim)`.
- 0x12043c (of entry 27): BL, the third of four parameters, is an unset
  `v1; // al | bl`, and a return value `CONCAT11(a1,a2)` is invented (entry
  11). 0x120453 likewise prints `v1 = gfx_wait_retrace() & 0xffffff00` for a call of
  a function without a result followed by `xor al, al`, and returns it.
- 0x1202d9: `a1 = v2 * 0x200`, a half of the division idiom, is stored to an
  invented parameter in the middle of an `if` condition.
- 0x120579: `pal_fade_start(0xff,0)` for a function of one argument, the 0 being
  what EDX holds for the store before it.

- 0x120842: `gfx_blit_glyph10(src,dst,10)` loses the fourth argument, `xor ecx,ecx`
  at 0x1208d6, which the callee tests (`or ecx,ecx` at 0x14a1e9). The signed
  `/ 32` and `% 32` print as `(v3 + (v3 >> 0x1f) * -0x20) - (unsigned
  int)((v3 >> 0x1f) << 4 < 0)) >> 5`, and `gfx_font_glyph` gets an invented second
  argument.
- 0x120f49: the first `screen_add_label_at(0x90,0x5a)` loses its third argument, the
  string loaded into EBX at 0x120f59, before the call of 0x1208f1, which takes
  two and preserves it; that call is given the string as an invented third.
- 0x120d73 (of entry 34): `input_tick_save(dat_338b84,0xff);
  input_tick_restore(cd_change_track(0x10),0xff,0x1615a1)` for `input_tick_save();
  cd_change_track(0x10,0xff); input_tick_restore();`: EDX, set at 0x120f09 for 0x110096
  across a call that preserves it, goes to the wrong call, and the result of a
  function without one is nested as an argument. 0x1213e0 does the same with
  `screen_clear_highlights(menu_draw_team_select(),0)` for two calls without arguments.

- 0x12145d (of entry 34): `pal_fade_out(0xffffffff,0x80,0xff)` for a function
  without arguments; EDX and EBX are loaded at 0x12165a-0x121661 for the
  `snd_play` after it. `screen_label_highlight` and `screen_redraw_label` each gain an argument.
- 0x12194a (of entry 27): the third parameter, EBX, is an unset local `v2`
  that every test reads, and the signature has two parameters.
- 0x121ca1: `menu_draw_background(menu_team_names_to_lines(),0)` for two calls without arguments, 0
  being what EDX holds for the store after them.
- 0x1223c2, 0x122701: nothing new; at 0x122701 `input_tick_save()` prints as
  `input_tick_save(8,v1)`.
- 0x122519: two invented parameters, and `menu_right_align_name`, which takes two
  arguments, gets six.
- 0x122aa6: `menu_video_line_value(v1,v2)` for a call of one argument.
- 0x122c34: nothing new; the 9-byte `name[9]` prints as `char v6 [8]` and a
  separate `char v8; // stack - 0x14`, its terminator at +8, so the string
  passed to `screen_draw_text_at` looks unterminated.
- 0x122d5e (of entry 14): the two stack-argument `sprintf` calls (`push; push;
  call 0x14a29d; add esp, 8`) print as `rt_sprintf(v1,v3,v2)`: both pushed
  strings are gone and three registers are invented.
- 0x122b48 (of entry 7): a byte `mov`, `xor dl,1` and store back on the
  `int32_t` at 0x335510 print as `gfx_planar_mode = CONCAT31(dat_335511,(char)v2)`,
  with a symbol one byte into it.
- 0x122f40: `sub_14acfe(v1,0x161703)` gives `fclose` the mode string left in
  EDX. (The parameter passed through to `fopen` in EAX is right here.)
- 0x122f5b: `input_tick_restore(cd_set_volume(v1 / 10,v2),v2,10)` for
  `cd_set_volume(v1 / 10); input_tick_restore();`: the divisor and the remainder become
  arguments (entry 34), and the result of a function without one is nested.
- 0x123037: `menu_apply_status(file_load(v1,0x1709e0),0x1709e0)` for two calls, the
  second without arguments. Its `rep movsd` prints rightly as one
  `builtin_memcpy` of 0x12d8 bytes.
- 0x123212, 0x12356b, 0x1235c8: right as far as their calls go.
- 0x121fb1: `menu_clear_team(v1,v3,v2)` for a call without arguments.
- 0x12204e: `menu_format_stock` gets a third argument, `menu_cheat_on`, which EBX holds
  for the test at 0x122058; the callee takes two. Its sparse `switch` prints
  as nested branches (entry 29).
- 0x1220a0: the second `screen_add_label_at(0xf0)` of the loop loses two of its three
  arguments, and `menu_weapon_line_stock`, which takes one, gets three.
- 0x12364a: `screen_draw_text_centred(0x4e,0x16177b,0x1615bb)` gives a two-argument call the
  string that `mov ebx` (0x12367c) loads for the next `screen_add_label_at`, which
  then loses it. 0x1236c3: `menu_clear_league_stats(1,v1)` for a call without arguments.
- 0x1238e2, 0x123d95 and 0x124127: the call of `screen_add_label_at` in the loop prints
  as `screen_add_label_at(0xa0)`, with the line's y (EDX) and string (EBX) both gone,
  while `menu_game_option_value`, `menu_game_options2_format_line` and `menu_game_options3_format_line`, which take one argument,
  get the y and the string of the previous round as a second and third.
- 0x123c02, 0x123c31 and 0x123c75 (of entry 27): EBX, the line's number, is an
  unset `v2` and each prints with two parameters; `--assert 'param
  0x123c02::2 EBX int line'` puts it right.
- 0x123e51: `screen_label_at_point(menu_pointer_x,menu_pointer_y,v3,v2)` for two arguments.
- 0x124300, 0x124426 (of entry 14): each `push; push; call 0x14a29d; add esp,
  8` loses both pushed strings, `rt_sprintf()` at 0x124426 and
  `rt_sprintf(v2,0x34399c,v3)` with leftovers at 0x124300, where the
  `screen_add_label_at` calls also lose the line (EBX). Its inline `strcat` prints as
  in entry 15.
- 0x124808: `input_tick_restore(cd_change_track(dat_171f20,v2),v2,v1)` for
  `cd_change_track(dat_171f20, v2); input_tick_restore();`.

- 0x1250c5: `cd_volume_restore`, which takes nothing, prints as
  `cd_volume_restore(v1,0)` nested in `input_tick_restore(...)`, and `input_tick_save` and
  `pal_fade_in` get leftovers.
- 0x125572 (of entry 23): EAX, the parameter, reaches `call 0x125370`
  (0x1255c5) untouched; the function prints as `void menu_round_result_open(void)` and the
  call as `menu_round_result_draw()`.
- 0x125636 (of entry 31): `menu_screen_shown = dat_16dd07;` is printed ahead of the
  test of `dat_16dd07`; the original stores that register only on the arm where
  it is 0 (0x1256b3).
- 0x125fa7 (of entry 30): the function ends in `jmp 0x125f22` (0x125fec), two
  instructions ahead of 0x125edd's last call. It prints with three parameters
  it does not have, and the call as `screen_add_label_at(0xa0,0x96,0x161611,v1,a1,a2)`.
- 0x1261ba: `menu_team_edit_end_typing(menu_hide_name_exists(),v2,v1)` for two calls without arguments,
  and `menu_show_name_exists(v3,v2,v1)` there and at 0x1261f9. 0x126423 assigns the
  result of `menu_team_edit_type_key`, which has none, and carries it to its stores of
  `menu_repeat_tick`. 0x126783 prints `menu_enough_teams(v2,v1)` for a call without
  arguments, and 0x126a11 `screen_move_highlight(v2,v2,menu_screen)` for one argument and
  leftovers for the screens' ticks, which take none.
- 0x12605b (of entry 12): `mov [0x16dd3f], ebp` (0x126136), on the arm where
  EBP, loaded from 0x171d29, is 0, prints as `menu_pointer_frozen = menu_typing_line;`.
- 0x126d38: `match_setup_sides` prints with three parameters it does not have, which
  it passes to the call of `match_set_worm_energy`, a function without any.

## 36. A tail call that was turned into running on hides the callee

- Seen at 0x122299: the function ends with `mov eax,1` and runs on into the
  routine at 0x1222e1, which `xor eax,eax; jmp 0x1222e1` (0x12235f) also
  reaches. That routine's other arm and end lie before 0x122211, at
  0x122186-0x122210, behind 0x122153. kuna prints one function: 0x122299 with
  the whole of 0x1222e1 inlined, `v2 = 1` or `0` standing for its parameter.
  `tools/kuna.sh 0x1222e1` is needed to see it as a function, which nothing in
  the output suggests: no instruction calls it. The code map lists no routine
  there either.
- Cost: two functions are read as one; the C does not match.
- Workaround: look for a second prologue (`push` of registers) inside a
  routine, and write it as a function that is called in tail position, where
  the other arm's address puts it in the source (docs/bytematching.md).
- Idea: where pushes follow a block that falls into them and a `jmp` also
  targets them, offer the address as a function's entry.

## 37. A halfword increment of a dword's upper half invents a variable

- Seen at 0x12334b: a dword at `[esp+0xc]`, zeroed at 0x12335a, is read whole
  (`mov ebp,[esp+0xc]`, `cmp esi,0x140000`) and stepped by `mov edx,[esp+0xe];
  inc edx; mov [esp+0xe],dx` (0x1233d8-0x1233e1). kuna prints an `unsigned
  short v12` for the upper half, never ties the dword to it, stores
  `(unsigned int)v12 << 0x10 | v8` as the record's key and ends the loop on
  `v12 != 0x14`. It also prints the inner loop's record index `v10` and the
  later swap flag as one variable (right: the program reuses it).
- Cost: reads as a 16-bit team counter; the source's is the `int` counter, and
  the dword is the compiler's `team << 16`.
- Workaround: take the slot's other accesses from the disassembly.
- Idea: merge a word access at offset 2 of a dword slot into the slot, and
  print the step as `+= 0x10000`.

## 38. A result is dropped when the function leaves through another's epilogue

- Seen at 0x124456: the loop keeps `strcmp`'s result in EAX, and both exits
  are conditional jumps into the epilogue of 0x123755 (`jge 0x1238de` at
  0x124465, `je 0x1238de` at 0x12446d). It prints as `void menu_password_find_mission(void)`
  with the result in a local `v2` that nothing reads after the loop, although
  the caller printed from 0x124499 tests it (`if (!menu_password_find_mission())`, `test eax,
  eax` at 0x124547).
- Cost: the function reads as having no result.
- Workaround: `--assert 'return 0x124456::EAX int'`, which gives `return v2;`.
- Idea: where a caller in the image reads EAX after the call, keep it as the
  result; follow a jump into another function's epilogue as a return.

## 39. A signed quotient and remainder of a quotient print as 64-bit divisions

- Seen at 0x124bba and 0x124cac: `idiv 50`, then the quotient copied to EDX,
  `sar edx, 0x1f` and `idiv 60`, and the same again from the saved copy. It
  prints `v1 = (long long)match_round_ticks / 0x32; v3 = (int)v1 >> 0x1f;` and then
  `(long long)((unsigned long long)v3 << 0x20 | v1 & 0xffffffff) / 0x3c` and
  `% 0x3c`.
- Cost: three lines that are `total = x / 50; total / 60; total % 60` have to
  be reduced by hand.
- Idea: where the high half of a dividend is the sign of the low half, print a
  32-bit signed division, whatever the low half came from.

## 40. A `rep movsd` into the frame prints as a pointer loop

- Seen at 0x1252b5: three copies from the code object into locals, of 6, 6 and
  7 dwords (0x1252ce, 0x1252de, 0x1252ee), print as three `while (v4)` loops
  that step two `unsigned int *` (the same instruction prints as one
  `builtin_memcpy` at 0x123037, entry 3's case). The destinations are right.
- Cost: 30 lines for three initialisations of automatic arrays.
- Idea: print `rep movs` with a constant count as a copy wherever it points.

## 41. Of two globals added to address a byte, the index is taken for the pointer

- Seen at 0x126256: 0x359098 holds a pointer (0x126083 stores a line's address
  plus 13 there) and 0x171d2d an index into it. The additions (0x1262ac,
  0x1262e9-0x1262f1) print as `v4 = &menu_cursor[menu_name_text]` and
  `v1 = &menu_cursor[-1]; menu_cursor = v1; v1[menu_name_text] = ' ';`: the index is
  a `char *`, so is every local that holds it, and the byte read from the
  keyboard is compared as `(char *)0x20 <= v4`.
- Cost: every use of the cursor reads as pointer arithmetic on the wrong
  object; the types of two globals have to be worked out from 0x12605b.
- Idea: where one operand of the sum is only ever stepped by 1 and compared
  with small values, make the other the base.

## 42. A conditional jump to another function prints as that function's body

- Seen at 0x126bac: its last test is `cmp [0x171d1d], 0x2e; je 0x125ff1; ret`
  (0x126ce0-0x126cec), a tail call. It prints as `if (menu_screen != 0x2e)
  return;` followed by all of 0x125ff1's body: eight stores and the call of
  `menu_artists_draw`.
- Cost: the function reads as setting up a screen itself, and 0x125ff1, which
  the code map did not list, is not named anywhere.
- Idea: a jump to an address that opens with a prologue, from outside the
  function's own frame, is a tail call; print the call.

## 43. A frame array is given an element ahead of it, and its subscripts shifted

- Seen at 0x127338, which copies 16 bytes into its 16-byte frame (`sub esp,
  0x10; mov edi, esp`) and counts into them: `inc dword ptr [esp+eax*4]`
  (0x1273d6). The array prints as `int v6[5]` and the count as
  `v6[(i / 4) + 1]`, the copy as stores to `v6[1]` to `v6[4]`, its names
  mixing `ram 0x120404` with five stack slots. 0x127483, whose frame is four
  int32_t too, prints `v6[v4 + 1]` for `mov [esp+eax], ebx` with `eax = v4 * 4`.
- Cost: every subscript and the array's size have to be checked against the
  frame; copied as printed, the C writes past a four element array.
- Workaround: size the array from `sub esp` and the subscripts from the
  instructions.
- Idea: take an array's base from the lowest address the frame is accessed at
  with the index at 0, not from a slot below it.

## Recurrences of 27 and 16 in the front end's end and the copies

- 0x128183 and 0x12808b (of 27): both take `sy` in EBX and save only ESI, EDI
  (and EBP). The source address prints with an unset `v5` or `v4` in it
  (`v8 = (char *)(a7 * v5 + a0 + a1);`), and one parameter fewer.
- 0x127f59 (of 27, at a call): `gfx_overlay_rows` takes the number of lines in EBX
  (`mov ebx, 0xa8` ahead of 0x127fa9) and prints with two arguments, so the
  local that is tested before the call is used for nothing else.
- 0x127dff (of 16): each of the nine `menu_text_checksum` calls but the first gets the
  sum so far as a second argument, which is only live in EDX; the two calls
  without arguments print as `snd_shutdown(input_remove_timer(),v1)`, and 0x127ebd's as
  `menu_screen_tick(menu_pointer_move(),v2)`.

## Recurrence of 11

- 0x1276dd: `if (seconds && match_round_time_left % 50 >= 25)` skips the drawing by `jge
  0x12118a` (0x127776), the epilogue of another function. It prints as `if
  (0x19 <= v4) return match_round_time_left / 0x32;` in an `unsigned int` function: the
  quotient left in EAX is made a result, which no caller reads (0x11041d's
  units call it as `void`), and the other exits return leftovers too.

## Recurrences of 6, 11, 16 and 27 in the landscape's routines

- 0x128258 (of 6, 10): the `width / 4` of 0x128318-0x128326 (`sar edx, 31;
  shl edx, 2; sbb eax, edx; sar eax, 2`) prints as `(int)((v1 + (v1 >> 0x1f)
  * -4) - (unsigned int)((v1 >> 0x1f) << 1 < 0)) >> 2`.
- 0x128258 (of 16): `random_range`, which takes two registers, prints with three
  or four arguments, and its result is assigned to the leftover that is later
  returned (of 11) from a function whose callers read nothing.
- 0x1286bc (of 27): the byte to store arrives in BL, and the function does not
  save EBX: it prints as `char v1; // bl`, stored without being set, and the
  third parameter is missing.

## 44. A call shared by two sites prints once, in a loop, with its arguments as variables

- At 0x128bd8: the second call of `gfx_blit_behind` in 0x128a7b and the call in the
  loop after it are one instruction (`jmp 0x128bd8` at 0x128c1c). The two are
  printed as a single call inside `while (true)`, with the picture's x and
  height as variables (`v5 = 0xe0; v9 = 0x19;` ahead of the loop, `v9 = 9; v5 =
  0x100;` in it) and the `break` between the call and the next round's
  assignments.
- Cost: two calls with constant arguments read as one loop with two induction
  variables; the source has a draw, then a loop of other draws.
- Workaround: read the pushes ahead of each jump into the call.
- Idea: where all arguments that differ between the two paths into a call are
  constants on one of them, print the call once per path.

## Recurrences in the landscape's line, bridge and places

- 0x128cbe (of 27): the third parameter, in EBX, which the function does not
  save, prints as an unset `v6` in `if (v6)`.
- 0x12871f (of 16): `random_range` gets a third argument of a leftover in most
  calls (`random_range(0xfa,0x15e,0xffffffff)`).
- 0x128813-0x12881f (of 39): the remainder of 360 and then of 180 prints as a
  `long long` with a 64-bit division whose dividend is spelled out of both
  halves.
- 0x128fcb (of 6, 10 and 32): `x / 512` prints as a `sbb` expression, four
  times, and `abs` as three operations.

## Recurrences in the placing of worms and the picture copies

- 0x129217 (of 16): `landscape_column_top` takes the column in EAX (`inc eax; mov
  [esp+4], eax; call`) and prints without an argument.
- 0x1294c8 and 0x129555 (of 24): `xor eax, esi` after a loop that ends with the
  two equal is a zero, and prints as `(unsigned int)v3 ^ (unsigned int)v2`,
  the first index of the next loop.

## Recurrences in the loading of a landscape

- 0x1295a1 (of 34): ECX, the file's length set at 0x1295f5 (`mov ecx, eax`),
  is the fourth argument of 0x116c8f at 0x12962a. Kuna gives it to
  `file_load_raw` at 0x12960e, which takes three, as `file_load_raw(0x1fcf90,
  0x176350,0x10000,v2)`, and prints `file_pcx_decode` with three. The second time
  round (0x12968b-0x1296aa) it does the same.
- 0x1295a1, 0x129753 (of 14): the `push; push; call 0x14a29d; add esp, 8`
  calls print as `rt_sprintf()`, or with live registers
  (`rt_sprintf(0,0x30c8b0,0x10000,v2,v2,0x16197c)`).
- 0x1296fe (of 27): the third parameter, in EBX, which the function does not
  save, is an unset `v1`, and the signature has two parameters; the call at
  0x129876 passes three.
- 0x129753 (of 16): `worm_cellmap_clear(landscape_clear_bottom(&v7),&v7)` and
  `landscape_place_worms(&v7,0,v4)`: none of the three routines takes an argument.

## 45. A register parameter pushed to serve as a local is lost (extends 27)

- At 0x129ee9-0x129eea: `push eax; push ebx` after `sub esp, 0x1c` store the
  first and third parameters as the two lowest locals (`add esp, 0x24` drops
  all of it, and nothing pops them). Kuna prints `worm_cellmap_add(int a0,char
  *a1,int a2)`: `a2` is ECX, the fourth, and EBX, the x the routine draws at,
  is an unset `v3` in `dat_x = v3` and in every clipping test.
- Cost: the signature is a parameter short and the picture's x reads as junk.
- Workaround: match `add esp, N` at the end against the pushes.
- Idea: a push of a register that no `pop` takes back is a store to a local.

## Recurrences in the landscape made from a number

- 0x129a13 (of 44): the arms of its switch enter two shared calls of
  `landscape_scatter_objects` at different places. The one printed as
  `landscape_scatter_objects(v3,v2,v4,v1)` takes its first argument from `v3` and its fourth
  from `v1`; the one at 0x129b37, shared by cases 2 and 9, prints as
  `landscape_scatter_objects(v1,4,v4,v3)`, and case 13 as a copy of it marked
  `crossjump-dupe`. Which constant is which argument is read from the
  registers at each jump.
- 0x129ad4-0x129ae8 (of 34): EDX = 0x81, loaded ahead of the call of 0x128517,
  which takes one argument, is the second of 0x128598 after it; kuna prints
  `landscape_fill_texture(0x1ea290,0x81); landscape_draw_edge(0x1f4290)`.
- 0x129a13 (of 16): `random_seed(a0,a1)`, `landscape_clear_bottom(v2)`,
  `landscape_draw_outline(v3,v6,v5)`: one argument, none and none.
- 0x129e1b, 0x129e61 (of 16): `snd_pan_for_worm` and `snd_pan_at_x`, which take one,
  print with four and five, and 0x129e1b gets three parameters for two.

## 46. A local left unset on some path becomes a parameter

- At 0x12a1eb: `y` lives in ECX and is set only when the worm's x is not 0
  (0x12a25d); the comparison at 0x12a2cc reads it on both paths. The function
  takes EAX alone (it pushes ECX at 0x12a1ec). Kuna prints `worm_cellmap_update(int
  a0,unsigned int a1,int a2)` with `a2` as that y, and `a1`, which is unused.
- Cost: two parameters invented; every caller seems to pass too few.
- Workaround: a register the function saves and pops is not its parameter.
- Idea: with a callee-saved push at the entry, treat a later read of the
  register before a write as an unset local.

## Recurrences in the cell map's routines

- 0x12a374 (of 27): the third parameter, y, in EBX, which the function does not
  save, is an unset `v1`.
- 0x12a65c (of 27): the width, in EBX, is an unset `v4`; six parameters print
  as five.
- 0x12a346, 0x12a406 (of 14, 36 and 38): both forward arguments, two and three
  of them on the stack, to one call and return its EAX. They print as `void`,
  with `worm_ground_slope(a1)` of five arguments and `landscape_trace_line(a1)` of six.

## Recurrences in the replay's routines

- 0x12ae82 (of 27): the third parameter, dx, in EBX, which the function does
  not save, is an unset `v5`, and the signature has three parameters of four.
- 0x12ae82 (of 31): the new x and y of the view are built in EBX (`lea
  ebx,[edx-0x300]; mov [0x338b94],ebx` at 0x12af7c). For y, kuna prints
  `dat_338b98 = -0x120; ... dat_338b98 = a1 * 4 + dat_338b98;`: a store of
  -0x120 to the global that the program never makes, with a `goto` over it.
- 0x12ae97-0x12aec5 (of 32): `abs` prints as `(v ^ v >> 0x1f) - (v >> 0x1f)`.
- 0x12acc2 (of 16): `pal_fade_wait(0,a1)` and `view_draw_frame(worm_draw_name_labels(),1)` give
  one- and no-argument routines more, and the function two parameters for
  none; `snd_pan_for_worm` gets two and three for one.

## 47. A local kept in a register is printed as stores to a global

- Seen at 0x12b76b (of 4): the worm's facing is loaded into ESI, set to -1 if
  0 (0x12b85d-0x12b872) and only multiplies the second sine; the one store to
  0x3388f8 is of that product (`imul eax,esi; mov [0x3388f8],eax`, after both
  arms). Kuna prints `dat_3388f8 = WORM[+0x30]; if (!dat_3388f8) dat_3388f8 =
  -1;` ahead of the arms and `dat_3388f8 *= ...` after them: two stores to a
  global that the program never makes.
- Cost: C written from the output stores to the global early, and on the path
  that is a different program for anything that reads it between.
- Workaround: count the stores to a global in the disassembly against the
  assignments in the output.
- Idea: do not coalesce a register-held value with the global it is later
  stored to when other writes to that value precede the store.

## 48. A call's result and its caller's other arguments nest the wrong way

- Seen at 0x12b335 (of 4 and 16): `mov ebx,0x40; mov edx,[0x3389d0]; mov
  ecx,[0x3388e0]; ...; call 0x1183b9; mov edx,eax; mov eax,0x37; call
  0x13b472` is `snd_play(55, snd_pan_at_x(x), 64, worm)`. It prints as
  `snd_play(0x37,snd_pan_at_x(a0,dat_3389d0,0x40,dat_3388e0))`: the outer
  call's third and fourth arguments, loaded ahead of the inner call, go to the
  inner one, with a stale EDX.
- Workaround: take each call's arguments from the registers the callee reads.
- Idea: when a register loaded before call A survives it (the callee saves it)
  and is not read by A, give it to the next call.

## Recurrences in the walk along a line and the falling things

- 0x12b02a (of 27): old_x, in EBX, which the function does not save, is an
  unset `v7`; five parameters of six print.
- 0x12b335 (of 27): the same for strength, EBX: an unset `v3`.
- 0x12b4f5, 0x12b558 (of 16): `random_range(low, high)` gets the loop's byte
  offset in EBX as a third argument.
- 0x12b62c, 0x12b6be (of 31): `x / 4` prints as `(int)((v + (v >> 0x1f) * -4)
  - (unsigned int)((v >> 0x1f) << 1 < 0)) >> 2`.

## 49. A loop's second test is printed inside the `||` of its first

- Seen at 0x12bc9f, the loops of cases 2 and 3 (0x12bedf, 0x12bf42): each
  goes on while the point is solid (`or eax,edx; je` out) and then while the
  line is in range (`test esi,esi; jle` out, or `cmp esi,0x190; jge` out): two
  tests, the second applying to both operands of the `or`. They print as
  `(pixel != 0x80 || cell & mask && (v8 <= 399))`, with no parentheses round
  the `||`, so as C the range test binds to the cell's operand alone. Cases 1
  and 4 print it outside, correctly.
- Cost: C taken from the output runs off the landscape wherever the pixel is
  not empty.
- Workaround: take the tests from the branches.
- Idea: parenthesise an `||` that is an operand of `&&` after merging the
  short-circuit conditions.

## Recurrences in the shot and the bounce

- 0x12c038 (of 27): the pointer to the speed across, in EBX, is an unset `v6`;
  four parameters of five print. 0x12bc9f (of 27): out_x, in EBX, is an unset
  `v6`, with three parameters of four.
- 0x12c038 (of 39): `vy = -vy * 30 / 100; if (slow) vy /= 3;` prints with a
  `long long` temporary and `(long long)(...) / 3` over a 32-bit concatenation,
  where each is one 32-bit `idiv` after `sar edx,0x1f`.
- 0x12ba66 (of 48): `snd_pan_at_x(v1, 0xfa, 0xff, worm)` takes the arguments of
  the 0x13b472 that follows.
- 0x12bc9f: its jump table, which no listing names, came out as a `switch` with
  the right four cases.

## 50. A pointer type spreads over a record's fields and its small numbers

- Seen at 0x12ca71: a register that holds `lea` of a local (`push eax` for the
  outputs of 0x12a406, `lea ecx,[esp+8]` for 0x12c038) also carries speeds and
  weapon numbers elsewhere. The speed down (0x33818a), the entry's weapon
  (0x338196) and a countdown print as `int **`: `if (dat_338196 != (int
  **)0x36)`, `dat_338a84 = (int **)0xfffffffc`.
- Cost: every use needs reading back as an integer.
- Workaround: take widths and signedness from the accesses.
- Idea: do not carry a pointer type through a register's separate lives.

## Recurrences in the shot's tick and the bullets

- 0x12ca71 (of 48): `v4 = snd_pan_at_x(weapon_cry_x,2,0xff,weapon_cry_worm);
  snd_play(0x10,v4);` is one nested call with four arguments for the outer.
- 0x12ca71 (of 16): `random_range(0,2,0)`.
- 0x12d136 (of 16, 44 and 48): `ai_seed_shot_no_advance(0,dat_3388fc)` for a callee that
  reads EAX only; the call of 0x13b472 that cases 1 and 56 share prints once
  with variables, and case 56's volume and worm are given to 0x1183b9.
- 0x12ca71, 0x12d03b, 0x12d136: a record at index 0 whose later accesses go
  through a register offset (`xor esi,esi; ... [esi+0x338176]`) prints as
  plain globals, which hides that the source indexes an array there.

## 51. `__CHP` is taken to change EAX (extends 21)

- Seen at 0x12dc2b: `mov eax,ecx; fmul [0x1619a8]; shl eax,3; call 0x14a3e2;
  fistp [esp]; lea edx,[ecx+eax]; ... shl edx,2; mov [edx+0x338042],eax` is
  `n * 36` formed across the call (`__CHP` keeps EAX). It prints `v9 =
  sub_14a3e2(a0 << 3); ... v9 = (a0 + v9) * 4; *(int *)(v9 + 0x338042) = v6;`.
- Cost: the address of two stores looks like it depends on the callee.
- Workaround: take `__CHP` to preserve every register.
- Idea: know the runtime's helpers that keep registers.

## Recurrences in the box tests, the shots' tick and the particles

- 0x12d870, 0x12d987, 0x12da8b (of 27 and 45): the width in EBX is lost; it
  prints as an unassigned local, three parameters for four, and `a2` is the
  height in ECX.
- 0x12def3 (of 27): the direction in EBX is an unassigned `v2`.
- 0x12def3, 0x12df80 (of 16): `random_range(0xfffffe00,0x600,v3)`,
  `worm_add_damage(dat_338928,v3,0)`.
- 0x12df80 (of 48): `snd_play(0x29,snd_pan_at_x(v3,4,0x80,dat_3388e0))` is the
  inner call's one argument and the outer's other three.
- 0x12df80 (of 50): the pixel x, whose address is passed to 0x13956d and
  0x12a406, is an `int *`, and `(x + 4) * 0x200` prints as `(int)&v12[1] *
  0x200`.

## Recurrences in the blasts

- 0x12e78f (of 27 and 14): the radius in EBX is an unassigned `v11`, and the
  stack argument prints as `a3` of four parameters, ECX's being `a2`.
- 0x12e78f (of 16): `worm_add_damage(v13,v8,v8)`, and `rope_bungee_release(v3,v10,v4)` for
  a routine that writes EAX, EBX and EDX before it reads them.
- 0x12e78f (of 48): `snd_play(random_range(0,2,0xff,v13) + 6,v10)` is two
  arguments of the inner call and four of the outer.

## 52. A global read in a loop's body is printed in its condition

- Seen at 0x12f760 and 0x12fa63: `mov eax,[0x3389bc]` stands inside the body
  (0x12f7ce, 0x12fb0d), after two tests that skip it. It prints as
  `for (v4 = a0 * 0x18; v2 = dat_3389bc, v4 < (a0 + 0x10) * 0x18; ...)`, `v2`
  being one variable for that global, for a pixel's y and for a loop value.
- Cost: reads as a load every iteration, ahead of the test.
- Workaround: take the access from the listing.
- Idea: keep a load where its instruction is.

## 53. An argument pushed for a call becomes a local's first value

- Seen at 0x13020c: `xor edx,edx; mov [esp+4],edx` sets the free set's number
  to 0. It prints `v7 = 9;` ahead of the call of 0x12f526, one of whose stack
  arguments is `push 9`, and `v7` goes on as the set's number.
- Cost: wrong behaviour (set 9 of 8 when none is free).
- Workaround: take initial values of frame slots from the listing.
- Idea: do not let a push for a callee that pops share a slot with the frame's
  locals (see 35).

## Recurrences in what pushes things and the blasts' tick

- 0x12f20d, 0x12f32a, 0x12f422 (of 27): the size in EBX is an unassigned local
  and two parameters of three are declared; 0x12f526's x in EBX and 0x12f62b's
  and 0x12f9ca's set in EBX likewise.
- 0x12f6c3, 0x12f9ca (of 16): `random_range(0xfffffc00,0x400,v2)` for two
  arguments.
- 0x12feca (of 48): `snd_play(0x11,snd_pan_at_x(0x3c000,7,0xff,dat_3388e0))`
  is one argument of the inner call, whose other three printed are the outer's
  (and 7, a leftover of the call before).

## Recurrences in the entries' ticks (0x1303cb-0x131533)

- 0x1304ea (of 35): after the hit of 0x12a406, the pushed 0 of 0x12c038, which
  pops it, renames the slots: the position is put back from `v11` and `v17`
  (`... & 0x1ff | v11 << 9`), where the instructions read the two dwords whose
  addresses were passed as x and y (`v13`, `v14`; `[esp+0x14]`, `[esp+0x10]`).
  `v11` is the unused fourth output's name, so the code reads as another
  program. 0x130fef, the same shape, keeps its names.
- 0x1304ea, 0x130fef (of 48): `snd_play(0x28,snd_pan_at_x(v10,v9,0xff,
  dat_3388e0))` is one argument of the inner call and four of the outer.
- 0x13131b (of 14, 27): the picture's offset in EBX is an unassigned `v4`, and
  the fifth argument, on the stack, is not among the four parameters.

## 54. A test that a mask makes impossible is dropped

- Seen at 0x132ba8: `and ebx,0x1fffff` (0x132ccf), later `test ebx,ebx; jl
  0x132d24; cmp ebx,0x180000; jle ...; cmp [0x17221c],0; jge ...` (0x132d0f).
  It prints `if (0x180001 <= v2 && rope_angle_speed <= -1)`: the `v2 < 0 ||` is gone.
- Cost: behaviour the same, but the source tested it: C without the first
  operand compiles to other bytes.
- Workaround: read the branches after a mask in the listing.
- Idea: keep an unreachable arm of a condition, with a comment.

## Recurrences in the pieces, the drops and the rope (0x131533-0x133007)

- 0x131677 (of 35): after the first call of 0x13131b, which pops its argument,
  the slots are renamed: the sum of the two results (`add eax,[esp+4]`,
  0x1316e1, the first result stored at 0x1316b9) prints as `v3 + v7`, `v7`
  being the second y. Wrong test.
- 0x131f32 (of 35): after 0x12b02a, which pops its two, the x and y whose
  addresses it was passed (`v13`, `v12`; `[esp+0xc]`, `[esp+8]` at 0x1320e0 and
  0x1321e0) print as its two other outputs (`v11`, `v10`): the position put
  back, the place the picture is saved from and copied to (0x128183) and the
  call of 0x12d987 all take the wrong pair, and the names of the table at
  `[esp+0x18]` print as `v16`, the old x. 0x12da8b's arguments, after the
  paths join, are right.
- 0x131c49 (of 48): `snd_play(0x42,snd_pan_at_x(0x3c000,0x32,0x80,v2))` is the
  inner call's one argument and the outer's last two; (of 16)
  `turn_next_worm(0x32,500,v5 * 9)` for a routine that takes nothing.
- 0x1327ba (of 21): `sub_14a3e2(v2 * v2)` between the `SQRT` and the store.
- 0x131533, 0x131677 (of 14, 27): the picture in EDX and x in EBX are lost
  from the parameters.

## 55. A load of a global just stored removes a term of a condition

- Seen at 0x134b2e: `mov [0x3388ce],dx` with EDX 0 (0x134b3b); 0x134bd4-0x134c0f
  load the cell and the mask from 0x3388ce again, AND them and OR the result
  with the pixel test. It prints the pixel test alone.
- Cost: behaviour the same, but the source tested both, with the same macro as
  elsewhere in the unit; C with the one term compiles to other bytes.
- Workaround: where a `SOLID` test lacks its cell, look for the load of
  0x3388ce in the listing. (At 0x134f7d and 0x13524f the original lacks it too:
  there Watcom folded it.)
- Idea: keep a term that the instructions compute.

## 56. A global's value from the function's start stands for a later load

- Seen at 0x134f12: 0x1352e0-0x1352f5 copy [0x338a24] to [0x338a0c] and
  [0x338a28] to [0x338a10]. It prints `dat_338a0c = v8; dat_338a10 = v9;`,
  with `v8`, `v9` loaded from 0x338a0c and 0x338a10 near the top, before
  `dat_338a24 = dat_338a0c`.
- Cost: reads as a restore of what the tick began with, through two locals the
  original does not have; the two globals' part in it is lost.
- Workaround: take the source of each store of a restore from the listing.
- Idea: do not forward a global through another global past calls and other
  stores.

## 57. Two arms of an `if` are rebuilt as negations

- Seen at 0x1354cc: `cmp edi,eax; jge 0x13552b` chooses `sub eax,ebp; sub
  edx,esi` or `add eax,ebp; add edx,esi`. It prints `if (a0 < v2) { v7 = -v7;
  v8 = -v8; } v4 += v8;` and the sum into `v2` after the loop's counters, in
  the `for`'s step.
- Cost: two temporaries and negations that are not in the code.
- Workaround: write the arms from the listing.
- Idea: keep the two blocks.

## Recurrences in the rope's tick and after (0x133007-0x13591b)

- 0x133b27 (of the dropped parameters above): four parameters, EAX, EDX, EBX
  and ECX, print as three, `a0, a1, a2` for EAX, EDX and ECX. EBX shows as a
  `v7` that nothing sets and that is added to the x and negates a speed, which
  reads as a local the original forgot to set. Take the parameters from which
  of the four the prologue does not push.
- 0x133007 (of 48): `weapon_use_up(v10,1)` and `rope_abort(v7,v10)` for routines
  that take nothing; at 0x1335fe and 0x13364c `snd_pan_at_x(dat_338a0c,3,0xff,
  dat_3388e0)` is the inner call's one argument with the outer's volume and
  worm (the 3 is the EDX of the call of 0x128021 before), and `snd_play`
  keeps two of its four. 0x133e79 is the same.
- 0x1357f1 (of the dropped parameters): the third parameter, in EBX, is lost;
  the limit it is compared with prints as an unset `v4`. 0x13591b passes its
  caller's EBX on to 0x135635 as that routine's third argument: the call prints
  as `ai_nearest_worm_dist2()` and the function has two parameters.
- 0x1348c4, 0x134f12 (of 48): `weapon_use_up(v2,0x11)` for a routine that takes
  nothing, `rope_bungee_release(1,v6 * 0x200,v1)` likewise.

## Recurrences after 0x135974

- 0x1359c6, 0x135aa3 (of the dropped parameters, 48 and before): the third
  argument, in EBX, is lost. 0x1359c6 prints as three parameters, the third
  being the fourth (ECX, tested first), with an unset `v1` clamped and compared
  where the third is; 0x135aa3 as two, with an unset `v2` compared with
  `dat_338a04`. 0x1362ab takes four (EAX, EDX, EBX, ECX): printed as three,
  the third the ECX one, and an unset `v3` for the EBX one.
- 0x13631d: `ai_rng_range(0,1,v3)` and `ai_rng_range(0,v6,v3)` for a routine of two
  arguments, v3 being what the caller keeps in EBX; 0x1364ac the same with
  `ai_weapon`. 0x1364ac is also printed as returning an `int`, built from a
  parameter it does not read; it saves EDX and not EAX, and no caller reads a
  result.
- 0x1362ab: one variable serves as the loop's condition and as the two
  differences, so the loop prints as `for (v1 = 0; v1 <= 3; v1 = v2 * v2 + v1 *
  v1)`. It is `while (d < 4)` with two other values in the body.

## 58. An unset local prints like a lost parameter

- Seen at 0x135d42: `int v2; // ebx`, added to in the loop and returned, never
  set. Here it is right: the prologue pushes EBX, which Watcom does not do for a
  register that brought an argument, and the one caller (0x137efb) keeps a score
  of its own in EBX across the call. The cases above print the same way and are
  arguments.
- Workaround: read the pushes: an unset register that the prologue pushes is
  the function's own local, one it does not push is an argument.
- Idea: use the callee-saved set of the convention to tell the two apart: make
  the unpushed register a parameter, and mark the pushed one as read unset.

## 59. A plain signed `jg` prints as two comparisons

- Seen at 0x13865e, 0x1389af and 0x138bee: `mov eax,[0x171b6c]; imul eax,
  [0x16dcd3]; mov esi,[0x338bac]; cmp eax,esi; jg` prints as
  `if (!(!(a * b - c) || a * b < c))`, and at 0x1389af as
  `if (a * b - c && c <= a * b)`.
- Workaround: it is `a * b > c`, read off the `jg`.
- Idea: fold `x != y && y <= x` (and its negation) back to `x > y` after the
  flags are lowered.

## 60. A switch that scans a table of values is lost

- Seen at 0x138ecc, 1505 bytes: Watcom's `dec eax; cmp eax,0x3bf; ja; mov
  ecx,0x1f; mov edi,0x138e14; repne scasw; jmp cs:[ecx*4+0x138e50]`, 30 words
  of values and 31 targets, both ahead of the function. kuna prints the scan as
  a `do` loop and then one indirect "jump-as-call": all 30 cases, the whole body
  of the function, are missing.
- Workaround: read the two tables: the case of word `i` is the word plus 1 (the
  `dec`), and its target is entry `30 - i` of the dwords; entry 0 is the
  default. Then the listing.
- Idea: recognise `repne scas` over constant data followed by a jump indexed by
  ECX, and recover the cases as for a tree of comparisons.

## Recurrences in the computer player's end (0x13865e-0x13974d)

- 0x1388df (of 11, the other way round): the function is printed as `void`; it
  returns the loop's flag in EAX, which its one caller tests.
- 0x13865e, 0x1389af (of 43): the automatic arrays are printed one element
  longer, and at 0x1389af the two arrays of three as one `v6[7]`; the extra
  element is a stack slot holding `x << 9` (0x13865e) or the index times 4
  (0x1389af), so the second array's read prints as `*(int *)((int)v6 + v6[6] +
  0xc)`.

## Recurrences in the sound card's ports (0x13976f-0x139915)

- 0x13989b, 0x1398ba (of the dropped parameters): three parameters, the third
  in EBX, print as two, with an unset `v1` written to the last port. Their
  callers' calls lose it too.
- 0x1397f2, 0x139873 (of 14 and 40): the `union REGS` of `int386` prints as
  loose locals, and `regs.x.ebx` and `regs.x.edx` as stores to variables that
  seem never used.
- 0x139b44 (of 14, 35 and the dropped parameters): four register parameters and
  four on the stack, popped by `ret 0x10`, print as seven: the EBX one is an
  unset `v5`, so ECX is called `a2`, and the stack ones, of which the second is
  never read, are numbered from there. 0x139abc's EBX parameter, the right
  volume, is an unset `v3`.

## 61. A register zeroed by an `xor` with its equal is not folded

- Seen at 0x13b586: after a loop that ends on `cmp ebx,esi; jne`, Watcom zeroes
  its next counter with `xor ebx,esi`. kuna prints `for (v7 = (unsigned int)v6
  ^ (unsigned int)&a0[0x200]; v7 < v3; ...)`, although the loop it printed just
  above ends on `v6 != &a0[0x200]`.
- Workaround: read the loop's exit test: the start is 0.
- Idea: on the exit edge of `while (a != b)`, fold `a ^ b` to 0.

## Recurrences in the sound driver and the CD audio (0x139ef4-0x13be93)

- 0x13a2a0, 0x13b13f, 0x13b51e, 0x13ad53, 0x13ba01 (dropped parameters): EBX
  prints as an unset local, at 0x13ba01 ECX does, and a stack parameter after
  it takes the dropped one's number. At 0x13a2e1 the calls of 0x13a2a0 print
  with one or no argument of three.
- 0x13aa51 (of 22): `mov word [0x37bc44],dx`, the selector `_dos_getvect`
  returns, prints as `dat_37bc44 = 0;`: the zero EDX held before the call.
  0x13a900, an `__interrupt` function, prints as taking and returning a value.
- 0x13b1d3: `mov edx,0x1619f1` (the mode `"rb"`) is loaded ahead of the call of
  0x1165c5, which keeps EDX, for the `fopen` after it. kuna prints
  `file_unpacked_length(a0,0x1619f1)` and `sub_14aafa(a0)`.
- 0x13b6c0, 0x13b326 (varargs): `sprintf`'s two pushed arguments and `printf`'s
  format and arguments are lost; registers that happen to live print instead.
- 0x13b006-0x13b0c1, 0x13b7f1: calls print arguments that are only registers a
  call before them kept (`snd_gus_detect(0x202,v4)` for a function of none).

## 62. Stores into a frame array between two calls that take it vanish

- Seen at 0x13c425: `call 0x13bb2a` fills 9 bytes at ESP, `mov [esp+2],dl; mov
  [esp+4],dl` changes two, and `call 0x13bbd4` reads the 9 back. kuna declares
  `char v1[2]` for the array and prints the two stores as `v2 = (char)a0; v3 =
  v2;`, two locals nothing reads: the printed function does not set anything.
- Workaround: compare every store at `[esp+n]` with the size of what the next
  call is given.
- Idea: when a frame address escapes to a call, keep every later store above
  it, up to the next known object, as a store into that object.

## 63. The value written to a port loses its `or`

- Seen at 0x13c6e0: `in al,dx; mov edx,[0x37fcf0]; or al,2; inc edx; out
  dx,al`. kuna prints `v3 = in(v1 + 1); v4 = v3 | 2; out(v1 + 1,v3);`: the
  port is written the value read, and the `or` only reaches the return value
  (of a function that returns none). 0x13c675 has the same instructions with 1
  and is printed right (`out(v1 + 1,v4)`).
- Workaround: check the operand of every `out` against the listing.
- Idea: `out` reads AL as it is at the instruction, whatever EAX is taken for
  afterwards.

## Recurrences in the CD audio's end, the serial driver and IPX (0x13be93-0x13ded3)

- 0x13da2b, 0x13daf9 (of 18): the calls of 0x13d603, `mov edx,ecx` (or `ebx`)
  `; mov eax,ebp; call`, print with one argument, `net_ipx_is_sender(v6)`. At
  0x13de64 `strstr` takes both of the function's parameters through untouched
  and prints with none (of 23).
- 0x13cd7d (of the dropped parameters, 14 and 35): four register and four stack
  parameters, popped by `ret 0x10`, print as seven, with the EBX one an unset
  `v9`; the `printf`s print without their formats, which are pushed, and one
  `call` reached by two pushes prints its format as a variable.
- 0x13d74d: a 13-byte struct passed by value on the stack and copied by `movsd`
  three times and `movsb` prints as four scalar parameters and the copy as four
  stores (of 3).
- 0x13dc93, 0x13dd67, 0x13ddf7 (of 14 and 40): the 0x32-byte register block
  given to a call prints as `char v1[16]` and loose locals, whose stores look
  dead.
- 0x13c019, 0x13c2a4, 0x13bf70 (of 16): calls print extra arguments that are
  registers an earlier call kept (`cd_read_track_info(v3,a0,v3)` for a function of
  one).
- 0x13c087 (of 7): `cmp eax,0x8102` of a word zero-extended prints as
  `cd_status != -0x7efe`.

## 64. A call's result and the next argument go to the call after

- Seen at 0x13ee9b-0x13eea7: `xor edx,edx; call 0x13c459; call 0x110010; call
  0x13c408`. 0x110010 takes 0x13c459's result in EAX and 0 in EDX, and 0x13c408
  takes nothing. kuna prints `cd_get_volume(); cd_stop(cd_fade_volume(),0);`: both
  arguments have moved one call on.
- Workaround: read what each callee reads before it writes.
- Idea: take a call's arguments from the callee's own live-in registers, and
  give a result in EAX to the first call that follows.

## 65. A function that runs on into the next loses the call

- Seen at 0x13ee5d: two tests, `sprintf`, `add esp,8`, and no `ret`: it runs on
  into 0x13ee81, which shuts the game down and exits. kuna prints the tests and
  `rt_sprintf()`, with the warning `funcboundflow: fall-through reached the
  next function entry; truncating flow here`: what the function is for is gone,
  and so are the call's arguments.
- Workaround: read the end of the listing wherever the warning shows.
- Idea: print the fall-through as a tail call of the function it reaches.

## 66. A store of a register known to be zero prints as the global tested

- Seen at 0x13f86a: `mov [0x17282c],edx`, where EDX is `[0x16dcc3]`, tested and
  found 0 at 0x13f444. kuna prints `net_talk_step = menu_overlay_open;`, which reads as a
  copy of one variable to another that has nothing to do with it.
- Workaround: look for the test that made the register 0.
- Idea: on the edge where a value is known to be a constant, print the constant.

## Recurrences in the network game's end (0x13ded3-0x13fd79)

- 0x13df69 (of 23): `mov edx,0x161c7f; call getenv; call 0x13de64`, EDX being
  0x13de64's second argument, prints as `rt_getenv(0x161c77,0x161c7f);
  net_config_file = net_info_get_value();`, ten times over.
- 0x13e283, 0x13e2fd, 0x13ed16 (varargs): `printf`'s formats and pushed
  arguments are lost or replaced by live registers.
- 0x13ea65 (of 14 and 40): the 0x32-byte register block prints as `int v7[4]`
  and loose `v8`, `v9`, `v10`, and `memset`'s other two arguments are lost.
- 0x13ef86 (of the dropped parameters): the third, in EBX, is an unset local.
- 0x13f8b9 (of 3): the calls of 0x13d74d lose the 13-byte struct on the stack,
  and 0x13d4d3 prints with two of its three arguments. At 0x13fac1-0x13fad3
  the value of the `volatile` tick counter held in EAX is printed as two more
  reads of the counter, with the store of it to 0x37fb28 moved ahead of the
  test.

## 67. A load after a loop is printed inside it

- Seen at 0x13fe80: the byte loop at 0x1400bb-0x1400fc ends, and then 0x1400fe
  loads EAX from 0x171d3c (the side's team, for the store at 0x14010f and the
  call at 0x140116). kuna prints `v6 = match_side_teams;` as the last statement of
  the loop's body. It gives the same value here, but reads as part of the loop.
- Workaround: place a statement by its address in the disassembly.
- Idea: do not sink a load from a loop's exit block into the body.

## Recurrences in the saved settings and missions (0x13fd79-0x1402c9)

- 0x13fe80 (of 16 and 66): `menu_clear_league_stats(challenge_restore_settings(),v5)`, two calls of
  functions that take and return nothing; `challenge_points = v5` is the 0 of the
  register just tested.
- 0x140223 (of 16): the function prints with two parameters and
  `file_save_kept_status(v3,a1,0)`; neither function takes any. The bytes copied through
  DL print as merges into the invented `a1`.
- 0x13fd79, 0x13fd91: both `rep movsd`s, the second of which is reached by a
  jump into the first, print as the right `builtin_memcpy` each.

## Seen to be right where the first reading doubted it

- At 0x1291d2-0x1291e8 kuna prints a loop condition `x <= 7 && 0x14f <= x`,
  which cannot hold. It is what the instructions say (`cmp 8; jge` out, then
  `cmp 0x14e; jle` out): the loop never runs.
- At 0x112a53 (`mov [0x3389e8],edx; jmp 0x11a21b`) kuna passes EAX through to
  the tail-called function; 0x11a21b does read EAX (`add eax,ebx` at 0x11a244)
  although its first instructions do not.

- At 0x12b488-0x12b49a kuna's `a1 <= 0 || 0x78001 <= a0` is right: `jle` goes
  to the body, past the `setg al; and eax,0xff; je` of the second test.

## Recurrences in the routines ahead of 0x11041d

- 0x11017c (of 14): both `sprintf`s print with no arguments, and the two
  `spawnlp`s (nine and eight dwords on the stack) as `sub_14a2cd(v4,0,a1)`; of
  the frame's 128 and 64 bytes only one array of 64 is printed.
- 0x110010 (of 16): `cd_set_volume(a0,a0)` and its result kept, and
  `input_tick_restore(v1,a0,v3)`; the first takes EAX alone, the second nothing.
- 0x110356 (of 11 and 16): the quotient of the `div` becomes the return value,
  and `cd_play_film` is given six arguments for its two.

## Values a branch fixes

- 0x112762 (0x1126f3): `view_top_bar_slide = menu_overlay_open`, where the store is of EBX on
  the path on which `test ebx, ebx; jne` has fallen through, so the value is 0.

## In use here

`tools/kuna.sh` takes the spec of entries 8 and 14 by default:
`tools/kuna_specs.py` generates it into `out/kuna-specs` from the specs the
installed kuna carries.
