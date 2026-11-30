/* WRMS.EXE (Worms, Team17, 1995), code object, 0x110010-0x1160a9: part of one
 * translation unit from 0x11017c at least (docs/units.md). No tie reaches the
 * routines before it or after 0x115e1e. */
/* wcc-flags: -zq -ox -s -5r */
#include <math.h>
#include <process.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "worms.h"

#pragma intrinsic(strcat)

/* One queued message. */
typedef struct {
    char *text;
    int32_t n;
    int32_t time;
} message_t;
STATIC_ASSERT(message_t_size, sizeof(message_t) == 0x0c);

typedef struct {
    int32_t field_00;
    int32_t field_04;
    int32_t field_08;
    int32_t field_0c;
    int32_t field_10;
} queue_state_t;
STATIC_ASSERT(queue_state_t_size, sizeof(queue_state_t) == 0x14);

/* A bar to redraw: how much of its 133 pixels is filled, and where. */
typedef struct {
    int32_t width;
    int32_t pitch;
    uint8_t *dst;
} bar_t;
STATIC_ASSERT(bar_t_size, sizeof(bar_t) == 0x0c);


/* The words a landscape can be asked for by, and two further codes are among
 * the text below. */
/* File names, in the data object. */
extern char dat_160046[], dat_160057[], dat_160068[], dat_16007a[], dat_16008c[];
extern char dat_16009c[];
extern char dat_1600ac[], dat_1600bc[], dat_1600cc[], dat_1600dc[], dat_1600ec[];
extern char dat_1600fc[];
extern char dat_160107[], dat_160116[], dat_160125[], dat_16013a[], dat_16014d[];
extern char dat_16015f[];
extern char dat_16016f[], dat_160181[], dat_160191[], dat_1601a3[], dat_1601b3[];
extern char dat_1601c7[];
extern char dat_1601d9[], dat_1601ec[], dat_1601fd[], dat_160210[], dat_160221[];
extern char dat_160232[];
extern char dat_160241[], dat_160253[], dat_160263[], dat_160277[], dat_160289[];
extern char dat_16029b[];
extern char dat_1602ab[], dat_1602bd[], dat_1602cd[], dat_1602df[], dat_1602ef[];
extern char dat_160301[];
/* Text in the data object. */
extern char dat_1603dd[], dat_1603f0[], dat_160421[], dat_160423[], dat_16044a[];
extern char dat_160460[];
extern char dat_160477[], dat_160482[], dat_160495[];
/* Message templates and their fixed parts, 40 characters each. */
extern char dat_16427e[], dat_1642a7[], dat_1642d0[];
/* Lines of 40 characters and a terminator: the weapon names and the source
 * they are copied from. */
extern char dat_164775[][41];
extern int32_t dat_165307, dat_16530b;
extern int32_t dat_16dcb7;
extern int32_t dat_16dccf;
extern int32_t dat_16dd3b;
extern char *dat_16e0e0[];
extern queue_state_t dat_16f364;
/* Per team: the value shown and the value it moves to. */
extern int32_t dat_16f378;
extern bar_t dat_174f00[6];
extern message_t dat_174f48[4];
extern uint8_t dat_174f90[];
extern uint8_t dat_1c8350[];
extern uint8_t dat_1cdd50[];
extern uint8_t dat_1cdda0[];
extern uint8_t dat_1cddf0[];
extern uint8_t dat_1cde40[];
extern uint8_t dat_1fd530[];
extern uint8_t dat_23f24b[], dat_240170[], dat_240290[], dat_241130[], dat_2411cb[];
extern uint8_t dat_241910[], dat_2419ab[], dat_2420f0[], dat_242210[], dat_2428d0[];
extern uint8_t dat_2429f0[];
extern uint8_t dat_2684f0[];
extern int32_t dat_3354ec, dat_3354f8;

extern void sub_126d38(void);
extern void sub_131f07(void);
extern void sub_14744a(const uint8_t *src, uint8_t *dst);
extern char dat_16049a[];
extern char dat_1604a1[];
extern char dat_1604a6[];
extern char dat_1604ad[];
extern char dat_1604b4[];
extern char dat_1604ba[];
extern char dat_1604c0[];
extern char dat_1604c6[];
extern char dat_1604ce[];
extern char dat_1604d3[];
extern char dat_1604d9[];
extern char dat_1604dd[];
extern char dat_1604e3[];
extern char dat_1604eb[];
extern char dat_1604f5[];
extern char dat_1604fa[];
extern char dat_1604fe[];
extern char dat_1640fa[];
extern char dat_164101[];
extern char dat_164117[];
extern char dat_164123[];
extern char dat_164b9f[];
extern char dat_164bc8[];
extern char dat_164ec4[];
extern int32_t dat_16dd4f;
extern int32_t dat_16dd5f;
extern int32_t dat_16dd63;
extern char *dat_16e124[];
extern int32_t dat_16f384;
extern int32_t dat_16f388;
extern int32_t dat_16f38c;
extern int32_t dat_16f394;
extern int32_t dat_16f3ac;
extern int32_t dat_16f3b0;
extern int32_t dat_16f60c;
extern int32_t dat_16f610;
extern int32_t dat_16f614;
extern int32_t dat_16f618;
extern int32_t dat_171ba8;
extern uint8_t dat_1d5750[];
extern uint8_t dat_205820[];
extern uint8_t dat_22c7f0[];
extern uint8_t dat_25c1f8[];
extern int32_t dat_3354b0;
extern int32_t dat_3354b4;
extern int32_t dat_3354d4;
extern int sub_14a340(const char *a, const char *b);

void sub_113635(void);
void sub_114662(void);
void sub_11138d(int n);
void sub_111ea0(const uint8_t *src, uint8_t *dst, int width, int height, int pitch);
void sub_11250a(int start, int split, int left, int right, const uint8_t *src, uint8_t *dst);
void sub_112872(const uint8_t *src, uint8_t *dst);
void sub_1128c0(const uint8_t *src, uint8_t *dst);
void sub_112d8f(void);

extern int32_t dat_16f61c;

extern void sub_1202d9(void);
extern void sub_12d03b(void);
extern void sub_12e620(void);
extern void sub_12f8e5(void);
extern void sub_131958(void);
extern void sub_132537(void);
extern void sub_134879(void);

/* File names, in the data object. */
extern char dat_160503[], dat_160519[], dat_16052f[], dat_160543[], dat_160557[];
extern char dat_16056b[];
extern int32_t dat_16ddab;
/* The squares of 0 to 255. */
extern int32_t dat_174b00[256];
extern uint8_t dat_243150[], dat_267870[], dat_268ef0[], dat_269cb0[];

extern void sub_12e692(void);
extern void sub_133793(void);
extern void sub_146e84(const uint8_t *src, uint8_t *dst);
extern void sub_1471a7(const uint8_t *src, uint8_t *dst);
/* Copies to the four planes of unchained video memory. */
extern void sub_14748d(const uint8_t *src, uint8_t *dst, int count);
extern void sub_14761f(const uint8_t *src, uint8_t *dst);

void sub_115477(int wait, const uint8_t *src);

/* A record of a recording, as far as it is read here. */
#pragma pack(1)
typedef struct {
    uint32_t field_00;     /* the tick it belongs to, inferred */
    uint8_t pad_04[9];
} rec37fb28_t;
#pragma pack()
STATIC_ASSERT(rec37fb28_t_size, sizeof(rec37fb28_t) == 0x0d);

/* "WORMSCD" and the text printed on the way out. */
extern char dat_16057f[], dat_160587[];
extern uint32_t dat_16f620, dat_16f624;
/* The tick counter the timer interrupt advances. */
/* The keys by scan code, and the copy the keyboard handler writes. Bytes such
 * as dat_342bd8[56] lie inside the first. */
extern rec37fb28_t dat_37fb28[];
extern int32_t dat_37fcfc;

extern void sub_11bfa1(void);
extern void sub_11cfe9(void);
extern void sub_11fd16(void);
extern void sub_12df80(void);
extern void sub_13182d(void);
extern void sub_131f32(void);
extern void sub_133007(void);
extern void sub_1345ae(void);
extern void sub_134f12(void);
extern void sub_13ea65(void);
extern void sub_13ed16(void);
extern void sub_13ee81(void);
extern void sub_13f8b9(void);
extern void sub_13fcba(void);
/* Returns the recording's value in place of `value` while one plays. */
/* The runtime's: time, getenv and _harderr, by what the calls pass. */
extern int sub_14a3ff(int *timer);
extern char *sub_14a42c(const char *name);
extern void sub_14a486(int (__far *handler)(unsigned deverr));

void sub_115da3(void);
void sub_116054(void);
int __far sub_11609b(unsigned deverr);

/* The program's name for the player of the films, its arguments and the
 * name 0x110356 gives it, in the data object. */
extern char dat_160007[], dat_160015[], dat_160021[], dat_160028[];
extern char dat_16002f[], dat_160038[], dat_16003f[];
/* The names of the files 0x110ea5 loads. */
extern char dat_160311[], dat_160321[], dat_160331[], dat_160344[];
extern char dat_160357[], dat_160368[], dat_160378[], dat_160388[];
extern char dat_160398[], dat_1603ab[], dat_1603bb[], dat_1603cc[];
/* Two settings that 0x110ea5 clears. */
extern int32_t dat_171a38, dat_171a48;
/* The track dat_16ddf3 was last asked to play, -1 for none (inferred). */
extern int32_t dat_16ddb7;
/* The films 0x1103a0 chooses among by dat_16df2e. */
extern char *dat_16defe[12];
/* The tick counter, put aside while a film plays. */
extern int32_t dat_16df36;
/* 0x1103a0 plays no film while this is 0. */
extern int32_t dat_1719dc;

void sub_11017c(const char *name, int fade);

/* 0x110010: runs the CD's volume from `from` to `to` in steps of 8. */
void sub_110010(int from, int to)
{
    int step, level;

    if (from == to)
        return;
    sub_13d102();
    if (from > to)
        step = -8;
    else
        step = 8;
    from &= -abs(step);
    to &= -abs(step);
    for (level = from; level != to; level += step) {
        sub_120435();
        sub_13c425(level);
    }
    sub_13d13e();
}

/* 0x110065: starts the current track again. */
void sub_110065(void)
{
    sub_13d102();
    sub_13c408();
    sub_13c2a4(dat_16ddf3[dat_16ddb7].track);
    dat_335518 = dat_16ddf3[dat_16ddb7].ticks;
    sub_13d13e();
}

/* 0x110096: unless it is playing already, fades the CD out, plays entry
 * `track` of dat_16ddf3 and fades in to `level` times dat_1719cc tenths. An
 * entry without a track only gets the first calls. */
void sub_110096(int track, int level)
{
    if (dat_16ddf3[track].track == 0) {
        sub_13d102();
        sub_13c408();
        dat_16ddb7 = track;
    } else if (track != dat_16ddb7 || dat_335518 == 0) {
        sub_13d102();
        sub_110010(sub_13c459(), 0);
        sub_13c408();
        sub_13c2a4(dat_16ddf3[track].track);
        dat_16ddb7 = track;
        dat_335518 = dat_16ddf3[track].ticks;
        sub_110010(0, dat_1719cc * level / 10);
    } else {
        return;
    }
    sub_13d13e();
}

/* 0x110123: shows the screen's buffer. */
void sub_110123(void)
{
    if (dat_335510) {
        sub_14744a(dat_25b2f0, (uint8_t *)0xa0000);
        sub_14744a(dat_25b2f0, (uint8_t *)0xa4000);
        sub_14744a(dat_25b2f0, (uint8_t *)0xa8000);
        sub_14744a(dat_25b2f0, (uint8_t *)0xac000);
    } else {
        sub_118053(dat_25b2f0, (uint8_t *)0xa0000);
    }
}

/* 0x11017c: plays the film of a name from the CD with another program, and
 * puts the sound and the screen back; with `fade` it fades back in. */
void sub_11017c(const char *name, int fade)
{
    char film[128];
    char player[64];
    int i;

    dat_16df36 = dat_3435e4;
    dat_171cdc = 0x100;
    sub_120718(0);
    for (i = 0; i < 64000; i += 4)
        *(uint32_t *)&dat_25b2f0[i] = 0;
    sub_110123();
    sub_1164ee();
    sub_11630c();
    sub_13b093();
    sub_110010(sub_13c459(), 0);
    sub_13c3ad();
    sprintf(film, dat_160007, dat_16f628, name);
    sprintf(player, dat_160015, dat_16f628);
    if (dat_335510)
        spawnlp(P_WAIT, dat_160038, dat_160038, player, dat_16002f,
                dat_160028, dat_160021, film, NULL);
    else
        spawnlp(P_WAIT, dat_160038, dat_160038, player, dat_16002f,
                dat_160028, film, NULL);
    sub_120453(NULL);
    sub_11628d();
    sub_116485();
    sub_13b7f1(dat_1719d4 * 1000 + 5000);
    dat_16dccb = 1;
    dat_16dcb3 = 40;
    dat_16dcc3 = 1;
    dat_33706a.field_199e = 1;
    sub_1169c7();
    sub_11686a();
    sub_112857();
    sub_112904();
    sub_1152d1();
    if (dat_16dd3b)
        for (i = 0; i < 50560; i += 4)
            *(uint32_t *)&dat_25b2f0[i] = 0;
    sub_110123();
    dat_171cdc = 0x100;
    if (fade)
        sub_120718(0xff);
    dat_171cdc = 0xb0;
    dat_16dccb = 0;
    dat_16dcc3 = 0;
    dat_33706a.field_199e = 0;
    dat_3435e4 = dat_16df36;
}

