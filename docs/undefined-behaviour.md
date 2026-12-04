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
3. **Read before write** (triaged 2026-12-04; each warning's reachability read
   from the code):
   - `best_x`, `best_y` (computer_player.c:1643): unreachable. `best` starts 0
     and is raised only with both set; the test is `best > apart / divisor`,
     with `apart` 65536, 16384 or 4096 in the data and divisor 1 or 2.
   - `time` (868) and `end_time` (894): unreachable as warned. `vx` and `vy`
     are both 0 only for `length` 0 or above 12000, and the larger of `dx`,
     `dy` is at least `length / 2`. **But `length` 0 divides by zero** (line
     ~857, `dx * 12000 / length`) when `ai_limits_lifted` skips the `length > 32`
     test and the target is at the shot's origin: real, and the original's too.
   - `energy` (804): read, never used. It is set whenever `ai_shot_miss` is
     lowered, and `ai_shot_miss` starts 0x7fffffff, so `energy > 50 &&
     ai_shot_miss < 0x1000` is false in either case. The read is formally
     indeterminate, its result never matters.
   - `sound` (worm.c:2005): `random_range(0, 2)` returns 0 to 2, so no case is
     missed; gcc cannot know that.
   - `offset_x`, `offset_y`, `picture`, `part` (worm.c:2706-2711): set by every
     branch of `weapon_kamikaze_picture` but `dx == 0 && dy == 0`, whose caller
     passes the aim vector scaled by 0x8800 / 256; `aim_dx` and `aim_dy` are 0
     only at the reset (main.c:426). Not shown reachable; not shown unreachable.
   Real: the division by zero, and possibly the kamikaze case. An initialiser
   for any of them changes Watcom's bytes.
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
