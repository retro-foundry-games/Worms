# Working on this reconstruction

Worms (Team17, 1995, DOS), reverse engineered from `game/BIN/WRMS.EXE` - a
Watcom C/C++32 program under DOS/4GW - and rebuilt as a **hybrid native
runner**: the original's code runs as x86 in a 32-bit host process, and only
what talked to DOS, DPMI and the hardware is replaced with C.

Two artefacts check each other: the **emulator** running the original binary
is the *reference* that defines what "correct" means, and the **runner** is
the deliverable. Neither is trusted alone.

## The shape of this port

The game is 32-bit flat-model code for the CPU the host has, so its logic is
not transcribed: mapped at the addresses the loader gave it, it *is* a program
for this CPU. The IO layer is the whole of what gets written. The method is
Destruction Derby's (`../DestructionDerby`), in three stages:

1. **The Python emulator** - `dos_emulator`'s `FlatMachine` plus
   `WormsMachine` in `tools/run.py`. A new service shows up as `[unhandled]`
   in either machine (`WORMS_STRICT=1` stops the runner at the first): read
   the routine that asked, answer it.
2. **`hybrid/worms`** - the IO layer in C, the CPU under Unicorn. The
   debuggable build.
3. **`hybrid/wormsn`** - the same IO layer, the CPU the host's. `int` and port
   instructions fault into it and interrupts are signals.

The C runner is dos_emulator's, vendored in `third_party/dos_emulator`.

`reconstruct/src/sdl/` is the port of the reconstructed units themselves: gcc
builds them over an SDL3 IO layer (its `README.md`). The units are not edited
for it: what differs from Watcom or DOS is answered in that directory. It
replaces drivers at high level (sound, CD, films, IPX, serial), never by
emulating their hardware; only there is FFmpeg linked.
`tools/bytematch.py` does not read it.

## Addresses

LE objects load at their LE base **plus 0x100000**: code at 0x110000, data at
0x160000, stack top 0x381200. Every address in the project is that linear
address (`docs/executable.md`). Every tool reaches the emulator through
`tools/worms.py`.

## Conventions for the C that is ours

- **`stdint` types.** A register keeps its width.
- **SDL3 for the window, input and sound. Always.** Never a platform library.
- Hex for addresses, decimal for quantities.
- Comments state the constraint and nothing else.
- Our work is GPL-2.0-or-later, tools and reconstructions alike (`README.md`
  says so). It does not cover Team17's game. No licence header on anything
  derived from the binary.
- The runner has no command line. Developer switches are `WORMS_*` variables.
- Scripted and interactive control of the runner is Lua.
- Third-party sources are vendored in `third_party/` at the repository's
  root, unmodified.
- `develop` holds everything; `master` is to be a `git subtree` of
  `reconstruct/`. It has not been published yet.
- The Python machine and the runner must answer a service the same way. A
  divergence is a bug in one; the caller's code settles which.

## The runner

`hybrid/run.c` and `hybrid/Makefile` are this project's. Everything else is
`third_party/dos_emulator/runner` (its `README.md`).

- **Never edit the vendored files.** A missing service or hook goes into
  dos_emulator (`../../dos_emulator`), is committed there and vendored again
  (`third_party/dos_emulator/README.md`).
- Nothing about Worms goes into dos_emulator: it belongs in `run.c`.
- No routine in the runner is a transcription of one in the binary.

## The tools

