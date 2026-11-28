/*
 * The BIOS services the game asks for - INT 10h to set a mode, INT 16h, and
 * the INT 33h mouse driver - and nothing else. NOT a transcription.
 */
#include <stdio.h>
#include "guest.h"
#include "io.h"
#include "vga.h"
#include "hw.h"

void bios_int10(void)
{
    uint8_t ah = AH, al = AL;
    switch (ah) {
    case 0x00:
        vga_set_mode(al & 0x7F);
        fop("[vga] set mode %#04x", al & 0x7F);
        return;
    case 0x10:                          /* AX=1001h: the border colour; none here */
        if (al == 0x01) return;
        break;
    case 0x0F:
        SET_AX(80 << 8 | vga.mode);
        SET_BX(0);
        return;
    case 0x1A:
        if (al == 0) { SET_AL(0x1A); SET_BX(0x0008); }
        return;
    case 0x12:
        if ((R.ebx & 0xFF) == 0x10) { SET_BX(0x0003); SET_CX(0x0009); }
        return;
    }
    fop("UNHANDLED INT 10h AH=%02xh AX=%04x", ah, AX);
}

void bios_int16(void)
{
    uint8_t ah = AH;
    switch (ah) {
    case 0x01: case 0x11:
        R.eflags |= 0x40u;          /* no key: the program reads the keyboard at INT 09h */
        return;
    case 0x02: SET_AL(0); return;
    }
    fop("UNHANDLED INT 16h AH=%02xh", ah);
}

/* The functions the program calls (its wrappers are int386 with 16-bit
 * registers; only the low words mean anything). */
void bios_int33(void)
{
    uint16_t ax = AX;
    int x, y, buttons;
    switch (ax) {
    case 0x0000:                        /* reset: installed, three buttons */
        mouse_reset();
        SET_AX(0xFFFF);
        SET_BX(3);
        return;
    case 0x0003:                        /* position and buttons */
        mouse_state(&x, &y, &buttons);
        SET_BX(buttons);
        SET_CX(x);
        SET_DX(y);
        return;
    case 0x0004:                        /* set position */
        mouse_warp(R.ecx & 0xFFFF, R.edx & 0xFFFF);
        return;
    case 0x0007: case 0x0008:           /* horizontal, vertical range */
        fop("[mouse] %s range %u..%u", ax == 7 ? "horizontal" : "vertical", R.ecx & 0xFFFF, R.edx & 0xFFFF);
        mouse_range(ax == 8, (int16_t)(R.ecx & 0xFFFF), (int16_t)(R.edx & 0xFFFF));
        return;
    case 0x001C:                        /* driver interrupt rate: nothing to set */
        return;
    }
    fop("UNHANDLED INT 33h AX=%04x at %#x", ax, R.eip);
}
