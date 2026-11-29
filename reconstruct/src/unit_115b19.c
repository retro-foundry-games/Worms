/* WRMS.EXE (Worms, Team17, 1995), code object, 0x115b19-0x1160a9. In the same
 * translation unit as unit_11041d.c (docs/units.md). The code map does not
 * list 0x11609b: until bytematch.py's UNLISTED does, 0x116086 reads as LENGTH
 * and 0x11609b as unchecked; with it listed both are MATCH. */
#include <stdint.h>
#include <stdlib.h>

#include "worms.h"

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
extern int32_t dat_16dcd7, dat_16df2e;
extern uint32_t dat_16f620, dat_16f624;
extern uint8_t *dat_171cd0;
extern int32_t dat_1719d4;
/* The tick counter the timer interrupt advances. */
extern volatile int32_t dat_3435e4;
/* The keys by scan code, and the copy the keyboard handler writes. Bytes such
 * as dat_342c10 lie inside the first. */
extern uint8_t dat_342bd8[256], dat_342cd8[256];
extern uint8_t dat_342be7, dat_342bf1, dat_342c0a, dat_342c10;
extern int32_t dat_335518;
extern uint8_t dat_3575bc[0x400];
extern rec37fb28_t dat_37fb28[];
extern int32_t dat_37fcfc;

extern void sub_110065(void);
extern void sub_110ea5(void);
extern void sub_1103a0(void);
extern int sub_1204c9(void);
extern void sub_11628d(void);
extern void sub_11630c(void);
extern void sub_116485(void);
extern void sub_1164ee(void);
extern void sub_116820(void);
extern void sub_11686a(void);
extern void sub_11690c(void);
extern void sub_117e20(void);
extern void sub_117f9d(void);
extern void sub_11941c(void);
extern void sub_11bfa1(void);
extern void sub_11cfe9(void);
extern void sub_11fc4a(void);
extern void sub_11fd16(void);
extern void sub_120453(int arg);
extern void sub_1205b1(void);
extern void sub_123037(void);
extern void sub_124a85(void);
extern void sub_127a8d(void);
extern void sub_128003(uint32_t seed);
extern void sub_12acc2(void);
extern void sub_12b9c7(void);
extern void sub_12ca71(void);
extern void sub_12df80(void);
extern void sub_12feca(void);
extern void sub_1304ea(void);
extern void sub_130989(void);
extern void sub_130fef(void);
extern void sub_13182d(void);
extern void sub_131f32(void);
extern void sub_133007(void);
extern void sub_1345ae(void);
extern void sub_134f12(void);
extern void sub_139653(void);
extern void sub_13b093(void);
extern void sub_13b7f1(int arg);
extern void sub_13c121(void);
extern void sub_13c408(void);
extern int sub_13c459(void);
extern void sub_13ea65(void);
extern void sub_13ed16(void);
extern void sub_13ee81(void);
extern void sub_13f8b9(void);
extern void sub_13fcba(void);
/* Returns the recording's value in place of `value` while one plays. */
extern int sub_13fd6a(int value);
extern int sub_14a2e3(const char *fmt, ...);
/* The runtime's: time, getenv and _harderr, by what the calls pass. */
extern int sub_14a3ff(int *timer);
extern char *sub_14a42c(const char *name);
extern void sub_14a486(int (__far *handler)(unsigned deverr));

void sub_115da3(void);
void sub_116054(void);
void sub_116086(void);
int __far sub_11609b(unsigned deverr);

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

/* 0x115b99: one tick of the game. The body agrees; the original ends in a jump
 * to the shared epilogue at 0x111478. */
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
    while (!sub_1204c9() && (dat_342c10 == 0 || dat_342bf1 == 0)) {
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
    if (dat_342be7 != 0)
        dat_342c0a = dat_342c10 = 1;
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
