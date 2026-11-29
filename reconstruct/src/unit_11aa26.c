/* WRMS.EXE (Worms, Team17, 1995), code object, 0x11aa26-0x11b6b2. It follows
 * unit_11a919.c. */
#include <stdint.h>

#include "worms.h"

extern int sub_12a374(int worm, int x, int y);
/* The two pointers are to locals of 0x11b566, which does not read them. */
extern int sub_12a346(int worm, int x, int y, int *out0, int *out1, int direction);

/* 0x11aa26: the keys that act on the weapons. While a timed weapon is chosen,
 * keys 1 to 5 set its fuse and the keys of - and = its bounce. F1 to F11 each
 * choose a weapon, and a second weapon when pressed again. At the end
 * field_18de is cleared if the team has none of the weapon in stock. Only the
 * end differs: the original jumps to the epilogue in 0x118413. */
void sub_11aa26(void)
{
    dat_33706a.field_1a06 = 0;
    if (WORM.field_48 == 4) {
        if (dat_342bd8[0x02] != 0)
            sub_11a38d(50, dat_164374[1], 15);
        if (dat_342bd8[0x03] != 0)
            sub_11a38d(100, dat_164374[1], 15);
        if (dat_342bd8[0x04] != 0)
            sub_11a38d(150, dat_164374[1], 15);
        if (dat_342bd8[0x05] != 0)
            sub_11a38d(200, dat_164374[1], 15);
        if (dat_342bd8[0x06] != 0)
            sub_11a38d(250, dat_164374[1], 15);
        if (dat_342bd8[0x0c] != 0)
            sub_11a3d5(1, dat_164374[1], dat_164374[1] + 25);
        if (dat_342bd8[0x0d] != 0)
            sub_11a3d5(0, dat_164374[1], dat_164374[1] + 25);
    }
    if (WORM.field_48 == 36) {
        if (dat_342bd8[0x02] != 0)
            sub_11a38d(50, dat_164374[10], 18);
        if (dat_342bd8[0x03] != 0)
            sub_11a38d(100, dat_164374[10], 18);
        if (dat_342bd8[0x04] != 0)
            sub_11a38d(150, dat_164374[10], 18);
        if (dat_342bd8[0x05] != 0)
            sub_11a38d(200, dat_164374[10], 18);
        if (dat_342bd8[0x06] != 0)
            sub_11a38d(250, dat_164374[10], 18);
        if (dat_342bd8[0x0c] != 0)
            sub_11a3d5(1, dat_164374[10], dat_164374[10] + 28);
        if (dat_342bd8[0x0d] != 0)
            sub_11a3d5(0, dat_164374[10], dat_164374[10] + 28);
    }
    if (WORM.field_48 == 54) {
        if (dat_342bd8[0x02] != 0)
            sub_11a38d(50, dat_164374[11], 18);
        if (dat_342bd8[0x03] != 0)
            sub_11a38d(100, dat_164374[11], 18);
        if (dat_342bd8[0x04] != 0)
            sub_11a38d(150, dat_164374[11], 18);
        if (dat_342bd8[0x05] != 0)
            sub_11a38d(200, dat_164374[11], 18);
        if (dat_342bd8[0x06] != 0)
            sub_11a38d(250, dat_164374[11], 18);
        if (dat_342bd8[0x0c] != 0)
            sub_11a3d5(1, dat_164374[11], dat_164374[11] + 28);
        if (dat_342bd8[0x0d] != 0)
            sub_11a3d5(0, dat_164374[11], dat_164374[11] + 28);
    }
    if (WORM.field_48 == 67) {
        if (dat_342bd8[0x02] != 0)
            sub_11a38d(50, dat_164374[12], 18);
        if (dat_342bd8[0x03] != 0)
            sub_11a38d(100, dat_164374[12], 18);
        if (dat_342bd8[0x04] != 0)
            sub_11a38d(150, dat_164374[12], 18);
        if (dat_342bd8[0x05] != 0)
            sub_11a38d(200, dat_164374[12], 18);
        if (dat_342bd8[0x06] != 0)
            sub_11a38d(250, dat_164374[12], 18);
        if (dat_342bd8[0x0c] != 0)
            sub_11a3d5(1, dat_164374[12], dat_164374[12] + 28);
        if (dat_342bd8[0x0d] != 0)
            sub_11a3d5(0, dat_164374[12], dat_164374[12] + 28);
    }
    if (dat_342bd8[0x3b] != 0) {
        dat_33706a.field_1b4a = 1;
        dat_33706a.field_1a06 = 0x3b;
        if (dat_33706a.field_1a0a != dat_33706a.field_1a06) {
            if (dat_33706a.field_1a06 == dat_33706a.field_1a0e)
                dat_33706a.field_1a26 ^= 1;
            dat_33706a.field_1a0e = dat_33706a.field_1a06;
            if (dat_33706a.field_1a26 == 0)
                sub_11a51b();
            else
                sub_11a8b2();
        }
    }
    if (dat_342bd8[0x3c] != 0) {
        dat_33706a.field_1b4a = 1;
        dat_33706a.field_1a06 = 0x3c;
        if (dat_33706a.field_1a0a != dat_33706a.field_1a06) {
            if (dat_33706a.field_1a06 == dat_33706a.field_1a0e)
                dat_33706a.field_1a2a ^= 1;
            dat_33706a.field_1a0e = dat_33706a.field_1a06;
            if (dat_33706a.field_1a2a == 0)
                sub_11a52e();
            else
                sub_11a70b();
        }
    }
    if (dat_342bd8[0x3d] != 0) {
        dat_33706a.field_1b4a = 1;
        dat_33706a.field_1a06 = 0x3d;
        if (dat_33706a.field_1a0a != dat_33706a.field_1a06) {
            if (dat_33706a.field_1a06 == dat_33706a.field_1a0e)
                dat_33706a.field_1a2e ^= 1;
            dat_33706a.field_1a0e = dat_33706a.field_1a06;
            if (dat_33706a.field_1a2e == 0)
                sub_11a56f();
            else
                sub_11a849();
        }
    }
    if (dat_342bd8[0x3e] != 0) {
        dat_33706a.field_1b4a = 1;
        dat_33706a.field_1a06 = 0x3e;
        if (dat_33706a.field_1a0a != dat_33706a.field_1a06) {
            if (dat_33706a.field_1a06 == dat_33706a.field_1a0e)
                dat_33706a.field_1a32 ^= 1;
            dat_33706a.field_1a0e = dat_33706a.field_1a06;
            if (dat_33706a.field_1a32 == 0)
                sub_11a6a8();
            else
                sub_11a6f7();
        }
    }
    if (dat_342bd8[0x3f] != 0) {
        dat_33706a.field_1b4a = 1;
        dat_33706a.field_1a06 = 0x3f;
        if (dat_33706a.field_1a0a != dat_33706a.field_1a06) {
            if (dat_33706a.field_1a06 == dat_33706a.field_1a0e)
                dat_33706a.field_1a36 ^= 1;
            dat_33706a.field_1a0e = dat_33706a.field_1a06;
            if (dat_33706a.field_1a36 == 0)
                sub_11a588();
            else
                sub_11a5bc();
        }
    }
    if (dat_342bd8[0x40] != 0) {
        dat_33706a.field_1b4a = 1;
        dat_33706a.field_1a06 = 0x40;
        if (dat_33706a.field_1a0a != dat_33706a.field_1a06) {
            if (dat_33706a.field_1a06 == dat_33706a.field_1a0e)
                dat_33706a.field_1a3a ^= 1;
            dat_33706a.field_1a0e = dat_33706a.field_1a06;
            if (dat_33706a.field_1a3a == 0)
                sub_11a7ec();
            else
                sub_11a638();
        }
    }
    if (dat_342bd8[0x41] != 0) {
        dat_33706a.field_1b4a = 1;
        dat_33706a.field_1a06 = 0x41;
        if (dat_33706a.field_1a0a != dat_33706a.field_1a06) {
            if (dat_33706a.field_1a06 == dat_33706a.field_1a0e)
                dat_33706a.field_1a3e ^= 1;
            dat_33706a.field_1a0e = dat_33706a.field_1a06;
            if (dat_33706a.field_1a3e == 0)
                sub_11a5f4();
            else
                sub_11a61c();
        }
    }
    if (dat_342bd8[0x42] != 0) {
        dat_33706a.field_1b4a = 1;
        dat_33706a.field_1a06 = 0x42;
        if (dat_33706a.field_1a0a != dat_33706a.field_1a06) {
            if (dat_33706a.field_1a06 == dat_33706a.field_1a0e)
                dat_33706a.field_1a42 ^= 1;
            dat_33706a.field_1a0e = dat_33706a.field_1a06;
            if (dat_33706a.field_1a42 == 0)
                sub_11a919();
            else
                sub_11a93d();
        }
    }
    if (dat_342bd8[0x43] != 0) {
        dat_33706a.field_1b4a = 1;
        dat_33706a.field_1a06 = 0x43;
        if (dat_33706a.field_1a0a != dat_33706a.field_1a06) {
            if (dat_33706a.field_1a06 == dat_33706a.field_1a0e)
                dat_33706a.field_1a46 ^= 1;
            dat_33706a.field_1a0e = dat_33706a.field_1a06;
            if (dat_33706a.field_1a46 == 0)
                sub_11a961();
            else
                sub_11a9d8();
        }
    }
    if (dat_342bd8[0x44] != 0) {
        dat_33706a.field_1b4a = 1;
        dat_33706a.field_1a06 = 0x44;
        if (dat_33706a.field_1a0a != dat_33706a.field_1a06) {
            if (dat_33706a.field_1a06 == dat_33706a.field_1a0e)
                dat_33706a.field_1a4a ^= 1;
            dat_33706a.field_1a0e = dat_33706a.field_1a06;
            if (dat_33706a.field_1a4a == 0)
                sub_11a6c8();
            else
                sub_11a9ff();
        }
    }
    if (dat_342bd8[0x57] != 0) {
        dat_33706a.field_1b4a = 1;
        dat_33706a.field_1a06 = 0x57;
        if (dat_33706a.field_1a0a != dat_33706a.field_1a06) {
            if (dat_33706a.field_1a06 == dat_33706a.field_1a0e)
                dat_33706a.field_1a4e ^= 1;
            dat_33706a.field_1a0e = dat_33706a.field_1a06;
            if (dat_33706a.field_1a4e == 0)
                sub_11a9bf();
            else
                sub_11a7b0();
        }
    }
    if (dat_33706a.field_1208[dat_33706a.field_187a * 22 + dat_33706a.field_197e] == 0)
        dat_33706a.field_18de = 0;
    dat_33706a.field_1a0a = dat_33706a.field_1a06;
}

