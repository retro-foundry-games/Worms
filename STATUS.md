# Status

## Matching (`uv run python tools/statustable.py --write`; keep it current)

| | Functions | Bytes | Share of functions | Share of bytes |
|---|---:|---:|---:|---:|
| Game functions in total (runtime library excluded) | **838** | 237,080 | 100.0% | 100.0% |
| Byte-matched (identical to the original) | **838** | 237,080 | 100.0% | 100.0% |
| Bytes agree, some references unchecked | **0** | 0 | 0.0% | 0.0% |
| Same shape, only registers, copies and spills differ | **0** | 0 | 0.0% | 0.0% |
| Reconstructed, not matched | **0** | 0 | 0.0% | 0.0% |
| Not reconstructed yet | **0** | 0 | 0.0% | 0.0% |

- A function's bytes are its span in the code map, up to any jump table of the function after it.
- No reconstructed C is part of either machine: the game runs on its original code. No reconstructed function has been run against the original.
- A match shows bytes, not that names, types or prototypes are right.

<!-- end of the generated table -->

*Last updated 2026-12-04.*

Reconstruction of **Worms** (Team17, 1995) from `game/BIN/WRMS.EXE`, as a
hybrid native runner.

**Which world this is in:** compiled Watcom C/C++32 under DOS/4GW
(`docs/executable.md`). The game's code is not transcribed: it runs as it is,
and only the IO is ours.

**The runner** is dos_emulator's C runner, vendored in
`third_party/dos_emulator` (its `README.md` names the commit), with
`hybrid/run.c`.

**The instrument:** `dos_emulator`'s Python package at 7a1f618 or later. Its
`src/` there is what the reference results here were taken with; the
reference has also been taken into a match on 41a61ba.

## Done - and what was checked

Checked again on the vendored runner: `match.lua` in both builds, headless and
through SDL's dummy drivers; `exit.lua` in both, with `WORMS.CFG` unchanged;
a line typed into the Lua shell; `WORMS_BREAK` and `WORMS_SITES` with
`trapmap.py`; the code map's figures; the team select comparison. In a run
into a match the only unanswered services are four refused EXECs. The other
results below are from the runner it replaced.

Input was scripted or typed into the Lua shell. "Reaches a match" means main menu, team select,
landscape preview, play.

- **The reference reaches a match.** `tools/match.sh` drives it. Its first
  click is timing-sensitive: confirm the screen with `tools/look.sh`.
- **Both runner builds reach a match headless**, with the sound card running
  (about 70 blocks a second) and the game asking the CD for its tracks.
- **Both run through SDL with the dummy video and audio drivers**, the audio
  callback clocking the card. Unacknowledged blocks: `wormsn` 0, `worms` 14.
  In a match 1.6-1.8 % of the card's output is not silence. In 30 s, 1,111,040
  CD frames were decoded, 1,110,225 of them not silent.
- **Both quit through *Exit to DOS*** (exit code 2), with `WORMS.CFG`
  unchanged.
- **Lua control, both builds.** `tools/match.lua` reaches a match headless
  and through SDL's dummy drivers; `tools/exit.lua` quits. A match has also
  been reached by typing into the shell. Checked: errors and a runaway loop
  leave the game running; bad addresses are Lua errors; an abandoned line is
  dropped; exit statuses; a second runner, a stale socket and an ordinary
  file at the socket's path. Not checked: that the game receives
  what the game does with `worms.key` (a key was seen to reach its INT 09h
  handler), and that a write to code takes effect under `worms`.
- **`tools/unpack.py`** makes, from the GOG installer, the same 603 files as
  the `game/` the other results were taken with, byte for byte.
- **The tracing tools work**: `WORMS_BREAK`, `WORMS_DUMP`, `WORMS_WATCH`,
  `WORMS_SITES`, and `trapmap.py log` and `sites`.
- **Team select, pixels, same theme** (`SNOW`). Reference against `wormsn`:
  the bottom panel, rows 168-199, is identical; 10,016 pixels differ with the
  vendored runner (10,657 with the runner it replaced), all above row 168,
  where the scenery shows. With the replaced runner, two `wormsn` runs of the same theme
  differ by 11,562 pixels in the same rows, so the scenery varies from run to
  run. By eye the text and logo agree; they have not been compared apart from
  the scenery.

