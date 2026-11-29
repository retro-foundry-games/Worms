/* WRMS.EXE (Worms, Team17, 1995), code object, 0x113216-0x113b27. In the same
 * translation unit as unit_11041d.c (docs/units.md). */
#include <stdint.h>

#include "worms.h"

typedef struct {
    int32_t field_00;
    uint8_t pad_04[0x14];
} rec35a9b0_t;
STATIC_ASSERT(rec35a9b0_t_size, sizeof(rec35a9b0_t) == 0x18);

#pragma pack(1)
typedef struct {
    int32_t field_00;
    uint8_t pad_04[0x0e];
} rec1d0f50_t;
#pragma pack()
STATIC_ASSERT(rec1d0f50_t_size, sizeof(rec1d0f50_t) == 0x12);

typedef struct {
    int32_t field_00, field_04, field_08, field_0c;
} rec1fd0b0_t;
STATIC_ASSERT(rec1fd0b0_t_size, sizeof(rec1fd0b0_t) == 0x10);

/* The words a landscape can be asked for by, and two further codes. */
extern char dat_16049a[], dat_1604a1[], dat_1604a6[], dat_1604ad[], dat_1604b4[];
extern char dat_1604ba[], dat_1604c0[], dat_1604c6[], dat_1604ce[], dat_1604d3[];
extern char dat_1604d9[], dat_1604dd[], dat_1604e3[], dat_1604eb[], dat_1604f5[];
extern char dat_1604fa[], dat_1604fe[];

extern int32_t dat_16dcdf, dat_16dd2f, dat_16dd33, dat_16dd37, dat_16dd3f, dat_16dd6b;
extern int32_t dat_16f390, dat_16f3a8, dat_16f6a0, dat_16f6a4, dat_16f6a8, dat_16f6ac;
extern int32_t dat_16f6b4;
extern int32_t dat_1719e4[21];
extern int32_t dat_171ba4, dat_171ba8;
extern int32_t dat_172308;
extern uint8_t dat_1c5150[];
extern rec1d0f50_t dat_1d0f50[1024];
extern int32_t dat_1fd090[8];
extern rec1fd0b0_t dat_1fd0b0[8];
extern uint8_t dat_201db0[][320];
extern char dat_3354bc[];
extern int32_t dat_3354d4;
extern rec35a9b0_t dat_35a9b0[128];
extern int32_t dat_35b5b0[8];
extern int32_t dat_35b8fc;

extern void sub_113f98(void);
extern uint8_t sub_11634e(void);
extern void sub_118ac6(void);
extern int sub_128055(const char *text);
extern void sub_129dd7(void);
extern void sub_129eb7(void);
extern int sub_14a340(const char *a, const char *b);

void sub_113635(void);
void sub_113934(void);

/* 0x113216: one key of the landscape code being typed. The mode-3 assignment
 * is tail-merged, and the shared 0x111478 epilogue is unavailable here. */
