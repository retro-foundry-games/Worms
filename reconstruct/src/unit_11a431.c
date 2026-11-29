/* WRMS.EXE (Worms, Team17, 1995), code object, 0x11a431-0x11a6a8. It follows
 * unit_1183b9.c: the routines that choose a weapon. They share their ends with
 * those of the next file. */
#include <stdint.h>

#include "worms.h"

void sub_11a5a8(void);

/* 0x11a431: chooses a weapon for the current worm: `weapon` becomes its
 * field_48 and `time` its field_70. With a stock index of 0 or more the line is
 * also kept, with its stock written into it. The line is then shown. The
 * original makes the zeros in two registers and loads and stores the rest in
 * another order. */
void sub_11a431(int time, int weapon, int stock, char *line)
{
    if (weapon != 63)
        dat_33706a.field_193e = 0;
    if (weapon != 56)
        dat_33706a.field_193a = 0;
    dat_33706a.field_19ce = 0;
    dat_33706a.field_1a86 = 0;
    dat_33706a.field_18de = 0;
    dat_33706a.field_197a = 0;
    dat_33706a.field_1b3a = 0;
    dat_33706a.field_18fa = 0;
    dat_33706a.field_1992 = 0;
    dat_33706a.field_192a = 960;
    dat_33706a.field_18c2 = 1;
    dat_33706a.field_18ce = 1;
    WORM.field_70 = time;
    WORM.field_48 = weapon;
    WORM.field_78 = 1;
    if (stock >= 0) {
        dat_33706a.field_197e = stock;
        dat_33706a.field_1982 = line;
        sub_11a21b(line);
    }
    if (dat_33706a.field_1a8a == 0 && dat_17278c == 0) {
        sub_11a326(line);
        dat_3354fc = -1;
    } else {
        sub_11a30c(line, 0, -1);
    }
}

/* 0x11a51b */
void sub_11a51b(void)
{
    sub_11a431(50, 0, 0, dat_164374[0]);
}

/* 0x11a52e */
void sub_11a52e(void)
{
    sub_11a3d5(dat_33706a.field_199a, dat_164374[1], dat_164374[1] + 25);
    sub_11a38d(dat_33706a.field_189a, dat_164374[1], 15);
    sub_11a431(50, 4, 2, dat_164374[1]);
}

/* 0x11a56f */
void sub_11a56f(void)
{
    sub_11a431(25, 6, 4, dat_164374[2]);
}

/* 0x11a588 */
void sub_11a588(void)
{
    sub_11a431(75, 11, 8, dat_164374[3]);
}

/* 0x11a5a8 */
void sub_11a5a8(void)
{
    sub_11a431(75, 62, 19, dat_164374[24]);
}

/* 0x11a5bc: with the worm's field_98 set, 0x11a5a8's weapon. The original ends
 * in a jump to the call and return in 0x11a6a8. */
void sub_11a5bc(void)
{
    if (WORM.field_98 != 0)
        sub_11a5a8();
    else
        sub_11a431(75, 51, 9, dat_164374[18]);
}

/* 0x11a5f4 */
void sub_11a5f4(void)
{
    sub_11a431(15, 16, 12, dat_164374[4]);
    dat_33706a.field_1896 = 0;
}

/* 0x11a61c: the original ends in a jump to the call and return in
 * 0x11a6a8. */
void sub_11a61c(void)
{
    sub_11a431(15, 20, 13, dat_164374[5]);
}

/* 0x11a638: not before field_1b42 has reached dat_171b68 times dat_16dcd3. */
void sub_11a638(void)
{
    if (dat_171b68 * dat_16dcd3 <= dat_33706a.field_1b42) {
        sub_11a431(0, 22, 11, dat_164374[6]);
        dat_33706a.field_18de = 1;
        dat_33706a.field_1992 = 1;
        dat_33706a.field_191a = 0;
        dat_33706a.field_191e = 0;
        dat_33706a.field_18e2 = dat_33706a.field_1b32 + 640;
        dat_33706a.field_18e6 = dat_33706a.field_1b36 + 320;
    }
}
