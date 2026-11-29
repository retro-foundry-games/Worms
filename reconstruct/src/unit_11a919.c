/* WRMS.EXE (Worms, Team17, 1995), code object, 0x11a919-0x11aa26. It follows
 * unit_11a6a8.c: the last of the routines that choose a weapon. */
#include <stdint.h>

#include "worms.h"

/* 0x11a919: sets field_193e, which choosing another weapon clears. The original
 * ends in a jump to the call and return in 0x11a768. */
void sub_11a919(void)
{
    dat_33706a.field_193e = 1;
    sub_11a431(0, 63, 15, dat_164374[19]);
}

/* 0x11a93d: the same with field_193a. The original ends in the same jump. */
void sub_11a93d(void)
{
    dat_33706a.field_193a = 1;
    sub_11a431(0, 56, 14, dat_164374[20]);
}

/* 0x11a961: the original ends in a jump to the last store and the return in
 * 0x11a7ec. */
void sub_11a961(void)
{
    dat_33706a.field_1976 = 4;
    sub_1182c7();
    sub_11a431(0, 20, 16, dat_164374[15]);
    dat_33706a.field_18de = 1;
    dat_33706a.field_18e2 = dat_33706a.field_1b32 + 640;
    dat_33706a.field_197a = 1;
    dat_33706a.field_19ce = 1;
    dat_33706a.field_18e6 = dat_33706a.field_1b36 + 336;
}

/* 0x11a9bf: the original ends in a jump to the call and return in
 * 0x11a768. */
void sub_11a9bf(void)
{
    sub_11a431(0, 52, -1, dat_164374[21]);
}

/* 0x11a9d8: chooses what 0x11969a does with field_1a86 at 1, ending the
 * turn's activity. */
void sub_11a9d8(void)
{
    sub_11a431(0, 61, -1, dat_164374[22]);
    dat_33706a.field_1a86 = 1;
}

/* 0x11a9ff: the same with 2, giving up. */
void sub_11a9ff(void)
{
    sub_11a431(0, 61, -1, dat_164374[23]);
    dat_33706a.field_1a86 = 2;
}