void sub_113216(void)
{
    int c;
    int i;

    if (dat_33706a.field_18a2 == 0)
        return;
    c = sub_11634e();
    if ((c >= '0' && c <= '9') || (c >= 'A' && c <= 'Z') || c == 1 || c == ' ') {
        if (c != 1) {
            if (dat_33706a.field_18a6 >= 10)
                dat_33706a.field_18a6 = 9;
            dat_164313[dat_33706a.field_18a6] = c;
            if (dat_33706a.field_18a6 < 10)
                dat_33706a.field_18a6++;
        }
        sub_111915(dat_1642f9, dat_1c6a50);
    }
    if (c == 8 && dat_33706a.field_18a6 != 0) {
        if (dat_33706a.field_18a6 != 9 || (uint8_t)dat_164313[dat_33706a.field_18a6] == ' ')
            dat_33706a.field_18a6--;
        dat_164313[dat_33706a.field_18a6] = ' ';
        sub_111915(dat_1642f9, dat_1c6a50);
    }
    if (c == '\n') {
        dat_16dd3f = 0;
        dat_16f3a8 = -1;
        dat_33706a.field_18a2 = 0;
        dat_16dd6b = 1;
        dat_164313[dat_33706a.field_18a6] = 0;
        dat_16433c[dat_33706a.field_18a6] = 0;
        sub_113934();
        dat_16dd2f = sub_128055(dat_164313);
        if (!sub_14a340(dat_16049a, dat_164313)) {
            dat_16f3a8 = 0;
            sub_11319f();
        } else if (!sub_14a340(dat_1604a1, dat_164313)) {
            dat_16f3a8 = 2;
            sub_11319f();
        } else if (!sub_14a340(dat_1604a6, dat_164313)) {
            dat_16f3a8 = 1;
            sub_11319f();
        } else if (!sub_14a340(dat_1604ad, dat_164313)) {
            dat_16f3a8 = 4;
            sub_11319f();
        } else if (!sub_14a340(dat_1604b4, dat_164313)) {
            dat_16f3a8 = 3;
            sub_11319f();
        } else if (!sub_14a340(dat_1604ba, dat_164313)) {
            dat_16f3a8 = 5;
            sub_11319f();
        } else if (!sub_14a340(dat_1604c0, dat_164313)) {
            dat_16f3a8 = 6;
            sub_11319f();
        } else if (!sub_14a340(dat_1604c6, dat_164313)) {
            dat_16f3a8 = 7;
            sub_11319f();
        } else if (!sub_14a340(dat_1604ce, dat_164313)) {
            dat_16f3a8 = 8;
            sub_11319f();
        } else if (!sub_14a340(dat_1604d3, dat_164313)) {
            dat_16f3a8 = 9;
            sub_11319f();
        } else if (!sub_14a340(dat_1604d9, dat_164313)) {
            dat_16dd37 = 1;
            dat_16f3a8 = 3;
            sub_11319f();
        } else if (dat_171ba4 == 0) {
            if (!sub_14a340(dat_1604dd, dat_164313)) {
                dat_16f3a8 = 10;
                sub_11319f();
            } else if (!sub_14a340(dat_1604e3, dat_164313)) {
                dat_16f3a8 = 11;
                sub_11319f();
            } else if (!sub_14a340(dat_1604eb, dat_164313)) {
                dat_16f3a8 = 12;
                sub_11319f();
            } else if (!sub_14a340(dat_1604f5, dat_164313)) {
                dat_16f3a8 = 13;
                sub_11319f();
            }
        }
        if (!sub_14a340(dat_1604fa, dat_164313)) {
            dat_16f3a8 = -1;
            sub_113137();
            dat_16dd2f = sub_128055(dat_164313);
        } else if (!sub_14a340(dat_1604fe, dat_164313)) {
            for (i = 0; i < 14; i++)
                dat_16433c[i] = dat_164313[i] = dat_3354bc[i];
            dat_16dd2f = sub_128055(dat_164313);
        } else if (dat_171ba4 == 0) {
            sub_1131b2(dat_164313);
        }
        if (dat_16f3a8 == -1) {
            for (i = 0; i < 14;)
                dat_16433c[i++] = ' ';
            for (i = 0; i < 14; i++)
                dat_16433c[i] = dat_164313[i];
            sub_112e3c(dat_16dd2f);
            if (dat_16f3a4 != 0)
                sub_113f98();
            dat_33706a.field_1872 = 0x225;
            dat_33706a.field_1b16 = 1;
            dat_33706a.field_1a8e = 0;
        } else {
            dat_16dd33 = 1;
        }
        dat_16dd6b = 0;
    }
    dat_33550c = 0x1400;
    dat_3354fc = 100;
    dat_3354e4 = 1;
}

/* 0x113635: sets the 16 worms up. Field scheduling and the signed i / 4
 * differ, and the original jumps to the shared 0x111478 epilogue. */
