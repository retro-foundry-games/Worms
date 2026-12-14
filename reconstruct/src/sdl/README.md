# The SDL port

The reconstructed units, built by gcc for 32-bit x86 and linked with an IO
layer over SDL3 in place of DOS, DPMI and the hardware. The units are compiled
as they are.

```sh
make
WORMS_DIR=/path/to/game ./worms
```

It needs gcc with 32-bit support, SDL3 as a 32-bit library and Python 3.
`WORMS_DIR` is the DOS game's drive C:, with the disc's files in its `cd/`
(default: `game`). Click in the window to give the game the mouse; Ctrl+Alt
takes it back. The game writes its settings into its directory.

## How it works

| part | what |
| --- | --- |
| data | the two objects of the player's `WRMS.EXE`, mapped at their LE base plus 0x100000 with the fixups applied; `gen.py` gives each data name of `../../symbols.txt` its address |
| pointers to functions | a fixup to a function built here gets that function |
| `.S` units | assembled as they are; the text is made writable because they store into their own instructions; `asm.c` passes arguments in registers |
| `asm.h`'s steps | C in `asm.c` |
| video | `video.c`: mode 13h as memory at 0xa0000, the DAC, mode X as four planes with its three copy routines in C |
| interrupts | `input.c`, `main.c`: the game runs on its own thread, its timer and keyboard handlers on the window's |
| DOS and the runtime | `dos.c`: paths, directory search, INT 10h, 31h and 33h, ports; the C library is the host's |

## Developer switches

| variable | effect |
| --- | --- |
| `WORMS_HEADLESS` | no window |
| `WORMS_STOP=SECONDS` | run that long |
| `WORMS_SHOT=FILE` | a PPM of the last frame, written on stopping |
| `WORMS_READONLY` | what the game writes is thrown away |
| `WORMS_INPUT=FILE` | lines of `SECONDS COMMAND` in time order: `pos X Y`, `click`, `key SCANCODE`, `shot FILE` |

## Not ported

Sound effects, music, the films, and the serial and network game.
