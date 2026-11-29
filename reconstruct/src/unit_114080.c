/* WRMS.EXE (Worms, Team17, 1995), code object, 0x114080-0x114737. In the same
 * translation unit as unit_11041d.c (docs/units.md). */
#include <stdint.h>

#include "worms.h"

/* 20-byte entries; the copies below leave field_0c alone. */
typedef struct {
    int32_t field_00;
    void (*field_04)(void);
    int32_t field_08;
    int32_t field_0c;
    int32_t field_10;      /* the weapon it stands for, inferred */
} entry16f3b4_t;
STATIC_ASSERT(entry16f3b4_t_size, sizeof(entry16f3b4_t) == 0x14);

/* Text in the data object. */
extern char dat_1646fa[], dat_164b9f[], dat_164bc8[], dat_164ec4[];
extern char dat_164175[], dat_164322[], dat_164365[];

extern char *dat_16e124[];
extern int32_t dat_16dcbb, dat_16dce3, dat_16dd47, dat_16dd67, dat_16dd77;
extern int32_t dat_16dd8f, dat_16ddaf, dat_16ddb7;
extern int32_t dat_16f384, dat_16f3b0, dat_16f6fc;
extern entry16f3b4_t dat_16f3b4[];
extern int32_t dat_171ba0;
extern uint8_t dat_174f90[];
extern int32_t dat_3354b8, dat_3354d0, dat_3354e0;
extern uint8_t dat_342c11, dat_342c23, dat_342c25;

extern void sub_11632f(void);
extern void sub_11a30c(char *text, int n, int time);
extern void sub_11a349(char *text);
extern void sub_11a9d8(void);
extern void sub_1152d1(void);
extern void sub_120579(void *data);
extern void sub_13c408(void);
extern int sub_13c459(void);

void sub_1144c0(void);
void sub_11451c(void);
void sub_114578(void);
void sub_114662(void);

/* 0x114080: centres one of 45 texts in a 40-character line and queues it.
 * The plain fill becomes __STOSB; postincrement loops fix that and the loop
 * layouts, but swap the name/count registers, so the plain form stays. */
void sub_114080(void)
{
    const char *name;
    const char *end;
    int n;
    int pos;

    name = dat_16e124[sub_128021(0, 45)];
    for (n = 0; n < 40; n++)
        dat_164ec4[n] = ' ';
    for (n = 0, end = name; *end != 0; end++)
        n++;
    pos = (40 - n) / 2;
    end = name + n;
    while (name != end)
        dat_164ec4[pos++] = *name++;
    sub_11a30c(dat_164ec4, 0, 200);
}

/* 0x1140ee: the screen between two rounds. Register allocation and stores
 * differ; caching dat_16dcc3 removes loads but not the mismatch. The original
 * also exits through the shared 0x111478 epilogue, unavailable here. */
void sub_1140ee(void)
{
    int seed;
    int i;

    if (dat_16f3b0 != 0) {
        dat_16f3b0--;
        dat_3354dc = 0;
    }
    if (dat_16dcbb != 0) {
        dat_16dcbb = 0;
        dat_16dd47 = 0;
        dat_16dd67 = 0;
        dat_16dd4b = 176;
        sub_13d102();
        dat_16ddb7 = -1;
        sub_110010(sub_13c459(), 0);
        sub_13c408();
        sub_13d13e();
    }
    if (dat_16dccb == 0 || dat_16dcc3 != 0)
        return;
    if (dat_16f384 == 0 && dat_342c11 != 0 && dat_33706a.field_18a2 == 0 && dat_17278c == 0) {
        sub_11632f();
        dat_16dce3 = dat_16dcc3;
        dat_16dd3f = 1;
        dat_33706a.field_18a2 = 1;
        for (i = 26; i < 40; i++)
            dat_1642f9[i] = ' ';
        dat_164313[0] = '?';
        sub_111915(dat_1642f9, dat_1c6a50);
        dat_33706a.field_18a6 = 0;
    } else if (dat_33706a.field_18a2 == 0 && dat_16dcc3 == 0 && dat_17206b >= 0) {
        sub_11a349(dat_164322);
        dat_3354fc = 1;
    } else if (dat_17278c != 0) {
        dat_16dccb = dat_33706a.field_1872 = 99;
    } else {
        dat_16dccb = dat_33706a.field_1872 = 0x225;
    }
    if (dat_16f384 == 0 && (dat_342c25 != 0 || dat_3354dc != 0 || dat_16dd33 != 0)
        && dat_33706a.field_18a2 == 0) {
        dat_16f3b0 = 10;
        if (dat_3354dc != 0 && dat_171ba0 != 0 && dat_16dce3 == 2)
            dat_16dce3 = dat_33706a.field_18a2;
        for (i = 0; i < 14; i++)
            dat_164365[i] = dat_164313[i];
        dat_16dd33 = 0;
        sub_113137();
        seed = sub_128055(dat_164313);
        for (i = 0; i < 14; i++)
            dat_16433c[i] = dat_164313[i];
        dat_16dd6b = 1;
        if (dat_16ddaf == 0)
            sub_1152d1();
        if (dat_16f3a8 < 0) {
            sub_112e3c(seed);
            if (dat_16f3a4 != 0)
                sub_113f98();
        } else {
            sub_113f98();
        }
        dat_16dd6b = 0;
        if (dat_16f6fc != 0)
            dat_16f384 = 1;
        if (dat_17278c != 0)
            dat_16dccb = dat_33706a.field_1872 = 99;
        else
            dat_16dccb = dat_33706a.field_1872 = 0x225;
        dat_33706a.field_1b16 = 1;
        dat_33706a.field_1a8e = 0;
    }
    if (dat_33706a.field_18a2 != 0)
        return;
    dat_16dccb--;
    if (dat_16dccb != 0 && dat_3354e0 == 0 && dat_342c23 == 0)
        return;
    sub_13d102();
    if (dat_17278c != 0) {
        if (dat_16dd77 != 0)
            sub_110096(17, 255);
        else
            sub_110096(16, 255);
    } else if (dat_16dd8f != -1) {
        sub_110096(18, 255);
        dat_16dd8f = -1;
    } else {
        sub_110096(dat_3354d0, 255);
    }
    sub_13d13e();
    dat_16f384 = 0;
    dat_16dd77 = 0;
    dat_33706a.field_185c = 1;
    dat_16dccb = 0;
    dat_33706a.field_1872 = dat_33706a.field_18d2;
    dat_33706a.field_1a8e = 100;
    dat_33706a.field_1858 = 2;
    sub_120579(dat_174f90);
    dat_3354fc = 1;
    dat_3354e4 = 1;
    sub_114080();
    sub_11a30c(dat_164175, dat_33706a.field_1876, 50);
    for (i = 0; i < 12; i++)
        dat_3354bc[i] = dat_164313[i];
    dat_3354b8 = 25;
    dat_16dda7 = 350;
}