/* 0x110356: nothing seen calls it. */
void sub_110356(void)
{
    if (dat_335510) {
        dat_16dcbf = 1;
        sub_11691b();
    }
    dat_16dd3b = 1;
    sub_11017c(dat_16003f, 1);
    dat_16df2e = dat_33706a.field_1866 % 10u;
}

/* 0x1103a0: if one is due, plays the next of the films. */
void sub_1103a0(void)
{
    if (dat_16df32 && dat_1719dc) {
        if (dat_17278c)
            dat_16df2e = (dat_16df2e + 1) % 12;
        else
            dat_16df2e = (dat_16df2e + 1) % 9;
        if (dat_16df2e == 0 && dat_17278c == 0)
            dat_16df2e++;
        sub_11017c(dat_16defe[dat_16df2e], 0);
    }
    dat_16df32 = 0;
}

/* 0x11041d */
void sub_11041d(void)
{
    dat_33551c = dat_33706a;
}

/* 0x110437 */
void sub_110437(void)
{
    dat_33706a = dat_33551c;
    sub_12a334();
}

/* 0x110456 */
void sub_110456(void)
{
    int i;

    for (i = 0; i < 4; i++) {
        dat_33706a.field_0f98[i].field_00 = 0;
        dat_33706a.field_0f98[i].field_04 = 0;
        dat_33706a.field_0f98[i].field_08 = 0;
    }
}

/* 0x110477: store order and values agree, but the constant registers differ. */
void sub_110477(void)
{
    sub_110456();
    dat_33706a.field_1b46 = 0;
    dat_33706a.field_1b4a = 0;
    dat_33706a.field_1858 = 0;
    dat_33706a.field_185c = 0;
    dat_16dd6f = 0;
    dat_33706a.field_1860 = 0;
    dat_335510 = 0;
    dat_335514 = 0;
    dat_33706a.field_1b2a = 0;
    dat_33706a.field_1b32 = 0;
    dat_33706a.field_1b2e = 0;
    dat_33706a.field_1b36 = 0;
    dat_3354f4 = 0x200;
    dat_3354f0 = 0x200;
    dat_3354e0 = 0;
    dat_3354dc = 0;
    dat_335504 = 0x200;
    dat_335508 = 0x200;
    dat_3354e8 = 0;
    dat_335500 = 0;
    dat_3354d8 = 0;
    dat_3354d0 = 0;
    dat_3354cc = 0;
    dat_33706a.field_1866 = 0;
    dat_33706a.field_186a = 0;
    dat_33706a.field_1b1a = 0;
    dat_33706a.field_186e = 0;
    dat_33706a.field_1876 = 0;
    dat_33706a.field_187a = 0;
    dat_33706a.field_187e = 150;
    dat_33706a.field_1882 = 0;
    dat_33706a.field_1886 = 0;
    dat_33706a.field_188e = 0;
    dat_33706a.field_1892 = 0;
    dat_33706a.field_1896 = 0;
    dat_33706a.field_189a = 150;
    dat_33706a.field_189e = 500;
    dat_33706a.field_18a2 = 0;
    dat_33706a.field_18a6 = 0;
    dat_33706a.field_18aa = 0;
    dat_33706a.field_18ae = 0;
    dat_33706a.field_18b2 = 0;
    dat_33706a.field_18be = 0;
    dat_33706a.field_18c2 = 0;
    dat_33706a.field_1b3a = 0;
    dat_33706a.field_1b12 = 0;
    dat_33706a.field_18ce = 0;
    dat_33706a.field_18d2 = 0x513;
    dat_33706a.field_18da = 0;
    dat_33706a.field_18e2 = 0;
    dat_33706a.field_18e6 = 0;
    dat_33706a.field_18f6 = 0;
    dat_33706a.field_18fe = 0;
    dat_33706a.field_1902 = 0;
    dat_33706a.field_1b22 = 0;
    dat_33706a.field_190e = 0;
    dat_33706a.field_1912 = 0;
    dat_33706a.field_1864 = 0xffff;
    dat_33706a.field_1872 = 0x1356;
    dat_33706a.field_188a = 16;
    dat_33706a.field_18b6 = 16;
    dat_33706a.field_18ba = 16;
    dat_33706a.field_18c6 = 16;
    dat_33706a.field_18ca = 16;
    dat_33706a.field_18d6 = 1;
    dat_33706a.field_18de = 0;
    dat_33706a.field_18ea = 0;
    dat_33706a.field_18ee = 0;
    dat_33706a.field_18f2 = 0;
    dat_33706a.field_18fa = 0;
    dat_33706a.field_1906 = 0;
    dat_33706a.field_190a = 0;
    dat_33706a.field_1b26 = 0;
    dat_33706a.field_1916 = 0;
    dat_33706a.field_1b1e = 0x10000;
    dat_33706a.field_191e = 0;
    dat_33706a.field_1922 = 0;
    dat_33706a.field_1926 = 0;
    dat_33706a.field_192a = 0;
    dat_33706a.field_192e = 0;
    dat_33706a.field_1932 = 0;
    dat_33706a.field_193a = 0;
    dat_33706a.field_193e = 0;
    dat_33706a.field_1942 = 0;
    dat_33706a.field_191a = 0;
    dat_33706a.field_194a = 64;
    dat_33706a.field_194e = 0;
    dat_33706a.field_1956 = 230;
    dat_33706a.field_195e = 0;
    dat_33706a.field_1946 = 4;
    dat_33706a.field_1936 = 150;
    dat_33706a.field_195a = 16;
    dat_33706a.field_1962 = 0;
    dat_33706a.field_1966 = 0;
    dat_33706a.field_196a = 0;
    dat_33706a.field_196e = 0;
    dat_33706a.field_1972 = 0;
    dat_33706a.field_1976 = 0;
    dat_33706a.field_197a = 0;
    dat_33706a.field_197e = 0;
    dat_33706a.field_1982 = 0;
    dat_33706a.field_1986 = 0;
    dat_33706a.field_198a = 0;
    dat_33706a.field_198e = 0;
    dat_33706a.field_1b16 = 0;
    dat_33706a.field_1992 = 0;
    dat_33706a.field_1996 = 0;
    dat_33706a.field_199a = 0;
    dat_33706a.field_199e = 0;
    dat_33706a.field_19a2 = 0;
    dat_33706a.field_19a6 = 0;
    dat_33706a.field_19aa = 0;
    dat_33706a.field_19ae = 0;
    dat_33706a.field_19b2 = 0;
    dat_33706a.field_19b6 = 0;
    dat_33706a.field_19ba = 0;
    dat_33706a.field_19be = 0;
    dat_33706a.field_19c2 = 0;
    dat_33706a.field_19c6 = 0;
    dat_33706a.field_19ca = 0;
    dat_33706a.field_1b0e = 0;
    dat_33706a.field_19ce = 0;
    dat_33706a.field_19d2 = 0;
    dat_33706a.field_19d6 = 0;
    dat_33706a.field_19da = 0;
    dat_33706a.field_19de = 0;
    dat_33706a.field_19f2 = 0;
    dat_33706a.field_19f6 = 0;
    dat_33706a.field_19fa = 0;
    dat_33706a.field_19fe = 0;
    dat_33706a.field_1a06 = 0;
    dat_33706a.field_1a0a = 0;
    dat_33706a.field_1a0e = 0;
    dat_33706a.field_1a12 = 0;
    dat_33706a.field_1a16 = 0;
    dat_33706a.field_1a1a = 0;
    dat_33706a.field_1a1e = 0;
    dat_33706a.field_1a22 = 0;
    dat_33706a.field_1a26 = 0;
    dat_33706a.field_1a2a = 0;
    dat_33706a.field_1a2e = 0;
    dat_33706a.field_1a32 = 0;
    dat_33706a.field_1a36 = 0;
    dat_33706a.field_1a3a = 0;
    dat_33706a.field_1a3e = 0;
    dat_33706a.field_1a42 = 0;
    dat_33706a.field_1a46 = 0;
    dat_33706a.field_1a4a = 0;
    dat_33706a.field_1952 = 61;
    dat_33706a.field_1a4e = 0;
    dat_33706a.field_1a02 = 1;
    dat_33706a.field_1a52 = 0;
    dat_33706a.field_1a56 = 0;
    dat_33706a.field_1a5a = 0;
    dat_33706a.field_1a5e = 0;
    dat_33706a.field_1a62 = 0;
    dat_33706a.field_1a66 = 0;
    dat_33706a.field_1a6a = 0;
    dat_33706a.field_1a6e = 0;
    dat_33706a.field_1a72 = 0;
    dat_33706a.field_1a76 = 0;
    dat_33706a.field_1a7a = 0;
    dat_33706a.field_1a7e = 0;
    dat_33706a.field_1a82 = 0;
    dat_33706a.field_1a86 = 0;
    dat_33706a.field_1a8a = 0;
    dat_33706a.field_1a8e = 0;
    dat_33706a.field_1a92 = 0;
    dat_33706a.field_1a96 = 0;
    dat_33706a.field_1a9a = 0;
    dat_33706a.field_1a9e = 0;
    dat_33706a.field_1aa2 = 0;
    dat_33706a.field_1aaa = 0;
    dat_33706a.field_1aae = 0;
    dat_33706a.field_1ab2 = 0;
    dat_33706a.field_1ab6 = 0;
    dat_33706a.field_1aba = 0;
    dat_33706a.field_1abe = 0;
    dat_33706a.field_1ac2 = 0;
    dat_33706a.field_1ac6 = 0;
    dat_33706a.field_1aca = 0;
    dat_33706a.field_1ace = 0;
    dat_33706a.field_1ad2 = 0;
    dat_33706a.field_1ad6 = 0;
    dat_33706a.field_1ade = 0;
    dat_33706a.field_1af2[0] = 0;
    dat_33706a.field_1af2[1] = 0;
    dat_33706a.field_1af2[2] = 0;
    dat_33706a.field_1af2[3] = 0;
    dat_33706a.field_1aa6 = -1;
    dat_33706a.field_1ada = 16;
    dat_33706a.field_1b02 = 0;
    dat_33706a.field_1b06 = 0;
    dat_33706a.field_19e2[0] = 3;
    dat_33706a.field_19e2[1] = 3;
    dat_33706a.field_19e2[2] = 3;
    dat_33706a.field_19e2[3] = 3;
    dat_33706a.field_1b0a = 0;
    dat_33706a.field_1b3e = 0;
    dat_33706a.field_1b42 = 0;
}

/* 0x11099e: the arithmetic agrees, but our compiler reuses EDX where the
 * original uses ECX and ESI for the second and third input bytes. */
void sub_11099e(void)
{
    int i;

    for (i = 0; i < 0x2c0; i += 4) {
        dat_3350b0[i] = 0;
        dat_3350b0[i + 1] = dat_3350b0[i + 1] * 192 / 256;
        dat_3350b0[i + 2] = dat_3350b0[i + 2] * 192 / 256;
        dat_3350b0[i + 3] = dat_3350b0[i + 3] * 192 / 256;
    }
}

/* 0x110a38 */
void sub_110a38(int theme)
{
    if (theme != dat_16dd83) {
        switch (theme) {
        case 0:
            sub_11666b(dat_160046, dat_30c8b0);
            sub_11666b(dat_160057, dat_320cb0);
            break;
        case 1:
            sub_11666b(dat_160068, dat_30c8b0);
            sub_11666b(dat_16007a, dat_320cb0);
            break;
        case 2:
            sub_11666b(dat_16008c, dat_30c8b0);
            sub_11666b(dat_16009c, dat_320cb0);
            break;
        case 3:
            sub_11666b(dat_1600ac, dat_30c8b0);
            sub_11666b(dat_1600bc, dat_320cb0);
            break;
        case 4:
            sub_11666b(dat_1600ac, dat_30c8b0);
            sub_11666b(dat_1600cc, dat_320cb0);
            break;
        case 5:
            sub_11666b(dat_1600dc, dat_30c8b0);
            sub_11666b(dat_1600ec, dat_320cb0);
            break;
        }
        dat_16dd83 = theme;
    }
}

/* 0x110b0a */
void sub_110b0a(unsigned int water)
{
    if (water != dat_16dd7f) {
        switch (water) {
        case 0:
            sub_11666b(dat_1600fc, dat_243fb0);
            break;
        case 1:
            sub_11666b(dat_160107, dat_243fb0);
            break;
        case 2:
            sub_11666b(dat_160116, dat_243fb0);
            break;
        }
        dat_16dd7f = water;
    }
}

