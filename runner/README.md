# Worms, natively hosted

The DOS version of Worms (Team17, 1995) run on a modern machine: the game's
own code, straight out of `WRMS.EXE`, with this program as the machine around
it - the DOS and DPMI services DOS/4GW gave it, the VGA, the timer, the
keyboard, the mouse driver, the CD-ROM drive and its audio, and a Sound
Blaster 16.

## Building and running

    make            # both builds
    ./wormsn        # the game on the host CPU, no emulator linked
    ./worms         # the same, with Unicorn executing the game's code

It is a 32-bit program on purpose - a pointer the game holds is a pointer
here. Lua is built from `../third_party/lua`. It needs, all as 32-bit: SDL3, libvorbisfile (with libvorbis and
libogg), and for `worms` only, Unicorn. The vorbis headers are needed; the
libraries are linked by their versioned names. The Makefile uses
`/usr/bin/gcc` and `/usr/bin/ld` when they exist, whatever `CC` and `PATH`
say (`make CC=...` overrides). Linux on x86 only: `wormsn` relies on
`modify_ldt`, `memfd_create` and signals.

Run it from this directory. It needs your own copy of the game in `../game`,
or `$WORMS_DIR`: `BIN/WRMS.EXE`, `DATA/`, `WORMS.CFG`, the disc's cue sheet
`WORMS.DAT` with the files it names, and the data track's files in `cd/`. The
repository's top-level `README.md` says how to make it.

**The mouse:** click in the window to give it to the game; Ctrl+Alt takes it
back. Keys are the game's own. Closing the window quits, as does the game's
own *Exit to DOS*.

## How it is known to be right

The reference is a Python emulator, in `../tools`, that runs the
unmodified `WRMS.EXE`. What has been checked, all with scripted input:

- the reference and both builds go from start through the main menu and team
  select into a match;
- both builds do the same through SDL with its dummy video and audio drivers,
  the audio device clocking the sound card;
- both quit through the game's *Exit to DOS*;
- by eye, their screens match the reference's; on team select under one
  landscape theme, `wormsn`'s bottom panel is identical to the reference's.
  The scenery above it varies from run to run, so whole frames are not yet
  compared.

**Not yet checked:** a real window on a display, a real mouse and keyboard,
the sound by ear, a whole match, and keys sent from Lua.

## Where it deviates from the original, on purpose

- **No films.** The game's attempts to start another program are refused and
  it carries on.
- **No network or serial play.**
- **Files the game writes are written**, into the game directory. The disc,
  D:, is read only.
- **Timing** is the wall clock: the timer interrupt at the rate the game
  programs, the retrace bit at 70 Hz. No CPU speed is modelled.
- **The CD's play position follows the wall clock**, not the samples heard.
- **The sound card waits for its handler** for up to 4 ms after each block,
  because the audio device asks for more than one block at a time.
- **The mouse** moves one game pixel for each screen pixel of the window.

## Developer switches

Environment variables; there is no command line.

| variable | effect |
| --- | --- |
| `WORMS_HEADLESS=1` | no window, no audio device |
| `WORMS_STOP=SECONDS` | stop after that long and print the report |
| `WORMS_SCRIPT=file.lua` | run a Lua script against the game |
| `WORMS_LUA=path` | serve a Lua shell on a Unix socket at `path` |
| `WORMS_WAV=file` | every byte the sound card plays, raw 8-bit stereo |
| `WORMS_VERBOSE=1` | log file and sound traffic |
| `WORMS_BREAK=addr,...` | `worms`: registers and stack on reaching an address |
| `WORMS_WATCH=lo:hi` | `worms`: report writes to a range of guest memory |
| `WORMS_DUMP=addr:lo:hi:file` | `worms`: write memory the first time an address is reached |
| `WORMS_TRACE=N` | `worms`: keep the last N basic blocks, printed with a fault |
| `WORMS_SITES=file` | `wormsn`: count every trap by instruction |
| `WORMS_IFTRACE=1` | `wormsn`: report each instruction patched for the interrupt flag |
| `WORMS_CRTC=1` | log CRTC register writes |

`../tools/trapmap.py` turns the reports' addresses into routines and a
backtrace.

## Lua

    WORMS_SCRIPT=../tools/match.lua ./wormsn      # a script
    WORMS_LUA=../out/lua.sock ./wormsn            # a shell, and then:
    python3 ../tools/luash.py ../out/lua.sock     # or: nc -U ../out/lua.sock

Both work in both builds, together or alone, with a window or headless. The
shell echoes an expression's value and asks for the rest of an unfinished
statement. `worms.help()` lists the calls: waiting for time, a condition or a
file the game opens; the mouse and keys; screenshots and pixels; guest
memory.

    > worms.click()                      -- the left button, held 0.6 s
    > worms.shot("../out/now.ppm")
    > string.format("%08x", worms.peek32(0x13a900))
    0f061e60

- A script or a shell line runs on the main loop and has to let it go: after
  2 s without `worms.wait` it is stopped with an error. Under `worms` the
  game stands still while Lua runs; under `wormsn` it runs on, so memory
  read in several calls can change between them.
- Paths are relative to the runner's working directory.
- When a script ends the game carries on. `worms.quit(n)` ends the run with
  status `n`. A run whose script failed, or had not finished, exits with 1.
- Lua can do anything you can. The socket is readable and writable by its
  owner only, and there is no network listener. One client at a time; a
  client that leaves takes its running line with it.
- There are no breakpoints from Lua.

## Licences

The game is Team17's. Nothing of it is in this directory: the runner reads
the player's own copy at start-up. The runner itself is the reconstruction
project's and is GPL-2.0; Lua (`../third_party/lua`) is MIT. Each file names what DOS/4GW, BIOS or hardware
service it stands in for.