/* 0x11b1ae: while the worm's field_3c is 66: lifts it by 8 pixels if it is
 * blocked both 4 and 8 pixels up (inferred), and sets it off to the side its
 * field_30 says, upwards, with a sound. The original ends in jumps to the call
 * and epilogue in 0x11969a and to the epilogue in 0x118413, loads field_30 once
 * for two uses, and keeps the constants it stores in other registers. */
void sub_11b1ae(int worm)
{
    dat_33706a.field_18c2 = 1;
    if (dat_33706a.field_04d8[worm].field_3c == 66) {
        if (sub_12a374(worm, dat_33706a.field_04d8[worm].field_18 / 512,
                       dat_33706a.field_04d8[worm].field_1c / 512 - 4) == 0
            && sub_12a374(worm, dat_33706a.field_04d8[worm].field_18 / 512,
                          dat_33706a.field_04d8[worm].field_1c / 512 - 8) == 0)
            dat_33706a.field_04d8[worm].field_1c -= 0x800;
        if (dat_33706a.field_04d8[worm].field_30 == 0)
            dat_33706a.field_04d8[worm].field_30 = -1;
        dat_33706a.field_04d8[worm].field_34 =
            dat_33706a.field_04d8[worm].field_30;
        dat_33706a.field_04d8[worm].field_14 = -1023;
        dat_33706a.field_04d8[worm].field_40 = 1;
        dat_33706a.field_04d8[worm].field_10 =
            dat_33706a.field_04d8[worm].field_30 * 486;
        sub_13b472(sub_128021(0, 1) + 32, sub_118357(worm), 255, worm);
    }
}

