# The SDL port

The reconstructed units, built by gcc for 32-bit x86 and linked with an IO
layer over SDL3 in place of DOS, DPMI and the hardware. The units are compiled
as they are; what was a driver is replaced whole.

```sh
make
WORMS_DIR=/path/to/game ./worms
```

It needs gcc with 32-bit support, Python 3, and SDL3 and libvorbisfile as
32-bit libraries. The films need FFmpeg's (`ffmpeg-devel.i686` on Fedora);
built without them, they are skipped.
`WORMS_DIR` is the DOS game's drive C:, with the disc's files in its `cd/`
(default: `game`). Click in the window to give the game the mouse; Ctrl+Alt
takes it back. The game writes its settings into its directory. It starts with
the four films `WORMS.BAT` played; a key or a click ends one.

## Network and serial play

Every machine needs its own copy of the game. The lobby prints to the
terminal; the window waits.

```sh
NETINFO=1 ./worms                       # IPX: everyone on one network

WORMS_SERIAL=listen ./worms             # serial: one end,
WORMS_SERIAL=192.168.1.2 ./worms        # and the other, naming it
```

`NETINFO` is the game's own setting (`MULTI.BAT`): `-Wn` seconds to wait for
players, `-Sn` the socket in hex, which is also the UDP port, `-Cfile` a
shared configuration file. IPX goes by UDP broadcast, to
`WORMS_BROADCAST` (default 255.255.255.255). The serial link is TCP, port
23213 unless `:PORT` follows. Both speak only to this port, not to the DOS
game, and trust what the other end sends.

## How it works

| part | what |
| --- | --- |
| data | the two objects of the player's `WRMS.EXE`, mapped at their LE base plus 0x100000 with the fixups applied; `gen.py` gives each data name of `../../symbols.txt` its address |
| pointers to functions | a fixup to a function built here gets that function |
| `.S` units | assembled as they are; the text is made writable because they store into their own instructions; `asm.c` passes arguments in registers |
| `asm.h`'s steps | C in `asm.c` |
| video | `video.c`: mode 13h as memory at 0xa0000, the DAC, mode X as four planes with its three copy routines in C |
| interrupts | `input.c`, `main.c`: the game runs on its own thread, its timer and keyboard handlers on the window's |
| sound | `sound.c` in place of `../sound.c`: the eight voices mixed by SDL from the same sample banks |
| music | `cd.c` in place of `../cd_audio.cpp`: the tracks `WORMS.DAT` names |
| films | `film.c` in place of the disc's `PLAY.EXE`, decoding with FFmpeg |
| network, serial | `net.c` in place of the IPX and COM port functions of `../network.c`; the lobby and the game above them are the unit's |
| DOS and the runtime | `dos.c`: paths, directory search, INT 10h, 31h and 33h, ports; the C library is the host's |

## Developer switches

| variable | effect |
| --- | --- |
| `WORMS_HEADLESS` | no window |
| `WORMS_STOP=SECONDS` | run that long |
| `WORMS_SHOT=FILE` | a PPM of the last frame, written on stopping |
| `WORMS_READONLY` | what the game writes is thrown away |
| `WORMS_NOINTRO` | no films at the start |
| `WORMS_INPUT=FILE` | lines of `SECONDS COMMAND` in time order: `pos X Y`, `click`, `key SCANCODE`, `shot FILE` |

In a network game the mouse travels as one byte a frame and the machines'
movements add, so a `WORMS_INPUT` script moves in steps of at most 127 and on
one machine at a time.

## Not ported

The UltraSound, the modem's dialling, and calling another program besides the
film player.
