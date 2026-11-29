#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-2.0-or-later
"""MSCDEX, the CD-ROM redirector, for one drive: INT 2Fh AH=15h and the
device-driver requests it forwards (AX=1510h).

The disc is described by a .cue-like sheet as GOG ships it: one MODE1/2352
data track and audio tracks in separate Ogg files. Only the table of contents
and the play state are modelled here; the host plays the samples, or does not.

Nothing here knows about a particular game; it is written to move upstream.
"""
import os
import re
import struct
import time

FPS = 75                # CD frames (sectors) per second
LEAD_IN = 150           # the two seconds before LBA 0 in MSF addresses

ST_DONE = 0x0100
ST_BUSY = 0x0200
ST_ERROR = 0x8000
ERR_UNKNOWN_COMMAND = 3


def ogg_seconds(path):
    """Length of an Ogg Vorbis file: the last page's granule position over the
    identification header's sample rate."""
    with open(path, "rb") as f:
        head = f.read(4096)
        f.seek(max(0, os.path.getsize(path) - 65536))
        tail = f.read()
    i = head.find(b"\x01vorbis")
    rate = struct.unpack_from("<I", head, i + 12)[0]
    j = tail.rfind(b"OggS")
    return struct.unpack_from("<q", tail, j + 6)[0] / rate


