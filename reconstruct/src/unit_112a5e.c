/* WRMS.EXE (Worms, Team17, 1995), code object, 0x112a5e-0x113216. */
/* wcc-flags: -zq -oax -s -5r */
#include <stdint.h>
#include <string.h>
#pragma intrinsic(strcat)

/* 172-byte records, as in unit_110fe9.c. */
typedef struct {
    int32_t f_00;
    uint8_t pad_04[0xa8];
} rec_t;

/* 294-byte records whose first field is a name. */
typedef struct {
    char *name;
    uint8_t pad_04[0x122];
} entry_t;

extern int32_t dat_16dccf, dat_16dcef, dat_16dcf3, dat_16dcf7, dat_16dcfb;
extern int32_t dat_16dcff, dat_16dd03, dat_16dd0b, dat_16dd0f;
extern int32_t dat_16dd17, dat_16dd1b, dat_16dd23, dat_16dd27;
extern int32_t dat_16dd57, dat_16dd5b, dat_16dd73, dat_16dd7b, dat_16dd8f, dat_16ddb3;
extern int32_t dat_16f398, dat_16f3a4, dat_16f628, dat_16f692, dat_16f6b8, dat_16f6fc;
extern int32_t dat_17278c, dat_1727f8;
extern entry_t dat_172964[];
extern int32_t dat_1745f6;
extern uint8_t dat_175390[];
extern char dat_1fcf90[];
extern uint8_t dat_23f1b0[];
extern uint8_t dat_342dd8[][8];
extern rec_t dat_33755a[];
extern int32_t dat_3354c8, dat_3354d0;
extern int32_t dat_3388c2, dat_3388dc, dat_3388e0, dat_3388e4, dat_3388e8, dat_3388f0;
extern int32_t dat_338900, dat_33892c, dat_338938, dat_33893c, dat_338940, dat_338944;
extern int32_t dat_33895c, dat_338964, dat_338980, dat_338988, dat_338990, dat_3389c0;
extern int32_t dat_3389d0, dat_3389e8, dat_3389f4, dat_3389f8, dat_338a3c, dat_338afc;
extern int32_t dat_338b7c, dat_338b88, dat_338b94, dat_338b98, dat_338b9c, dat_338ba0;
extern int32_t dat_338ba4;

/* Text in the data object. */
extern char dat_1603dd[], dat_1603f0[], dat_160421[], dat_160423[], dat_16044a[], dat_160460[];
extern char dat_160477[], dat_160482[], dat_160495[];
/* Lines of 40 characters and a terminator: the weapon names and the source
 * they are copied from. */
extern char dat_164374[][41];
extern char dat_164775[][41];
extern char dat_164313[], dat_16433c[], dat_1642f9[];

extern void sub_112857(void);
extern void sub_112904(void);
extern void sub_1123b8(uint8_t *dst, int pitch);
extern void sub_112282(void);
extern void sub_1126f3(void);
extern void sub_1129b6(void);
extern void sub_113635(void);
extern void sub_113934(void);
extern void sub_1144c0(void);
extern void sub_11451c(void);
extern void sub_114578(void);
extern void sub_1145d4(void);
extern void sub_1146e1(void);
extern void sub_1164ee(void);
extern void sub_11630c(void);
extern int sub_11655b(const char *name);
extern int sub_116590(const char *name);
extern void sub_116a7f(int mode);
extern void sub_116cd4(const char *pattern);
extern void sub_11870d(void);
extern void sub_11a21b(char *text);
extern void sub_1204a0(void);
extern void sub_12056c(void);
extern void sub_120718(int arg);
extern void sub_126d38(void);
extern int sub_128021(int low, int high);
extern void sub_129753(void);
extern void sub_129a13(int seed);
extern void sub_131f07(void);
extern void sub_13b093(void);
extern void sub_13b5d4(void);
extern void sub_13c408(void);
extern void sub_13d102(void);
extern void sub_13d13e(void);
extern void sub_13fe04(void);
extern int sub_14a29d(char *buf, const char *fmt, ...);
extern int sub_14a2e3(const char *fmt, ...);
extern void sub_14a306(int status);

void sub_112a53(char *text, int weapon);
void sub_112d8f(void);
void sub_1131b2(char *name);

