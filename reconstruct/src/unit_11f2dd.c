/* WRMS.EXE (Worms, Team17, 1995), code object, 0x11f2dd-0x11f943. It continues
 * the translation unit of unit_1183b9.c: 0x11f2dd ends in a jump to the
 * epilogue in 0x11b566, 0x11f6a8 and 0x11f8c7 in jumps to the one in
 * 0x118413. */
#include <stdint.h>

#include "worms.h"

void sub_11f4d7(int x, int y);

/* 0x11f2dd: one tick of a worm's walking animation (inferred), the entry of the
 * table at 0x16e1dc numbered by its weapon, at field_50 times its speed. At
 * its first frame the worm's position is taken over, and there or when the
 * worm has turned 0x12a346 is asked about it. Returns the frame. n is not
 * read: the caller passes 0, having chosen this over 0x11ef72 for it. The
 * original keeps worm * 0xac in ESI at first and holds other values in other
 * registers throughout; it ends in a jump to the epilogue in 0x11b566. */
int sub_11f2dd(int worm, int n)
{
    int weapon, frame, x, out0, out1;

    weapon = dat_33706a.field_04d8[worm].field_48;
    dat_33706a.field_04d8[worm].field_00 +=
        dat_16e1dc[weapon].field_08 * dat_33706a.field_04d8[worm].field_50;
    if (dat_33706a.field_04d8[worm].field_00 < dat_16e1dc[weapon].field_00 * 16)
        dat_33706a.field_04d8[worm].field_00 =
            dat_16e1dc[weapon].field_00 * 16;
    if (dat_33706a.field_04d8[worm].field_00
        >= dat_16e1dc[weapon].field_04 * 16)
        dat_33706a.field_04d8[worm].field_00 =
            dat_16e1dc[weapon].field_00 * 16;
    if (dat_33706a.field_04d8[worm].field_00
        == dat_16e1dc[weapon].field_00 * 16) {
        dat_33706a.field_04d8[worm].field_20 =
            dat_33706a.field_04d8[worm].field_18;
        dat_33706a.field_04d8[worm].field_24 =
            dat_33706a.field_04d8[worm].field_1c;
    }
    if (dat_33706a.field_04d8[worm].field_00
            == dat_16e1dc[weapon].field_00 * 16
        || dat_33706a.field_04d8[worm].field_30
            != dat_33706a.field_04d8[worm].field_34) {
        x = dat_33706a.field_04d8[worm].field_18 / 512;
        dat_33706a.field_04d8[worm].field_2c =
            sub_12a346(worm, x, dat_33706a.field_04d8[worm].field_1c / 512,
                       &out0, &out1, dat_33706a.field_04d8[worm].field_30);
    }
    frame = dat_33706a.field_04d8[worm].field_00 / 16;
    dat_33706a.field_04d8[worm].field_9c = dat_16e1dc[weapon].field_0c;
    dat_33706a.field_04d8[worm].field_a0 = dat_16e1dc[weapon].field_10;
    if (worm == dat_33706a.field_1876) {
        frame += dat_33706a.field_190a;
        if (dat_33706a.field_190a == 5)
            dat_33706a.field_04d8[worm].field_a0 += 3;
        if (dat_33706a.field_190a == 10)
            dat_33706a.field_04d8[worm].field_a0--;
        dat_33706a.field_190a = 0;
    }
    return frame;
}

/* 0x11f494: adds to the damage a worm has taken. With field_1b0e set, one that
 * has taken as much as its energy is finished at once: field_60 marks it
 * (inferred). */
void sub_11f494(int worm, int damage)
{
    dat_33706a.field_04d8[worm].field_68 += damage;
    if (dat_33706a.field_1b0e != 0
        && dat_33706a.field_04d8[worm].field_68
            >= dat_33706a.field_04d8[worm].field_64) {
        dat_33706a.field_04d8[worm].field_64 = 0;
        dat_33706a.field_04d8[worm].field_68 = 0;
        dat_33706a.field_04d8[worm].field_60 = 1;
    }
}

/* 0x11f4d7: what the current worm's rush (inferred), with the worm at (x, y) in
 * 1/512 pixel, does to a worm just ahead: that one is thrown up and away,
 * lifted if it has no landscape just above its position, and hurt by field_70.
 * It also leaves where it happened in field_18ea to field_18f6. */
void sub_11f4d7(int x, int y)
{
    int offset;

    offset = -0x1200;
    if (WORM.field_30 > 0)
        offset = 0x800;
    if (sub_12d870(x + offset, y - 0x800, 0x1000, 0x4000) != 0) {
        dat_33706a.field_04d8[dat_33706a.field_18be].field_38 = 1;
        dat_33706a.field_04d8[dat_33706a.field_18be].field_10 =
            WORM.field_30 * 0x300;
        dat_33706a.field_04d8[dat_33706a.field_18be].field_14 = -0x400;
        dat_33706a.field_1864 = 0;
        if (!SOLID(dat_33706a.field_04d8[dat_33706a.field_18be].field_18 / 512,
                   dat_33706a.field_04d8[dat_33706a.field_18be].field_1c / 512
                       - 2))
            dat_33706a.field_04d8[dat_33706a.field_18be].field_1c -= 0x400;
        dat_33706a.field_1864 = 0xffff;
        dat_33706a.field_04d8[dat_33706a.field_18be].field_30 =
            WORM.field_30;
        dat_33706a.field_18f6 = 0x204e20;
        dat_33706a.field_18ea = WORM.field_18;
        if (WORM.field_30 <= 0)
            dat_33706a.field_18ea -= 0x1c00;
        dat_33706a.field_18ee = WORM.field_1c + 0xe00;
        dat_33706a.field_18f2 = 1;
        sub_11f494(dat_33706a.field_18be, WORM.field_70);
        sub_13b472(11, sub_118357(dat_33706a.field_1876), 255,
                   dat_33706a.field_1876);
    }
}

