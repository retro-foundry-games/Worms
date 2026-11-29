/* WRMS.EXE (Worms, Team17, 1995), code object, 0x120a30-0x120d73: the table of
 * lines of text on the view. 0x120b1c and 0x120bd1 end in jumps to epilogues
 * of other functions, 0x120842 and 0x121069, so this continues the
 * translation unit of unit_1204e4.c. */
/* wcc-flags: -zq -ox -s -5r */
#include <stdint.h>
#include <string.h>

#include "worms.h"

/* Per entry of dat_343cfc: while it is not 0, 0x120c75 and 0x120d09 draw the
 * line from the font's second sheet. */
extern int32_t dat_343c7c[32];
/* The picture without the text, 320 wide, which a line is erased from. */
extern uint8_t dat_1dcf50[];

/* The entry that 0x120cdd has highlighted. */
extern int32_t dat_171d15;


void sub_120b92(int n);
void sub_120bd1(int n);
void sub_120c75(int n, int add);

/* 0x120a30: adds a line, centred in the view at line y: draws it and puts it
 * in the next entry of the table. Entry 31 is reused once the table is full. */
void sub_120a30(int y, char *text)
{
    sub_120842(dat_34a3bc + y * 320 + 160 - strlen(text) * 10 / 2, text);
    dat_3590ac &= 31;
    if (dat_3590ac < 31)
        dat_3590ac++;
    sub_120969(dat_3590ac, 160, y, text);
}

/* 0x120aa3: the same, centred at column x. */
void sub_120aa3(int x, int y, char *text)
{
    sub_120842(dat_34a3bc + y * 320 + x - strlen(text) * 10 / 2, text);
    dat_3590ac &= 31;
    if (dat_3590ac < 31)
        dat_3590ac++;
    sub_120969(dat_3590ac, x, y, text);
}

/* 0x120b1c: the entry whose rectangle has (x, y) inside it, or 0. dat_3354c8
 * says whether there is one. Only the end differs: the original jumps to the
 * epilogue in 0x120842. */
int sub_120b1c(int x, int y)
{
    int i;

    dat_3354c8 = 0;
    for (i = 1; i <= dat_3590ac; i++) {
        if (x > dat_343cfc[i].x
            && x < dat_343cfc[i].x + dat_343cfc[i].width
            && y > dat_343cfc[i].y
            && y < dat_343cfc[i].y + dat_343cfc[i].height) {
            dat_3354c8 = 1;
            return i;
        }
    }
    return 0;
}

/* 0x120b92: draws entry n where it is. */
void sub_120b92(int n)
{
    if (n != 0)
        sub_120842(dat_34a3bc + dat_343cfc[n].y * 320 + dat_343cfc[n].x,
                   dat_343cfc[n].text);
}

/* 0x120bd1: erases entry n: copies its rectangle, widened to whole 4-byte
 * words, from the picture at 0x1dcf50. The original copies a word through the
 * registers the other way round, advancing the source before the store, and
 * ends in a jump to 0x12118d, an epilogue. */
void sub_120bd1(int n)
{
    uint8_t *src, *dst;
    int row, x, skew, width;

    if (n != 0) {
        src = dat_1dcf50 + dat_343cfc[n].y * 320 + dat_343cfc[n].x;
        dst = dat_34a3bc + dat_343cfc[n].y * 320 + dat_343cfc[n].x;
        skew = (uintptr_t)dst & 3;
        dst -= skew;
        src -= skew;
        width = skew + dat_343cfc[n].width;
        for (row = 0; row < dat_343cfc[n].height; row++) {
            for (x = 0; x < width; x += 4)
                *(uint32_t *)(dst + x) = *(uint32_t *)(src + x);
            src += 320;
            dst += 320;
        }
    }
}

/* 0x120c75: raises or lowers entry n's count and redraws it, from the second
 * sheet while the count is not 0. */
void sub_120c75(int n, int add)
{
    if (n != 0) {
        if (add != 0)
            dat_343c7c[n]++;
        else
            dat_343c7c[n]--;
        if (dat_343c7c[n] != 0) {
            dat_171d11 = 1;
            sub_120b92(n);
            dat_171d11 = 0;
        } else {
            sub_120b92(n);
        }
    }
}

/* 0x120cc6: clears the counts. */
void sub_120cc6(void)
{
    int i;

    for (i = 0; i < 32;)
        dat_343c7c[i++] = 0;
}

/* 0x120cdd: moves the highlight from the entry at 0x171d15 to entry n. */
void sub_120cdd(int n)
{
    if (n != dat_171d15) {
        sub_120c75(dat_171d15, 0);
        sub_120c75(n, 1);
        dat_171d15 = n;
    }
}

/* 0x120d09: erases entry n and draws it again, from the sheet its count
 * selects. */
void sub_120d09(int n)
{
    if (n != 0) {
        if (dat_343c7c[n] != 0) {
            dat_171d11 = 1;
            sub_120bd1(n);
            sub_120b92(n);
            dat_171d11 = 0;
        } else {
            sub_120bd1(n);
            sub_120b92(n);
        }
    }
}

/* 0x120d4b: whether two or more of the 16 records have a first field that is
 * not 0. */
int sub_120d4b(void)
{
    int i, count;

    count = 0;
    for (i = 0; i < 16; i++) {
        if (dat_1709e0[i].field_82 != 0)
            count++;
    }
    return count >= 2;
}
