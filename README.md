# Worms, reconstructed

The DOS version of Worms (Team17, 1995), from `BIN/WRMS.EXE`, as a native
runner: the game's own code executes on the host CPU, and only what talked to
DOS, DPMI and the hardware is replaced with C. See [hybrid/README.md](hybrid/README.md)
to build, play and script it, [STATUS.md](STATUS.md) for where the work stands and
[CLAUDE.md](CLAUDE.md) for how it is done.

`third_party/` holds vendored sources: dos_emulator's C runner, and Lua, which
it is built with.

## Getting started

The game is not in this repository: you need your own copy. These steps are
for Linux on x86.

**1. Install what is needed.** On Fedora (these are the packages that provide
what the build uses here; the line has not been tried on a clean system):

```sh
sudo dnf install gcc make innoextract python3 \
    glibc-devel.i686 libgcc.i686 SDL3-devel.i686 unicorn-devel.i686 \
    libvorbis.i686 libogg.i686 libvorbis-devel
```

**2. Fetch the installer from GOG.** Buy or own *Worms United* on
[GOG](https://www.gog.com). Sign in on the website, open your library, choose
Worms United, and download the **offline backup installer** for Windows (not
through GOG Galaxy). It is named like `setup_worms_united_1.0_(28045).exe`.
You do not need to run it, or Wine.

**3. Put it in the repository's root** (git ignores it there) **and unpack
it:**

```sh
python3 tools/unpack.py
```

Or leave it where it is and name it:
`python3 tools/unpack.py ~/Downloads/'setup_worms_united_1.0_(28045).exe'`.
This makes `game/`, the DOS game's drive C:, with the disc's files in
`game/cd/`, drive D:. It checks that `BIN/WRMS.EXE` is the build this project
is for (SHA-256 `ecac1ea4...eb58a54`) and never writes over an existing
`game/`. The installer is not needed afterwards.

**4. Build and play:**

```sh
cd hybrid
make
./wormsn
```

Click in the window to give the game the mouse; Ctrl+Alt takes it back.
[hybrid/README.md](hybrid/README.md) has the rest. `make wormsn` builds just
the game, without needing Unicorn.

## The reference emulator

Only needed to work on the reconstruction. It uses
[dos_emulator](https://github.com/borancar/dos_emulator), checked out two
levels up from this repository's root (`../../dos_emulator`), with
[uv](https://docs.astral.sh/uv/):

```sh
git clone git@github.com:borancar/dos_emulator.git ../../dos_emulator
uv sync
uv run python tools/run.py    # the unmodified game under the emulator
```

## Licence

Our work here, the tools and the reconstructed code alike, is free software:
you can redistribute it and/or modify it under the terms of the GNU General
Public License, **version 2 or (at your option) any later version**
(SPDX: `GPL-2.0-or-later`). See [LICENSE](LICENSE). It comes with no warranty.

What that does not cover:

- **Worms itself** is Team17's. None of the game is in this repository, and
  this licence grants no rights to it.
- **`third_party/`** keeps its own terms: Lua is MIT, and dos_emulator's runner
  is `GPL-2.0-or-later`.

