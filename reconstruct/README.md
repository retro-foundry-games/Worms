# Worms, reconstructed

C, and one file of C++, for functions of `WRMS.EXE` from Team17's Worms (1995,
DOS), written to compile with Watcom C/C++32 10.0a to the original's bytes,
and two files of assembly. `src/sdl/` builds them with gcc into a game that
runs over SDL3, from the player's own copy ([src/sdl/README.md](src/sdl/README.md)).

- `src/`: functions in address order, each under the linear address it has when
  the executable is loaded (LE base plus 0x100000). Each file is one object
  of the original, named after its first function's address; where the
  bytes do not show a boundary's place, its head comment says so.
- `include/`: what Watcom 10.0a lacks.
- `symbols.txt`: names and their addresses.

How it is checked, byte by byte against the player's own copy, is in the
`develop` branch of the repository.

## Licence

GNU General Public License, version 2 or (at your option) any later version
(SPDX: `GPL-2.0-or-later`); see [LICENSE](LICENSE). It comes with no warranty.
It does not cover Worms: the game belongs to Team17 or whoever holds their
rights, none of it is here, and this licence grants no rights to it. It covers
what this project has the right to license.
