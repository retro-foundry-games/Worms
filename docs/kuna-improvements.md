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
  NAME; call 0x11666b` print as the same `sub_11666b(a1)`, so every case of the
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
  (`sub_110a38(1,0x1ea290,v1)` at 0x110b94, `sub_13d13e(sub_13c3ad(),0,v1)`).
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
  sub_111989(...)` returning the quotient `idiv` left in EAX, in a function
  that only fills a four-entry ring.
- Workaround: look at whether any caller reads EAX.
- Idea: infer a return from the callers, which are in the image.

## 12. A register's known value is printed by another name

- Seen at 0x111c5c: `mov [0x33550c], ecx`, reached only where `ecx =
  [0x3354fc]` has tested as zero, prints `dat_33550c = dat_3354fc;`. At
  0x11191b-0x111954, `xor ebx, esi` where the loop leaves only when the two are
  equal prints `dat_3354ec = v3 ^ a1 + 0x140;`. Both store 0, and the source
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
  variadic runtime function) prints with no argument, `sub_14a29d();`, or with
  whatever registers are live (`sub_14a29d(0x280,a0,0x10)`), with the stock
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
  prints `sub_14a3ff(0); v1 = sub_13fd6a();`. 0x13fd6a is `cmp [flag],0; je L;
  mov eax,[value]; L: ret`: its argument is its result on one path, so the
  first call's result reaches the seed through it.
- Cost: reads as if the first call's result were thrown away; written so, the
  program would seed from nothing whenever no recording plays.
- Idea: a register live through a callee to its `ret` and read by the caller
  is both argument and result; that needs the callee's body.

## 19. A far function pointer argument makes parameters out of nothing

- Seen at 0x115e1e: `mov eax,0x11609b; mov edx,cs; call 0x14a486` prints
  `v4 = (a1 & 0xffff0000) | (v6 & 0xffff); sub_14a486(0x11609b,v4);`, and the
  function, which takes nothing, gets three parameters `a0, a1, a2`: the
  upper half of EDX counts as input, then travels as `v4`, `v5` into the later
  calls (`sub_116820(v4,v5)`, `sub_11628d(v4,v5,a2)`).
- Workaround: read `mov edx, cs` as the segment of a `__far` pointer
  (`_harderr`).
- Idea: take a 32-bit `mov` from a segment register as writing all of the
  register; print an offset with CS as a far code pointer.

## 20. `retf` goes unremarked

- Seen at 0x11609b, which ends both paths in `retf`: prints as an ordinary
  `unsigned int sub_11609b(unsigned short a0)`.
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
  iretd`): prints `unsigned int sub_116210(unsigned int a0,unsigned int a1)`
  with `sub_14a830();` for `__GETDS`, `return a0;`, and
  `sub_14a846(dat_34360c, (a1 & 0xffff0000) | (uint16_t)dat_343610)` for
  `_chain_intr` of a 6-byte far pointer.
- Cost: two parameters, a return value and half of a pointer that are not
  there. The same at 0x11628d, where the far pointer `_dos_getvect` returns in
  DX:EAX prints as `dat_34360c = sub_14a85f(8); dat_343610 =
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
  `sub_116b3b(a0);`, with two parameters of its own instead of four. 0x116c8f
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

## Recurrences of 16

- 0x114de0: `sub_114847(v3,v1,v4);` for a call of a function without
  arguments.
- 0x115477: `sub_118053(a1,0xa0000,a1,a0,a2);` for a two-argument copy, which
  also gives 0x115477 a third parameter it does not have.
- 0x1152d1: `sub_1169a1(v1);` for the argumentless page flip.
- 0x116aa0: nearly every call gets leftover registers as arguments, among them
  `sub_13d13e(sub_116086(),v1,0x100);`. Its `xor ah,1` on the byte
  `dat_335510` prints as a `CONCAT11` of the previous call's result `^ 0x100`.
- 0x116cd4: `sub_14b263(v6,v5)` for `_dos_findnext(&found)`.

## Seen to be right where the first reading doubted it

- At 0x112a53 (`mov [0x3389e8],edx; jmp 0x11a21b`) kuna passes EAX through to
  the tail-called function; 0x11a21b does read EAX (`add eax,ebx` at 0x11a244)
  although its first instructions do not.

## In use here

`tools/kuna.sh` takes the spec of entries 8 and 14 by default:
`tools/kuna_specs.py` generates it into `out/kuna-specs` from the specs the
installed kuna carries.
