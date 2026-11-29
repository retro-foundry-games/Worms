/* WRMS.EXE (Worms, Team17, 1995), code object, 0x11a6a8-0x11a919. It follows
 * unit_11a431.c: more of the routines that choose a weapon. */
#include <stdint.h>

#include "worms.h"

void sub_11a768(void);
void sub_11a88a(void);

/* 0x11a6a8 */
void sub_11a6a8(void)
{
    sub_11a431(30, 25, 6, dat_164374[7]);
}

/* 0x11a6c8: the original ends in a jump into 0x11a5f4. */
void sub_11a6c8(void)
{
    sub_11a431(50, 31, 17, dat_164374[8]);
    dat_33706a.field_190e = 0;
    dat_33706a.field_1912 = 0;
    dat_33706a.field_1896 = 0;
}

/* 0x11a6f7: only the distance of the jump into 0x11a6a8 differs. */
void sub_11a6f7(void)
{
    sub_11a431(30, 34, 7, dat_164374[9]);
}

/* 0x11a70b: with the worm's field_94 set, 0x11a768's weapon. */
void sub_11a70b(void)
{
    if (WORM.field_94 != 0) {
        sub_11a768();
    } else {
        sub_11a3d5(dat_33706a.field_199a, dat_164374[10], dat_164374[10] + 28);
        sub_11a38d(dat_33706a.field_189a, dat_164374[10], 18);
        sub_11a431(30, 36, 3, dat_164374[10]);
    }
}

/* 0x11a768 */
void sub_11a768(void)
{
    sub_11a3d5(dat_33706a.field_199a, dat_164374[11], dat_164374[11] + 28);
    sub_11a38d(dat_33706a.field_189a, dat_164374[11], 18);
    sub_11a431(50, 54, 20, dat_164374[11]);
}

/* 0x11a7b0 */
void sub_11a7b0(void)
{
    sub_11a3d5(dat_33706a.field_199a, dat_164374[12], dat_164374[12] + 28);
    sub_11a38d(dat_33706a.field_189a, dat_164374[12], 18);
    sub_11a431(50, 67, 21, dat_164374[12]);
}

/* 0x11a7ec: not before field_1b42 has reached dat_171b6c times dat_16dcd3. */
void sub_11a7ec(void)
{
    if (dat_171b6c * dat_16dcd3 <= dat_33706a.field_1b42) {
        sub_11a431(30, 38, 10, dat_164374[13]);
        dat_33706a.field_18e2 = dat_33706a.field_1b32 + 640;
        dat_33706a.field_18de = 1;
        dat_33706a.field_18e6 = dat_33706a.field_1b36 + 320;
    }
}

/* 0x11a849: with the worm's field_90 set, 0x11a88a's weapon. */
void sub_11a849(void)
{
    if (WORM.field_90 != 0) {
        sub_11a88a();
    } else {
        sub_11a431(5, 39, 5, dat_164374[14]);
        dat_33706a.field_195e = 0;
    }
}

/* 0x11a88a */
void sub_11a88a(void)
{
    sub_11a431(5, 47, 18, dat_164374[17]);
    dat_33706a.field_195e = 0;
}

/* 0x11a8b2: not before field_1b42 has reached dat_171b70 times dat_16dcd3. */
void sub_11a8b2(void)
{
    if (dat_171b70 * dat_16dcd3 <= dat_33706a.field_1b42) {
        sub_11a431(50, 43, 1, dat_164374[16]);
        dat_33706a.field_18de = 1;
        dat_33706a.field_192a = 0;
        dat_33706a.field_18e2 = dat_33706a.field_1b32 + 640;
        dat_33706a.field_18e6 = dat_33706a.field_1b36 + 336;
    }
}