/* 0x11b2bb: after a step: if the cell map has another worm's bit ahead of this
 * one, at its height, one cell on, or 8 pixels up and one cell on: unless the
 * two face the same way (a field_30 of 0 counting as -1) or the spot 3 pixels
 * up and four steps on is solid or off the landscape, moves this worm to a
 * whole pixel and answers -0x10000; else answers -0x20001 if the other worm is
 * not below. Then, if 0x12a374 holds here but not 8 pixels up, it moves the
 * worm 4 pixels up. Returns `result` where no case changes it. The original
 * makes the solid test's 1 or 0 before testing it, and its frame and register
 * allocation differ; ours is 33 bytes shorter. */
int sub_11b2bb(int result, int worm)
{
    int x, y, direction, mask, found, other;

    x = dat_33706a.field_04d8[worm].field_18 / 512;
    y = dat_33706a.field_04d8[worm].field_1c / 512;
    direction = dat_33706a.field_04d8[worm].field_30 > 0 ? 1 : -1;
    dat_33706a.field_1864 = (1 << worm) ^ 0xffff;
    mask = dat_33706a.field_1864;
    found = mask & (dat_196350[y / 2][x / 2]
                    | dat_196350[y / 2][x / 2 + direction * 2]);
    found |= mask & dat_196350[(y - 8) / 2][x / 2 + direction * 2];
    if (found != 0) {
        for (other = 0; (found & 1) == 0 && other++ < 16;)
            found >>= 1;
        dat_33706a.field_1864 = 0;
        if ((dat_33706a.field_04d8[worm].field_30
                 == dat_33706a.field_04d8[other].field_30
             || (dat_33706a.field_04d8[other].field_30 == 0 && direction == -1))
            && !SOLID(dat_33706a.field_04d8[worm].field_30 * 4 + x, y - 3)) {
            dat_33706a.field_04d8[worm].field_1c = y << 9;
            result = -0x10000;
        } else if (dat_33706a.field_04d8[other].field_1c / 512 <= y) {
            result = -0x20001;
        }
        dat_33706a.field_1864 = mask;
        if (sub_12a374(worm, x, y) != 0 && result > -0x20000
            && sub_12a374(worm, x, y - 8) == 0) {
            dat_33706a.field_04d8[worm].field_1c = (y - 4) << 9;
            dat_33706a.field_04d8[worm].field_14 = 0;
        }
    }
    return result;
}

