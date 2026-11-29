/* WRMS.EXE (Worms, Team17, 1995), code object, 0x1160a9-0x116379. The start of
 * the next range of docs/units.md: no shared tail ties it to unit_11041d.c's
 * translation unit. 0x1161e6,
 * which uses pushf and cli, is left out. */
#include <conio.h>
#include <dos.h>
#include <stdint.h>

#include "worms.h"

#pragma intrinsic(outp)

/* The head of a packed file; the packed bytes follow it. */
typedef struct {
    char field_00[4];
    uint32_t crc;          /* of the unpacked bytes */
    uint32_t length;       /* unpacked */
} packed_t;
STATIC_ASSERT(packed_t_size, sizeof(packed_t) == 0x0c);

/* The text of the checksum failure. */
extern char dat_16058c[];

/* The timer interrupt's own: its count, and two accumulators in 1/65536 with
 * their increments. Set up before it is installed. */
extern uint32_t dat_3435e8;
extern uint32_t dat_3435ec, dat_3435f0, dat_3435f8, dat_3435fc;
/* The tick counter the timer interrupt advances. */
extern volatile int32_t dat_3435e4;
/* The key buffers' read and write positions; the keyboard interrupt uses the
 * second buffer's. */
extern volatile int32_t dat_3435d8, dat_3435dc;
extern int32_t dat_3435e0, dat_3435f4;
extern uint8_t dat_338bb8[16];
/* The timer interrupt installed, and the one it replaced. */
extern void (__interrupt __far *dat_343606)(void);
extern void (__interrupt __far *dat_34360c)(void);

/* Sets the rate of timer 0; written with pushf and cli, so not in C. */
extern void sub_1161e6(int divisor);
extern int sub_14a2e3(const char *fmt, ...);
extern void sub_14a306(int status);

void __interrupt __far sub_116210(void);
void sub_116339(void);

/* 0x1160a9: reads a code of 1 to 4 bytes: bit 7 of the first goes to bit 31,
 * bits 5-6 count the further bytes, and the value is one more than stored. The
 * value and the count take each other's registers. */
uint32_t sub_1160a9(const uint8_t **src)
{
    uint32_t value;
    uint32_t flag;
    int count;

    value = **src;
    (*src)++;
    flag = (value >> 7) & 1;
    count = (value >> 5) & 3;
    value &= 0x1f;
    while (count--)
    {
        value = (value << 8) + **src;
        (*src)++;
    }
    value++;
    return flag << 31 | value;
}

/* 0x1160ed: the same without the flag: two bits of count, six of value. */
uint32_t sub_1160ed(const uint8_t **src)
{
    uint32_t value;
    int count;

    value = **src;
    (*src)++;
    count = (value >> 6) & 3;
    value &= 0x3f;
    while (count--)
    {
        value = (value << 8) + **src;
        (*src)++;
    }
    return value + 1;
}

/* 0x116122: the checksum: each byte xored into the sum rotated left once. The
 * original enters the loop by a jump to its test; ours tests twice. */
uint32_t sub_116122(const uint8_t *p, int length)
{
    const uint8_t *end;
    uint32_t sum;

    sum = 0;
    end = p + length;
    while (p < end)
        sum = *p++ ^ (((sum >> 31) & 1) | sum << 1);
    return sum;
}

/* 0x11614b: unpacks into dst and returns the length; exits if the checksum is
 * wrong. A code with the flag copies that many bytes from the distance that
 * follows it; one without, that many bytes from the source. Ours reloads src to
 * read the length, and the original also copies dst to ESI on entry. */
int sub_11614b(const uint8_t *src, uint8_t *dst)
{
    uint32_t crc;
    uint32_t sum;
    uint32_t code;
    int length;
    uint8_t *end;
    const uint8_t *from;

    crc = ((const packed_t *)src)->crc;
    *(uint8_t *)&((packed_t *)src)->crc = 0;
    length = ((const packed_t *)src)->length;
    src += sizeof(packed_t);
    end = dst + length;
    while (dst < end) {
        code = sub_1160a9(&src);
        if (code & 0x80000000) {
            from = dst - sub_1160ed(&src);
            code &= 0x7fffffff;
            while (code--)
                *dst++ = *from++;
        } else {
            while (code != 0) {
                *dst++ = *src++;
                code--;
            }
        }
    }
    sum = sub_116122(end - length, length);
    if (sum != crc) {
        sub_14a2e3(dat_16058c, crc, sum);
        sub_14a306(1);
    }
    return length;
}

/* 0x116210: the timer interrupt. Advances the tick counter by dat_3435f8 and
 * passes on to the old handler at the rate dat_3435fc gives. All agrees but the
 * end of interrupt: the original has `out 0x20, al`, ours the intrinsic's
 * `out dx, al`. */
void __interrupt __far sub_116210(void)
{
    dat_3435e8++;
    dat_3435ec += dat_3435f8;
    dat_3435e4 += dat_3435ec >> 16;
    dat_3435ec &= 0xffff;
    dat_3435f0 += dat_3435fc;
    if (dat_3435f0 & 0xffff0000) {
        dat_3435f0 &= 0xffff;
        _chain_intr(dat_34360c);
    } else {
        outp(0x20, 0x20);
    }
}

/* 0x11628d: installs the timer interrupt. Differs as long as the variables it
 * sets up are plain; volatile would match, but they are not shared yet then. */
void sub_11628d(void)
{
    dat_3435f8 = 0xb1c7;
    dat_3435ec = 0;
    dat_3435fc = 0x4111;
    dat_3435f0 = 0;
    dat_343606 = sub_116210;
    dat_3435e8 = 0;
    dat_3435e4 = 0;
    dat_34360c = _dos_getvect(8);
    _dos_setvect(8, dat_343606);
    sub_1161e6(0x40a2);
}

/* 0x11630c: takes it out again. */
void sub_11630c(void)
{
    _dos_setvect(8, dat_34360c);
    sub_1161e6(0);
}

/* 0x11632f: empties both key buffers. The original runs on into 0x116339. */
void sub_11632f(void)
{
    dat_3435f4 = dat_3435e0;
    sub_116339();
}

/* 0x116339: empties the second key buffer. */
void sub_116339(void)
{
    dat_3435d8 = 0;
    dat_3435dc = dat_3435d8;
}

/* 0x11634e: takes the next key of the first buffer, 0 if there is none. Differs
 * with plain positions; no interrupt uses them, so they are not volatile. */
uint8_t sub_11634e(void)
{
    uint8_t key;

    key = 0;
    if (dat_3435e0 != dat_3435f4)
        key = dat_338bb8[dat_3435e0++];
    dat_3435e0 &= 15;
    return key;
}
