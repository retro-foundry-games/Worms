# The executable

`game/BIN/WRMS.EXE`, 493,309 bytes, SHA-256
`ecac1ea40bff26d529ec5852dbfdbe14a44ba0a4767985886a89bda09eb58a54`. The copy
on the CD's data track is identical.

Watcom C/C++32 (run-time banner 1988-1994), a linear executable bound to the
DOS/4GW extender. Strings include `Version:170396.1251` and
`BJORN LYNNE SOUND+MUSIC`. There is no third-party sound library to be seen:
the game has its own 32-bit mixer and drives the card itself.

## Layout

The LE header is at file offset 0x2A50; 89 pages of 0x1000.

| object | LE base | loaded at | flags | contents |
| --- | --- | --- | --- | --- |
| 1 | 0x10000 | 0x110000-0x153907 | R X | code, pages 1-68 |
| 2 | 0x60000 | 0x160000-0x381200 | R W | data, BSS and stack; pages 69-89 (0x15000 bytes) from the file |

Entry 0x14A564, stack top 0x381200, automatic data object 2. Fixups: 13,607
32-bit offsets and one 16-bit.

**Every address in this project is a linear address after loading**: LE base
plus 0x100000. `tools/worms.py` has `dos_emulator.le.LE` write
`out/WRMS.img`, in which offset N is linear address N, and the runner's `le.c` maps
the same bytes at the same addresses. Keep the two agreeing.

## The code map

The runner's `tools/codemap.py` (recursive descent from the entry) reaches 71,702
instructions, 246,335 of 276,743 code bytes (89.0 %): 936 call targets and 8
jump tables of 131 entries, with 23 seed candidates. Interrupt handlers are
installed by address, so the map folds them into whatever precedes them;
`tools/trapnames.json` lists them for `trapmap.py` to split out:

| handler | vector |
| --- | --- |
| 0x116210 | INT 08h, the timer; chains to the previous handler or sends the EOI itself |
| 0x116420 | INT 09h, the keyboard: port 0x60 into a table at 0x342CD8 |
| 0x13A900 | INT 0Fh, the sound card's IRQ 7 |
| 0x14A4C2 | INT 24h, DOS's critical error |

## The environment

`WORMS.BAT` sets `DOS4G=quiet`, `WORMSCFG=C:\WORMS.CFG` and `WORMSCD=D:` and
runs `C:\bin\wrms` from the root with no arguments. The installer's DOSBox
configuration puts a Sound Blaster 16 at 220h, IRQ 7, DMA 1 and 5, which is
`BLASTER=A220 I7 D1 H5 T6`. The program's path in the environment block is
`C:\BIN\WRMS.EXE`. Without `WORMSCFG` the game runs with no sound at all.