/* 0x110b94 */
void sub_110b94(void)
{
    int level;
    int i;

    sub_13d102();
    level = sub_13c459();
    sub_110010(level, 0);
    sub_13c3ad();
    sub_13d13e();
    dat_3354cc = dat_3354d0;
    switch (dat_3354cc) {
    case 0:
        sub_11666b(dat_160125, dat_3350b0);
        sub_11666b(dat_16013a, dat_1ea290);
        sub_110a38(0);
        sub_110b0a(0);
        break;
    case 1:
        sub_11666b(dat_16014d, dat_3350b0);
        sub_11666b(dat_16015f, dat_1ea290);
        sub_110a38(0);
        sub_110b0a(0);
        break;
    case 2:
        sub_11666b(dat_16016f, dat_3350b0);
        sub_11666b(dat_160181, dat_1ea290);
        sub_110a38(1);
        sub_110b0a(1);
        break;
    case 3:
        sub_11666b(dat_160191, dat_3350b0);
        sub_11666b(dat_1601a3, dat_1ea290);
        sub_110a38(2);
        sub_110b0a(2);
        break;
    case 4:
        sub_11666b(dat_1601b3, dat_3350b0);
        sub_11666b(dat_1601c7, dat_1ea290);
        sub_110a38(0);
        sub_110b0a(0);
        break;
    case 5:
        sub_11666b(dat_1601d9, dat_3350b0);
        sub_11666b(dat_1601ec, dat_1ea290);
        sub_110a38(0);
        sub_110b0a(0);
        break;
    case 6:
        sub_11666b(dat_1601fd, dat_3350b0);
        sub_11666b(dat_160210, dat_1ea290);
        sub_110a38(0);
        sub_110b0a(0);
        break;
    case 7:
        sub_11666b(dat_160221, dat_3350b0);
        sub_11666b(dat_160232, dat_1ea290);
        sub_110a38(0);
        sub_110b0a(0);
        break;
    case 8:
        sub_11666b(dat_160241, dat_3350b0);
        sub_11666b(dat_160253, dat_1ea290);
        sub_110a38(0);
        sub_110b0a(0);
        break;
    case 9:
        sub_11666b(dat_160263, dat_3350b0);
        sub_11666b(dat_160277, dat_1ea290);
        sub_110a38(1);
        sub_110b0a(0);
        break;
    case 10:
        sub_11666b(dat_160289, dat_3350b0);
        sub_11666b(dat_16029b, dat_1ea290);
        sub_110a38(5);
        sub_110b0a(0);
        break;
    case 11:
        sub_11666b(dat_1602ab, dat_3350b0);
        sub_11666b(dat_1602bd, dat_1ea290);
        sub_110a38(4);
        sub_110b0a(0);
        break;
    case 12:
        sub_11666b(dat_1602cd, dat_3350b0);
        sub_11666b(dat_1602df, dat_1ea290);
        sub_110a38(0);
        sub_110b0a(0);
        break;
    case 13:
        sub_11666b(dat_1602ef, dat_3350b0);
        sub_11666b(dat_160301, dat_1ea290);
        sub_110a38(3);
        sub_110b0a(0);
        break;
    case -1:
        if (dat_16dd87 != 0x8888)
            sub_110a38(dat_16dd87);
        sub_110b0a(dat_16dd8b);
        break;
    }
    dat_3350b0[0] = 0;
    dat_3350b0[1] = 0;
    dat_3350b0[2] = 0;
    dat_3350b0[3] = 0;
    if (dat_16dccb) {
        for (i = 0; i < 0x400; i++)
            dat_174f90[i] = dat_3350b0[i];
        sub_11099e();
    }
    sub_13d102();
    if (dat_16dd3b == 0) {
        sub_13c3d9();
        sub_110010(0, level);
    } else {
        dat_16dd3b = 0;
        sub_110096(16, 0);
        sub_110010(0, dat_1719cc * 255 / 10);
    }
    sub_13d13e();
}

/* 0x110e85 */
void sub_110e85(uint8_t *p, int n)
{
    int i;

    for (i = 0; i < n; i++) {
        if (*p == 128)
            *p = 0;
        p++;
    }
}

/* 0x110ea5: loads what the game keeps in memory, sets five of the options and
 * blacks out the first colour of the palette. */
void sub_110ea5(void)
{
    sub_11666b(dat_1600fc, dat_243fb0);
    sub_11666b(dat_160311, dat_201db0);
    sub_11666b(dat_160321, dat_1d5750);
    sub_11666b(dat_160331, dat_1fd530);
    sub_11666b(dat_160344, dat_2430b0);
    sub_11666b(dat_160357, dat_23f1b0);
    sub_11666b(dat_160368, dat_26def0);
    sub_11666b(dat_160378, dat_2ac1f0);
    sub_11666b(dat_160388, dat_1dcf50);
    sub_11666b(dat_160398, dat_34437c);
    sub_11666b(dat_1603ab, dat_1ffd30);
    sub_11666b(dat_16016f, dat_3350b0);
    sub_11666b(dat_16016f, dat_1fd130);
    sub_11666b(dat_1603bb, dat_30c8b0);
    sub_11666b(dat_1603cc, dat_320cb0);
    dat_1719d4 = 7;
    dat_171a3c = 8;
    dat_171a40 = 0;
    dat_171a44 = 1;
    dat_171a48 = 0;
    dat_171a38 = 0;
    sub_123037();
    dat_3350b0[0] = 0;
    dat_3350b0[1] = 0;
    dat_3350b0[2] = 0;
    dat_3350b0[3] = 0;
}

/* 0x110fe9 */
void sub_110fe9(void)
{
    dat_33706a.field_04d8[dat_33706a.field_1876].field_84 = 0;
    dat_33706a.field_04d8[dat_33706a.field_1876].field_34 = 0;
    dat_33706a.field_1886 = dat_33706a.field_04d8[dat_33706a.field_1876].field_1c - 0x4000;
    dat_33706a.field_1882 = 1;
    dat_33706a.field_187e = 0;
}

/* 0x11103b */
void sub_11103b(void)
{
    if (dat_33706a.field_187e == 0 && dat_33706a.field_1886 > -0xa000) {
        if (dat_33706a.field_04d8[dat_33706a.field_1876].field_84 != 0 || dat_16dccb != 0) {
            dat_33706a.field_1882 -= 85;
            if (dat_33706a.field_1886 < 0)
                dat_33706a.field_187e = 0;
        }
        dat_33706a.field_1886 += dat_33706a.field_1882;
        dat_33706a.field_1882 += dat_33706a.field_1952;
        if (dat_33706a.field_1886 > dat_33706a.field_04d8[dat_33706a.field_1876].field_1c) {
            dat_33706a.field_1882 = dat_33706a.field_1952 * 24;
            dat_33706a.field_1882 = -dat_33706a.field_1882;
            dat_33706a.field_1886 = dat_33706a.field_04d8[dat_33706a.field_1876].field_1c;
        }
    }
}

/* 0x1110f9 */
void sub_1110f9(void)
{
    if (dat_33706a.field_187e == 0 && dat_33706a.field_04d8[dat_33706a.field_1876].field_18 != 0)
        sub_118076(dat_201db0[545] + 304, dat_33706a.field_04d8[dat_33706a.field_1876].field_18 / 512 - 8,
                   dat_33706a.field_1886 / 512 - 38, 16, 16);
}

/* 0x11115c */
void sub_11115c(void)
{
    sub_118117(dat_201db0[561] + 288, dat_25b2f0, 44, 161, 20, 7, 320, 320);
}

/* 0x11118a: only the jumps to the shared epilogue at 0x111478 differ: ours
 * reach another copy of it. */
void sub_11118a(void)
{
    int value;
    int row;

    value = dat_33706a.field_1872 / 50;
    if (value < 0)
        value = 0;
    if ((dat_1719c0 != 70 || dat_16dccb != 0) && (dat_16dccb & 15) < 8) {
        row = (dat_16dd4b - 40) * 320;
        sub_147572(dat_201db0[0] + 240 + value / 10 * 8, dat_25b300 + row, 8, 15);
        sub_147572(dat_201db0[0] + 240 + value % 10 * 8, dat_25b300 + 8 + row, 8, 15);
    }
}

/* 0x111245: copies one 5x6 glyph from a 296-wide font to a 320-wide surface. */
void sub_111245(int c, uint8_t *dst, const uint8_t *font)
{
    int x, y;

    font += (c - 32) * 5;
    for (y = 0; y < 6; y++) {
        for (x = 0; x < 5; x++)
            dst[x] = font[x];
        dst += 320;
        font += 296;
    }
}

/* 0x11129c: draws the number of up to three digits of value, blank before its
 * first digit, on record n's picture, and keeps the count of digits. */
void sub_11129c(int n, int value)
{
    const uint8_t *font;
    int divisor;
    int digits;
    int i;
    int c;

    digits = 0;
    font = dat_2ac1f0 + n / 4 * 1776;
    divisor = 100;
    for (i = 0; i < 3; i++) {
        c = value / divisor % 10 + '0';
        if (c == '0' && digits == 0 && i < 2)
            c = ' ';
        else
            digits++;
        sub_111245(c, dat_1c8350 + n / 3 * 3840 + n % 3 * 100 + 1940 + i * 5, font);
        divisor /= 10;
    }
    dat_33706a.field_04d8[n].field_5c = digits;
}

/* 0x11138d: the same for record n's field_64, 20 pixels further left. Kept,
 * not matched: only the jumps to the shared epilogue differ (ours keeps
 * another copy of it); MATCH in a copy of this file cut before 0x113f98. */
void sub_11138d(int n)
{
    int divisor;
    const uint8_t *font;
    int digits;
    int i;
    int c;

    digits = 0;
    font = dat_2ac1f0 + n / 4 * 1776;
    divisor = 100;
    i = 0;
    while (i < 3) {
        c = dat_33706a.field_04d8[n].field_64 / divisor % 10 + '0';
        if (c == '0' && digits == 0 && i < 2)
            c = ' ';
        else
            digits++;
        sub_111245(c, dat_1c8350 + n / 3 * 3840 + n % 3 * 100 + 1920 + i * 5, font);
        divisor /= 10;
        i++;
    }
    dat_33706a.field_04d8[n].field_58 = digits;
}

/* 0x11147f: ours calls __STOSB for the fill where the original has a byte
 * loop, and the loops around it take other registers. */
void sub_11147f(void)
{
    const uint8_t *font;
    uint8_t *dst;
    int n;
    int i;
    int j;

    for (n = 0; n < 16; n++) {
        for (i = 15; dat_16df3a[n][i] == ' '; i--)
            ;
        dat_33706a.field_04d8[n].field_54 = i + 1;
    }
    for (i = 0; i < 7200; i++)
        dat_1c8350[i] = 0x80;
    for (n = 0; n < 16; n++) {
        font = dat_2ac1f0 + n / 4 * 1776;
        dst = dat_1c8350 + n / 3 * 3840 + n % 3 * 100;
        for (j = 0; j < 16; j++)
            sub_111245(dat_16df3a[n][j], dst + j * 5, font);
        if (dat_33706a.field_04d8[n].field_18 != 0)
            sub_11138d(n);
    }
}

/* 0x11158f: the original has a byte-fill loop where this build calls
 * __STOSB, and its loop registers differ. */
void sub_11158f(void)
{
    const uint8_t *font;
    uint8_t *dst;
    int i;
    int team;
    int j;

    for (i = 0; i < 1920; i++)
        dat_1cdd50[i] = 0x80;
    for (team = 0; team < 4; team++) {
        font = dat_2ac1f0 + team * 1776;
        dst = dat_1cdd50 + team * 80;
        for (j = 0; j < 16; j++)
            sub_111245(dat_16e03b[team][j], dst + j * 5, font);
    }
}

/* 0x11162c: y/width temporaries use different registers. */
void sub_11162c(int y)
{
    sub_118117(dat_1cdd50, dat_25b2f0, 18, y - 6, dat_16e07c[0], 6, 320, 320);
    sub_118117(dat_1cdda0, dat_25b2f0, 304 - dat_16e07c[1], y - 6, dat_16e07c[1], 6, 320, 320);
    sub_118117(dat_1cddf0, dat_25b2f0, 18, y + 15, dat_16e07c[2], 6, 320, 320);
    sub_118117(dat_1cde40, dat_25b2f0, 304 - dat_16e07c[3], y + 15, dat_16e07c[3], 6, 320, 320);
}

/* 0x1116ed: four steps of dx along the ground from (x, y). */
int sub_1116ed(int x, int y, int *out_x, int *out_y, int dx)
{
    int i;
    int start;

    start = y;
    i = 0;
    while (i < 4) {
        x += dx;
        if (SOLID(x, y)) {
            while (SOLID(x, y) && y > 0)
                y--;
        } else {
            while (!SOLID(x, y) && y < 400)
                y++;
            y--;
        }
        i++;
    }
    *out_x = x;
    *out_y = y;
    if (SOLID(x, y - 4))
        return -0x20001;
    return ((y - start) << 16) / 4;
}

/* 0x111915: 40 characters of the 8-wide font. */
void sub_111915(const char *text, uint8_t *dst)
{
    int i;
    int c;

    for (i = 0; i < 40; i++) {
        c = (uint8_t)text[i];
        if (c == 0)
            c = ' ';
        sub_14a122(dat_26def0 + (c - 32) * 8, dst + i * 8);
    }
    dat_33550c = 0;
    dat_3354ec = 0;
    if (dat_17223c)
        dat_3354fc = 25;
    else
        dat_3354fc = 50;
    dat_3354e4 = 0;
}

/* 0x111989: queues a message. The second argument is not used. */
void sub_111989(char *text, uint8_t *unused, int n, int time)
{
    dat_174f48[dat_16f364.field_00].n = n;
    dat_174f48[dat_16f364.field_00].text = text;
    dat_174f48[dat_16f364.field_00++].time = time;
    dat_16f364.field_00 %= 4;
    dat_16f364.field_04++;
}

/* 0x1119dd: shows the oldest queued message. Queue and rendering locals use
 * different registers and stack slots. */
