#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-2.0-or-later
"""Make game/ from GOG's "Worms United" Windows installer.

    python3 tools/unpack.py [INSTALLER.exe] [--into DIR]

With no installer named, the one setup_worms_united*.exe in the repository's
root is used. Needs `innoextract` and nothing else. An existing directory is
never written over: it holds the game's saved settings.

game/ is the DOS game's drive C:. game/cd/ is its drive D:, the files of the
disc's data track, read here from WORMS.GOG (raw 2352-byte sectors holding an
ISO 9660 file system).
"""
import argparse
import glob
import hashlib
import os
import shutil
import subprocess
import sys
import tempfile

REPO = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
EXE_SHA256 = "ecac1ea40bff26d529ec5852dbfdbe14a44ba0a4767985886a89bda09eb58a54"
# The Windows installer's own files.
NOT_THE_GAME = ("tmp", "__redist", "commonappdata", "app")

RAW, DATA = 2352, 2048


class Disc:
    """ISO 9660 over a raw Mode 1 data track."""

    def __init__(self, path):
        self.f = open(path, "rb")

    def sector(self, n):
        self.f.seek(n * RAW)
        raw = self.f.read(RAW)
        if len(raw) != RAW or raw[15] != 1:
            sys.exit(f"{self.f.name}: sector {n} is not a Mode 1 sector")
        return raw[16:16 + DATA]

    def extent(self, first, size):
        """The `size` bytes starting at sector `first`, a sector at a time."""
        while size > 0:
            part = self.sector(first)[:size]
            yield part
            size -= len(part)
            first += 1

    def entries(self, first, size):
        """(name, is_directory, first sector, size) of a directory's records."""
        table = b"".join(self.extent(first, size))
        at = 0
        while at < len(table):
            length = table[at]
            if length == 0:                     # records do not cross sectors
                at = (at // DATA + 1) * DATA
                continue
            rec = table[at:at + length]
            at += length
            name = rec[33:33 + rec[32]]
            if name in (b"\x00", b"\x01"):      # itself and its parent
                continue
            name = name.decode("ascii").split(";")[0].rstrip(".")
            if name in ("", ".", "..") or "/" in name or "\\" in name:
                sys.exit(f"{self.f.name}: refusing the file name {name!r}")
            yield (name, bool(rec[25] & 2),
                   int.from_bytes(rec[2:6], "little"), int.from_bytes(rec[10:14], "little"))

    def copy_to(self, directory):
        volume = self.sector(16)
        if volume[:6] != b"\x01CD001":
            sys.exit(f"{self.f.name}: no ISO 9660 volume descriptor")
        root = volume[156:190]
        todo = [(directory, int.from_bytes(root[2:6], "little"),
                 int.from_bytes(root[10:14], "little"))]
        files, seen = 0, set()
        while todo:
            where, first, size = todo.pop()
            if first in seen:
                continue
            seen.add(first)
            os.makedirs(where, exist_ok=True)
            for name, is_dir, at, length in self.entries(first, size):
                path = os.path.join(where, name)
                if is_dir:
                    todo.append((path, at, length))
                else:
                    with open(path, "xb") as out:
                        for part in self.extent(at, length):
                            out.write(part)
                    files += 1
        return files


def find_installer():
    found = sorted(glob.glob(os.path.join(glob.escape(REPO), "setup_worms_united*.exe")))
    if len(found) != 1:
        sys.exit(f"name the installer: {len(found)} setup_worms_united*.exe in {REPO}")
    return found[0]


def main():
    ap = argparse.ArgumentParser(description=__doc__,
                                 formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("installer", nargs="?")
    ap.add_argument("--into", default=os.path.join(REPO, "game"))
    args = ap.parse_args()
    installer = os.path.abspath(args.installer or find_installer())
    into = os.path.abspath(args.into)
    if not os.path.isfile(installer):
        sys.exit(f"{installer}: no such file")
    if os.path.lexists(into):
        sys.exit(f"{into} exists: move it away first")
    if not shutil.which("innoextract"):
        sys.exit("innoextract is not installed (https://constexpr.org/innoextract/)")

    # Unpacked beside the destination and renamed into place only when whole.
    work = tempfile.mkdtemp(prefix=".unpack-", dir=os.path.dirname(into))
    try:
        print(f"unpacking {os.path.basename(installer)} ...", flush=True)
        if subprocess.run(["innoextract", "--silent", "--output-dir", work, installer]).returncode:
            sys.exit("innoextract failed")
        for name in NOT_THE_GAME:
            shutil.rmtree(os.path.join(work, name), ignore_errors=True)

        exe = os.path.join(work, "BIN", "WRMS.EXE")
        if not os.path.isfile(exe):
            sys.exit("no BIN/WRMS.EXE: is this the Worms United installer?")
        with open(exe, "rb") as f:
            digest = hashlib.sha256(f.read()).hexdigest()
        if digest != EXE_SHA256:
            sys.exit(f"BIN/WRMS.EXE is another build (sha256 {digest}).\n"
                     "Every address in this project is for " + EXE_SHA256)

        # WORMSCFG names C:\WORMS.CFG; the installer keeps it aside.
        shutil.copyfile(os.path.join(work, "__support", "save", "WORMS.CFG"),
                        os.path.join(work, "WORMS.CFG"))
        print("reading the disc's data track ...", flush=True)
        files = Disc(os.path.join(work, "WORMS.GOG")).copy_to(os.path.join(work, "cd"))

        os.chmod(work, 0o755)
        os.rename(work, into)
        print(f"done: {into} ({files} files in cd/)")
    finally:
        shutil.rmtree(work, ignore_errors=True)


if __name__ == "__main__":
    main()