/* 0x112a5e */
void sub_112a5e(void)
{
    int i;

    for (i = 0; i < 40; i++) {
        dat_164374[0][i] = dat_164775[0][i];
        dat_164374[1][i] = dat_164775[1][i];
        dat_164374[2][i] = dat_164775[2][i];
        dat_164374[3][i] = dat_164775[3][i];
        dat_164374[4][i] = dat_164775[4][i];
        dat_164374[5][i] = dat_164775[5][i];
        dat_164374[6][i] = dat_164775[6][i];
        dat_164374[7][i] = dat_164775[7][i];
        dat_164374[8][i] = dat_164775[8][i];
        dat_164374[9][i] = dat_164775[9][i];
        dat_164374[10][i] = dat_164775[10][i];
        dat_164374[11][i] = dat_164775[11][i];
        dat_164374[13][i] = dat_164775[13][i];
        dat_164374[14][i] = dat_164775[14][i];
        dat_164374[15][i] = dat_164775[15][i];
        dat_164374[16][i] = dat_164775[16][i];
        dat_164374[17][i] = dat_164775[17][i];
        dat_164374[18][i] = dat_164775[18][i];
        dat_164374[19][i] = dat_164775[19][i];
        dat_164374[20][i] = dat_164775[20][i];
        dat_164374[21][i] = dat_164775[21][i];
        dat_164374[22][i] = dat_164775[22][i];
        dat_164374[23][i] = dat_164775[23][i];
        dat_164374[24][i] = dat_164775[24][i];
        dat_164374[12][i] = dat_164775[12][i];
    }
    sub_112a53(dat_164374[0], 0);
    sub_112a53(dat_164374[1], 2);
    sub_112a53(dat_164374[2], 4);
    sub_112a53(dat_164374[3], 8);
    sub_112a53(dat_164374[4], 12);
    sub_112a53(dat_164374[5], 13);
    sub_112a53(dat_164374[6], 11);
    sub_112a53(dat_164374[7], 6);
    sub_112a53(dat_164374[8], 17);
    sub_112a53(dat_164374[9], 7);
    sub_112a53(dat_164374[10], 3);
    sub_112a53(dat_164374[11], 20);
    sub_112a53(dat_164374[13], 10);
    sub_112a53(dat_164374[14], 5);
    sub_112a53(dat_164374[15], 16);
    sub_112a53(dat_164374[16], 1);
    sub_112a53(dat_164374[17], 18);
    sub_112a53(dat_164374[18], 9);
    sub_112a53(dat_164374[19], 15);
    sub_112a53(dat_164374[20], 14);
    sub_112a53(dat_164374[24], 19);
    sub_112a53(dat_164374[12], 21);
    dat_3389e8 = 0;
}

/* 0x112ce8: counts the records in use. */
void sub_112ce8(void)
{
    int i;

    dat_16dccf = 0;
    for (i = 0; i < 16; i++) {
        if (dat_33755a[i].f_00 != 0)
            dat_16dccf++;
    }
}

/* 0x112d10: exits unless the CD's file is there with its size. */
void sub_112d10(void)
{
    char name[32];

    sub_14a29d(name, dat_1603dd, dat_16f628);
    if (sub_11655b(name) != 0x1996) {
        sub_116a7f(3);
        sub_14a2e3(dat_1603f0);
        sub_14a2e3(dat_160421);
        sub_14a2e3(dat_160423);
        sub_1164ee();
        sub_11630c();
        sub_13b093();
        sub_13c408();
        sub_14a306(1);
    }
}

/* 0x112d8f: picks one of the user's landscape pictures. */
void sub_112d8f(void)
{
    char name[256];
    const uint8_t *p;
    int last;
    int i;

    if (dat_17278c != 0 && dat_1727f8 == 0 && sub_128021(0, 3) == 0) {
        if (dat_16f692 == 0)
            sub_116cd4(dat_16044a);
        last = dat_16f692 - 1;
        if (last < 0)
            last = 0;
        p = dat_342dd8[sub_128021(0, last)];
        for (i = 0; *p != ' ' && i < 8; i++)
            name[i] = *p++;
        name[i] = 0;
        sub_14a29d(dat_1fcf90, dat_160460, name);
        dat_16dd7b = 1;
    }
}