/* 0x11f6a8: takes over the position of a worm that is moving, running the
 * rush at animation 27, and moves it on while field_18fa is set. The original's
 * exits jump to the epilogue in 0x118413; ours differs by more than that, 3
 * bytes shorter. */
void sub_11f6a8(int worm)
{
    if (dat_33706a.field_04d8[worm].field_3c != 0
        || dat_33706a.field_04d8[worm].field_04 != 0
        || dat_33706a.field_04d8[worm].field_38 != 0) {
        dat_33706a.field_04d8[worm].field_20 =
            dat_33706a.field_04d8[worm].field_18;
        dat_33706a.field_04d8[worm].field_24 =
            dat_33706a.field_04d8[worm].field_1c;
        if (dat_33706a.field_04d8[worm].field_04 == 27)
            sub_11f4d7(dat_33706a.field_04d8[worm].field_18,
                       dat_33706a.field_04d8[worm].field_1c);
    }
    if (dat_33706a.field_18fa != 0) {
        dat_33706a.field_04d8[worm].field_18 +=
            dat_33706a.field_04d8[worm].field_10;
        if (dat_33706a.field_04d8[worm].field_48 == 31)
            dat_33706a.field_04d8[worm].field_1c +=
                dat_33706a.field_04d8[worm].field_14;
        dat_33706a.field_04d8[worm].field_20 =
            dat_33706a.field_04d8[worm].field_18;
        dat_33706a.field_04d8[worm].field_24 =
            dat_33706a.field_04d8[worm].field_1c;
    }
}

/* 0x11f765: counts field_1916 down, and looks over the worms still in the game:
 * the first at animation 10 starts it again, with a call of 0x11825b, and
 * ends the loop; those before it without energy have field_78 set. The
 * original enters the loop by a jump to its test; no ordinary loop form tried
 * does. */
void sub_11f765(void)
{
    int i;

    if (dat_33706a.field_1916 != 0) {
        dat_33706a.field_1b12 = 50;
        dat_33706a.field_1916--;
    }
    i = 0;
    while (i < 16) {
        if (dat_33706a.field_04d8[i].field_18 != 0) {
            if (dat_33706a.field_04d8[i].field_04 == 10) {
                sub_11825b();
                dat_33706a.field_1b12 = 50;
                dat_33706a.field_1916 = 128;
                i = 16;
            } else if (dat_33706a.field_04d8[i].field_64 == 0) {
                dat_33706a.field_04d8[i].field_78 = 1;
            }
        }
        i++;
    }
}

/* 0x11f7e4: notes that the current worm has hurt worm dat_17222c - 1
 * (inferred): sets flags for what is remarkable about it, and leaves in the
 * victim's field_74 who it was. */
void sub_11f7e4(void)
{
    int victim;

    victim = dat_17222c - 1;
    if (dat_33706a.field_1abe == 0 && victim / 4 != dat_33706a.field_187a)
        dat_33706a.field_1abe = 1;
    if (victim == dat_33706a.field_1876)
        dat_33706a.field_1ab2 = 1;
    if (victim / 4 == dat_33706a.field_187a) {
        dat_33706a.field_1ab6 = 1;
    } else {
        if (sub_128021(0, 1) == 0) {
            dat_16f6f0 = victim;
            dat_33706a.field_1ac6 = 1;
        }
        if (dat_172230 == WORM.field_70)
            dat_33706a.field_1aaa = 1;
    }
    if (victim == dat_33706a.field_1ada) {
        dat_16f6f8 = dat_33706a.field_1ada;
        dat_33706a.field_1ad6 = 1;
    }
    dat_33706a.field_1ada = victim;
    dat_33706a.field_04d8[victim].field_74 = dat_33706a.field_1876;
}

/* 0x11f8c7: sets dat_343658 if the other worms still in the game together lose
 * more than the current one: of each, its damage up to its energy. The
 * original keeps field_1876 in EBP over the loop and its own share in ESI, and
 * ends in a jump to the epilogue in 0x118413. */
void sub_11f8c7(void)
{
    int i, own, others;

    others = 0;
    own = WORM.field_68 > WORM.field_64 ? WORM.field_64 : WORM.field_68;
    dat_343658 = 0;
    for (i = 0; i < 16; i++) {
        if (dat_33706a.field_04d8[i].field_18 != 0
            && i != dat_33706a.field_1876)
            others += dat_33706a.field_04d8[i].field_68
                              > dat_33706a.field_04d8[i].field_64
                          ? dat_33706a.field_04d8[i].field_64
                          : dat_33706a.field_04d8[i].field_68;
    }
    if (others > own)
        dat_343658 = 1;
}
