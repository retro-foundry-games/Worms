# Status

*Last updated 2026-11-29.*

Reconstruction of **Worms** (Team17, 1995) from `game/BIN/WRMS.EXE`, as a
hybrid native runner.

**Which world this is in:** compiled Watcom C/C++32 under DOS/4GW
(`docs/executable.md`). The game's code is not transcribed: it runs as it is,
and only the IO is ours.

**The instrument:** `dos_emulator` at 41a61ba. Most results here were taken
with uncommitted changes in its working tree (`__init__.py`, `emulator.py`,
`flat.py`, and an untracked `pmw1.py`) that are not this project's. The
reference has also been taken into a match on the commit alone.

## Done - and what was checked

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
  `worms.key`, and that a write to code takes effect under `worms`.
- **`tools/unpack.py`** makes, from the GOG installer, the same 603 files as
  the `game/` the other results were taken with, byte for byte.
- **The tracing tools work**: `WORMS_BREAK`, `WORMS_DUMP`, `WORMS_WATCH`,
  `WORMS_SITES`, and `tools/trapmap.py log` and `sites`.
- **Team select, pixels, same theme** (`SNOW`). Reference against `wormsn`:
  the bottom panel, rows 168-199, is identical; 10,657 pixels differ, all in
  rows 19-167, where the scenery shows. Two `wormsn` runs of the same theme
  differ by 11,562 pixels in the same rows, so the scenery varies from run to
  run. By eye the text and logo agree; they have not been compared apart from
  the scenery.

## Open

- **No whole-frame pixel match with the reference.** The theme (one of 14)
  and its scenery vary per run; what chooses them has not been read.
- **A real window is untested**: no real display, mouse, keyboard or audio
  device, and nobody has heard the sound.
- **No whole match has been played.** Services that only a later screen asks
  for are still unanswered.
- **Keys sent from Lua are untested**, and so is the block trace that
  `WORMS_TRACE` prints with a fault.
- **The landscape preview prints `GENERATED LANDSCAPE : <number>`.** It may be
  the seed behind the scenery; not followed up.
- **`wormsn`'s timer signal arrives late at times**: 47 gaps over 50 ms in one
  80 s headless run. Not investigated.
- **What the game passes to EXEC** has not been read.
- Most routine names in `tools/trapmap.py` are `sub_xxxxxx`; the guesses say
  so.

## Known deviations

`runner/README.md` lists them. The native build has no breakpoints, watches or
block trace: reproduce under `worms`. Lua has no breakpoints in either.

## Next

1. Play it in a real window: mouse feel, keys, music, effects.
2. Fix what chooses the theme and scenery in both machines, then compare
   whole frames, in a match too.
3. Play a match through to the end and answer what it asks for.

## For the shared instrument

Nothing in `../../dos_emulator` was changed. Candidates to move there:

- `tools/mscdex.py`, an MSCDEX drive from a cue sheet;
- `tools/sb16.py`, the SB16 DMA commands, and the reload of the 8237's current
  registers, which belongs in its `sb.py`;
- INT 33h reading only CX and DX under a flat machine (`tools/run.py`).

## Found in Destruction Derby's runner

Read from the code this one was copied from; not changed or reproduced there.

- `backend_native.c` patches the instruction that ends a `cli` section before
  it has run. Here that skipped a `popfd` and crashed.
- `main.c` builds the PSP before `backend_init` assigns the environment's
  selector. Here that made every `getenv` fail.
- Its scratch-copy handling of several-plane VGA writes loses a store of the
  value already in the copy.
