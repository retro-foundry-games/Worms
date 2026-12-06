# The assembler of the hand-written units

`gfx.S` and `sound_mixers.S` are GNU as, which is not what Team17 used: the bytes
carry the choices of an assembler of the era. What the bytes and three
assemblers say (2026-12-04):

- **Register to register is always the load form.** Of the 2,804 `mov`, `or`,
  `xor`, `add`, `sub` and `cmp` of two registers in the 40,894 + 517 bytes, all
  use `8B`, `0B`, `33`, `03`, `2B`, `3B` (register from register/memory), never
  `89`, `09`, `31`. That is the 2,805 `{load}` prefixes. Watcom's WASM 1.0
  (10.0, 10.0a, 10.6) gives the store form (`89 df`, `09 d2`) and imm8 (`83 c6 66`):
  it did not assemble these.
- **UASM 2.57 (a MASM clone, built from source, not vendored) gives the load
  form with no hint.** `sound_mixers.S`, converted to MASM syntax (numeric
  labels to named ones, `.equ` to `equ`, `ORG` at 0x13c470), assembles to the
  517 original bytes with none of the 12 `{load}` prefixes.
  `gfx.S`, converted the same way, assembles to 12,599 instructions with the
  original's mnemonics; 62 + 3 differ in one way: the 65 stores
  `mov word ptr [edi + n], ax` (the `{disp32}` sites) are `66 89 87 n 00 00 00`
  in the original and `66 89 47 n` in UASM, and its near jumps over them are 193
  bytes short in total. UASM never gives a constant displacement 32 bits: not for
  a forward equate, not for a label difference, not with `-Zg` or `-Zm`.
- **The original assembler sized a displacement it could not yet know as 32 bits
  and never shrank it** (the behaviour of a one-pass or MASM-style first pass: a
  forward reference is assumed large). That is what the 65 sites are.
- **Padding.** Three bytes `2e 8b c0` (`mov eax, eax` with a `cs:` prefix) lie
  between `jmp three_layer0_load` and the label, at 0x140395, so that the label
  is 8-aligned. UASM pads `align 4` with `lea eax, [eax+0]` or `mov edi, edi`,
  gas with `nop`s; neither is this. `add esi, 0x66` is `81 c6` with a 4-byte
  immediate, `lea edi, [0x398]` has an address-size prefix (`67 8d 3e 98 03`):
  these three are `.byte`s in `gfx.S`.

So: the assembler is of the MASM/TASM kind (load-form moves, 32-bit forward
displacements), not WASM or GNU as. Which one is not shown: no MASM or TASM
binary is here. The `align` filler and the prefix `2e` on a register move are
the things to compare against a real one.

## Turbo Assembler, tried

TASM 1.0, 1.01, 2.0, 2.01, 2.51 and 3.0 (from `~/git/turboc/dos-c`, run under
`dos_emulator`'s `DosMachine` with the host's files read-only and the OBJ read
from its overlay) assemble a probe of the same instructions. All six agree:

- register to register is the load form (`8b fb`, `0b d2`, `33 c0`, `3b f8`):
  consistent with the original;
- `add esi, 66h` is `83 c6 66`, imm8, as with UASM;
- a displacement known only later (`[edi + FWD]`, `FWD equ 2`) is assembled
  as `66 89 47 02` (disp8) followed by **three `nop`s**: sized large in the first
  pass, shrunk in the second, the difference filled with `90`. The original has
  `66 89 87 02 00 00 00`, a real disp32, and no `nop`s;
- `align 4` pads 3 bytes with `xchg ebx, ebx; nop` (`87 db 90`, from 1.01),
  not `2e 8b c0`.

None of the six gives the original's disp32 or its three-byte filler. So the
assembler is not one of these TASMs: MASM 6.x (which keeps a forward
reference's disp32 and does not pad), or a later TASM, are what is left.

## MASM 6.11, tried

`ML.EXE` 6.11 (`~/git/compilers/dos-c/MASM611`) is a protected-mode program
(it brings its own DOS extender), which `dos_emulator`'s 16-bit machine cannot
run (it asks for 0xffff paragraphs in a loop), so it ran under DOSBox, headless
(`SDL_VIDEODRIVER=offscreen`, `[sdl] output = surface`, an `[autoexec]` with
`mount c .` and `ML /c /nologo /Fo X.OBJ X.ASM`), and the OBJ was read with
`tools/omf.py`. On the same probe, with `/Zm` too:

- load-form register moves, as the original;
- `add esi, 66h` is `83 c6 66`; `[edi + FWD]` with `FWD equ 2` defined later is
  `66 89 47 02`, disp8, and unlike TASM with no `nop`s; `[edi + n]` from a
  `REPT` with `n = n + 2` is disp8 in MASM 6.11 and in TASM 3.0; a label
  difference and an offset difference are disp8; `align 4` pads with `90`.

So neither the original's disp32 nor its `add esi, 0x66` with a 4-byte immediate
nor `2e 8b c0` comes from MASM 6.11, TASM 1.0 to 3.0, UASM or WASM by
any spelling tried. What the LE does show: 53 of its fixups lie in the two
assembly ranges (the mixers' `mov dword ptr [label+2], ecx` are relocations, so
the source named labels and data and the linker resolved them; our `.S` writes
those as constants). The three odd encodings and the 65 disp32 stores are
therefore best taken as written with `db` and `dd` where the author needed a
field of a given width, which is what `gfx.S` has for the three.
