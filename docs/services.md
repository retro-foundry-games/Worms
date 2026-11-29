# What the game asks of the machine

From the reference and the native runner, through the main menu, team select
and into a match. A service that has not been seen has not been implemented
on purpose: both machines report an unanswered one and the run shows it.

## Software interrupts

| service | functions |
| --- | --- |
| INT 10h | AH=00h (mode 13h only), AX=1001h (border colour) |
| INT 21h | 0Bh 1Ah 25h 2Ah 2Ch 30h 35h 3Dh 3Eh 3Fh 40h 42h 44h 4Bh 4Dh 4Eh FFh; 4Ch on exit |
| INT 31h | 0006h 0100h 0101h 0300h 0501h 0502h 0600h |
| INT 33h | 0000h 0003h 0004h 0007h 0008h 001Ch |
| INT 2Fh | only through DPMI 0300h: MSCDEX |

No 16-bit code runs. The one simulated real-mode interrupt is the CD-ROM
redirector.

**EXEC.** In a scripted run into a match the game tries to start
`.\dos4gw.com` and `.\dos4gw.exe` (INT 21h AH=4Bh). Both machines refuse and
the game carries on. What it passes has not been read; `WORMS.BAT` plays the
CD's films with `D:\fmv\play`, so a film is the likely reason - unverified.

**The mouse** is the game's main input. It sets both ranges to 0..1024, puts
the pointer back at (512,512) each time it looks and takes the offset as
motion, one unit a screen pixel. The wrappers pass 16-bit registers: only the
low words of ECX and EDX mean anything.

## MSCDEX

The request routine is at 0x13B968: DPMI 0300h with AX=1510h, repeated until
the status word has the done bit. IOCTL requests are built from 0x13BA92.
Both machines answer 1500h, 150Bh, 150Ch, 150Dh and 1510h, the IOCTL inputs
for position, channels, device status, volume size, media change, disc and
track information, Q channel and audio status, and the play, stop, resume and
seek requests: `tools/mscdex.py` and the runner's `cd.c`.

## The sound card

DSP reset, E1h (the version: 4.5), D1h, D0h, 41h (15151 Hz) and C6h with mode
20h: 8-bit, auto-init, unsigned, stereo, 432 bytes a block. DMA channel 1.

The IRQ handler (0x13A900) masks the channel, points it at the other of two
buffers, writes the count, unmasks, acknowledges the card at 0x22E and only
then mixes the next block. A write of the address or count therefore has to
reload the channel's **current** registers, as an 8237 does; `dos_emulator`'s
card loads only the base ones, and `tools/sb16.py` makes up the difference.

## The VGA

Mode 13h unchained (Mode X) with page flipping through the CRTC start address
(0x0000, 0x4000, 0x8000, 0xC000; offset register 40), and the DAC. The
unchaining routine at 0x11691B reads the Graphics Controller, sequencer and
CRTC registers, changes a bit and writes them back, so they must read as the
BIOS left them. The game never reads A000. Its writes select one plane,
except the clear at 0x11698E, which writes zeros to all four at once.

The palette is a 256-entry table of 4-byte records, the first byte skipped,
sent by 0x120453; the fades are 0x12074D and 0x1207AA. A landscape theme's
`coltab1` fills the table, entries 244-247 of the bottom panel included, and
those four differ between themes. The theme changes from run to run, so two
captures only compare pixel for pixel when they loaded the same one, and even
then the scenery above row 168 varies.

## What the native runner traps on

`runner/wormsn`, 80 seconds headless from start into a match, counted by
instruction:

| trap | count |
| --- | --- |
| `out` 0x3C4 (map mask) | 2,478,682 |
| `in` 0x3DA (retrace) | 2,152,297 |
| `int 21h` (mostly AH=2Ch, the time) | 209,348 |
| `out` 0x3C9 (palette) | 206,592 |
| stores into a trapped A000 window (the clear) | 16,000 |
| delivered interrupts returning | 11,029 |
| `int 33h` | 7,317 |
| `in` 0x22E (card acknowledge) | 5,437 |
| single steps | 2,517 |

Run with `WORMS_SITES=file` and give the file to the runner's `trapmap.py
sites` to see them by routine.