/* 0x1144c0: entry 5 takes entry 25 or 28, by a flag of the current worm. */
void sub_1144c0(void)
{
    int from;

    if (dat_33706a.field_04d8[dat_33706a.field_1876].field_90 != 0)
        from = 25;
    else
        from = 28;
    dat_16f3b4[5].field_00 = dat_16f3b4[from].field_00;
    dat_16f3b4[5].field_04 = dat_16f3b4[from].field_04;
    dat_16f3b4[5].field_08 = dat_16f3b4[from].field_08;
    dat_16f3b4[5].field_10 = dat_16f3b4[from].field_10;
}

/* 0x11451c */
void sub_11451c(void)
{
    int from;

    if (dat_33706a.field_04d8[dat_33706a.field_1876].field_94 != 0)
        from = 24;
    else
        from = 27;
    dat_16f3b4[3].field_00 = dat_16f3b4[from].field_00;
    dat_16f3b4[3].field_04 = dat_16f3b4[from].field_04;
    dat_16f3b4[3].field_08 = dat_16f3b4[from].field_08;
    dat_16f3b4[3].field_10 = dat_16f3b4[from].field_10;
}

/* 0x114578 */
void sub_114578(void)
{
    int from;

    if (dat_33706a.field_04d8[dat_33706a.field_1876].field_98 != 0)
        from = 26;
    else
        from = 29;
    dat_16f3b4[9].field_00 = dat_16f3b4[from].field_00;
    dat_16f3b4[9].field_04 = dat_16f3b4[from].field_04;
    dat_16f3b4[9].field_08 = dat_16f3b4[from].field_08;
    dat_16f3b4[9].field_10 = dat_16f3b4[from].field_10;
}

/* 0x1145d4: turns the cheat on. */
void sub_1145d4(void)
{
    int i;

    for (i = 0; i < 16; i++) {
        dat_33706a.field_04d8[i].field_90 = 1;
        dat_33706a.field_04d8[i].field_94 = 1;
        dat_33706a.field_04d8[i].field_98 = 1;
    }
    sub_11451c();
    sub_1144c0();
    sub_114578();
    if (dat_16dd73 == 0)
        sub_11a349(dat_164b9f);
    dat_16dd73 = 1;
    dat_33706a.field_1208[0][20] = -1;
    dat_33706a.field_1208[1][20] = -1;
    dat_33706a.field_1208[2][20] = -1;
    dat_33706a.field_1208[3][20] = -1;
    dat_33706a.field_1208[0][19] = -1;
    dat_33706a.field_1208[1][19] = -1;
    dat_33706a.field_1208[2][19] = -1;
    dat_33706a.field_1208[3][19] = -1;
}

/* 0x114662: takes the first of 19 entries whose weapon the team has, or the
 * skipped turn. Team-row scaling, the loop's initial jump and fallback register
 * allocation differ; the direct typed access stays. */
void sub_114662(void)
{
    int saved;
    int i;

    saved = dat_17278c;
    dat_17278c = 1;
    for (i = 0; i < 19; i++) {
        if (dat_33706a.field_1208[dat_33706a.field_187a][dat_16f3b4[i].field_10] != 0) {
            dat_16f3b4[i].field_04();
            break;
        }
    }
    if (i == 19) {
        sub_11a9d8();
        dat_33706a.field_197e = 61;
        dat_33706a.field_1982 = dat_1646fa;
    }
    dat_17278c = saved;
}

/* 0x1146e1: turns the cheat off. */
void sub_1146e1(void)
{
    int i;

    for (i = 0; i < 16; i++) {
        dat_33706a.field_04d8[i].field_90 = 0;
        dat_33706a.field_04d8[i].field_94 = 0;
        dat_33706a.field_04d8[i].field_98 = 0;
    }
    sub_11451c();
    sub_1144c0();
    sub_114578();
    if (dat_16dd73 != 0) {
        sub_11a349(dat_164bc8);
        sub_114662();
    }
    dat_16dd73 = 0;
}
