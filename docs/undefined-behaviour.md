# Undefined behaviour in the reconstructed C

A sweep of `reconstruct/src/*.c` of 2026-12-04. The C is written to byte-match
Watcom C/C++32 10.0a, which defines what the original does; this lists where
the source is undefined or implementation-defined by the C standard, i.e. what a
port compiled by another compiler (gcc `-m32`) could not rely on.

Method: `gcc -m32 -std=gnu11 -O2 -c` with `-Wall -Wextra -Wstrict-aliasing
-Warray-bounds=2 -Wnull-dereference -Wmaybe-uninitialized -Wshift-overflow=2
-Wsequence-point`, against shim headers for `<conio.h>`, `<i86.h>`, `<dos.h>`,
`<process.h>` and with `__far`, `__interrupt` empty and `#pragma aux` ignored.
Nothing was run: no sanitizer, so only what the compiler proves is listed.
`system.c` and `network.c` do not parse past Watcom's `union REGS`, `find_t`
and `<direct.h>`; they have the warnings below only where gcc got far enough.

## Found

1. **Unsequenced `y--` and `y++` in `SOLID` (landscape.c:435, 438, 443).**
   `SOLID(x, y--)` expands the argument three times (`y > 0`, `y * 960`,
   `y / 2`), the last two unsequenced: a different number of decrements per
   test than one, and undefined. The bytes are Watcom's reading of it.
   Fixed: the three loops are written out, the cell read into a variable before the pixel, y stepping once per read.
2. **Access past an object (challenge.c:14, 20).** `*(saved_t *)menu_teams`
   copies 0x12d8 bytes from an array of 20 `team_t`; the rest are the following
   globals. A port needs them in one object (`saved_t` is the stand-in already).
   Fixed: the block is one object, `saved_settings`, every use is a member of it (`saved_settings.turn_seconds`).
3. **Read before write.** `time` (computer_player.c:868, 894 `end_time`) when
   both velocities are 0; `energy` (804); `best_x`, `best_y` (1643, 1644) when
   no cell qualified; `sound` (worm.c:2005) when no case applies; `offset_x`,
   `offset_y`, `picture`, `part` (worm.c:2706-2711) on a branch that sets none.
   The original reads a register or stack slot; the value is indeterminate in C.
4. **Strict aliasing, 26 sites.** `uint32_t`/`int32_t` loads and stores through
   byte arrays (`landscape_pixels`, `snd_next_buffer`, `input_keys`,
   `net_talk_strip`, `palette`, `dst` copies in landscape.c and view.c).
   Also misaligned: byte offsets that are not multiples of 4 are legal on x86
   only. gcc needs `-fno-strict-aliasing` or `memcpy`.
5. **Integers.** 231 left shifts, most of signed values that can be negative
   (`dx << 9`, `x << 9`): undefined before C23, gcc defines it. 62 divisions
   by a non-constant, none guarded for 0 by the compiler's view (`/ length`,
   `/ step`, `/ vx`): the game's own state keeps them non-zero where it ran.
   Signed multiplications such as `y * 960 + x` and `* 12000` can overflow only
   if coordinates leave the landscape.
6. **Integer to pointer.** Fixed linear addresses (`0xa0000`, the DMA block
   `snd_dos_block << 4`) dereferenced directly: valid only in the flat DOS/4GW
   address space.

## Not undefined, noted

- Pointer-sign mismatch (main.c:1686), discarded `const` (weapons.c:3853,
  3858), multi-character constants (network.c:426-432, implementation-defined),
  `^` over a comparison without parentheses (network.c:325), signed/unsigned
  compares (about 15).

## What this means

None of it changes a matched byte: the compiler that matters defines these
cases. It matters for a gcc port (see STATUS.md, Next): fix 1 and 3 in the
source, give 2 one object, build with `-fno-strict-aliasing -fwrapv`, and
compare frames and state against the reference after each.
