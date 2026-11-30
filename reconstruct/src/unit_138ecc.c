/* WRMS.EXE (Worms, Team17, 1995), code object, 0x138ecc-0x13974d: the end of
 * the translation unit of unit_1354cc.c, after unit_1354cc.c: 0x138ecc ends in
 * jumps to the epilogue at 0x138449. Inferred: the computer player's turn. The
 * unit ends here: at 0x13974d a path's text lies in the code, and no jump out
 * of 0x13976f-0x139f00 into this unit was found. The tables of 0x138ecc's
 * switch, 30 words of values from 0x138e14 and 31 dwords from 0x138e50, lie
 * ahead of it. bytematch.py has the 34 bytes from 0x13974d in DATA, to keep
 * them out of 0x139653. */
/* wcc-flags: -zq -ox -s -5r */
#include <stdint.h>
#include <stdlib.h>

#include "worms.h"

/* 0x138ecc: a tick of the computer's turn, by its state dat_1726dc; each step
 * moves it on once it is done, and 0 does nothing. From 1, 0x1378bf plans a
 * walk leftwards (1), then rightwards (2); where it gives 1, states 900 to 910
 * leftwards or 950 to 960 rightwards walk to dat_35b984, ask 0x13770f, walk on
 * to dat_35b978 and end at 0; one who ends more than 2 pixels off dat_35b984,
 * or whom neither walk suits, goes to 5. 5 and 7 plan 0x137d29's walk each way
 * and 8 walks it (0x1383eb). Then 0x1389af (9) and 0x13865e (10), whose aim
 * 110 fires (0x138d93). Then 0x137248 (11), which looks for a shot with weapon
 * 6 and may make it 0x27: 100 fires 0x27; 200 fires weapon 6, after which 205
 * to 230 walk off as 5 to 8 do and 240 looks again, firing a shot found as
 * weapon 6 (100) and else setting the velocity to 0 and -0x2ee0 for 400 to
 * fire with 0x1359c6. Without a shot, 90 and 91 look for shots with weapons 0
 * and 4; where both miss by more than 0x400 (92), 0x138bee (700 and 710 fire
 * it) or 0x1389af with divisor 2 (110) may be used; else 0x137437 picks one
 * for 100, or 800 and then 500, at which it stays, choose weapon 0x3d and
 * press space. Kept, not matched: alone it differs in the jumps to the
 * epilogue at 0x138449. In a copy of unit_1354cc.c with the text after the
 * includes of this file appended, it has the original's length and bytes, and
 * only the jump table's first entry, which goes to 0x138449 in 0x1383eb,
 * reaches a place 1 byte further. The judge stops there and cannot check the
 * reference to the table of words; compared apart, the 30 words and the other
 * 30 entries are the original's. */
