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