void sub_1119dd(void)
{
    char *text;
    int n;
    int time;
    int pos;
    int i;

    text = dat_174f48[dat_16f364.field_08].text;
    n = dat_174f48[dat_16f364.field_08].n;
    time = dat_174f48[dat_16f364.field_08].time;
    dat_16f364.field_08++;
    dat_16f364.field_08 %= 4;
    dat_16f364.field_0c++;
    if (text == dat_164175) {
        pos = (40 - (dat_33706a.field_04d8[n].field_54 + 8)) / 2;
        for (i = 0; i < 40; i++)
            text[i] = ' ';
        for (i = 0; i < 9; i++)
            text[pos + i] = dat_16427e[i];
        for (i = 0; i < dat_33706a.field_04d8[n].field_54; i++)
            text[pos + 8 + i] = dat_16df3a[n][i];
    }
    if (text == dat_16419e) {
        pos = (40 - (dat_33706a.field_04d8[n].field_54 + 14)) / 2;
        for (i = 0; i < 40; i++)
            text[i] = ' ';
        for (i = 0; i < dat_33706a.field_04d8[n].field_54; i++)
            text[pos + i] = dat_16df3a[n][i];
        for (i = 0; i < 14; i++)
            text[pos + dat_33706a.field_04d8[n].field_54 + 1 + i] = dat_1642a7[i];
    }
    if (text == dat_1641c7) {
        /* dat_16e07c is a team name's width in pixels, 5 a character. */
        pos = (40 - (dat_16e07c[n / 4] / 5 + 22)) / 2;
        for (i = 0; i < 40; i++)
            text[i] = ' ';
        for (i = 0; i < dat_16e07c[n / 4] / 5; i++)
            text[pos + i] = dat_16e03b[n / 4][i];
        for (i = 0; i < 22; i++)
            text[pos + dat_16e07c[n / 4] / 5 + i] = dat_1642d0[i];
    }
    sub_111915(text, dat_1c6a50);
    dat_3354fc = time;
}

/* 0x111c5c: one tick of the message line. Several globals use different
 * registers. */
void sub_111c5c(void)
{
    if (dat_16f364.field_04 > dat_16f364.field_0c && (dat_3354e4 == 2 || dat_16f364.field_10 == 0)) {
        dat_16f364.field_10 = 1;
        sub_1119dd();
    } else if (dat_3354e4 == 2) {
        if (dat_17278c) {
            dat_16f364.field_10 = 0;
            dat_3354f8 %= 16;
            sub_111915(dat_16e0e0[++dat_3354f8], dat_1c6a50);
            dat_3354fc = 100;
        } else {
            dat_16f364.field_10 = 0;
        }
    }
    if (dat_3354fc == -1)
        dat_16f364.field_10 = 0;
    if (dat_16f364.field_10 && dat_3354fc != -1)
        dat_33706a.field_1b12 = 50;
    if (dat_3354e4 == 1 && dat_3354fc > 0)
        dat_3354fc--;
    if (dat_3354fc != 0 && dat_3354e4 == 0) {
        dat_33550c += 256;
        if (dat_33550c > 0x1400) {
            dat_33550c = 0x1400;
            dat_3354e4 = 1;
        }
    }
    if (dat_3354fc == 0 && dat_3354e4 != 0) {
        dat_33550c -= 256;
        if (dat_33550c < 0) {
            dat_33550c = 0;
            dat_3354e4 = 2;
        }
    }
}

/* 0x111dc5 */
void sub_111dc5(const uint8_t *src, uint8_t *dst)
{
    int start;
    int end;
    int y, x;

    if (dat_33706a.field_188a != dat_33706a.field_18c6 && dat_33706a.field_188a != 17 && dat_33706a.field_18ce != 0) {
        dat_33706a.field_18c6 = dat_33706a.field_18b6;
        start = dat_33706a.field_18ba - 16;
        end = (dat_33706a.field_18b6 - 16) * 150 / 134;
        if (end > 149)
            end = 149;
        dst += 0xea65;
        for (y = 0; y < 6; y++) {
            for (x = start; x < end; x++)
                dst[x] = src[x + 0x780];
            for (x = end; x < 149; x++)
                dst[x] = src[x];
            dst += 320;
            src += 320;
        }
    }
}

/* 0x111ea0: copies a rectangle out of a 288-wide source. */
void sub_111ea0(const uint8_t *src, uint8_t *dst, int width, int height, int pitch)
{
    int dwords;
    uint8_t *d;
    int x;
    const uint8_t *s;
    int y;
    int words;

    dwords = width & ~3;
    words = width & ~1;
    if (dwords != 0) {
        s = src;
        d = dst;
        for (y = 0; y < height; y++) {
            for (x = 0; x < dwords; x += 4)
                *(uint32_t *)(d + x) = *(const uint32_t *)(s + x);
            s += 288;
            d += pitch;
        }
    }
    if (dwords < words) {
        s = src;
        d = dst;
        for (y = 0; y < height; y++) {
            for (x = dwords; x < words; x += 2)
                *(uint16_t *)(d + x) = *(const uint16_t *)(s + x);
            s += 288;
            d += pitch;
        }
    }
    if (words < width) {
        d = dst;
        s = src + words;
        for (y = 0; y < height; y++) {
            d[words] = *s;
            s += 288;
            d += pitch;
        }
    }
}

/* 0x111fc8: draws the bars marked in dat_16f378. Shared-value scheduling and
 * register allocation differ. */
void sub_111fc8(void)
{
    uint8_t *dst;
    int width;
    int pitch;
    int i;

    for (i = 0; i < 6; i++) {
        if ((1 << i) & dat_16f378) {
            dst = dat_174f00[i].dst;
            width = dat_174f00[i].width;
            pitch = dat_174f00[i].pitch;
            switch (i) {
            case 0:
                sub_111ea0(dat_240170, dst, width, 14, pitch);
                sub_111ea0(dat_23f1b0 + width, dst + width, 133 - width, 14, pitch);
                break;
            case 1:
                sub_111ea0(dat_240290 - width, dst + 288 - width, width, 14, pitch);
                sub_111ea0(dat_23f24b, dst + 155, 133 - width, 14, pitch);
                break;
            case 2:
                sub_111ea0(dat_2420f0, dst, width, 7, pitch);
                sub_111ea0(dat_241130 + width, dst + width, 133 - width, 7, pitch);
                break;
            case 3:
                sub_111ea0(dat_2428d0, dst + pitch * 7, width, 7, pitch);
                sub_111ea0(dat_241910 + width, dst + pitch * 7 + width, 133 - width, 7, pitch);
                break;
            case 4:
                sub_111ea0(dat_242210 - width, dst + 288 - width, width, 7, pitch);
                sub_111ea0(dat_2411cb, dst + 155, 133 - width, 7, pitch);
                break;
            case 5:
                sub_111ea0(dat_2429f0 - width, dst + 155 + pitch * 7 + 133 - width, width, 7, pitch);
                sub_111ea0(dat_2419ab, dst + 155 + pitch * 7, 133 - width, 7, pitch);
                break;
            }
        }
    }
    dat_16f378 = 0;
}

/* 0x1121b2: moves *shown towards *total and marks the bar for redrawing.
 * Step registers and the timeout store's scheduling still differ. */
void sub_1121b2(int32_t *shown, int32_t *total, int slot, uint8_t *dst, int pitch, int rate,
                int full)
{
    int step;
    int width;

    step = full * (rate * 2) / 100;
    if (*shown != *total) {
        if (*shown < *total) {
            *shown += step;
            if (*shown > *total)
                *shown = *total;
        } else {
            *shown -= step;
            if (*shown < *total)
                *shown = *total;
        }
        dat_33706a.field_1b12 = 50;
        width = 133 - *shown * 133 / (full * 4);
        if (width < 0)
            width = 0;
        if (slot > 1)
            dat_16f378 &= 0xfc;
        else
            dat_16f378 &= 3;
        dat_16f378 |= 1 << slot;
        dat_174f00[slot].width = width;
        dat_174f00[slot].dst = dst;
        dat_174f00[slot].pitch = pitch;
    }
}

/* 0x112282: totals field_64 (energy, inferred) over each team's four worms.
 * Kept, not matched: only the jumps to the shared epilogue differ (ours keeps
 * another copy of it); MATCH in a copy of this file cut before 0x113f98. */
void sub_112282(void)
{
    int i;

    dat_16dcff[0].field_04 = 0;
    dat_16dcff[1].field_04 = 0;
    dat_16dcff[2].field_04 = 0;
    dat_16dcff[3].field_04 = 0;
    i = 0;
    while (i < 4) {
        if (dat_33706a.field_04d8[i].field_18 != 0)
            dat_16dcff[0].field_04 += dat_33706a.field_04d8[i].field_64;
        if (dat_33706a.field_04d8[i + 4].field_18 != 0)
            dat_16dcff[1].field_04 += dat_33706a.field_04d8[i + 4].field_64;
        if (dat_33706a.field_04d8[i + 8].field_18 != 0)
            dat_16dcff[2].field_04 += dat_33706a.field_04d8[i + 8].field_64;
        if (dat_33706a.field_04d8[i + 12].field_18 != 0)
            dat_16dcff[3].field_04 += dat_33706a.field_04d8[i + 12].field_64;
        i++;
    }
    if (dat_16dcff[0].field_04 != 0 && dat_16dcff[0].field_04 < 10)
        dat_16dcff[0].field_04 = 10;
    if (dat_16dcff[1].field_04 != 0 && dat_16dcff[1].field_04 < 10)
        dat_16dcff[1].field_04 = 10;
    if (dat_16dcff[2].field_04 != 0 && dat_16dcff[2].field_04 < 10)
        dat_16dcff[2].field_04 = 10;
    if (dat_16dcff[3].field_04 != 0 && dat_16dcff[3].field_04 < 10)
        dat_16dcff[3].field_04 = 10;
}

/* 0x1123b8 */
void sub_1123b8(uint8_t *dst, int pitch)
{
    int rate;

    rate = dat_33706a.field_1b1a - dat_16f37c;
    dat_16f37c = dat_33706a.field_1b1a;
    if (rate > 4)
        rate = 4;
    else if (rate == 0)
        rate = 1;
    if (dat_16dcd3 == 2) {
        sub_1121b2(&dat_16dcff[0].field_00, &dat_16dcff[0].field_04, 0, dst, pitch, rate, dat_16dcef[0]);
        sub_1121b2(&dat_16dcff[1].field_00, &dat_16dcff[1].field_04, 1, dst, pitch, rate, dat_16dcef[1]);
    }
    if (dat_16dcd3 >= 3) {
        sub_1121b2(&dat_16dcff[0].field_00, &dat_16dcff[0].field_04, 2, dst, pitch, rate, dat_16dcef[0]);
        sub_1121b2(&dat_16dcff[1].field_00, &dat_16dcff[1].field_04, 4, dst, pitch, rate, dat_16dcef[1]);
        sub_1121b2(&dat_16dcff[2].field_00, &dat_16dcff[2].field_04, 3, dst, pitch, rate, dat_16dcef[2]);
        sub_1121b2(&dat_16dcff[3].field_00, &dat_16dcff[3].field_04, 5, dst, pitch, rate, dat_16dcef[3]);
    }
}

/* 0x1124be */
void sub_1124be(void)
{
    if (dat_33706a.field_185c != 0) {
        if (dat_16dcc3 != 0)
            dat_33706a.field_18aa = 0;
        else
            dat_33706a.field_18aa = sub_135992(-dat_33706a.field_195a, dat_33706a.field_195a);
        dat_33706a.field_18ca = -400;
        dat_33706a.field_185c = 0;
    }
}

/* 0x11250a: six rows of 58 pixels, from one source up to `split` and from
 * another after it. */
void sub_11250a(int start, int split, int left, int right, const uint8_t *src, uint8_t *dst)
{
    const uint8_t *a;
    const uint8_t *b;
    int x, y;

    for (y = 0; y < 6; y++) {
        a = src + left;
        for (x = start; x < split; x++)
            dst[x] = a[x];
        b = src + right;
        for (x = split; x < 58; x++)
            dst[x] = b[x];
        dst += 320;
        src += 320;
    }
}

/* 0x1125a1 */
void sub_1125a1(const uint8_t *src, uint8_t *dst)
{
    int start;
    int value;

    if (dat_33706a.field_18aa != dat_33706a.field_18ca) {
        dat_33706a.field_18ca = dat_33706a.field_18ae;
        start = dat_33706a.field_18b2;
        if (dat_33706a.field_195a == 0)
            value = 0;
        else
            value = dat_33706a.field_18ae * 58 / dat_33706a.field_195a;
        dst += 0xdc00;
        if (value <= 0) {
            value = -value;
            if (value > 58)
                value = 58;
            sub_11250a(start, 58 - value, 0, 0x780, src, dst + 165);
            sub_11250a(start, 0, 0x7ba, 58, src, dst + 255);
        } else {
            if (value > 58)
                value = 58;
            sub_11250a(start, value, 0x7ba, 58, src, dst + 255);
            sub_11250a(start, 58, 0, 0x780, src, dst + 165);
        }
    }
}

/* 0x11267e: mirrors 784 rows of twenty 16-pixel cells, cell by cell. Row and
 * cell temporaries and bounds differ. */
void sub_11267e(void)
{
    int x, y;
    int i;

    for (y = 0; y < 784; y++) {
        for (i = 0; i < 20; i++) {
            for (x = 0; x < 16; x++)
                dat_26edf0[y][i * 16 + x] = dat_201db0[y][i * 16 + 15 - x];
        }
    }
}

/* 0x1126f3: slides the 288x14 panel in or out at the top of the screen. Top,
 * source and destination allocation and tail-copy scheduling differ. */
void sub_1126f3(void)
{
    const uint8_t *src;
    uint8_t *dst;
    int ticks;
    int top;
    int x, row;

    ticks = dat_33706a.field_1b1a - dat_16dcb7;
    if (ticks < 0 || ticks > 50)
        ticks = 0;
    dat_16dcb7 = dat_33706a.field_1b1a;
    if (dat_16dcc3 != 0 || dat_16dccb != 0) {
        dat_16dcb3 += ticks;
        if (dat_16dcb3 > 40)
            dat_16dcb3 = 40;
    } else {
        dat_16dcb3 -= ticks;
        if (dat_16dcb3 < 0)
            dat_16dcb3 = 0;
    }
    top = 16 - (dat_16dcb3 + dat_33706a.field_1b26 / 5);
    sub_1276dd(top + 2);
    sub_114f76(top);
    sub_11162c(top);
    src = dat_175390;
    if (top < 0) {
        row = -top;
        src += row * 288;
        dst = dat_25b300;
    } else {
        dst = dat_25b2f0 + top * 320 + 16;
        row = 0;
    }
    for (; row < 14; row++) {
        for (x = 0; x < 132; x += 4) {
            *(uint32_t *)(dst + x) = *(const uint32_t *)(src + x);
            *(uint32_t *)(dst + x + 154) = *(const uint32_t *)(src + x + 154);
        }
        *(uint16_t *)(dst + 132) = *(const uint16_t *)(src + 132);
        *(uint16_t *)(dst + 286) = *(const uint16_t *)(src + 286);
        src += 288;
        dst += 320;
    }
}