void sub_113635(void)
{
    int i;

    for (i = 0; i < 16; i++) {
        dat_33706a.field_04d8[i].field_a4 = dat_201db0[0];
        dat_33706a.field_04d8[i].field_a8 = dat_201db0[0];
        dat_33706a.field_04d8[i].field_18 = 1;
        dat_33706a.field_04d8[i].field_20 = 1;
        dat_33706a.field_04d8[i].field_70 = 50;
        dat_33706a.field_04d8[i].field_24 = 10;
        dat_33706a.field_04d8[i].field_00 = 0;
        dat_33706a.field_04d8[i].field_04 = 0;
        dat_33706a.field_04d8[i].field_08 = 0;
        dat_33706a.field_04d8[i].field_1c = 0;
        dat_33706a.field_04d8[i].field_9c = 0;
        dat_33706a.field_04d8[i].field_a0 = 0;
        dat_33706a.field_04d8[i].field_28 = 0;
        dat_33706a.field_04d8[i].field_30 = 0;
        dat_33706a.field_04d8[i].field_34 = 0;
        dat_33706a.field_04d8[i].field_3c = 0;
        dat_33706a.field_04d8[i].field_44 = 0;
        dat_33706a.field_04d8[i].field_50 = 0;
        dat_33706a.field_04d8[i].field_10 = 0;
        dat_33706a.field_04d8[i].field_4c = 0;
        dat_33706a.field_04d8[i].field_68 = 0;
        dat_33706a.field_04d8[i].field_6c = 0;
        dat_33706a.field_04d8[i].field_38 = 0;
        dat_33706a.field_04d8[i].field_60 = 0;
        dat_33706a.field_04d8[i].field_7c = 0;
        dat_33706a.field_04d8[i].field_84 = 0;
        dat_33706a.field_04d8[i].field_80 = 0;
        dat_33706a.field_04d8[i].field_90 = 0;
        dat_33706a.field_04d8[i].field_94 = 0;
        dat_33706a.field_04d8[i].field_98 = 0;
        dat_33706a.field_04d8[i].field_14 = 0x100;
        dat_33706a.field_04d8[i].field_48 = 4;
        dat_33706a.field_04d8[i].field_74 = -1;
        dat_33706a.field_04d8[i].field_64 = dat_16dcef[i / 4];
        dat_33706a.field_04d8[i].field_78 = 16;
        dat_33706a.field_04d8[i].field_88 = 150;
        dat_33706a.field_04d8[i].field_8c = 1;
    }
    dat_33706a.field_189a = 150;
    dat_33706a.field_199a = 1;
    dat_16f6a0 = 0;
    dat_16f6a4 = 0;
    dat_16f6a8 = 0;
    dat_33706a.field_19e2[0] = 3;
    dat_33706a.field_19e2[1] = 3;
    dat_33706a.field_19e2[2] = 3;
    dat_33706a.field_19e2[3] = 3;
    dat_16f6ac = 0;
    dat_33706a.field_187a = (sub_128021(0, dat_16dcd3 - 1) - 1) & 3;
    sub_118ac6();
    dat_33706a.field_04d8[dat_33706a.field_1876].field_48 = 0;
    dat_33706a.field_197e = 0;
    dat_33706a.field_1982 = dat_164374[0];
    sub_11147f();
    sub_11158f();
}

/* 0x1137fb: every team gets the 22 stock counts. */
void sub_1137fb(void)
{
    int i;

    for (i = 0; i < 21; i++) {
        dat_33706a.field_1208[0][i] = dat_1719e4[i];
        dat_33706a.field_1208[1][i] = dat_1719e4[i];
        dat_33706a.field_1208[2][i] = dat_1719e4[i];
        dat_33706a.field_1208[3][i] = dat_1719e4[i];
    }
    dat_33706a.field_1208[0][21] = dat_171ba8;
    dat_33706a.field_1208[1][21] = dat_171ba8;
    dat_33706a.field_1208[2][21] = dat_171ba8;
    dat_33706a.field_1208[3][21] = dat_171ba8;
}

/* 0x11383f: keeps the counts that are -1 and zeroes the rest. Its final
 * stores tail-merge into 0x1137fb; the original uses EDX and its own ret. */