class Disc:
    """`tracks` is [(number, is_audio, start_lba, length, path)]."""

    def __init__(self, sheet):
        base = os.path.dirname(sheet)
        self.tracks = []
        lba = 0
        name = None
        for line in open(sheet, encoding="latin1"):
            m = re.match(r'\s*FILE\s+"([^"]+)"', line)
            if m:
                name = os.path.join(base, m.group(1))
                continue
            m = re.match(r"\s*TRACK\s+(\d+)\s+(\S+)", line)
            if m:
                audio = m.group(2) == "AUDIO"
                length = (int(round(ogg_seconds(name) * FPS)) if audio
                          else os.path.getsize(name) // 2352)
                self.tracks.append((int(m.group(1)), audio, lba, length, name))
                lba += length
        self.leadout = lba

    def track_at(self, lba):
        for t in self.tracks:
            if t[2] <= lba < t[2] + t[3]:
                return t
        return self.tracks[-1]


def redbook(lba):
    """An LBA as the driver's red book dword: frame, second, minute, 0."""
    f = lba + LEAD_IN
    return (f % FPS) | ((f // FPS % 60) << 8) | ((f // (FPS * 60)) << 16)


def from_address(mode, value):
    """A play or seek address: mode 0 is high sierra (an LBA), 1 is red book."""
    if mode == 0:
        return value
    return ((value >> 16) & 0xFF) * 60 * FPS + ((value >> 8) & 0xFF) * FPS + (value & 0xFF) - LEAD_IN


class Mscdex:
    def __init__(self, disc, drive=3, log=None):
        self.disc = disc
        self.drive = drive              # 0 = A:, 3 = D:
        self.log = log or (lambda msg: None)
        self.play_start = self.play_end = 0
        self.play_t0 = None             # None: not playing
        self.paused_at = None
        self.counts = {}

    # ------------------------------------------------------------- play state
    def position(self):
        if self.play_t0 is None:
            return self.paused_at if self.paused_at is not None else self.play_start
        pos = self.play_start + int((time.monotonic() - self.play_t0) * FPS)
        if pos >= self.play_end:
            self.play_t0 = None
            self.paused_at = None
            return self.play_end
        return pos

    def playing(self):
        self.position()
        return self.play_t0 is not None

    def play(self, start, count):
        self.play_start, self.play_end = start, start + count
        self.play_t0 = time.monotonic()
        self.paused_at = None
        t = self.disc.track_at(start)
        self.log(f"CD PLAY track {t[0]} lba {start} for {count} sectors")

    def stop(self):
        """The first stop pauses, so that resume has a place to go."""
        if self.playing():
            self.paused_at = self.position()
            self.play_t0 = None
        else:
            self.paused_at = None

    def resume(self):
        if self.paused_at is not None:
            left = self.play_end - self.paused_at
            self.play(self.paused_at, left)

    # ------------------------------------------------------------ INT 2Fh
    def int2f(self, regs, read, write):
        """`regs` is a DPMI real-mode call structure as a dict; `read(addr, n)`
        and `write(addr, data)` reach linear memory. True if served."""
        ax = regs["eax"] & 0xFFFF
        if ax >> 8 != 0x15:
            return False
        self.counts[ax] = self.counts.get(ax, 0) + 1
        if ax == 0x1500:
            regs["ebx"] = 1
            regs["ecx"] = self.drive
        elif ax == 0x150B:
            regs["ebx"] = 0xADAD
            regs["eax"] = 1 if regs["ecx"] & 0xFFFF == self.drive else 0
        elif ax == 0x150C:
            regs["ebx"] = 0x0217        # MSCDEX 2.23
        elif ax == 0x150D:
            write(regs["es"] * 16 + (regs["ebx"] & 0xFFFF), bytes([self.drive]))
        elif ax == 0x1510:
            self.request(regs["es"] * 16 + (regs["ebx"] & 0xFFFF), read, write)
        else:
            self.log(f"CD UNHANDLED INT 2Fh AX={ax:04x}h")
            return False
        return True

    def request(self, hdr, read, write):
        length, _unit, cmd = read(hdr, 3)
        status = ST_DONE
        if cmd == 3 or cmd == 12:
            off, seg = struct.unpack("<HH", read(hdr + 0x0E, 4))
            block = seg * 16 + off
            code = read(block, 1)[0]
            self.counts[(cmd, code)] = self.counts.get((cmd, code), 0) + 1
            if not (self.ioctl_in if cmd == 3 else self.ioctl_out)(code, block, read, write):
                self.log(f"CD UNHANDLED IOCTL {'input' if cmd == 3 else 'output'} {code}")
                status |= ST_ERROR | ERR_UNKNOWN_COMMAND
        else:
            self.counts[cmd] = self.counts.get(cmd, 0) + 1
            if cmd == 131:              # seek
                mode = read(hdr + 0x0D, 1)[0]
                lba = from_address(mode, struct.unpack("<I", read(hdr + 0x14, 4))[0])
                self.play_start = lba
                self.play_t0 = self.paused_at = None
            elif cmd == 132:            # play audio
                mode = read(hdr + 0x0D, 1)[0]
                start, count = struct.unpack("<II", read(hdr + 0x0E, 8))
                self.play(from_address(mode, start), count)
            elif cmd == 133:
                self.stop()
            elif cmd == 136:
                self.resume()
            else:
                self.log(f"CD UNHANDLED request command {cmd} (length {length})")
                status |= ST_ERROR | ERR_UNKNOWN_COMMAND
        if self.playing():
            status |= ST_BUSY
        write(hdr + 3, struct.pack("<H", status))

    def ioctl_in(self, code, block, read, write):
        tracks = self.disc.tracks
        if code == 1:                   # head location, in the mode asked
            mode = read(block + 1, 1)[0]
            pos = self.position()
            write(block + 2, struct.pack("<I", redbook(pos) if mode else pos))
        elif code == 4:                 # audio channel info: straight through, full volume
            write(block + 1, bytes([0, 255, 1, 255, 2, 0, 3, 0]))
        elif code == 6:                 # device status: audio, door locked
            write(block + 1, struct.pack("<I", 0x00000210))
        elif code == 8:                 # volume size in sectors
            write(block + 1, struct.pack("<I", self.disc.leadout))
        elif code == 9:                 # media changed: no
            write(block + 1, bytes([1]))
        elif code == 10:                # audio disk info
            write(block + 1, struct.pack("<BBI", tracks[0][0], tracks[-1][0],
                                         redbook(self.disc.leadout)))
        elif code == 11:                # audio track info
            n = read(block + 1, 1)[0]
            t = next((t for t in tracks if t[0] == n), None)
            if t is None:
                return False
            write(block + 2, struct.pack("<IB", redbook(t[2]), 0x00 if t[1] else 0x40))
        elif code == 12:                # Q channel
            pos = self.position()
            t = self.disc.track_at(pos)
            rel = pos - t[2]
            f = pos + LEAD_IN
            bcd = lambda v: (v // 10) << 4 | (v % 10)
            write(block + 1, bytes([
                0x01 if t[1] else 0x41, bcd(t[0]), 1,
                rel // (FPS * 60), rel // FPS % 60, rel % FPS, 0,
                f // (FPS * 60), f // FPS % 60, f % FPS]))
        elif code == 15:                # audio status
            write(block + 1, struct.pack("<HII", 1 if self.paused_at is not None else 0,
                                         redbook(self.play_start), redbook(self.play_end)))
        else:
            return False
        return True

    def ioctl_out(self, code, block, read, write):
        # 0 eject, 1 lock, 2 reset, 3 audio channel control, 5 close tray.
        return code in (0, 1, 2, 3, 5)