/* 0x112857 */
void sub_112857(void)
{
    int i;

    for (i = 0; i < 0x2800; i += 4)
        *(uint32_t *)(dat_2684f0 + i) = *(uint32_t *)(dat_1fd530 + i);
}

/* 0x112872: six rows of 149 bytes between 320-wide surfaces. */
void sub_112872(const uint8_t *src, uint8_t *dst)
{
    int x, y;

    for (y = 0; y < 6; y++) {
        for (x = 0; x < 149; x++)
            dst[x] = src[x];
        dst += 320;
        src += 320;
    }
}

/* 0x1128c0: the same, 58 bytes a row. */
void sub_1128c0(const uint8_t *src, uint8_t *dst)
{
    int x, y;

    for (y = 0; y < 6; y++) {
        for (x = 0; x < 58; x++)
            dst[x] = src[x];
        dst += 320;
        src += 320;
    }
}

/* 0x112904: the body agrees. The original jumps to the shared epilogue in
 * 0x11138d; this build keeps that tail in 0x114737 and jumps there. */
void sub_112904(void)
{
    if (dat_335510 == 0) {
        sub_112872(dat_2430b0, (uint8_t *)0xaea65);
        sub_1128c0(dat_2430b0, (uint8_t *)0xadca5);
        sub_1128c0(dat_2430b0, (uint8_t *)0xadcff);
    } else {
        sub_112872(dat_2430b0, dat_25b2f0 + 0xea65);
        sub_1128c0(dat_2430b0, dat_25b2f0 + 0xdca5);
        sub_1128c0(dat_2430b0, dat_25b2f0 + 0xdcff);
    }
    dat_33706a.field_188a = 16;
    dat_33706a.field_18b6 = 16;
    dat_33706a.field_18ba = 16;
    dat_33706a.field_185c = 0;
    dat_33706a.field_18aa = 0;
    dat_33706a.field_18ae = 0;
    dat_33706a.field_18b2 = 0;
    dat_33706a.field_18ca = 0;
    dat_165307 = 2;
    dat_16530b = 1;
}

/* 0x1129b6: puts the back buffer on the screen, in one of two video modes. */
void sub_1129b6(void)
{
    if (dat_335510 != 0) {
        if (dat_16dcbf == 0) {
            dat_16dcbf = 1;
            sub_11691b();
        }
        sub_14744a(dat_25b2f0, (uint8_t *)0xa0000);
        sub_14744a(dat_25b2f0, (uint8_t *)0xa4000);
        sub_14744a(dat_25b2f0, (uint8_t *)0xa8000);
        sub_14744a(dat_25b2f0, (uint8_t *)0xac000);
    } else {
        if (dat_16dcbf == 0) {
            dat_16dcbf = 1;
            sub_116a7f(0x13);
            sub_120453(0);
        }
        sub_118053(dat_25b2f0, (uint8_t *)0xa0000);
    }
    sub_1169c7();
}

/* 0x112a53: `text` stays in EAX, where 0x11a21b reads it. */
void sub_112a53(char *text, int weapon)
{
    dat_33706a.field_197e = weapon;
    sub_11a21b(text);
}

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
    dat_33706a.field_197e = 0;
}

/* 0x112ce8: counts the records in use. */
void sub_112ce8(void)
{
    int i;

    dat_16dccf = 0;
    for (i = 0; i < 16; i++) {
        if (dat_33706a.field_04d8[i].field_18 != 0)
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

/* 0x112e3c: sets a round up. Kept, not matched: only the jumps to the shared
 * epilogue differ (ours keeps another copy of it); MATCH in a copy of this
 * file cut before 0x113f98. */
void sub_112e3c(int seed)
{
    int i;
    int flag;

    sub_13d102();
    sub_1204a0();
    sub_120718(0);
    sub_131f07();
    dat_33706a.field_1926 = 0;
    dat_33706a.field_18da = 0;
    dat_33706a.field_19d2 = 0;
    dat_33706a.field_191e = 0;
    dat_33706a.field_18f2 = 0;
    dat_33706a.field_1a92 = 0;
    dat_33706a.field_1916 = 0;
    dat_33706a.field_1966 = 0;
    dat_33706a.field_18fa = 0;
    sub_113934();
    sub_11870d();
    dat_16f398 = 0;
    dat_3354c8 = 0;
    dat_16f6b8 = 0;
    dat_33706a.field_1896 = 0;
    dat_33706a.field_18d6 = 1;
    dat_33706a.field_18ce = 1;
    dat_33706a.field_18c2 = 0;
    dat_33706a.field_1b12 = 0;
    dat_33706a.field_1b3a = 0;
    dat_33706a.field_1876 = 0;
    dat_33706a.field_187a = 0;
    dat_33706a.field_198e = 0;
    dat_33706a.field_198a = 0;
    dat_33706a.field_1b1e = 0x20000;
    dat_33706a.field_1858 = 0;
    dat_33706a.field_1872 = dat_33706a.field_18d2;
    dat_16dd57 = 640;
    dat_16dd5b = 16;
    sub_113635();
    dat_16dd8f = -1;
    if (dat_16f6fc != 0) {
        sub_1131b2(dat_17293c[dat_1745f6].name);
        if (dat_16dd7b != 0) {
            sub_14a29d(dat_164313, dat_160477);
            sub_14a29d(dat_164313, dat_17293c[dat_1745f6].name);
            for (i = 0; i < 14; i++)
                dat_16433c[i] = dat_164313[i];
        }
    }
    sub_112d8f();
    flag = dat_16dd7b;
    if (flag != 0)
        sub_129753();
    if (flag == 0 || dat_16f3a4 != 0) {
        sub_129a13(seed);
        if (dat_3354d0 == 1 || dat_3354d0 == 6 || dat_3354d0 == 9)
            dat_33706a.field_1956 = 248;
        else
            dat_33706a.field_1956 = 230;
    }
    sub_13b5d4();
    sub_112d10();
    dat_16ddb3 = dat_33706a.field_1956 == 248;
    sub_126d38();
    sub_112ce8();
    dat_16dcff[0].field_00 = dat_16dcef[0] * 4;
    dat_16dcff[1].field_00 = dat_16dcef[1] * 4;
    dat_16dcff[0].field_04 = 0;
    dat_16dcff[1].field_04 = 0;
    dat_16dcff[2].field_00 = dat_16dcef[2] * 4;
    dat_16dcff[2].field_04 = 0;
    dat_16dcff[3].field_04 = 0;
    dat_16dcff[3].field_00 = dat_16dcef[3] * 4;
    for (i = 0; i < 0xfc0; i++)
        dat_175390[i] = dat_23f1b0[i];
    sub_112a5e();
    sub_1123b8(dat_175390, 288);
    sub_1126f3();
    sub_112857();
    sub_112904();
    dat_33706a.field_1b2a = 0x500;
    dat_33706a.field_1b2e = 0x3a0;
    dat_33706a.field_1b32 = 0x500;
    dat_33706a.field_1b36 = 0x3a0;
    sub_1129b6();
    sub_112282();
    dat_33706a.field_1858 = 0;
    dat_33706a.field_1b1e = 0x20000;
    dat_33706a.field_187e = 1;
    dat_33706a.field_1886 = -0xa000;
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

    for (i = 0; i < 14;)
        dat_164313[i++] = ' ';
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

    for (i = 0; i < 14;)
        dat_16433c[i++] = ' ';
}

/* 0x1131b2: looks for a named landscape picture. */
void sub_1131b2(char *name)
{
    sub_14a29d(dat_1fcf90, dat_160482, name);
    strcat(dat_1fcf90, dat_160495);
    if (dat_1727f8 == 0 && sub_116590(dat_1fcf90) != 0)
        dat_16dd7b = 1;
}

/* 0x113216: one key of the landscape code being typed. Kept, not matched:
 * only the jumps to the shared epilogue differ (ours keeps another copy of
 * it); MATCH in a copy of this file cut before 0x113f98. */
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
            dat_16f3a8 = 3;
            dat_16dd37 = 1;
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

/* 0x113635: sets the 16 worms up. Kept, not matched: only its last jump
 * differs, into the shared epilogue that the original keeps in 0x11138d; it
 * reads MATCH in a copy of this file with 0x114847 reduced to a declaration. */
void sub_113635(void)
{
    int i;

    for (i = 0; i < 16; i++) {
        dat_33706a.field_04d8[i].field_a4 = dat_201db0[0];
        dat_33706a.field_04d8[i].field_a8 = dat_201db0[0];
        dat_33706a.field_04d8[i].field_18 = 1;
        dat_33706a.field_04d8[i].field_20 = 1;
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
        dat_33706a.field_04d8[i].field_70 = 50;
        dat_33706a.field_04d8[i].field_64 = dat_16dcef[i / 4];
        dat_33706a.field_04d8[i].field_78 = 16;
        dat_33706a.field_04d8[i].field_74 = -1;
        dat_33706a.field_04d8[i].field_88 = 150;
        dat_33706a.field_04d8[i].field_8c = 1;
    }
    dat_33706a.field_189a = 150;
    dat_33706a.field_199a = 1;
    dat_16f6a0[0] = 0;
    dat_16f6a0[1] = 0;
    dat_16f6a0[2] = 0;
    dat_16f6a0[3] = 0;
    dat_33706a.field_19e2[0] = 3;
    dat_33706a.field_19e2[1] = 3;
    dat_33706a.field_19e2[2] = 3;
    dat_33706a.field_19e2[3] = 3;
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
        dat_33706a.field_1208[i] = dat_1719e4[i];
        dat_33706a.field_1208[22 + i] = dat_1719e4[i];
        dat_33706a.field_1208[44 + i] = dat_1719e4[i];
        dat_33706a.field_1208[66 + i] = dat_1719e4[i];
    }
    dat_33706a.field_1208[21] = dat_171ba8;
    dat_33706a.field_1208[43] = dat_171ba8;
    dat_33706a.field_1208[65] = dat_171ba8;
    dat_33706a.field_1208[87] = dat_171ba8;
}

/* 0x11383f: keeps the counts that are -1 and zeroes the rest. */
void sub_11383f(void)
{
    int i;
    int n;

    i = 0;
    while (i < 21) {
        n = dat_1719e4[i];
        if (n != -1)
            n = 0;
        dat_33706a.field_1208[i] = n;
        dat_33706a.field_1208[22 + i] = n;
        dat_33706a.field_1208[44 + i] = n;
        dat_33706a.field_1208[66 + i] = n;
        i++;
    }
    n = dat_171ba8;
    if (n != -1)
        n = 0;
    dat_33706a.field_1208[21] = n;
    dat_33706a.field_1208[43] = n;
    dat_33706a.field_1208[65] = n;
    dat_33706a.field_1208[87] = n;
}

/* 0x113896: adds the stock counts that are not -1. Kept, not matched: only
 * the jumps to the shared epilogue differ (ours keeps another copy of it);
 * MATCH in a copy of this file cut before 0x113f98. */
void sub_113896(void)
{
    int i;
    int n;

    i = 0;
    while (i < 21) {
        n = dat_1719e4[i];
        if (n != -1) {
            dat_33706a.field_1208[i] += n;
            dat_33706a.field_1208[22 + i] += n;
            dat_33706a.field_1208[44 + i] += n;
            dat_33706a.field_1208[66 + i] += n;
        }
        i++;
    }
    n = dat_171ba8;
    if (n != -1) {
        dat_33706a.field_1208[21] += n;
        dat_33706a.field_1208[43] += n;
        dat_33706a.field_1208[65] += n;
        dat_33706a.field_1208[87] += n;
    }
}

/* 0x113934: clears what a round leaves behind. Kept, not matched: only its
 * last jump differs, into the copy of the shared epilogue that ours keeps
 * elsewhere (0x114847). */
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
    i = 0;
    for (; i < 0x3200; i++)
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
    i = 0;
    for (; i < 4; i++)
        dat_33706a.field_1af2[i] = 0;
    for (i = 0; i < 10; i++)
        dat_33706a.field_0000[i].field_00 = 0;
    for (i = 0; i < 8; i++)
        dat_33706a.field_0fc8[i].field_00 = 0;
    dat_33706a.field_110c[0].field_00 = 0;
    for (i = 0; i < 32; i++)
        dat_33706a.field_1368[i].field_00 = 0;
    for (i = 0; i < 5; i++)
        dat_33706a.field_1154[i].field_00 = 0;
    i = 0;
    for (; i < 8; i++)
        dat_1fd090[i] = 0;
    i = 0;
    for (; i < 8; i++)
        dat_35b5b0[i] = 0;
    for (i = 0; i < 128; i++)
        dat_35a9b0[i].x = 0;
    dat_33706a.field_1768[0].field_00 = 0;
    for (i = 0; i < 24; i++) {
        dat_33706a.field_0118[i].field_00 = 0;
        dat_33706a.field_0118[i].field_10 = 0;
        dat_33706a.field_0118[i].field_14 = 0;
        dat_33706a.field_0118[i].field_18 = 0;
        dat_33706a.field_0118[i].field_20 = 0;
    }
    for (i = 0; i < 1024; i++)
        dat_1d0f50[i].x = 0;
    for (i = 0; i < 8; i++) {
        dat_1fd0b0[i * 4] = 0x41;
        dat_1fd0b0[i * 4 + 1] = 0x42;
        dat_1fd0b0[i * 4 + 2] = 0x43;
        dat_1fd0b0[i * 4 + 3] = 0x44;
    }
}