## Byte matching

The counts are in the table at the top. The C covers `0x110010`-`0x1402c9`
but for the two hand-written mixers (*Routines with no C* in `docs/units.md`,
which also has what is known of the translation units). From `0x1402cc` to the
runtime library are 12 more routines of hand-written assembly (inferred), in
`reconstruct/src/gfx.S`: all 12 are byte-identical and are counted as matches,
**as assembly source, not C**: the source dictates the bytes, the routines'
meaning is not documented yet, and three instructions are written as bytes. The
table counts every game function as reconstructed: the two sound mixers and
their two marks are in `reconstruct/src/sound_mixers.S`, likewise as assembly
source. What does not match was reconstructed
from the disassembly, so its behaviour is a reading. 0x112a53 matched with a
wrong prototype.

- **The whole code object, rebuilt** (`uv run python tools/rebuild.py`): every unit is built,
  placed at the address of its first function and its linker fields resolved in that layout
  (functions where their unit puts them, data by `symbols.txt`; the 24 bytes of constants of
  `weapons.c` are found in the original's data by content). Of the code object's 276,743 bytes
  the units make 237,999 (86.0%); 38,525 are the runtime library, not reconstructed, 117 the
  padding between objects, and 102 the game's initial values at the start of `frontend.c`'s
  object (read from the game's files, not kept). No field is unresolved and no units overlap.
  **All 15 units are byte-identical to the original**; no byte of the 237,999 differs.
- **The binary** (`uv run python tools/build_exe.py`): the rebuilt code object is written into
  a copy of the game's LE file, each of its 12,923 address fields from the value the units
  resolved (turned back into the offset within the object it points into), and the whole file is
  compared with `game/BIN/WRMS.EXE`: **493,309 bytes, 0 differ, equal sha256**; the loader's
  flat image of it equals the game's. What is the original's: the DOS stub and LE header, the
  data object (the game's content, not kept), the runtime library, and the fixup table, whose
  locations were checked against the fields the units hold: all those of compiled code agree
  (none only in the table or only in the units); the 52 only in the table are in
  `sound_mixers.S`, which writes the data addresses it uses as constants. The rebuilt file
  has not been run.
- **Types** (`reconstruct/src/worms.h`, `docs/structures.md`): the 0x1b4e-byte
  game state at `0x33706a` is one packed struct. Most meanings are inferred.
- **Compiler:** the matches come from Watcom 10.0a with `-zq -s -5r` and `-ox`
  or `-oax`, by the unit's flag line (`-oax` is the tool's default). Measured on
  the 431 functions of 472fb2a, changing one thing over every unit: `-3r` keeps
  68 of 274 matches, `-4r` loses 5 and gains none, and 10.5 and 10.6 each gain
  5 and lose 15. The sources were tuned on 10.0a with `-5r`.
  One unit is C++ (inferred), the CD audio from `0x13b968`
  (`cd_audio.cpp`, built by `WPP386`): 28 of its 29 functions match, 23 as
  C. No other unit gained a match as C++.
- **3 matches share locals across unrelated values** (plain C, the compiler splits such a local
  into one temporary per value): `0x1365b1` (`a` and `b`, and `d` and `ticks` for a second
  role each), `0x125821` (one `value` for the five award values) and `0x12bc9f` (`tx` and `ty`:
  the probed column and row, then the two differences; `x = tx;` copies, read afterwards).
- **`0x138ecc` (`ai_turn_step`) matches by a reference checked by distance:** its switch's table
  of words is in the unit outside the function, so the judge cannot compare it by name. It
  checks that the field lies at the function's own distance from the table (0x138e14, 0xb8
  before the function) and counts the match only while `0x138d93`, the function before the table, matches. The rebuild resolves the same field in its own layout and
  finds the table's bytes equal to the original's.
- **7 matches use short instruction macros, register pins or products written as shifts and adds, by the user's widening of 2026-12-02:** `0x13ba27` (both products written as the shifts and adds the original shows, by the user's decision of 2026-12-02, with four register pins), `0x116420` (the keyboard interrupt: one ten-instruction macro, `asm_kbd_read`, for its whole port read, by the user's decision of 2026-12-02; its logic stays C), `0x13cd7d` (six instruction-free register pins and nothing else; the user's 'pin the registers' of 2026-12-02), `0x13a900` (13 macro and pin uses in a 266-byte function: the closest to the Rules' limit on a function that is mostly macros; three of them are instruction-free pins, one on the value of `counter++`), `0x13adca`
  (nine kinds of macro, among them two instruction-free register pins, by the user's decision of 2026-12-02: they make 10.0a fold an `or ecx, [mem]`), `0x13cc00`
  with one (`and eax, 0Fh` for the checksum's low nibble, which gives the original's `cmp` order), and `0x1388df`,
  with three single-instruction macros of `asm.h` (`lea ecx, [ebx - 2]`, `lea edi, [edx - 2]`,
  `xor eax, eax`). C gives a `mov` and a `sub` for the first two, and places the `xor` after a
  copy that the next statement makes. A function of five statements and three macros: the
  macros give its instruction order and the C gives the rest.
- **5 matches rely on a jump's offset instead of its distance:** the jump
  lands at the original's offset in the original's function, but code in
  between still has another length, so the distance differs. Each counts only
  while the function it lands in matches (`docs/bytematching.md`):
  `0x12d03b`, `0x12feca`, `0x130989`, `0x133007` and `0x1339da`.
- **5 matches use a form the project allows for it** (`docs/bytematching.md`,
  Rules); no such form shows how the original was written. A comparison
  written negated: `0x126256`, `0x12b335` and `0x13ea65`. `switch` cases each
  with a body of its own though the bodies are the same: `0x11dddb`. A store
  repeated at once: `0x115e1e`.
- **6 matches need a conditional that does nothing,** `(i == 6 ? 6 : i)` in
  `0x12261c`: `0x12261c` itself, and `0x12128d`, `0x122aa6`, `0x1238e2`,
  `0x124127` and `0x124300`, which share its end.
- **1 match writes its sums column-first,** by the user's approval for that function:
  `0x133f4e`, four `SOLID` tests through `SOLID_COLUMN_FIRST` (the operands of the cell's
  address in the order the original's code shows).
- **2 matches need a dead store,** `prev2 = prev;` (once in `0x116d51`, twice in
  `0x117290`), by the user's approval for those two functions: it reads a column
  nothing uses later and gives the original's frame.
- **1 match needs a redundant store,** `found = 0;` in `0x131c49`: `found` is
  already 0 there; the statement gives `count` its register and compiles to
  nothing.
- **12 routines are C with assembly macros** (inferred): the timer, seven of
  the Sound Blaster driver and four of the serial driver. `pushfd; cli`,
  `popfd`, the DSP waits, port writes and a byte rotate are `#pragma aux`
  macros in `reconstruct/src/asm.h`, which the judge's ban on inline assembly
  does not see; the two DSP macros load their status port from the game's
  variable. All 12 now match.
- **15 matches use those macros:** `0x116420`, `0x13a900`, `0x13adca`, `0x13cc00` (with a further macro of the widening, below), `0x116210`, `0x1161e6`, `0x13a0d5`,
  `0x13a138`, `0x13a207`, `0x13a500`, `0x13a594`, `0x13aa9a`, `0x13c8d3`,
  `0x13c926` and `0x13caee`.
- **`volatile` on the original's evidence alone:** the timer interrupt's
  counters and the first key buffer's positions are not shared with an
  interrupt as the rule asks, and are `volatile` by the project's choice
  (`docs/bytematching.md`, Rules). `0x11628d`, `0x11634e`, `0x116379` and
  `0x116485` match by it, and `0x116210` needs it with its macro.
- **3 matches use a `volatile` the user approved:** `0x13d74d` (the same
  pointer form as `0x13d8f9`, under the user's general allowance of 2026-12-02), `0x13d8f9`,
  the pointer to the receive buffer (the network driver reads the fields stored
  through it and does not write them), and `0x13aa0a`, two variables it shares
  with the interrupt handler `0x13a900`, which the accesses found do not show
  as the rule asks.
- **1 match has a test written out, by the user's approval:** `0x133b27`, where
  one `SOLID` test is spelled apart with a cast. Both are there for the bytes.
- **One file is compiled with a stand-in for data we may not include:** the
  object of `frontend.c` starts with 102 bytes of the game's own values.
  `bytematch.py` puts as many placeholder bytes there, checking that they move
  only offsets. Without them `0x12334b` is lost, and 22 more of the file's
  matches would count only by their jumps' offsets.
- **The runtime library** in `WRMS.EXE` is nearest to Watcom 10.0a. With library
  fixup fields masked (their targets are not checked), 10.0a's register
  convention libraries explain 98.1 % of `0x14a28a`-`0x153907`; 10.5 explains
  46.6 % and 10.6 45.5 %, neither any byte 10.0a does not. 733 bytes are
  unexplained, 462 of them at `0x152b78`. The scripts that measured this are
  not in the repository.

## SDL port

`reconstruct/src/sdl/` builds the reconstructed units with gcc over SDL3
(its `README.md`). Checked headless with `WORMS_INPUT`:

- main menu, team select, landscape preview, a match in which the turn clock
  runs and an arrow key moves the worm, in mode 13h and in mode X
  (`gfx_planar_mode` set under gdb);
- *Exit to DOS* ends the program;
- the main menu against `hybrid/wormsn` with `net_seed_or` made to return one
  seed in both: every pixel outside the animated water rows is equal.

Sound, music, films, IPX and serial play are replaced at high level (its
`README.md`). Checked headless:

- sound effects on a match's events, with music off under gdb, and music and
  effects together, from SDL's disk audio driver (not listened to);
- the four intro films and a film between rounds, by screenshot;
- two instances over IPX on loopback: lobby, one seed, a team picked by each,
  and both in the same match;
- two instances over the serial link: lobby, one seed, team select.

Open: a real window, mouse, keyboard and speakers are untried for the new
parts; no whole match, and no network turn passed between machines, has been
played; serial play has not reached a match; two real machines are untried;
where the game reads through a null pointer only the cases met are covered.

## Open

- **No whole-frame pixel match with the reference.** The theme (one of 14)
  and its scenery vary per run; what chooses them has not been read.
- **A real window is untested**: no real display, mouse, keyboard or audio
  device, and nobody has heard the sound.
- **No whole match has been played.** Services that only a later screen asks
  for are still unanswered.
- **What the game does with keys sent from Lua is untested**, and so is the block trace that
  `WORMS_TRACE` prints with a fault.
- **The landscape preview prints `GENERATED LANDSCAPE : <number>`.** It may be
  the seed behind the scenery; not followed up.
- **`wormsn`'s timer signal arrives late at times**: 47 gaps over 50 ms in one
  80 s headless run. Not investigated.
- **What the game passes to EXEC** has not been read.
- Most routines have no name in `tools/trapnames.json`; the guesses there say
  so.

## Known deviations

`hybrid/README.md` lists them. The native build has no breakpoints, watches or
block trace: reproduce under `worms`. Lua has no breakpoints in either.

## Next

1. Play it in a real window: mouse feel, keys, music, effects.
2. Fix what chooses the theme and scenery in both machines, then compare
   whole frames, in a match too.
3. Play a match through to the end and answer what it asks for.

## For the shared instrument

Candidates to move into dos_emulator's Python package:

- `tools/mscdex.py`, an MSCDEX drive from a cue sheet;
- `tools/sb16.py`, the SB16 DMA commands, and the reload of the 8237's current
  registers, which belongs in its `sb.py`;
- INT 33h reading only CX and DX under a flat machine (`tools/run.py`).

## Found in Destruction Derby's runner

Its own copy of the runner, read from its code; nothing there was changed.
The vendored runner has the fixes.

- `backend_native.c` patches the instruction that ends a `cli` section before
  it has run. Here that skipped a `popfd` and crashed.
- Its Unicorn build writes the environment's selector into the PSP before
  `backend_init` assigns it. Its native build writes it again itself.
- Its scratch-copy handling of several-plane VGA writes loses a store of the
  value already in the copy.