void sub_11383f(void)
{
    int i;
    int n;

    for (i = 0; i < 21; i++) {
        n = dat_1719e4[i];
        if (n != -1)
            n = 0;
        dat_33706a.field_1208[0][i] = n;
        dat_33706a.field_1208[1][i] = n;
        dat_33706a.field_1208[2][i] = n;
        dat_33706a.field_1208[3][i] = n;
    }
    n = dat_171ba8;
    if (n != -1)
        n = 0;
    dat_33706a.field_1208[0][21] = n;
    dat_33706a.field_1208[1][21] = n;
    dat_33706a.field_1208[2][21] = n;
    dat_33706a.field_1208[3][21] = n;
}

/* 0x113896: adds the stock counts that are not -1. Loop/final register
 * allocation and the shared 0x111478 epilogue differ. */
void sub_113896(void)
{
    int i;

    for (i = 0; i < 21; i++) {
        if (dat_1719e4[i] != -1) {
            dat_33706a.field_1208[0][i] += dat_1719e4[i];
            dat_33706a.field_1208[1][i] += dat_1719e4[i];
            dat_33706a.field_1208[2][i] += dat_1719e4[i];
            dat_33706a.field_1208[3][i] += dat_1719e4[i];
        }
    }
    if (dat_171ba8 != -1) {
        dat_33706a.field_1208[0][21] += dat_171ba8;
        dat_33706a.field_1208[1][21] += dat_171ba8;
        dat_33706a.field_1208[2][21] += dat_171ba8;
        dat_33706a.field_1208[3][21] += dat_171ba8;
    }
}

/* 0x113934: clears what a round leaves behind. Some fills become __STOSB or
 * __STOSD, and register allocation and the 0x111478 epilogue differ. */
void sub_113934(void)
{
    int i;

    sub_11870d();
    dat_16f6b4 = -1;
    sub_110456();
    sub_129dd7();
    dat_16f390 = 0;
    dat_33706a.field_1ada = 16;
    dat_16f37c = 0;
    dat_33706a.field_18d6 = 1;
    dat_33706a.field_18ce = 1;
    dat_33706a.field_1b12 = 0;
    dat_16dcdf = 100;
    sub_129eb7();
    sub_113635();
    sub_11267e();
    for (i = 0; i < 0x3200; i++)
        dat_1c5150[i] = 0x80;
    dat_3354d4 = 0x50000;
    sub_111c5c();
    sub_1169c7();
    dat_33706a.field_1abe = 0;
    dat_33706a.field_1986 = 0;
    dat_35b8fc = sub_128021(2, 5);
    dat_172308 = 0;
    dat_33706a.field_1986 = 0;
    dat_33706a.field_198a = 0;
    dat_33706a.field_199a = 1;
    for (i = 0; i < 4; i++)
        dat_33706a.field_1af2[i] = 0;
    for (i = 0; i < 10; i++)
        dat_33706a.field_0000[i].field_00 = 0;
    for (i = 0; i < 8; i++)
        dat_33706a.field_0fc8[i].field_00 = 0;
    dat_33706a.field_0fc8[9].field_00 = 0;
    for (i = 0; i < 32; i++)
        dat_33706a.field_1368[i].field_00 = 0;
    for (i = 11; i < 16; i++)
        dat_33706a.field_0fc8[i].field_00 = 0;
    for (i = 0; i < 8; i++)
        dat_1fd090[i] = 0;
    for (i = 0; i < 8; i++)
        dat_35b5b0[i] = 0;
    for (i = 0; i < 128; i++)
        dat_35a9b0[i].field_00 = 0;
    dat_33706a.field_1768[0].field_00 = 0;
    for (i = 0; i < 24; i++) {
        dat_33706a.field_0118[i].field_00 = 0;
        dat_33706a.field_0118[i].field_10 = 0;
        dat_33706a.field_0118[i].field_14 = 0;
        dat_33706a.field_0118[i].field_18 = 0;
        dat_33706a.field_0118[i].field_20 = 0;
    }
    for (i = 0; i < 1024; i++)
        dat_1d0f50[i].field_00 = 0;
    for (i = 0; i < 8; i++) {
        dat_1fd0b0[i].field_00 = 0x41;
        dat_1fd0b0[i].field_04 = 0x42;
        dat_1fd0b0[i].field_08 = 0x43;
        dat_1fd0b0[i].field_0c = 0x44;
    }
}