/* 0x113b27: moves two values a step towards their targets. */
void sub_113b27(void)
{
    if (dat_33706a.field_188a != dat_33706a.field_18b6) {
        if (dat_33706a.field_18b6 > dat_33706a.field_188a) {
            dat_33706a.field_18b6 -= 2;
            if (dat_33706a.field_18b6 < dat_33706a.field_188a)
                dat_33706a.field_18b6 = dat_33706a.field_188a;
        } else {
            dat_33706a.field_18b6 += 2;
            if (dat_33706a.field_18b6 > dat_33706a.field_188a)
                dat_33706a.field_18b6 = dat_33706a.field_188a;
        }
    }
    if (dat_33706a.field_18aa != dat_33706a.field_18ae) {
        if (dat_33706a.field_18ae > dat_33706a.field_18aa)
            dat_33706a.field_18ae--;
        else
            dat_33706a.field_18ae++;
    }
}

/* 0x113b8e: the body agrees; its exits reach another copy of the shared
 * epilogue (see 0x112904). */
void sub_113b8e(void)
{
    if (dat_342bd8[56] != 0)
        return;
    if (dat_16dcc3 == 0 && dat_16dccb == 0 && dat_16f390 == 0) {
        if (dat_342bd8[50] != 0 && dat_33706a.field_1b1e == 0x10000 && dat_33706a.field_1858 == 0)
            dat_33706a.field_1858 = 1;
        if (dat_342bd8[50] != 0 && dat_33706a.field_1b1e == 0x20000 && dat_33706a.field_1858 == 0)
            dat_33706a.field_1858 = 2;
    }
    if (dat_33706a.field_1858 == 0)
        return;
    if (dat_33706a.field_1858 == 1) {
        dat_33706a.field_1b1e += 0x600;
        if (dat_33706a.field_1b1e >= 0x20000) {
            dat_33706a.field_1858 = 0;
            dat_33706a.field_1b1e = 0x20000;
        }
    } else {
        dat_33706a.field_1b1e -= 0x600;
        if (dat_33706a.field_1b1e <= 0x10000) {
            dat_33706a.field_1858 = 0;
            dat_33706a.field_1b1e = 0x10000;
        }
    }
    if (dat_342bd8[50] == 0)
        sub_11862a();
    dat_33706a.field_187e = 0;
}

/* 0x113c99: a blinking 48x8 sign. */
void sub_113c99(void)
{
    uint8_t *p;

    dat_16f388++;
    dat_16f388 &= 63;
    if (dat_17206b >= 0 && dat_16dcc3 == 0) {
        if (dat_16f388 < 32) {
            p = dat_201db0[0];
            sub_118117(p + 48 * 320 + 272, dat_25b2f0, 136, 100, 48, 8, 320, 320);
        } else {
            p = dat_201db0[0];
            sub_118117(p + 56 * 320 + 272, dat_25b2f0, 136, 100, 48, 8, 320, 320);
        }
    }
}

/* 0x113d25: counts up to limit. The code map does not list it. */
int sub_113d25(int limit)
{
    int n;

    for (n = 0; n < limit; n++)
        ;
    return n;
}

/* 0x113d33: one step of the volume fade. */
void sub_113d33(void)
{
    if (dat_16f38c != 0)
        dat_16f38c--;
    if (dat_16f38c != 0) {
        if (dat_1719cc * 255 / 10 > dat_16f38c)
            sub_13c425(dat_1719cc * 255 / 10 - dat_16f38c);
    }
}

/* 0x113d7b */
void sub_113d7b(void)
{
    dat_16f38c = 0;
    sub_110010(0, dat_1719cc * 255 / 10);
}

/* 0x113daa: times the weapon message and handles the pause key. Kept, not
 * matched: only the jumps to the shared epilogue differ (ours keeps another
 * copy of it); MATCH in a copy of this file cut before 0x113f98. */
void sub_113daa(void)
{
    int i;

    sub_13d102();
    sub_113d33();
    sub_13d13e();
    if (dat_16dda7 != 0) {
        dat_16dda7--;
        if (dat_16dda7 == 0) {
            sub_11a326(dat_33706a.field_1982);
            dat_16dd63 = -1;
            if (dat_17278c == 0)
                dat_3354fc = -1;
        }
    }
    if (dat_33706a.field_18d6 == 0 || dat_33706a.field_18a2 != 0 || dat_16dcc3 != 0
        || dat_17278c != 0)
        return;
    if (dat_16f394 != 0)
        dat_16f394--;
    if (dat_16f390 != 0)
        dat_3354fc = 50;
    if (dat_342bd8[25] != 0 && dat_16f394 == 0) {
        dat_16f390 ^= 1;
        dat_16f394 = 12;
        if (dat_16f390 == 0) {
            sub_13d102();
            sub_13c3d9();
            sub_113d7b();
            sub_13d13e();
            dat_33706a.field_04d8[dat_33706a.field_1876].field_84 = 1;
            sub_11a326(dat_164123);
            dat_16dda7 = 50;
        } else {
            dat_16dda7 = 0;
            sub_110fe9();
            i = 0;
            while (i < 16) {
                dat_164101[i] = ' ';
                i++;
            }
            for (i = 0; i < dat_33706a.field_04d8[dat_33706a.field_1876].field_54; i++)
                dat_164101[i] = dat_16df3a[dat_33706a.field_1876][i];
            for (i = 0; i < 10; i++)
                dat_164117[i] = dat_16433c[i];
            sub_11a326(dat_1640fa);
            sub_13d102();
            sub_110010(sub_13c459(), 0);
            sub_13c3ad();
            sub_13d13e();
        }
    }
}

/* 0x113f55 */
void sub_113f55(void)
{
    if (dat_16f398 != 0 && dat_16dcc3 == 0) {
        dat_16f398 = (dat_16f398 & 7) + 1;
        if (dat_16f398 > 3)
            sub_147572(dat_205820, dat_25c1f8, 16, 18);
    }
}

/* 0x113f98: tries up to 128 landscape codes while dat_16f3a4 stays set. */
void sub_113f98(void)
{
    int i;

    dat_16f3a4 = 1;
    dat_16f3ac = 0;
    while (dat_16f3a4 != 0 && dat_16f3ac < 128) {
        if (dat_16f3ac < 64) {
            sub_113137();
        } else {
            dat_164313[0] = (dat_164313[0] - 45) % 10 + '0';
            dat_164313[1] = (dat_164313[1] - 41) % 10 + '0';
            dat_164313[2] = (dat_164313[2] - 45) % 10 + '0';
        }
        dat_16dd2f = sub_128055(dat_164313);
        for (i = 0; i < 14; i++)
            dat_16433c[i] = dat_164313[i];
        sub_112e3c(dat_16dd2f);
        dat_16f3ac++;
    }
    if (dat_16dd37 != 0) {
        dat_16f3a8 = 0;
        dat_16dd37 = 0;
    }
}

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
 * differ; caching dat_16dcc3 removes loads but not the mismatch. The
 * copy of the shared epilogue reached differs too. */