| tool | what for |
| --- | --- |
| `tools/unpack.py INSTALLER` | make `game/` from GOG's installer |
| `tools/worms.py` | paths and constants; builds the flat image `out/WRMS.img` |
| `tools/disasm.py ADDR` | 32-bit disassembly with strings |
| `third_party/.../tools/codemap.py` | `--exe game/BIN/WRMS.EXE`: recursive descent; `--ints`, `--json out/codemap.json` |
| `tools/run.py` | the reference; `--control-socket out/ctl.sock` to drive it |
| `tools/wcc.py [-I DIR] FLAGS SRC.c -fo=OBJ` | compile with Watcom 10.0a (`--version 10.5`, `10.6`) through `tools/pe_run`; needs `~/git/compilers` and a built `~/git/win32_layer` |
| `tools/kuna.sh ADDR` | decompile one function with kuna (the code object as a raw image) |
| `tools/bytematch.py [UNIT] --diff` | compile reconstructed units (`.c`, `.cpp`, and `.S` assembled with GNU as) and compare each function with the binary |
| `tools/matchq.py add\|worker\|status\|stop` | the queue for the one Kimi byte matcher |
| `tools/rebuild.py [--pinned] [--write]` | rebuild the whole code object from `reconstruct/src` (linker fields resolved in this run's layout) and compare it with the original byte for byte |
| `tools/build_exe.py` | write the rebuilt code object into a copy of the game's LE file and compare the whole file with `WRMS.EXE` |
| `tools/omf.py` | Watcom's object files, for `bytematch.py` |
| `tools/mscdex.py`, `tools/sb16.py` | what the reference adds to `dos_emulator` |
| `tools/ref.sh LOG SHOTS EVERY` | a headless reference run with screenshots |
| `tools/drive.py SOCK cmd...` | the reference's control-socket client |
| `third_party/.../tools/luash.py SOCK` | the client for the runner's Lua shell |
| `tools/match.lua`, `tools/exit.lua` | `WORMS_SCRIPT`: into a match; out through *Exit to DOS* |
| `tools/look.sh cmd...` | send commands, then capture `out/snaps/now.png` |
| `tools/match.sh` | take a reference on the main menu into a match |
| `third_party/.../tools/trapmap.py` | `--exe ... --map out/codemap.json --names tools/trapnames.json`, then `log`, `sites` or `at` |
| `third_party/.../tools/compare_frames.py REF RUN` | pixel comparison, with a difference image |
| `tools/trapnames.json` | this project's routine names, and the interrupt handlers |
| `tools/sheet.py OUT IN...` | a contact sheet |
| `tools/scrn.py` | a SCRN dump to PNG |

The control socket's path is relative: a long absolute one is too long for
AF_UNIX. Its `screen` command returns black in Mode X; use `snap`.

## Tracing a fault to its function

Reproduce it under `hybrid/worms`, then give the log to `trapmap.py log`.
`WORMS_TRACE`, `WORMS_BREAK`, `WORMS_WATCH` and `WORMS_DUMP` are `worms`
only. `wormsn` prints registers, stack and the last interrupts delivered,
which the same tool reads.

## Reconstruction

`docs/bytematching.md` has the rules and what is known about the compiler. The
runtime linked into `WRMS.EXE` is nearest to Watcom 10.0a's `CLIB3R.LIB`
(98.1 % of the runtime block, against 46.6 % for 10.5, library fixups masked).

- **Structs and globals are typed** (`docs/bytematching.md`, *Types*): one
  declaration each in `reconstruct/src/worms.h`, layouts asserted.
- **A decompiler writes, a matcher matches, a third party commits.** One agent
  reconstructs with kuna and queues each batch (`tools/matchq.py add UNIT`);
  one Kimi matcher takes the queue; its changes are verified and then committed
  by whoever runs them. The matcher never commits.
- **A queued unit is the matcher's** until its job is done. Each batch is a new
  unit file.
- **Both agents have a quota** on their context: 400k tokens soft (finish what
  is in hand, hand over to a fresh session), 600k hard (stop).
- What kuna got wrong or made slow goes in `docs/kuna-improvements.md`, with
  the address that shows it.
- `bytematch.py`'s `MATCH` is the only evidence of a match. Neither agent's
  report is. It shows the bytes, not that the names or types are right.

## Traps this project has already hit

- **An 8237 loads current with base.** The game repoints its DMA channel on
  every block without restarting the DSP.
- **The VGA registers must read back as the BIOS left them**; the game
  unchains by read-modify-write.
- **The reference's INT 33h read whole ECX and EDX** under a flat machine.
- **Two captures of one screen may differ by landscape theme**, palette
  entries of the bottom panel included. Check which `coltab1` each loaded.
- **Another compiler or `ld` first in `PATH`** builds a binary that cannot
  load the system's 32-bit libraries.
- **zsh does not split `$cmd` into words.**
