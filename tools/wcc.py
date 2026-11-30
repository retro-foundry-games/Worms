#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-2.0-or-later
"""Compile C with a Watcom wcc386, or a .cpp file with its WPP386, run on Linux
by tools/pe_run (no Wine).
Adapted from rayman_recon's tools/wcc.py.

    python3 tools/wcc.py [--version 10.0a] [-I DIR]... FLAGS... SRC.c -fo=OUT.obj

FLAGS go to wcc386 as they are: no set of them is established for WRMS.EXE.
The compilers are in $WORMS_COMPILERS (~/git/compilers) and win32_layer, which
pe_run is built against, in $WIN32_LAYER (~/git/win32_layer).
"""
import hashlib
import os
import subprocess
import sys
import tempfile
from pathlib import Path

REPO = Path(__file__).resolve().parent.parent
COMPILERS = Path(os.environ.get("WORMS_COMPILERS", "~/git/compilers")).expanduser()
LAYER = Path(os.environ.get("WIN32_LAYER", "~/git/win32_layer")).expanduser()
PE_RUN = REPO / "out" / "pe_run" / "pe_run"
TMP = REPO / "out" / "tmp"

# The runtime linked into WRMS.EXE is nearest to this release's CLIB3R.LIB.
DEFAULT = "10.0a"
# version: (directory, sha256 of the files that say which compiler it is)
INSTALLS = {
    "10.0a": ("watcom-10.0a", {
        "BINNT/WCC386.EXE":
            "8fee7d6ab3f2c06a0a874135e3898386898679e7dd53993fcc508e296364767d",
        "BINB/WCC386.EXE":
            "c3666de94f6fa6800f452dae8acf45505ecdb62f0ade2cc27cc86c2d9e8e2b6b",
        "LIB386/DOS/CLIB3R.LIB":
            "ea6f73080f9ea18825258369989f6e1d0b7abc7c3df05e4bb8f17a31a5cbdee8",
    }),
    "10.5": ("watcom-10.5-pck", {
        "BINNT/WCC386.EXE":
            "115de0dd01c6513f53f12632be3956b43bf7360e46a5ae100ce33134df479469",
        "BINW/WCC386.EXE":
            "1b97a68f7b8a3efd89b05f64ce99836b1e533f398699305f96dc423254939d6a",
        "LIB386/DOS/CLIB3R.LIB":
            "151fc7d895b171145466f77b1624d27952fa631971b0fc33d479e02eda3bbcc8",
    }),
    "10.6": ("watcom-10.6", {
        "BINNT/WCC386.EXE":
            "b533dd0b4685cd6e1b32a4dcb2e83624a5bf36d61453af6d171527602c049d7e",
        "BINW/WCC386.EXE":
            "a257b6a25a95f02b404c4571839297af0a8cd941479f4dd19149ea949fd88c42",
        "LIB386/DOS/CLIB3R.LIB":
            "ab66fffd9a3bc898d949921bab9f584e566fa13fd9eedb111df7b801f452ff38",
    }),
}
STUB = "BINNT/WCC386.EXE"
# The C++ compiler, for .cpp sources: only this release's is known.
CPP_STUB = "BINNT/WPP386.EXE"
CPP = {"10.0a": "8fee7d6ab3f2c06a0a874135e3898386898679e7dd53993fcc508e296364767d"}

_checked = set()
_built = False


def install(version):
    """The install's directory, its key files checked."""
    if version not in INSTALLS:
        raise SystemExit(f"no Watcom {version!r}: one of {', '.join(INSTALLS)}")
    directory, files = INSTALLS[version]
    base = COMPILERS / directory
    if version not in _checked:
        for rel, want in files.items():
            if not (base / rel).is_file():
                raise SystemExit(f"{base / rel}: missing (set WORMS_COMPILERS)")
            got = hashlib.sha256((base / rel).read_bytes()).hexdigest()
            if got != want:
                raise SystemExit(f"{base / rel}: sha256 {got}, expected {want}")
        _checked.add(version)
    return base


def pe_run_build():
    global _built
    if not _built:
        r = subprocess.run(["make", "-C", str(REPO / "tools" / "pe_run"), f"LAYER={LAYER}",
                            f"OUT={PE_RUN.parent}"], capture_output=True, text=True)
        if r.returncode:
            raise SystemExit(f"tools/pe_run does not build (is win32_layer built in {LAYER}?)\n"
                             + r.stdout + r.stderr)
        _built = True


def winpath(path):
    """wcc386 reads a leading '/' as an option: C:\\native\\path, whose drive
    letter the host layer drops."""
    return "C:" + str(Path(path).resolve()).replace("/", "\\")


def compile_c(src, obj, flags, version=DEFAULT, include=()):
    """Compile `src` to the OMF object `obj`: (exit status, compiler output).
    A failed compile leaves no object."""
    base = install(version)
    stub = STUB
    if Path(src).suffix.lower() == ".cpp":
        stub = CPP_STUB
        if version not in CPP:
            raise SystemExit(f"no known C++ compiler for Watcom {version}")
        if hashlib.sha256((base / stub).read_bytes()).hexdigest() != CPP[version]:
            raise SystemExit(f"{base / stub}: not the expected WPP386")
    pe_run_build()
    obj = Path(obj).resolve()
    obj.unlink(missing_ok=True)
    TMP.mkdir(parents=True, exist_ok=True)
    with tempfile.TemporaryDirectory(prefix="wcc", dir=TMP) as tmp:
        env = {
            "SYSTEMROOT": "C:\\Windows",
            "WATCOM": winpath(base),
            "INCLUDE": ";".join(winpath(d) for d in [base / "H", *include]),
            "TMP": winpath(tmp),
            "TEMP": winpath(tmp),
            "W32L_PE": str(base / stub),
            "W32L_PLATFORM_QUIET": "1",
            "SDL_VIDEO_DRIVER": "dummy",
        }
        cmd = [str(PE_RUN), *flags, winpath(src), f"-fo={winpath(obj)}"]
        r = subprocess.run(cmd, env=env, cwd=tmp, capture_output=True, timeout=120)
    text = (r.stdout + r.stderr).decode("cp437", "replace")
    if r.returncode:
        obj.unlink(missing_ok=True)
    elif not obj.is_file():
        return 1, text + "\nwcc386 reported success and wrote no object\n"
    return r.returncode, text


def main(argv):
    version, include, flags, sources, objects = DEFAULT, [], [], [], []
    args = iter(argv)
    for a in args:
        if a == "--version":
            version = next(args, "")
        elif a == "-I":
            include.append(next(args, "."))
        elif a.startswith("-fo="):
            objects.append(a[4:])
        elif a.startswith("-"):
            flags.append(a)
        else:
            sources.append(a)
    if len(sources) != 1 or len(objects) != 1:
        print(__doc__.strip())
        return 2
    if not os.path.isfile(sources[0]):
        raise SystemExit(f"{sources[0]}: no such file")
    rc, text = compile_c(sources[0], objects[0], flags, version, include)
    print(text, end="")
    return rc


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