void sub_1140ee(int seed)
{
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
    if (dat_16f384 == 0 && dat_342bd8[57] != 0 && dat_33706a.field_18a2 == 0 && dat_17278c == 0) {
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
    if (dat_16f384 == 0 && (dat_342bd8[77] != 0 || dat_3354dc != 0 || dat_16dd33 != 0)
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
    if (dat_16dccb != 0 && dat_3354e0 == 0 && dat_342bd8[75] == 0)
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
    dat_16f3b4[5].text = dat_16f3b4[from].text;
    dat_16f3b4[5].select = dat_16f3b4[from].select;
    dat_16f3b4[5].icon = dat_16f3b4[from].icon;
    dat_16f3b4[5].weapon = dat_16f3b4[from].weapon;
}

/* 0x11451c */
void sub_11451c(void)
{
    int from;

    if (dat_33706a.field_04d8[dat_33706a.field_1876].field_94 != 0)
        from = 24;
    else
        from = 27;
    dat_16f3b4[3].text = dat_16f3b4[from].text;
    dat_16f3b4[3].select = dat_16f3b4[from].select;
    dat_16f3b4[3].icon = dat_16f3b4[from].icon;
    dat_16f3b4[3].weapon = dat_16f3b4[from].weapon;
}

/* 0x114578 */
void sub_114578(void)
{
    int from;

    if (dat_33706a.field_04d8[dat_33706a.field_1876].field_98 != 0)
        from = 26;
    else
        from = 29;
    dat_16f3b4[9].text = dat_16f3b4[from].text;
    dat_16f3b4[9].select = dat_16f3b4[from].select;
    dat_16f3b4[9].icon = dat_16f3b4[from].icon;
    dat_16f3b4[9].weapon = dat_16f3b4[from].weapon;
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
    dat_33706a.field_1208[20] = -1;
    dat_33706a.field_1208[42] = -1;
    dat_33706a.field_1208[64] = -1;
    dat_33706a.field_1208[86] = -1;
    dat_33706a.field_1208[19] = -1;
    dat_33706a.field_1208[41] = -1;
    dat_33706a.field_1208[63] = -1;
    dat_33706a.field_1208[85] = -1;
}

/* 0x114662: takes the first of 19 entries whose weapon the team has, or the
 * skipped turn. */
void sub_114662(void)
{
    int saved;
    int i;

    saved = dat_17278c;
    dat_17278c = 1;
    i = 0;
    for (; i < 19; i++) {
        if (dat_33706a.field_1208[dat_33706a.field_187a * 22 + dat_16f3b4[i].weapon] != 0) {
            dat_16f3b4[i].select();
            dat_17278c = saved;
            return;
        }
    }
    if (i == 19) {
        sub_11a9d8();
        dat_33706a.field_197e = 61;
        dat_33706a.field_1982 = dat_164374[22];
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

/* 0x114737: opens the weapon panel, or closes it. Store scheduling and register
 * allocation differ, and this build keeps the unit's shared epilogue here
 * where the original jumps to 0x111478. */
void sub_114737(void)
{
    if (dat_16dd43 == 0) {
        dat_16f60c = dat_33706a.field_1b1a;
        dat_33706a.field_1b4a = 1;
        dat_16dd43 = 1;
        dat_16dd4f = 0;
        dat_16dd53 = 0;
        dat_16dd5f = 0;
        dat_16dd67 = 1;
        dat_16dda7 = 0;
        dat_3354e4 = 1;
        dat_33706a.field_04d8[dat_33706a.field_1876].field_50 = 0;
        dat_33706a.field_1b16 = 1;
        dat_16dd63 = -1;
        dat_33706a.field_197a = 0;
        dat_3354fc = -1;
        dat_16dd47 = -2;
        dat_33706a.field_18de = 0;
        dat_33550c = 0x1400;
    } else {
        dat_16dd47 = 2;
        dat_16dd53 = 1;
    }
    sub_13b472(30, sub_118357(dat_33706a.field_1876), 255, dat_33706a.field_1876);
}

/* 0x114817: puts the panel away at once. */
void sub_114817(void)
{
    dat_16dda7 = 0;
    dat_16dd47 = 0;
    dat_16dd43 = 0;
    dat_16dd67 = 0;
    dat_16dd53 = 0;
    dat_16dd4b = 176;
}

/* 0x114847: takes the entry under the cursor, if it may be taken. Ours saves
 * ESI and EBP besides and has `icon` and `weapon` in other registers; its final
 * sound call and exits tail-merge into 0x114737, where the original keeps its
 * own. That puts the unit's shared epilogue in 0x114737, not 0x11138d. */
void sub_114847(void)
{
    int icon;
    int weapon;

    icon = dat_16f3b4[dat_16dd4f * 12 + dat_16dd63].icon;
    weapon = dat_16f3b4[dat_16dd4f * 12 + dat_16dd63].weapon;
    if (icon < 0 && weapon != -1)
        return;
    if (icon < 0)
        return;
    if (weapon != -1 && dat_33706a.field_1208[dat_33706a.field_187a * 22 + weapon] == 0)
        return;
    if (dat_16f3b4[dat_16dd4f * 12 + dat_16dd63].weapon == 10
        && dat_171b6c * dat_16dcd3 > dat_33706a.field_1b42)
        return;
    if (dat_16f3b4[dat_16dd4f * 12 + dat_16dd63].weapon == 11
        && dat_171b68 * dat_16dcd3 > dat_33706a.field_1b42)
        return;
    if (dat_16f3b4[dat_16dd4f * 12 + dat_16dd63].weapon == 1
        && dat_171b70 * dat_16dcd3 > dat_33706a.field_1b42)
        return;
    dat_16dda7 = 0;
    dat_16dd47 = 2;
    dat_16dd43 = 0;
    dat_33706a.field_1a8e = 50;
    dat_16dd53 = 0;
    dat_33706a.field_188a = 16;
    dat_3354e8 = 1;
    dat_3354e0 = 1;
    dat_342bd8[57] = 0;
    if (dat_16dcc3 != 0) {
        sub_11a51b();
    } else if (dat_16f3b4[dat_16dd4f * 12 + dat_16dd63].icon >= 0) {
        dat_16f3b4[dat_16dd4f * 12 + dat_16dd63].select();
        dat_33706a.field_199e = 0;
    }
    sub_13b472(30, sub_118357(dat_33706a.field_1876), 255, dat_33706a.field_1876);
}

/* 0x114a32: draws the page's 12 icons, the one under the cursor blinking.
 * Loop addressing and register allocation differ, as does the copy of the
 * shared epilogue reached. */
void sub_114a32(void)
{
    int i;
    int blink;

    if (dat_16f614 == 0)
        return;
    for (i = 0; i < 12; i++) {
        if (dat_16f3b4[dat_16dd4f * 12 + i].icon >= 0) {
            blink = 0;
            if (dat_16dd4f * 12 + i == dat_16dd4f * 12 + dat_16dd5f && dat_16dd47 == 0
                && dat_16f610 < 8)
                blink = 0x3c00;
            sub_118117(dat_1d5750 + dat_16f3b4[dat_16dd4f * 12 + i].icon + blink,
                       dat_25b2f0, 16 + i * 24, dat_16dd4b, 24, 24, 320, 320);
        }
    }
    dat_16f614 = 0;
}

/* 0x114ae1: slides the panel. Kept, not matched: only the jumps to the shared
 * epilogue differ (ours keeps another copy of it, which lies in a function
 * that does not match). */
void sub_114ae1(void)
{
    int ticks;

    ticks = dat_33706a.field_1b1a - dat_16f60c;
    dat_16f60c = dat_33706a.field_1b1a;
    if (ticks == 0)
        ticks = 1;
    dat_16dd4b += ticks * dat_16dd47;
    if (dat_16dd4b < 132) {
        dat_16dd47 = 0;
        dat_16dd4b = 132;
    }
    if (dat_16dd4b > 176) {
        dat_16dd4b = 176;
        if (dat_16dd53 != 0 && dat_33706a.field_1872 != 0) {
            dat_16dd47 = -2;
            dat_16dd63 = -1;
            dat_16dd4f = (dat_16dd4f + 1) & 1;
        } else {
            dat_16dd47 = 0;
            dat_16dd67 = 0;
            if (dat_33706a.field_1872 == 0) {
                dat_16dd43 = 0;
                dat_16dd53 = 0;
                dat_16dd4f = 0;
                dat_33706a.field_18ce = 0;
                sub_11a30c(dat_16414c, 0, 50);
                dat_33706a.field_199e = 1;
                dat_33706a.field_1b12 = 50;
                dat_33706a.field_1a7e = 1;
                sub_13b472(45, sub_118357(dat_33706a.field_1876), 255,
                           dat_33706a.field_1876);
            }
        }
    }
    dat_16f610 = (dat_16f610 + 1) & 15;
    dat_16f614 = 1;
}

/* 0x114c24: draws the pointer. */
void sub_114c24(void)
{
    if (dat_16f618 != 0) {
        sub_118117(dat_22c7f0, dat_25b2f0, dat_3354b4, dat_3354b0, 16, 13, 320, 320);
        dat_16f618 = 0;
    }
}

/* 0x114c65: follows the pointer over the panel. Call/store scheduling differs,
 * as does the copy of the shared epilogue reached. */
void sub_114c65(void)
{
    int x;
    int y;

    if (dat_16dd57 < 0x40)
        dat_16dd57 = 0x40;
    if (dat_16dd57 > 0x4a0)
        dat_16dd57 = 0x4a0;
    if (dat_16dd5b < 0)
        dat_16dd5b = 0;
    if (dat_16dd5b > 0x48)
        dat_16dd5b = 0x48;
    x = dat_16dd57 / 4;
    y = dat_16dd5b / 4 + dat_16dd4b;
    dat_3354c8 = 0;
    if (dat_16dcc3 == 0) {
        dat_3354b4 = x;
        dat_3354b0 = y;
        dat_16f618 = 1;
    }
    dat_16dd5f = (x - 16) / 24;
    if (dat_16dd5f != dat_16dd63 || dat_16dcdf != 0) {
        dat_16dd63 = dat_16dd5f;
        if (dat_16f3b4[dat_16dd4f * 12 + dat_16dd5f].field_0c == 0
            && dat_16f3b4[dat_16dd4f * 12 + dat_16dd5f].weapon != -1) {
            dat_33706a.field_197e = dat_16f3b4[dat_16dd4f * 12 + dat_16dd5f].weapon;
            dat_33706a.field_1982 = dat_16f3b4[dat_16dd4f * 12 + dat_16dd5f].text;
            sub_11a21b(dat_16f3b4[dat_16dd4f * 12 + dat_16dd5f].text);
        }
        sub_11a349(dat_16f3b4[dat_16dd4f * 12 + dat_16dd5f].text);
        dat_3354fc = -1;
    }
    if (dat_16dcdf != 0)
        dat_16dcdf--;
}

/* 0x114de0: one tick of the weapon panel: may open it by itself, then runs it. */
void sub_114de0(void)
{
    int value;
    int moving;

    value = dat_171d4c[dat_33706a.field_1876 / 4];
    if (dat_3354b8 != 0)
        dat_3354b8--;
    if (dat_33706a.field_18ce == 0 || dat_16f390 != 0)
        return;
    moving = abs(dat_33706a.field_04d8[dat_33706a.field_1876].field_14) > 0x200;
    if (dat_3354dc != 0 && dat_3354b8 == 0 && dat_16dccb == 0 && dat_16dd47 == 0
        && dat_16dcc3 == 0 && dat_16f6c8 != 3 && dat_33706a.field_1a9e == 0
        && dat_33706a.field_1a96 == 0 && dat_33706a.field_188a == 16 && dat_17278c == 0
        && dat_1726d4 == 0 && value == 3 && dat_33706a.field_193a != 2
        && dat_33706a.field_191a == 0 && dat_33706a.field_191e == 0 && !moving
        && dat_33706a.field_1926 == 0
        && (dat_33706a.field_1b46 == 0 || dat_33706a.field_1b4a == 0))
        sub_114737();
    if (dat_16dd43 != 0 || dat_16dd47 != 0)
        sub_114ae1();
    if (dat_16dd4b != 132)
        return;
    sub_114c65();
    if (dat_3354e0 != 0 && dat_16dcc3 == 0)
        sub_114847();
    if (dat_33706a.field_1872 == 0) {
        dat_16dd47 = 2;
        dat_16dd43 = 0;
    }
}

/* 0x114f76: draws field_08 of each team's dat_16dcff as a picture, at the two
 * sides of the screen: larger ones with two teams, 9x9 with more. Only the end
 * differs: the original jumps to the call and epilogue in 0x11162c; ours makes
 * the call itself and jumps to a copy of the epilogue. */
void sub_114f76(int y)
{
    if (dat_16dcd3 == 2) {
        if (dat_16dcff[0].field_08 != 0)
            sub_118117(dat_201db0[768] + (dat_16dcff[0].field_08 - 1) * 16, dat_25b2f0,
                       2, y, 12, 16, 320, 320);
        if (dat_16dcff[1].field_08 != 0)
            sub_118117(dat_201db0[768] + (dat_16dcff[1].field_08 - 1) * 16, dat_25b2f0,
                       305, y, 12, 16, 320, 320);
    } else if (dat_16dcd3 >= 3) {
        if (dat_16dcff[0].field_08 != 0)
            sub_118117(dat_201db0[148] + 208 + (dat_16dcff[0].field_08 - 1) * 12,
                       dat_25b2f0, 7, y - 1, 9, 9, 320, 320);
        if (dat_16dcff[2].field_08 != 0)
            sub_118117(dat_201db0[148] + 208 + (dat_16dcff[2].field_08 - 1) * 12,
                       dat_25b2f0, 7, y + 7, 9, 9, 320, 320);
        if (dat_16dcff[1].field_08 != 0)
            sub_118117(dat_201db0[148] + 208 + (dat_16dcff[1].field_08 - 1) * 12,
                       dat_25b2f0, 305, y - 1, 9, 9, 320, 320);
        if (dat_16dcd3 == 4 && dat_16dcff[3].field_08 != 0)
            sub_118117(dat_201db0[148] + 208 + (dat_16dcff[3].field_08 - 1) * 12,
                       dat_25b2f0, 305, y + 7, 9, 9, 320, 320);
    }
}

/* 0x1150fc: draws the status line's label. */
void sub_1150fc(void)
{
    if (dat_17206b < 0)
        return;
    if (dat_16f6fc != 0) {
        sub_118117(dat_201db0[599], dat_25b2f0, 125, 10, 76, 8, 320, 320);
    } else if (dat_16dd6b == 0) {
        sub_118117(dat_201db0[599], dat_25b2f0, 73, 10, 128, 8, 320, 320);
        sub_118117(dat_201db0[752] + 224, dat_25b2f0, 201, 10, 46, 8, 320, 320);
    } else {
        sub_118117(dat_201db0[744] + 112, dat_25b2f0, 76, 10, 168, 8, 320, 320);
    }
}

/* 0x1151c1: a blinking 32x8 sign. */
void sub_1151c1(void)
{
    dat_16f61c++;
    dat_16f61c &= 63;
    if (dat_17278c != 0 && dat_16dcc3 == 0 && dat_16dcdb == 0) {
        if (dat_16f61c < 32)
            sub_118117(dat_201db0[64] + 272, dat_25b2f0, 144, 32, 32, 8, 320, 320);
        else
            sub_118117(dat_201db0[72] + 272, dat_25b2f0, 144, 32, 32, 8, 320, 320);
    }
}

/* 0x11524c */
void sub_11524c(void)
{
    dat_3354d8 = 0;
    sub_1110f9();
    sub_1303cb();
    sub_12f8e5();
    sub_12b6be();
    sub_131958();
    sub_12ba01();
    sub_12b76b();
    sub_12b991();
    sub_134879();
    sub_1202d9();
    sub_132537();
    sub_12e620();
    sub_130914();
    sub_130da9();
    sub_12d03b();
    sub_131253();
}

/* 0x1152a7 */
void sub_1152a7(void)
{
    sub_117cb7();
    sub_114de0();
    if (dat_16dccb == 0)
        sub_1123b8(dat_175390, 288);
    sub_1124be();
}

/* 0x1152d1: draws a frame and puts it on the screen. */
void sub_1152d1(void)
{
    dat_16ddab = 1;
    sub_117de8();
    sub_11524c();
    sub_12e692();
    sub_1180c2();
    if (dat_33706a.field_199e == 0 && dat_16dcc3 == 0 && dat_17206b >= 0)
        sub_11118a();
    sub_111fc8();
    sub_114a32();
    sub_114c24();
    sub_133793();
    sub_1126f3();
    if (dat_172929 == 0) {
        if (dat_3354e4 != 2 && dat_16dcc3 == 0 && dat_16dd47 == 0)
            sub_14761f(dat_1c5150 + dat_33550c / 512 * 640, dat_267870);
    } else {
        sub_14761f(dat_172929, dat_267870);
    }
    if (dat_16dccb != 0 && dat_16dcc3 == 0)
        sub_1150fc();
    sub_113f55();
    sub_1151c1();
    sub_127f59();
    sub_11115c();
    if (dat_16f390 != 0)
        sub_113c99();
    sub_120593();
    if (dat_335510 != 0) {
        sub_1125a1(dat_243150, dat_25b2f0);
        sub_14748d(dat_268ef0, (uint8_t *)(dat_335514 + 0xa3700), 240);
        sub_111dc5(dat_2430b0, dat_25b2f0);
        sub_14748d(dat_269cb0, (uint8_t *)(dat_335514 + 0xa3a70), 240);
        sub_1471a7(dat_25b2f0, (uint8_t *)(dat_335514 + 0xa0000));
        sub_1169a1();
    } else {
        sub_1125a1(dat_243150, (uint8_t *)0xa0000);
        sub_111dc5(dat_2430b0, (uint8_t *)0xa0000);
        sub_146e84(dat_25b2f0, (uint8_t *)0xa0000);
    }
    dat_16ddab = 0;
}

/* 0x115477: shows a picture and fades it in; with `wait`, holds it and fades
 * it out again. */
void sub_115477(int wait, const uint8_t *src)
{
    int i;

    if (dat_335510 != 0) {
        sub_1471a7(src, (uint8_t *)0xa0000);
        sub_1471a7(src, (uint8_t *)0xa4000);
        sub_1471a7(src, (uint8_t *)0xa8000);
        sub_1471a7(src, (uint8_t *)0xac000);
    } else {
        sub_118053(src, (uint8_t *)0xa0000);
    }
    dat_171cdc = 0x100;
    sub_120718(255);
    if (wait != 0) {
        for (i = 0; i < 150; i++)
            sub_120435();
        dat_171cdc = 0x100;
        sub_120718(0);
    }
}

/* 0x115502: shows the loading screen. Only the final jump differs: the
 * original's goes to the shared epilogue at 0x111479, ours to another copy of
 * it. */
void sub_115502(void)
{
    int i;

    sub_11666b(dat_160503, dat_25b2f0);
    sub_11666b(dat_160519, dat_3350b0);
    for (i = 0; i < 0x400;)
        dat_3575bc[i++] = 0;
    dat_171cd4 = 0;
    sub_115477(0, dat_25b2f0);
    dat_171cdc = 0x100;
    for (i = 0; i < 0x2c0; i++) {
        dat_3575bc[i] = 0;
        dat_3350b0[i] = 0;
    }
    dat_171cdc = 0xb0;
    dat_171cd4 = 0;
    dat_16ddaf = 1;
}

/* 0x115591: the two logos. */
void sub_115591(void)
{
    sub_11666b(dat_16052f, dat_25b2f0);
    sub_11666b(dat_160543, dat_3350b0);
    sub_115477(1, dat_25b2f0);
    sub_11666b(dat_160557, dat_25b2f0);
    sub_11666b(dat_16056b, dat_3350b0);
    sub_115477(1, dat_25b2f0);
}

/* 0x1155ee */
void sub_1155ee(void)
{
    int i;

    for (i = 0; i < 25; i++)
        sub_120435();
    for (i = 0; i < 0x400;)
        dat_3575bc[i++] = 0;
    dat_33706a.field_1b1a = 0;
    dat_3435e4 = 0;
}

/* 0x11561e: moves the pointer, or scrolls by it. */
void sub_11561e(void)
{
    if (dat_16dd67 != 0) {
        dat_16dd57 += dat_3354f4 - dat_335504;
        dat_16dd5b += dat_3354f0 - dat_335508;
    }
    if (dat_33706a.field_18de == 0 || dat_33706a.field_199e != 0)
        return;
    dat_33706a.field_18e2 += (dat_3354f4 - dat_335504) * 4;
    dat_33706a.field_18e6 += (dat_3354f0 - dat_335508) * 4;
    if (dat_33706a.field_18e2 < 0)
        dat_33706a.field_18e2 = 0;
    if (dat_33706a.field_18e2 > 0xed4)
        dat_33706a.field_18e2 = 0xed4;
    if (dat_33706a.field_18e6 < 0x20)
        dat_33706a.field_18e6 = 0x20;
    if (dat_33706a.field_18e6 > 0x600)
        dat_33706a.field_18e6 = 0x600;
    if (dat_33706a.field_197a == 0)
        return;
    if (dat_33706a.field_18e6 < 0xa8)
        dat_33706a.field_18e6 = 0xa8;
    if (dat_33706a.field_18e2 - dat_33706a.field_1b2a > 0x480)
        dat_33706a.field_1b2a = dat_33706a.field_18e2 - 0x480;
    if (dat_33706a.field_18e2 - dat_33706a.field_1b2a < 0x80)
        dat_33706a.field_1b2a = dat_33706a.field_18e2 - 0x80;
    if (dat_33706a.field_18e6 - dat_33706a.field_1b2e > 0x220)
        dat_33706a.field_1b2e = dat_33706a.field_18e6 - 0x220;
    if (dat_33706a.field_18e6 - dat_33706a.field_1b2e < 0x80)
        dat_33706a.field_1b2e = dat_33706a.field_18e6 - 0x80;
}

/* Widens the box to take in the point. */
#define BOUND(x, y)                                                       \
    {                                                                     \
        if (left > (x))                                                   \
            left = (x);                                                   \
        if (right < (x))                                                  \
            right = (x);                                                  \
        if (top > (y))                                                    \
            top = (y);                                                    \
        if (bottom < (y))                                                 \
            bottom = (y);                                                 \
    }

/* 0x1157b1: once the mouse has been still for a while, points the view at the
 * middle of what is moving. The four bounds take other registers, ours reduces
 * the one-element loop to a constant offset where the original multiplies the
 * index at each access, and its exits through 0x111478 reach another copy of
 * the epilogue. */
void sub_1157b1(void)
{
    int left, right, top, bottom;
    int i;
    int moving;

    left = 0x78000;
    top = 0x32000;
    right = 0;
    bottom = 0;
    if (dat_16dcc3 != 0 || dat_16dccb != 0)
        return;
    if (abs((dat_335504 - dat_3354f4) * 8) > 0x40
        || abs((dat_335508 - dat_3354f0) * 8) > 0x40)
        dat_172250 = 100;
    if (dat_172250 != 0)
        dat_172250--;
    if (dat_171a44 == 0 || dat_172250 != 0)
        return;
    for (i = 0; i < 16; i++) {
        moving = dat_33706a.field_04d8[i].field_10 != 0
            || abs(dat_33706a.field_04d8[i].field_14) > 0x100
            || dat_33706a.field_04d8[i].field_38 != 0
            || dat_33706a.field_04d8[i].field_04 == 10;
        if (dat_33706a.field_04d8[i].field_18 != 0 && moving)
            BOUND(dat_33706a.field_04d8[i].field_18, dat_33706a.field_04d8[i].field_1c)
    }
    for (i = 0; i < 1; i++) {
        if (dat_33706a.field_1768[i].field_00 != 0)
            BOUND(dat_33706a.field_1768[i].field_00, dat_33706a.field_1768[i].field_04)
    }
    for (i = 0; i < 24; i++) {
        if (dat_33706a.field_0118[i].field_00 != 0) {
            moving = (abs(dat_33706a.field_0118[i].field_10) & ~0x1ff) != 0
                || (abs(dat_33706a.field_0118[i].field_14) & ~0x1ff) != 0;
            if (moving || dat_33706a.field_0118[i].field_24 > 0) {
                if (dat_33706a.field_0118[i].field_24 == 0)
                    dat_33706a.field_0118[i].field_24 = 7;
                BOUND(dat_33706a.field_0118[i].field_00, dat_33706a.field_0118[i].field_04)
            }
        }
    }
    for (i = 0; i < 10; i++) {
        moving = (abs(dat_33706a.field_0000[i].field_08) & ~0xff) != 0
            || (abs(dat_33706a.field_0000[i].field_0c) & ~0xff) != 0;
        if (dat_33706a.field_0000[i].field_00 != 0 && moving)
            BOUND(dat_33706a.field_0000[i].field_00, dat_33706a.field_0000[i].field_04)
    }
    if (left > right || top > bottom)
        return;
    dat_33706a.field_1b2a = (left + right) / 2 / 512 * 4 - 0x280;
    dat_33706a.field_1b2e = (top + bottom) / 2 / 512 * 4 - 0x1a0;
}

/* 0x115a95: fills the table of squares. */
void sub_115a95(void)
{
    int i;

    for (i = 0; i < 256; i++)
        dat_174b00[i] = i * i;
}

/* 0x115ab4: the square root of the magnitude, by search up to 0x10000. The
 * search takes other registers, and the original ends in the shared epilogue at
 * 0x111475. */
int sub_115ab4(int value)
{
    int result;
    int n, step;
    int i;

    value = abs(value);
    n = 0x80;
    step = 0x80;
    if (value > 0x10000) {
        result = sqrt(value);
    } else {
        for (i = 0; i < 7; i++) {
            step /= 2;
            if (value < dat_174b00[n])
                n -= step;
            else
                n += step;
        }
        result = n;
    }
    return result;
}

/* 0x115b19: lets field_68 follow field_64 down, one below it, then redoes the
 * teams' totals. */
void sub_115b19(void)
{
    int i;

    for (i = 0; i < 16; i++) {
        if (dat_33706a.field_04d8[i].field_18 != 0 && dat_33706a.field_04d8[i].field_7c == 0
            && dat_33706a.field_04d8[i].field_64 - dat_33706a.field_04d8[i].field_68 > 0)
            dat_33706a.field_04d8[i].field_68 = dat_33706a.field_04d8[i].field_64 - 1;
    }
    sub_11fc4a();
    sub_112282();
    dat_33706a.field_1b0e = 0;
    dat_16dcd7 = 0;
}

/* 0x115b73: seeds the random numbers from the clock. */
void sub_115b73(void)
{
    unsigned int seed;

    seed = sub_13fd6a(sub_14a3ff(0));
    sub_128003((seed & 0xffff) | seed << 16);
    sub_113137();
}

/* 0x115b99: one tick of the game. The body agrees. Only the displacements of
 * the call of 0x116086 and of the final jump differ: both span other
 * functions, and ours jumps to another copy of the epilogue (docs/units.md). */
void sub_115b99(void)
{
    sub_113daa();
    if (dat_16dcbb != 0) {
        dat_16dccb = 1;
        dat_3354dc = 1;
        dat_3354b8 = 25;
        sub_1140ee(dat_16dd2f);
    }
    if (dat_16f390 == 0 && dat_16dcc3 == 0) {
        if (dat_33706a.field_1b12 != 0)
            dat_33706a.field_1b12--;
        if (dat_33706a.field_1872 != 0 && dat_33706a.field_199e == 0
            && dat_33706a.field_198a == 0 && dat_16dcc3 == 0 && dat_1719c0 != 70
            && dat_33706a.field_1a8e == 0)
            dat_33706a.field_1872--;
        if (dat_1719c0 == 70 && dat_16dccb != 0 && dat_16dcc3 == 0)
            dat_33706a.field_1872--;
        if (dat_33706a.field_187e != 0)
            dat_33706a.field_187e--;
        sub_124a85();
        sub_117f9d();
        sub_139653();
        sub_12acc2();
        sub_1157b1();
        sub_117e20();
        sub_111c5c();
        if (dat_33706a.field_18a2 == 0)
            sub_11bfa1();
        sub_11fd16();
        sub_11cfe9();
        sub_1304ea();
        sub_12feca();
        sub_11103b();
        sub_12df80();
        sub_13182d();
        sub_12b9c7();
        sub_12ca71();
        sub_130fef();
        sub_130989();
        sub_131f32();
        sub_113b27();
        sub_133007();
        sub_134f12();
        sub_1345ae();
        if (dat_33706a.field_18a2 == 0)
            sub_113b8e();
        sub_11941c();
        sub_1140ee(dat_16dd2f);
        sub_11561e();
        if (dat_335518 != 0)
            dat_335518--;
    } else {
        if (dat_335518 != 0)
            dat_335518--;
        sub_113b8e();
        sub_111c5c();
    }
    if (dat_335518 <= 0 && dat_16dcc3 != 0) {
        sub_13d102();
        sub_110065();
        sub_13d13e();
    }
    sub_127a8d();
    sub_1205b1();
    sub_116086();
    if (dat_16dcd7 != 0 && dat_16dcc3 == 0)
        sub_115b19();
    sub_113216();
    sub_1103a0();
    sub_1152a7();
}

/* 0x115da3: runs the ticks that are due since the last call, drawing a frame
 * whenever the timer has been caught up with. */
void sub_115da3(void)
{
    uint32_t end;
    uint32_t due;

    if (dat_33706a.field_1b1a >= dat_16f624) {
        dat_16f624 = dat_33706a.field_1b1a;
    } else {
        dat_3435e4 = dat_33706a.field_1b1a;
        end = dat_16f620;
        while (end > dat_33706a.field_1b1a) {
            if ((int32_t)dat_33706a.field_1b1a > dat_3435e4)
                dat_3435e4 = dat_33706a.field_1b1a;
            while (dat_33706a.field_1b1a == dat_3435e4)
                ;
            due = dat_3435e4;
            if (due > end)
                due = end;
            while (due > dat_33706a.field_1b1a) {
                sub_115b99();
                dat_33706a.field_1b1a++;
            }
            sub_1152d1();
        }
        dat_3435e4 = dat_33706a.field_1b1a;
    }
}

/* The tick the loop may run to: the recording's while one plays. */
#define LIMIT() (dat_1727f8 != 0 ? dat_37fb28[dat_37fcfc].field_00 : (uint32_t)dat_3435e4)

/* 0x115e1e: the program: sets up, runs the game until told to leave, puts the
 * machine back and prints the way out. The constants of the start-up stores take
 * other registers, and the original ends in a jump to 0x111479. */
void sub_115e1e(void)
{
    int i;

    if (sub_14a42c(dat_16057f) != 0)
        dat_16f628 = sub_14a42c(dat_16057f);
    sub_110477();
    sub_14a486(sub_11609b);
    sub_116820();
    sub_11628d();
    sub_13ea65();
    sub_11630c();
    sub_115b73();
    sub_13c121();
    sub_123037();
    dat_1719d4 = 10;
    sub_13b7f1(15000);
    sub_116a7f(0x13);
    sub_120453(0);
    sub_11690c();
    sub_11628d();
    sub_116485();
    sub_113934();
    sub_1155ee();
    sub_112d10();
    sub_110ea5();
    sub_113934();
    dat_16df2e = sub_128021(0, 8);
    dat_16dcbb = 1;
    dat_16dcbf = 1;
    dat_16dccb = 1;
    dat_3354e0 = 1;
    dat_3435e4 = 1;
    dat_33706a.field_1b1a = 0;
    dat_16dcb3 = 40;
    for (i = 0; i < 0x2c0; i++) {
        dat_3350b0[i] = 0;
        dat_3575bc[i] = 0;
    }
    dat_171cd0 = dat_3350b0;
    sub_120718(0);
    dat_16dcbf = 0;
    while (!sub_1204c9() && (dat_342bd8[56] == 0 || dat_342bd8[25] == 0)) {
        if (dat_3435e4 < (int32_t)dat_33706a.field_1b1a)
            dat_3435e4 = dat_33706a.field_1b1a;
        while (dat_33706a.field_1b1a == dat_3435e4)
            ;
        sub_11686a();
        sub_116054();
        sub_13f8b9();
        if (LIMIT() <= dat_33706a.field_1b1a)
            sub_13ee81();
        dat_16f620 = LIMIT();
        while (dat_33706a.field_1b1a < dat_16f620) {
            sub_13fcba();
            sub_115b99();
            dat_33706a.field_1b1a++;
            sub_115da3();
        }
        sub_1152d1();
    }
    sub_116a7f(3);
    sub_1164ee();
    sub_11630c();
    sub_13b093();
    sub_110010(sub_13c459(), 0);
    sub_13c408();
    sub_13ed16();
    sub_14a2e3(dat_160587, dat_335510);
}

/* 0x116054: takes the keyboard's state. Tab turns on what Alt and M do. */
void sub_116054(void)
{
    int i;

    for (i = 0; i < 256; i += 4)
        *(uint32_t *)&dat_342bd8[i] = *(uint32_t *)&dat_342cd8[i];
    if (dat_342bd8[15] != 0)
        dat_342bd8[50] = dat_342bd8[56] = 1;
}

/* 0x116086 */
void sub_116086(void)
{
    dat_3354f4 = dat_335504;
    dat_3354f0 = dat_335508;
}

/* 0x11609b: the critical error handler. */
int __far sub_11609b(unsigned deverr)
{
    if (deverr & 0xf000)
        return 0;
    return 2;
}