/* 0x11b566: one step of a worm that walks, in `direction` (inferred). Nothing
 * happens while field_18ce and field_1b46 are 0, unless its field_48 is 11 or
 * 51. */
void sub_11b566(int worm, int direction)
{
    int x, y, result, out0, out1;

    if (dat_33706a.field_18ce != 0 || dat_33706a.field_04d8[worm].field_48 == 11
        || dat_33706a.field_04d8[worm].field_48 == 51
        || dat_33706a.field_1b46 != 0) {
        dat_33706a.field_18c2 = 1;
        x = dat_33706a.field_04d8[worm].field_18 / 512;
        y = dat_33706a.field_04d8[worm].field_1c / 512;
        result = sub_12a346(worm, x, y, &out0, &out1, direction);
        if (worm == dat_33706a.field_1876)
            result = sub_11b2bb(result, worm);
        if (result > -0x20000
            || direction != dat_33706a.field_04d8[worm].field_30) {
            dat_33706a.field_04d8[worm].field_34 =
                dat_33706a.field_04d8[worm].field_30;
            if (direction != dat_33706a.field_04d8[worm].field_30)
                dat_33706a.field_19f6 = 4;
            if (dat_33706a.field_19f6 != 0) {
                dat_33706a.field_19f6--;
                dat_33706a.field_04d8[worm].field_00 = 0;
            } else {
                dat_33706a.field_04d8[worm].field_28 = direction * 176;
            }
            dat_33706a.field_04d8[worm].field_50 = 1;
            dat_33706a.field_04d8[worm].field_30 = direction;
        }
        if (result <= -0x20000) {
            dat_33706a.field_04d8[worm].field_20 =
                dat_33706a.field_04d8[worm].field_18;
            dat_33706a.field_04d8[worm].field_24 =
                dat_33706a.field_04d8[worm].field_1c;
        }
    }
}
