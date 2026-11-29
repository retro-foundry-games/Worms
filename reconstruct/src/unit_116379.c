/* WRMS.EXE (Worms, Team17, 1995), code object, 0x116379-0x11666b. It follows
 * unit_1160a9.c (docs/units.md). The keyboard interrupt, 0x116420, is left out:
 * it saves the flags around cli (pushf, popf). */
#include <dos.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

#include "worms.h"

/* "rb", the two messages and the packed files' mark. */
extern char dat_1605b5[], dat_1605b8[], dat_1605cf[], dat_1605e6[];

/* The first key buffer's read and write positions. */
extern int32_t dat_3435e0, dat_3435f4;
/* The second's, which the keyboard interrupt fills. */
extern volatile int32_t dat_3435d8, dat_3435dc;
extern uint8_t dat_338bb8[16], dat_338bc8[16];
/* The keys by scan code, as the keyboard interrupt leaves them. */
extern uint8_t dat_342cd8[256];
/* The keyboard interrupt installed, and the one it replaced. */
extern void (__interrupt __far *dat_343600)(void);
extern void (__interrupt __far *dat_343612)(void);

/* The keyboard interrupt: not reconstructed. While dat_16f6c8 is below 3 it
 * sets or clears the key's byte of dat_342cd8, and on a press hands
 * sub_1163e2 the key's entry of the table at 0x16f62c. */
extern void __interrupt __far sub_116420(void);
extern void sub_116339(void);

/* 0x116379: adds a key to the first buffer; when full the newest is lost. The
 * original updates the positions in memory, as it does the second buffer's in
 * 0x1163e2; ours holds them in registers. With them volatile it matches, but no
 * interrupt handler touches them (callers: 0x13f904 and 0x13fd11). */
void sub_116379(uint8_t key)
{
    if (key != 0) {
        dat_338bb8[dat_3435f4++] = key;
        dat_3435f4 &= 15;
        if (dat_3435f4 == dat_3435e0)
            dat_3435f4 = (dat_3435f4 - 1) & 15;
    }
}

/* 0x1163b7: takes the next key of the second buffer, 0 if there is none. */
uint8_t sub_1163b7(void)
{
    uint8_t key;

    key = 0;
    if (dat_3435d8 != dat_3435dc)
        key = dat_338bc8[dat_3435d8++];
    dat_3435d8 &= 15;
    return key;
}

/* 0x1163e2: adds a key to the second buffer. */
void sub_1163e2(uint8_t key)
{
    if (key != 0) {
        dat_338bc8[dat_3435dc++] = key;
        dat_3435dc &= 15;
        if (dat_3435dc == dat_3435d8)
            dat_3435dc = (dat_3435dc - 1) & 15;
    }
}

/* 0x116485: installs the keyboard interrupt. Ours loads the handler's address
 * before the two stores of 0, the original after the call. */
void sub_116485(void)
{
    int i;

    for (i = 0; i < 256; i++)
        dat_342cd8[i] = 0;
    dat_3435f4 = 0;
    dat_3435e0 = 0;
    sub_116339();
    dat_343600 = sub_116420;
    dat_343612 = _dos_getvect(9);
    _dos_setvect(9, dat_343600);
}

/* 0x1164ee: takes it out again. */
void sub_1164ee(void)
{
    _dos_setvect(9, dat_343612);
}

/* 0x11650a: a file's length; exits if there is no such file. */
int sub_11650a(const char *name)
{
    FILE *file;
    int length;

    file = fopen(name, dat_1605b5);
    if (file == NULL) {
        printf(dat_1605b8, name);
        exit(1);
    }
    fseek(file, 0, SEEK_END);
    length = ftell(file);
    fclose(file);
    return length;
}

/* 0x11655b: a file's length, 0 if there is no such file. */
int sub_11655b(const char *name)
{
    FILE *file;
    int length;

    file = fopen(name, dat_1605b5);
    if (file == NULL)
        return 0;
    fseek(file, 0, SEEK_END);
    length = ftell(file);
    fclose(file);
    return length;
}

/* 0x116590: whether a file can be opened. */
int sub_116590(const char *name)
{
    FILE *file;

    sub_13d102();
    file = fopen(name, dat_1605b5);
    if (file == NULL) {
        sub_13d13e();
        return 0;
    }
    fclose(file);
    sub_13d13e();
    return 1;
}

/* 0x1165c5: the length a file has unpacked: its own, unless it starts with the
 * packed files' mark. */
int sub_1165c5(const char *name)
{
    char mark[5];
    int length;
    FILE *file;

    length = sub_11650a(name);
    file = fopen(name, dat_1605b5);
    if (file == NULL) {
        printf(dat_1605cf, name);
        exit(1);
    }
    fseek(file, 0, SEEK_SET);
    fread(mark, 4, 1, file);
    mark[4] = 0;
    if (stricmp(mark, dat_1605e6) == 0) {
        fseek(file, 8, SEEK_SET);
        fread(&length, 4, 1, file);
    }
    fclose(file);
    return length;
}
