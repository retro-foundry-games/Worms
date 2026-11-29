/* WRMS.EXE (Worms, Team17, 1995), code object, 0x1202d9-0x1204e4. 0x1202d9
 * ends in a jump into 0x118413, so it continues the translation unit of
 * unit_1183b9.c. Nothing ties the routines from 0x120417 to it: between them
 * lie strings in the code object (0x1203b1-0x120417), which are left out. */
#include <conio.h>
#include <i86.h>
#include <stdint.h>

#include "worms.h"

#pragma intrinsic(inp, outp)

extern int32_t dat_171ce4;

void sub_120417(void);
void sub_120426(void);

/* 0x1202d9: draws the 16 worms from the sheet of this frame's picture,
 * field_a8, or from the mirrored one for a worm that faces left, and calls
 * 0x1200d1 for one without field_60 while field_1b1e is 0x10000. The current
 * worm is left out while field_191e is set. Only the end differs: the original
 * jumps into 0x118413. */
void sub_1202d9(void)
{
    uint8_t *picture;
    int i, x, y, left;

    for (i = 0; i < 16; i++) {
        if (dat_33706a.field_04d8[i].field_18 != 0) {
            if (dat_33706a.field_04d8[i].field_60 == 0
                && dat_33706a.field_1b1e == 0x10000)
                sub_1200d1(i);
            picture = dat_33706a.field_04d8[i].field_a8;
            if (dat_33706a.field_04d8[i].field_30 > 0) {
                left = 3 - dat_33706a.field_04d8[i].field_9c;
            } else {
                left = dat_33706a.field_04d8[i].field_9c + 13;
                picture = picture - dat_201db0[0] + dat_26edf0[0];
            }
            x = dat_33706a.field_04d8[i].field_20 / 512 - left;
            y = dat_33706a.field_04d8[i].field_a0
                + (dat_33706a.field_04d8[i].field_24 / 512 - 12);
            if (i != dat_33706a.field_1876 || dat_33706a.field_191e == 0)
                sub_118076(picture, x, y, 16, 16);
        }
    }
}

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

/* 0x120435: waits for the next vertical retrace to begin. The original is 7
 * bytes, a call and a jump back to 0x120417; ours is the call alone, the
 * compiler having placed sub_120417 after it to run on into. */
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
