/* WRMS.EXE (Worms, Team17, 1995), code object, 0x120417-0x1204e4: the VGA's
 * retraces and palette. Nothing ties them to the unit that ends with 0x1202d9
 * (docs/units.md): between lie strings in the code object (0x1203b1-0x120417),
 * which are left out. */
#include <conio.h>
#include <i86.h>
#include <stdint.h>

#include "worms.h"

#pragma intrinsic(inp, outp)

void sub_120417(void);
void sub_120426(void);

/* 0x120417: waits for a vertical retrace to be under way. */
void sub_120417(void)
{
    while ((inp(0x3da) & 8) == 0)
        ;
}

/* 0x120426: waits for the display to be out of a vertical retrace. */
void sub_120426(void)
{
    while ((inp(0x3da) & 8) != 0)
        ;
}

/* 0x120435: waits for the next vertical retrace to begin: it ends in a jump
 * back to 0x120417. */
void sub_120435(void)
{
    sub_120426();
    sub_120417();
}

/* 0x12043c: sets one colour of the VGA's palette. No caller was found. */
void sub_12043c(uint8_t index, uint8_t red, uint8_t green, uint8_t blue)
{
    outp(0x3c8, index);
    outp(0x3c9, red);
    outp(0x3c9, green);
    outp(0x3c9, blue);
}

/* 0x120453: at the next retrace, loads the VGA's palette from 256 entries of
 * 4 bytes, the fourth unused and the others scaled down to 6 bits, or makes it
 * black for a null pointer. */
void sub_120453(const uint8_t *palette)
{
    int i;

    sub_120435();
    outp(0x3c8, 0);
    if (palette == 0) {
        for (i = 0; i < 768;) {
            i++;
            outp(0x3c9, 0);
        }
    } else {
        for (i = 0; i < 1024; i++) {
            if (i & 3)
                outp(0x3c9, palette[i] >> 2);
        }
    }
}

/* 0x1204a0: sets the VGA's overscan colour to 0 through the BIOS. */
void sub_1204a0(void)
{
    union REGS regs;

    regs.w.ax = 0x1001;
    regs.w.bx = 0;
    int386(0x10, &regs, &regs);
}

/* 0x1204c9: whether the fade to black has reached level 0: dat_171cd4 is 0 and
 * dat_171ce4 is not (what they stand for is inferred, docs/structures.md). */
int sub_1204c9(void)
{
    if (dat_171cd4 == 0 && dat_171ce4 != 0)
        return 1;
    return 0;
}
