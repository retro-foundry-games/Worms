/* WRMS.EXE (Worms, Team17, 1995), code object, 0x13976f-0x139915: the start of
 * another translation unit: 0x1397b5 ends in a jump into 0x13976f's end, and
 * 0x13983c and 0x139873 in jumps into 0x1397f2's. Inferred: a Gravis
 * UltraSound driver, from the ports 0x13a040-0x13a07b sets up (base + 0x102 to
 * 0x107) and the card's registers 0x43 and 0x44, taken as the address of a
 * byte of its memory; the hex and decimal readers are for its settings, and
 * 0x1397d8 sets a VGA colour. Every function matches
 * with -ox and with -oax alike. The code map lists
 * neither 0x1397d8, 0x13983c, 0x1398d8 nor 0x1398f7, and no caller was found
 * for them; bytematch.py needs the four in UNLISTED. */
/* wcc-flags: -zq -ox -s -5r */
#include <conio.h>
#include <i86.h>
#include <stdint.h>

#include "worms.h"

#pragma intrinsic(inp, inpw, outp, outpw)

/* 0x13976f: the value of s read as hexadecimal; any other character counts
 * as a digit 0. */
int sub_13976f(const uint8_t *s)
{
    int c, value = 0;

    while ((c = *s++) != 0) {
        value <<= 4;
        if (c >= '0' && c <= '9')
            value = value + c - '0';
        if (c >= 'A' && c <= 'F')
            value = value + c - 'A' + 10;
        if (c >= 'a' && c <= 'f')
            value = value + c - 'a' + 10;
    }
    return value;
}

/* 0x1397b5: as 0x13976f, in decimal. */
int sub_1397b5(const uint8_t *s)
{
    int c, value = 0;

    while ((c = *s++) != 0) {
        value *= 10;
        if (c >= '0' && c <= '9')
            value = value + c - '0';
    }
    return value;
}

/* 0x1397d8: sets a colour of the VGA's palette. */
void sub_1397d8(int colour, int red, int green, int blue)
{
    outp(0x3c8, colour);
    outp(0x3c9, red);
    outp(0x3c9, green);
    outp(0x3c9, blue);
}

/* 0x1397f2: allocates bytes of DOS memory (DPMI function 0x100): the block's
 * selector in the upper half and its real-mode segment in the lower; 0 if
 * that fails. */
uint32_t sub_1397f2(int bytes)
{
    union REGS regs;

    regs.x.eax = 0x100;
    regs.x.ebx = (bytes + 15) >> 4;
    int386(0x31, &regs, &regs);
    if (regs.x.cflag)
        return 0;
    return ((uint32_t)regs.w.dx << 16) | regs.w.ax;
}

/* 0x13983c: asks DPMI for 0x7ffffff paragraphs of DOS memory, so that it
 * fails and gives the largest block there is: its bytes, from BX; 0 if the
 * call does not fail. */
int sub_13983c(void)
{
    union REGS regs;

    regs.x.eax = 0x100;
    regs.x.ebx = 0x7ffffff;
    int386(0x31, &regs, &regs);
    if (regs.x.cflag)
        return regs.w.bx << 4;
    return 0;
}

/* 0x139873: frees a block of 0x1397f2's (DPMI function 0x101); returns the
 * carry. */
int sub_139873(uint32_t block)
{
    union REGS regs;

    regs.x.eax = 0x101;
    regs.x.edx = block >> 16;
    int386(0x31, &regs, &regs);
    return regs.x.cflag;
}

/* 0x13989b: writes the word value to register reg of voice. */
void sub_13989b(int voice, int reg, int value)
{
    outp(dat_37bc38, voice);
    outp(dat_37bc34, reg);
    outpw(dat_37bc28, value);
}

/* 0x1398ba: writes the byte value to the high half of register reg of
 * voice. */
void sub_1398ba(int voice, int reg, int value)
{
    outp(dat_37bc38, voice);
    outp(dat_37bc34, reg);
    outp(dat_37bc2c, value);
}

/* 0x1398d8: reads the word in register reg of voice. */
int sub_1398d8(int voice, int reg)
{
    outp(dat_37bc38, voice);
    outp(dat_37bc34, reg);
    return inpw(dat_37bc28);
}

/* 0x1398f7: reads the byte in the high half of register reg of voice. */
int sub_1398f7(int voice, int reg)
{
    outp(dat_37bc38, voice);
    outp(dat_37bc34, reg);
    return inp(dat_37bc2c);
}
