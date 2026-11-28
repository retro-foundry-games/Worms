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
   `WormsMachine` in `tools/run.py`. Services are discovered here: run, stop
   at the first unhandled thing, read the routine that asked, answer it.
2. **`runner/worms`** - the IO layer in C, the CPU under Unicorn. The
   debuggable build.
3. **`runner/wormsn`** - the same IO layer, the CPU the host's. `int` and port
   instructions fault into it and interrupts are signals.

## Addresses

LE objects load at their LE base **plus 0x100000**: code at 0x110000, data at
0x160000, stack top 0x381200. Every address in the project is that linear
address (`docs/executable.md`). Every tool reaches the emulator through
`tools/worms.py`.

## Conventions for the C that is ours

- **`stdint` types.** A register keeps its width.
- **SDL3 for the window, input and sound. Always.** Never a platform library.
- **One way out, in the IO layer**: SIGINT, SIGTERM and SIGHUP `_exit` at once.
- Hex for addresses, decimal for quantities.
- Anything standing in for a DOS, DPMI, BIOS or hardware service names the
  interrupt and function or the port in its comment, and where the guest
  asked for it.
- Comments state the constraint and nothing else.
- No licence header on anything derived from the binary. The guest code is
  Team17's; our tooling is GPL-2.0.
- The runner has no command line. Developer switches are `WORMS_*` variables
  (`runner/README.md`).
- Scripted and interactive control of the runner is Lua (`runner/script.c`).
- Third-party sources are vendored in `third_party/` at the repository's
  root, unmodified.
- No routine in `runner/` is a transcription of one in the binary.
- `develop` holds everything; `master` is to be a `git subtree` of
  `reconstruct/`, which does not exist yet.
- The Python machine and the runner must answer a service the same way. A
  divergence is a bug in one, and the Python one is the reference.

## The runner

| file | what |
| --- | --- |
| `guest.h` | the memory layout and what a backend provides |
| `le.c` | loads the executable; keep it agreeing with `dos_emulator.le.LE` |
| `dos.c` `dpmi.c` `bios.c` | INT 21h, INT 31h, INT 10h/16h/33h |
| `cd.c` | MSCDEX and the audio tracks; keep it agreeing with `tools/mscdex.py` |
| `vga.c` `hw.c` `sb.c` | the VGA; PIC, PIT, keyboard, mouse; the SB16 |
| `backend_uc.c` `backend_native.c` | the CPU, twice |
| `sdl.c` `main.c` | the host side; the entry point |
| `script.c` | Lua: scripts, and the shell on a socket |

### The native backend

- **Faults are the boundary.** `int`, `in`, `out`, `cli`, `sti` and `hlt`
  raise SIGSEGV; the handler decodes at EIP, serves it and resumes past it.
- **Interrupts are a signal on the guest thread**, which must unblock it: the
  main thread blocks SIGALRM, and a new thread inherits the mask.
- **The interrupt flag is a model**, `g_if`: ring 3 ignores IF in `popfd` and
  `iretd`. A `cli` section is single-stepped once; the instruction that ends
  it is patched to `int3` **after it has run**. Everything that resumes a
  stepped section - a step, an emulated instruction, a patched one - looks at
  the next instruction.
- **Deliver only into the guest's context** (`is_guest_ctx`).
- **Descriptors are LDT entries**; the process's own CS and DS are the flat
  selectors, so `SEL_CODE` and friends are variables the backend sets.
- **VGA planes are views of one memory file**, remapped at A000 by the map
  mask. With several planes or none selected the window is inaccessible and
  each store is decoded.
- Handlers are compiled without the stack protector.

### The sound card

The audio device's callback is the card's clock (`sb_audio_driven`); with no
device, `sb_clock` follows the wall clock. Either way the card stops after a
block that raised the IRQ, and does not run on until the guest's handler has
acknowledged it or, from the audio thread, 4 ms have passed.

## The tools

| tool | what for |
| --- | --- |
| `tools/unpack.py INSTALLER` | make `game/` from GOG's installer |
| `tools/worms.py` | paths and constants; builds the flat image `out/WRMS.img` |
| `tools/disasm.py ADDR` | 32-bit disassembly with strings |
| `tools/codemap.py` | recursive descent; `--ints`, `--json out/codemap.json` |
| `tools/run.py` | the reference; `--control-socket out/ctl.sock` to drive it |
| `tools/mscdex.py`, `tools/sb16.py` | what the reference adds to `dos_emulator` |
| `tools/ref.sh LOG SHOTS EVERY` | a headless reference run with screenshots |
| `tools/drive.py SOCK cmd...` | the reference's control-socket client |
| `tools/luash.py SOCK` | the client for the runner's Lua shell |
| `tools/match.lua`, `tools/exit.lua` | `WORMS_SCRIPT`: into a match; out through *Exit to DOS* |
| `tools/look.sh cmd...` | send commands, then capture `out/snaps/now.png` |
| `tools/match.sh` | take a reference on the main menu into a match |
| `tools/trapmap.py` | `log`, `sites` or `at`: addresses to routines, reports to backtraces |
| `tools/compare_frames.py REF RUN` | pixel comparison, with a difference image |
| `tools/sheet.py OUT IN...` | a contact sheet |
| `tools/scrn.py` | a SCRN dump to PNG |

The control socket's path is relative: a long absolute one is too long for
AF_UNIX. Its `screen` command returns black in Mode X; use `snap`.

## Tracing a fault to its function

Reproduce it under `runner/worms`, then
`uv run python tools/trapmap.py log out/the.log`. `WORMS_TRACE`,
`WORMS_BREAK`, `WORMS_WATCH` and `WORMS_DUMP` are `worms` only. `wormsn`
prints registers, stack and the last interrupts delivered, which the same tool
reads.

## Traps this project has already hit

- **The PSP names the environment by selector**, and the backend chooses the
  selectors: build the PSP after `backend_init`. Built before, every `getenv`
  failed, and the only sign was a game with no sound.
- **Patching the next instruction while stepping to it** means it never runs.
  A skipped `popfd` left the stack 4 bytes out and `ret` went to 0x20.
- **A multi-plane write cannot be recovered from a copy.** Writing the value
  already in the copy is invisible.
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