void sub_138ecc(void)
{
    switch (dat_1726dc) {
    case 1:
        if (sub_1378bf(-1))
            dat_1726dc = 900;
        else
            dat_1726dc = 2;
        break;
    case 2:
        if (sub_1378bf(1))
            dat_1726dc = 950;
        else
            dat_1726dc = 5;
        break;
    case 5:
        sub_137d29(-1);
        dat_1726dc = 7;
        break;
    case 7:
        sub_137d29(1);
        dat_1726dc = 8;
        break;
    case 8:
        if (sub_1383eb()) {
            dat_1726ec = 8;
            dat_35ba28 = dat_33706a.field_04d8[dat_1726d0].field_18 - 0x200;
            dat_35ba2c = dat_33706a.field_04d8[dat_1726d0].field_1c - 0xc00;
            dat_1726dc = 9;
        }
        break;
    case 9:
        if (sub_1389af(1)) {
            dat_1726ec = 8;
            dat_35ba28 = dat_33706a.field_04d8[dat_1726d0].field_18 - 0x200;
            dat_35ba2c = dat_33706a.field_04d8[dat_1726d0].field_1c - 0xc00;
            dat_1726dc = 110;
        } else {
            dat_1726dc = 10;
        }
        break;
    case 10:
        if (sub_13865e())
            dat_1726dc = 110;
        else
            dat_1726dc = 11;
        break;
    case 11:
        if (sub_137248(0)) {
            sub_13738c();
            if (dat_35ba58 != 6)
                dat_1726dc = 100;
            else
                dat_1726dc = 200;
        } else {
            dat_1726dc = 90;
        }
        break;
    case 90:
        sub_137155();
        dat_1726dc = 91;
        break;
    case 91:
        sub_1371bc();
        dat_1726dc = 92;
        break;
    case 92:
        if (dat_35b9cc > 0x400 && dat_35b9f4 > 0x400) {
            if (sub_138bee()) {
                dat_1726ec = 8;
                dat_35ba28 = dat_33706a.field_04d8[dat_1726d0].field_18
                             - 0x200;
                dat_35ba2c = dat_33706a.field_04d8[dat_1726d0].field_1c
                             - 0xc00;
                dat_1726dc = 700;
                break;
            }
            if (sub_1389af(2)) {
                dat_1726ec = 8;
                dat_35ba28 = dat_33706a.field_04d8[dat_1726d0].field_18
                             - 0x200;
                dat_35ba2c = dat_33706a.field_04d8[dat_1726d0].field_1c
                             - 0xc00;
                dat_1726dc = 110;
                break;
            }
        }
        if (sub_137437()) {
            sub_13738c();
            dat_1726dc = 100;
        } else {
            dat_1726dc = 800;
        }
        break;
    case 100:
        if (sub_1370f4())
            dat_1726dc = 0;
        break;
    case 110:
        if (sub_138d93())
            dat_1726dc = 0;
        break;
    case 200:
        if (sub_1370f4())
            dat_1726dc = 205;
        break;
    case 205:
        if (dat_33706a.field_1b12 == 0 && dat_33706a.field_18ce != 0)
            dat_1726dc = 210;
        break;
    case 210:
        sub_137d29(-1);
        dat_1726dc = 220;
        break;
    case 220:
        sub_137d29(1);
        dat_1726dc = 230;
        break;
    case 230:
        if (sub_1383eb()) {
            dat_1726ec = 8;
            dat_35ba28 = dat_33706a.field_04d8[dat_1726d0].field_18 - 0x200;
            dat_35ba2c = dat_33706a.field_04d8[dat_1726d0].field_1c - 0xc00;
            dat_1726dc = 240;
        }
        break;
    case 240:
        if (sub_137248(1)) {
            sub_13738c();
            dat_35ba58 = 6;
            dat_1726dc = 100;
        } else {
            dat_35ba44 = 0;
            dat_35ba48 = -0x2ee0;
            dat_1726dc = 400;
        }
        break;
    case 400:
        if (sub_1359c6(64, 1, 150, 0))
            dat_1726dc = 0;
        break;
    case 500:
        if (sub_135aa3(0x3d, 50, 1))
            dat_342bd8[0x39] = 1;
        break;
    case 700:
        if (sub_138d93())
            dat_1726dc = 710;
        break;
    case 710:
        if (sub_1359c6(64, 1, 150, 0))
            dat_1726dc = 0;
        break;
    case 800:
        dat_1726dc = 500;
        break;
    case 900:
        if (sub_137c20(dat_35b984, -1))
            dat_1726dc = 905;
        break;
    case 905:
        if (abs(dat_33706a.field_04d8[dat_1726d0].field_18 / 512
                - dat_35b984) > 2)
            dat_1726dc = 5;
        else if (sub_13770f())
            dat_1726dc = 910;
        break;
    case 910:
        if (sub_137c20(dat_35b978, 1))
            dat_1726dc = 0;
        break;
    case 950:
        if (sub_137c20(dat_35b984, 1))
            dat_1726dc = 955;
        break;
    case 955:
        if (abs(dat_33706a.field_04d8[dat_1726d0].field_18 / 512
                - dat_35b984) > 2)
            dat_1726dc = 5;
        else if (sub_13770f())
            dat_1726dc = 960;
        break;
    case 960:
        if (sub_137c20(dat_35b978, -1))
            dat_1726dc = 0;
        break;
    }
}

/* 0x1394ad: sets up entry i of field_110c from the shot the computer found:
 * where it starts, its velocity, moved on by 0x1362ab, and in field_1c the
 * ticks left of its dat_35ba3c. */
