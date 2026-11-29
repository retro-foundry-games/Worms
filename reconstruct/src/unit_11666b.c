/* WRMS.EXE (Worms, Team17, 1995), code object, 0x11666b-0x1169c7. It follows
 * unit_116379.c (docs/units.md). */
#include <conio.h>
#include <i86.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

#include "worms.h"

#pragma intrinsic(inp, outp, outpw)

/* "rb", "wb" and the messages. */
extern char dat_1605b5[], dat_1605eb[], dat_160602[], dat_160623[], dat_160626[];
extern char dat_160638[];
/* Where a packed file is read to before it is unpacked. */
extern uint8_t dat_338bd8[0xa000];
/* The mouse: position and the two buttons as of the last reading, and of the
 * one before. */
extern int32_t dat_335500, dat_3354e8;

extern int sub_11614b(const uint8_t *src, uint8_t *dst);
extern int sub_11650a(const char *name);
extern int sub_1165c5(const char *name);
void sub_1167f6(int x, int y);

/* 0x11666b: loads a file, unpacking it if it is packed. What it returns is
 * fread's count of the one item asked for. The original ends in a jump to the
 * epilogue in 0x11614b. */
int sub_11666b(const char *name, void *dst)
{
    FILE *file;
    unsigned int unpacked;
    unsigned int length;

    sub_13d102();
    unpacked = sub_1165c5(name);
    length = sub_11650a(name);
    if (unpacked == length) {
        file = fopen(name, dat_1605b5);
        if (file == NULL) {
            printf(dat_1605eb, name);
            exit(1);
        }
        length = fread(dst, length, 1, file);
        fclose(file);
    } else {
        file = fopen(name, dat_1605b5);
        if (file == NULL) {
            printf(dat_1605eb, name);
            exit(1);
        }
        if (length > sizeof(dat_338bd8)) {
            printf(dat_160602, name);
            exit(1);
        }
        length = fread(dat_338bd8, length, 1, file);
        fclose(file);
        sub_11614b(dat_338bd8, dst);
    }
    sub_13d13e();
    return length;
}

/* 0x116752: reads up to `length` bytes of a file as one item; 0 if there is no
 * such file. */
int sub_116752(const char *name, void *dst, int length)
{
    FILE *file;
    int count;

    sub_13d102();
    file = fopen(name, dat_1605b5);
    if (file == NULL) {
        sub_13d13e();
        return 0;
    }
    count = fread(dst, length, 1, file);
    fclose(file);
    sub_13d13e();
    return count;
}

/* 0x1167a4: writes a file; exits if it cannot be opened. */
int sub_1167a4(const char *name, const void *data, int length)
{
    int size;
    FILE *file;
    int count;

    size = length;
    file = fopen(name, dat_160623);
    if (file == NULL) {
        printf(dat_160626, name);
        exit(1);
    }
    count = fwrite(data, size, 1, file);
    fclose(file);
    return count;
}

/* 0x1167f6: puts the mouse pointer at (x, y). */
void sub_1167f6(int x, int y)
{
    union REGS regs;

    regs.w.ax = 4;
    regs.w.cx = x;
    regs.w.dx = y;
    int386(0x33, &regs, &regs);
}

/* 0x116820: exits without a mouse driver. */
void sub_116820(void)
{
    union REGS regs;

    unsigned int present;

    regs.w.ax = 0;
    int386(0x33, &regs, &regs);
    present = regs.w.ax;
    if (present == 0) {
        sub_116a7f(3);
        printf(dat_160638);
        exit(2);
    }
}

/* 0x11686a: reads the mouse, then puts its pointer back in the middle, so that
 * the next reading is the movement. */
void sub_11686a(void)
{
    union REGS regs;
    int32_t value;

    regs.w.ax = 3;
    int386(0x33, &regs, &regs);
    value = dat_3354f4;
    dat_335504 = value;
    value = dat_3354f0;
    dat_335508 = value;
    value = dat_3354e0;
    dat_3354e8 = value;
    value = dat_3354dc;
    dat_335500 = value;
    dat_3354f4 = regs.w.cx;
    dat_3354f0 = regs.w.dx;
    dat_3354e0 = regs.w.bx & 1;
    dat_3354dc = regs.w.bx & 2;
    sub_1167f6(0x200, 0x200);
    dat_335504 = 0x200;
    dat_335508 = 0x200;
}

/* 0x11690c: waits for the vertical retrace. */
void sub_11690c(void)
{
    while (!(inp(0x3da) & 8))
        ;
}

/* 0x11691b: unchains the video memory and clears it. */
void sub_11691b(void)
{
    int i;

    outp(0x3ce, 5);
    outp(0x3cf, inp(0x3cf) & 0xef);
    outp(0x3ce, 6);
    outp(0x3cf, inp(0x3cf) & 0xfd);
    outp(0x3c4, 4);
    outp(0x3c5, (inp(0x3c5) & 0xf7) | 4);
    outp(0x3d4, 0x14);
    outp(0x3d5, inp(0x3d5) & 0xbf);
    outp(0x3d4, 0x17);
    outp(0x3d5, inp(0x3d5) | 0x40);
    for (i = 0; i < 0xfa00; i += 4)
        *(uint32_t *)(0xa0000 + i) = 0;
}

/* 0x1169a1: shows the page being drawn on and moves on to the next of four. */
void sub_1169a1(void)
{
    outpw(0x3d4, dat_335514 + 0x0c);
    dat_335514 = (dat_335514 + 0x4000) & 0xffff;
}
