# Worms, natively hosted

The DOS version of Worms (Team17, 1995) run on a modern machine: the game's
own code, straight out of `WRMS.EXE`, with the C runner from
[dos_emulator](../third_party/dos_emulator/runner/README.md) as the machine
around it - the DOS and DPMI services DOS/4GW gave it, the VGA, the timer,
the keyboard, the mouse driver, the CD-ROM drive and its audio, and a Sound
Blaster 16.

This directory is what is particular to Worms: `game.c` (the executable, its
environment, the sound card, the disc) and a makefile.

## Building and running

    make            # both builds
    make wormsn     # just the game; does not need Unicorn
    ./wormsn        # the game on the host CPU, no emulator linked
    ./worms         # the same, with Unicorn executing the game's code

It needs, all as 32-bit: SDL3, libvorbisfile (with libvorbis and libogg), the
vorbis headers, and for `worms`, Unicorn. Linux on x86 only.

Run it from this directory. It needs your own copy of the game in `../game`,
or `$WORMS_DIR`; the top-level `README.md` says how to make it.

**The mouse:** click in the window to give it to the game; Ctrl+Alt takes it
back. Keys are the game's own. Closing the window quits, as does the game's
own *Exit to DOS*.

## Developer switches and Lua

Environment variables, `WORMS_` and the names in the
[runner's manual](../third_party/dos_emulator/runner/README.md), which also
has Lua and the tools.

    WORMS_SCRIPT=../tools/match.lua ./wormsn      # a script
    WORMS_LUA=../out/lua.sock ./wormsn            # a shell

and for the shell, from the repository's root:

    python3 third_party/dos_emulator/runner/tools/luash.py out/lua.sock

In Lua the table is `worms` (and `game`); `worms.help()` lists the calls.

**The runner writes the files the game writes**, into the game directory. Set
`WORMS_READONLY=1` for a scripted run.

## How it is known to be right

The reference is a Python emulator, in `../tools`, that runs the unmodified
`WRMS.EXE`. `../STATUS.md` lists what was checked, with what, and what was
not: all of it with scripted or typed input, none in a real window. On team
select under one landscape theme, `wormsn`'s bottom panel is identical to the
reference's; the scenery above it varies from run to run, so whole frames are
not yet compared.

## Where it deviates from the original, on purpose

The runner's own are in its manual. For this game:

- **No films.** The game's attempts to start another program are refused and
  it carries on.
- **No network or serial play.**

## Licences

The game is Team17's. Nothing of it is here: the runner reads the player's own
copy at start-up. This directory and the vendored runner are GPL-2.0-or-later; Lua is MIT.