void sub_1394ad(int i)
{
    dat_33706a.field_110c[i].field_00 = dat_35ba28;
    dat_33706a.field_110c[i].field_04 = dat_35ba2c;
    dat_33706a.field_110c[i].field_10 = dat_35ba44;
    dat_33706a.field_110c[i].field_14 = dat_35ba48;
    dat_33706a.field_110c[i].field_1c =
        dat_35ba3c - sub_1362ab(&dat_33706a.field_110c[i].field_00,
                                &dat_33706a.field_110c[i].field_04,
                                &dat_33706a.field_110c[i].field_10,
                                &dat_33706a.field_110c[i].field_14);
}

/* 0x13950f: as 0x1394ad, for entry i of field_0fc8, but leaves its ticks in
 * dat_35b940. */
void sub_13950f(int i)
{
    dat_33706a.field_0fc8[i].field_00 = dat_35ba28;
    dat_33706a.field_0fc8[i].field_04 = dat_35ba2c;
    dat_33706a.field_0fc8[i].field_10 = dat_35ba44;
    dat_33706a.field_0fc8[i].field_14 = dat_35ba48;
    sub_1362ab(&dat_33706a.field_0fc8[i].field_00,
               &dat_33706a.field_0fc8[i].field_04,
               &dat_33706a.field_0fc8[i].field_10,
               &dat_33706a.field_0fc8[i].field_14);
    dat_35b940 = dat_35ba3c;
}

/* 0x13956d: while the computer plays at skill 0 with weapon 0, counts
 * dat_35b940 down; once it is below 0, gives (*x, *y) as the pixel hit,
 * (*hit_x, *hit_y), and returns 1. */
int sub_13956d(int *x, int *y, int *hit_x, int *hit_y)
{
    if (dat_1726d4 != 0 && dat_35ba58 == 0 && dat_1726d8 == 0
        && --dat_35b940 < 0) {
        *hit_x = *x;
        *hit_y = *y;
        return 1;
    }
    return 0;
}

/* 0x1395ad: 0x13950f's four stores alone. */
void sub_1395ad(int i)
{
    dat_33706a.field_0fc8[i].field_00 = dat_35ba28;
    dat_33706a.field_0fc8[i].field_04 = dat_35ba2c;
    dat_33706a.field_0fc8[i].field_10 = dat_35ba44;
    dat_33706a.field_0fc8[i].field_14 = dat_35ba48;
}

/* 0x1395eb: counts the ticks of the computer's turn in dat_35b944 and returns
 * 1 below 3000. From then on, chooses weapon 0x3d and then presses space, and
 * returns 0. */
int sub_1395eb(void)
{
    dat_35b944++;
    if (dat_35b944 < 3000)
        return 1;
    if (sub_135aa3(0x3d, 50, 1))
        dat_342bd8[0x39] = 1;
    return 0;
}

/* 0x13962e: whether dat_171d4c of the current worm's team is below 3
 * (inferred: the computer plays that team, at that skill). */
int sub_13962e(void)
{
    return dat_171d4c[dat_33706a.field_1876 / 4] < 3;
}

/* 0x139653: the computer player's tick, while the game is not held
 * (dat_17223c, dat_16dcc3, field_1b16) and field_18ce is not 0. Ends its turn
 * when the current worm is no longer the one it plays. While it plays, steps
 * 0x138ecc until 0x1395eb gives 0; else, for a team 0x13962e holds for, starts
 * a turn: takes the skill and the worm, fills dat_35b900 and starts at state
 * 1. Each tick of a turn first lets go of what the computer holds down
 * (0x13555c). */
void sub_139653(void)
{
    if (dat_17223c == 0 && dat_16dcc3 == 0 && dat_33706a.field_1b16 == 0
        && dat_33706a.field_18ce != 0) {
        if (dat_1726d4 != 0 && dat_33706a.field_1876 != dat_1726d0) {
            sub_13555c();
            dat_1726d4 = 0;
        }
        if (dat_1726d4 != 0) {
            dat_35ba0c++;
            sub_13555c();
            if (sub_1395eb())
                sub_138ecc();
        } else if (dat_171d4c[dat_33706a.field_1876 / 4] < 3) {
            sub_13555c();
            dat_1726d4 = 1;
            dat_1726d8 = dat_171d4c[dat_33706a.field_1876 / 4];
            dat_1726d0 = dat_33706a.field_1876;
            dat_35ba1c = 0;
            sub_136269();
            dat_1726dc = 1;
            dat_35b944 = 0;
            dat_35ba0c = 0;
        }
    }
}