/* 0x112e3c: sets a round up. */
void sub_112e3c(int seed)
{
    int i;

    sub_13d102();
    sub_1204a0();
    sub_120718(0);
    sub_131f07();
    dat_338990 = 0;
    dat_338944 = 0;
    dat_338a3c = 0;
    dat_338988 = 0;
    dat_33895c = 0;
    dat_338afc = 0;
    dat_338980 = 0;
    dat_3389d0 = 0;
    dat_338964 = 0;
    sub_113934();
    sub_11870d();
    dat_16f398 = 0;
    dat_3354c8 = 0;
    dat_16f6b8 = 0;
    dat_338900 = 0;
    dat_338940 = 1;
    dat_338938 = 1;
    dat_33892c = 0;
    dat_338b7c = 0;
    dat_338ba4 = 0;
    dat_3388e0 = 0;
    dat_3388e4 = 0;
    dat_3389f8 = 0;
    dat_3389f4 = 0;
    dat_338b88 = 0x20000;
    dat_3388c2 = 0;
    dat_3388dc = dat_33893c;
    dat_16dd57 = 640;
    dat_16dd5b = 16;
    sub_113635();
    dat_16dd8f = -1;
    if (dat_16f6fc != 0) {
        sub_1131b2(dat_172964[dat_1745f6].name);
        if (dat_16dd7b != 0) {
            sub_14a29d(dat_164313, dat_160477);
            sub_14a29d(dat_164313, dat_172964[dat_1745f6].name);
            for (i = 0; i < 14; i++)
                dat_16433c[i] = dat_164313[i];
        }
    }
    sub_112d8f();
    if (dat_16dd7b != 0)
        sub_129753();
    if (dat_16dd7b == 0 || dat_16f3a4 != 0) {
        sub_129a13(seed);
        if (dat_3354d0 == 1 || dat_3354d0 == 6 || dat_3354d0 == 9)
            dat_3389c0 = 248;
        else
            dat_3389c0 = 230;
    }
    sub_13b5d4();
    sub_112d10();
    dat_16ddb3 = dat_3389c0 == 248;
    sub_126d38();
    sub_112ce8();
    dat_16dcff = dat_16dcef * 4;
    dat_16dd0b = dat_16dcf3 * 4;
    dat_16dd03 = 0;
    dat_16dd0f = 0;
    dat_16dd17 = dat_16dcf7 * 4;
    dat_16dd1b = 0;
    dat_16dd27 = 0;
    dat_16dd23 = dat_16dcfb * 4;
    for (i = 0; i < 0xfc0; i++)
        dat_175390[i] = dat_23f1b0[i];
    sub_112a5e();
    sub_1123b8(dat_175390, 288);
    sub_1126f3();
    sub_112857();
    sub_112904();
    dat_338b98 = 0x3a0;
    dat_338ba0 = 0x3a0;
    dat_338b94 = 0x500;
    dat_338b9c = 0x500;
    sub_1129b6();
    sub_112282();
    dat_3388c2 = 0;
    dat_338b88 = 0x20000;
    dat_3388e8 = 1;
    dat_3388f0 = -0xa000;
    if (dat_16dd73 != 0)
        sub_1145d4();
    else
        sub_1146e1();
    sub_1144c0();
    sub_11451c();
    sub_114578();
    if (dat_16f6fc != 0)
        sub_13fe04();
    sub_12056c();
    sub_13d13e();
}

/* 0x113137: makes up a ten-digit landscape code and pads the prompt around it. */
void sub_113137(void)
{
    int pad;
    int i;

    for (i = 0; i < 14; i++)
        dat_164313[i] = ' ';
    for (i = 0; i < 10; i++)
        dat_164313[i] = sub_128021(0, 9) + '0';
    pad = sub_128021(0, 5);
    for (i = 0; i < pad; i++)
        dat_1642f9[36 - pad + i] = ' ';
    dat_1642f9[36 - pad] = 0;
}

/* 0x11319f */
void sub_11319f(void)
{
    int i;

    for (i = 0; i < 14; i++)
        dat_16433c[i] = ' ';
}

/* 0x1131b2: looks for a named landscape picture. */
void sub_1131b2(char *name)
{
    sub_14a29d(dat_1fcf90, dat_160482, name);
    strcat(dat_1fcf90, dat_160495);
    if (dat_1727f8 == 0 && sub_116590(dat_1fcf90) != 0)
        dat_16dd7b = 1;
}
