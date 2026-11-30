/* WRMS.EXE (Worms, Team17, 1995), code object, 0x1160a9-0x116d51. Shared tails
 * tie 0x1160a9-0x116bbf into one translation unit, another object than
 * unit_11041d.c's (docs/units.md). It ends after 0x116bbf and by 0x116d51: the
 * routines from 0x116c1f are kept in it, as their data lies in its block,
 * which is not shown. 0x1161e6 saves and restores the flags around its cli
 * with asm.h's macros. */
/* wcc-flags: -zq -oax -s -5r -bt=dos */
#include <conio.h>
#include <dos.h>
#include <i86.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

#include "asm.h"
#include "worms.h"

#pragma intrinsic(inp, outp, outpw)

/* The head of a packed file; the packed bytes follow it. */
typedef struct {
    char field_00[4];
    uint32_t crc;          /* of the unpacked bytes */
    uint32_t length;       /* unpacked */
} packed_t;
STATIC_ASSERT(packed_t_size, sizeof(packed_t) == 0x0c);

/* The head of a PCX file, as far as it is read: the manufacturer and version,
 * the last row, and the bytes of a row. */
typedef struct {
    uint8_t manufacturer;
    uint8_t version;
    uint8_t pad_02[8];
    uint8_t ymax[2];
    uint8_t pad_0c[0x36];
    uint8_t bytes_per_line[2];
    uint8_t pad_44[0x3c];
} pcx_t;
STATIC_ASSERT(pcx_t_size, sizeof(pcx_t) == 0x80);

/* The text of the checksum failure. */
extern char dat_16058c[];
/* "rb", the two messages and the packed files' mark. */
extern char dat_1605b5[], dat_1605b8[], dat_1605cf[], dat_1605e6[];
/* "rb", "wb" and the messages. */
extern char dat_1605eb[], dat_160602[], dat_160623[], dat_160626[];
extern char dat_160638[];

/* The timer interrupt's own: its count, and two accumulators in 1/65536 with
 * their increments. Set up before it is installed. */
extern uint32_t dat_3435e8;
extern uint32_t dat_3435ec, dat_3435f0, dat_3435f8, dat_3435fc;
/* The key buffers' read and write positions; the keyboard interrupt uses the
 * second buffer's, dat_3435d8 and dat_3435dc. */
extern volatile int32_t dat_3435d8, dat_3435dc;
extern int32_t dat_3435e0, dat_3435f4;
extern uint8_t dat_338bb8[16], dat_338bc8[16];
/* The timer interrupt installed, and the one it replaced. */
extern void (__interrupt __far *dat_343606)(void);
extern void (__interrupt __far *dat_34360c)(void);
/* The keyboard interrupt installed, and the one it replaced. */
extern void (__interrupt __far *dat_343600)(void);
extern void (__interrupt __far *dat_343612)(void);
void sub_1161e6(int divisor);
/* By scan code, what the keyboard interrupt queues for a key pressed. */
extern uint8_t dat_16f62c[128];

void __interrupt __far sub_116210(void);
void __interrupt __far sub_116420(void);
void sub_116339(void);
int sub_11614b(const uint8_t *src, uint8_t *dst);
void sub_1167f6(int x, int y);
void sub_116b3b(const uint8_t *data, uint8_t *palette, int size);
void sub_116bbf(const uint8_t *data, uint8_t *dst);

/* 0x1160a9: reads a code of 1 to 4 bytes: bit 7 of the first goes to bit 31,
 * bits 5-6 count the further bytes, and the value is one more than stored. */
uint32_t sub_1160a9(const uint8_t **src)
{
    uint32_t value;
    uint32_t flag;
    int count;
    const uint8_t *p;

    p = *src;
    value = *p++;
    *src = p;
    flag = (value >> 7) & 1;
    count = (value >> 5) & 3;
    value &= 0x1f;
    while (count--)
    {
        value = (value << 8) + **src;
        (*src)++;
    }
    value++;
    value |= flag << 31;
    return value;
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

/* 0x116122: the checksum: each byte xored into the sum rotated left once. */
uint32_t sub_116122(const uint8_t *p, int length)
{
    uint32_t sum;
    const uint8_t *q;

    sum = 0;
    for (q = p; q < p + length; q++)
        sum = (((sum >> 31) & 1) | sum << 1) ^ *q;
    return sum;
}

/* 0x11614b: unpacks into dst and returns the length; exits if the checksum is
 * wrong. A code with the flag copies that many bytes from the distance that
 * follows it; one without, that many bytes from the source. */
int sub_11614b(const uint8_t *src, uint8_t *dst)
{
    uint32_t crc;
    uint32_t sum;
    uint32_t code;
    int length;
    uint8_t *out;
    uint8_t *end;
    const uint8_t *from;
    packed_t *head;

    head = (packed_t *)src;
    crc = head->crc;
    *(uint8_t *)&head->crc = 0;
    length = head->length;
    src += sizeof(packed_t);
    out = dst;
    end = dst + length;
    while (out < end) {
        code = sub_1160a9(&src);
        if (code & 0x80000000) {
            from = out - sub_1160ed(&src);
            code &= 0x7fffffff;
            while (code--)
                *out++ = *from++;
        } else {
            while (code != 0) {
                *out++ = *src++;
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

/* 0x1161e6: sets timer 0 to a square wave of the divisor given, with
 * interrupts disabled and then as the caller had them. */
void sub_1161e6(int divisor)
{
    asm_pushf_cli();
    outp(0x43, 0x36);
    outp(0x40, divisor & 0xff);
    outp(0x40, (divisor >> 8) & 0xff);
    asm_popf();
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

/* 0x116420: the keyboard interrupt. Reads the scan code and acknowledges it,
 * and while dat_16f6c8 is below 3 sets or clears the key's byte of dat_342cd8,
 * queuing on a press the key's entry of dat_16f62c. The original saves the
 * flags with pushfd ahead of its cli and ends with popfd, which C has no form
 * for; interrupts are off on entry, so nothing follows from the pair. Its
 * ports are constants in the instructions; ours go through DX, and the
 * registers around them differ. */
void __interrupt __far sub_116420(void)
{
    int code;

    _disable();
    outp(0x61, inp(0x61) | 0x80);
    code = inp(0x60);
    outp(0x61, inp(0x61) & 0x7f);
    if (dat_16f6c8 < 3) {
        if (code >> 7) {
            dat_342cd8[code & 0x7f] = 0;
        } else {
            dat_342cd8[code & 0x7f] = 1;
            sub_1163e2(dat_16f62c[code & 0x7f]);
        }
    }
    outp(0x20, 0x20);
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

/* 0x11666b: loads a file, unpacking it if it is packed. What it returns is
 * fread's count of the one item asked for. */
int sub_11666b(const char *name, void *dst)
{
    FILE *file;
    unsigned int unpacked;
    unsigned int length;

    sub_13d102();
    unpacked = sub_1165c5(name);
    length = sub_11650a(name);
    if (unpacked == length) {
        file = fopen(name, dat_1605b5);
        if (file == NULL) {
            printf(dat_1605eb, name);
            exit(1);
        }
        length = fread(dst, length, 1, file);
        fclose(file);
    } else {
        file = fopen(name, dat_1605b5);
        if (file == NULL) {
            printf(dat_1605eb, name);
            exit(1);
        }
        if (length > sizeof(dat_338bd8)) {
            printf(dat_160602, name);
            exit(1);
        }
        length = fread(dat_338bd8, length, 1, file);
        fclose(file);
        sub_11614b(dat_338bd8, dst);
    }
    sub_13d13e();
    return length;
}

/* 0x116752: reads up to `length` bytes of a file as one item; 0 if there is no
 * such file. */
int sub_116752(const char *name, void *dst, int length)
{
    FILE *file;
    int count;

    sub_13d102();
    file = fopen(name, dat_1605b5);
    if (file == NULL) {
        sub_13d13e();
        return 0;
    }
    count = fread(dst, length, 1, file);
    fclose(file);
    sub_13d13e();
    return count;
}

/* 0x1167a4: writes a file; exits if it cannot be opened. */
int sub_1167a4(const char *name, const void *data, int length)
{
    int size;
    FILE *file;
    int count;

    size = length;
    file = fopen(name, dat_160623);
    if (file == NULL) {
        printf(dat_160626, name);
        exit(1);
    }
    count = fwrite(data, size, 1, file);
    fclose(file);
    return count;
}

/* 0x1167f6: puts the mouse pointer at (x, y). */
void sub_1167f6(int x, int y)
{
    union REGS regs;

    regs.w.ax = 4;
    regs.w.cx = x;
    regs.w.dx = y;
    int386(0x33, &regs, &regs);
}

/* 0x116820: exits without a mouse driver. */
void sub_116820(void)
{
    union REGS regs;

    unsigned int present;

    regs.w.ax = 0;
    int386(0x33, &regs, &regs);
    present = regs.w.ax;
    if (present == 0) {
        sub_116a7f(3);
        printf(dat_160638);
        exit(2);
    }
}

/* 0x11686a: reads the mouse, then puts its pointer back in the middle, so that
 * the next reading is the movement. */
void sub_11686a(void)
{
    union REGS regs;
    int32_t value;

    regs.w.ax = 3;
    int386(0x33, &regs, &regs);
    value = dat_3354f4;
    dat_335504 = value;
    value = dat_3354f0;
    dat_335508 = value;
    value = dat_3354e0;
    dat_3354e8 = value;
    value = dat_3354dc;
    dat_335500 = value;
    dat_3354f4 = regs.w.cx;
    dat_3354f0 = regs.w.dx;
    dat_3354e0 = regs.w.bx & 1;
    dat_3354dc = regs.w.bx & 2;
    sub_1167f6(0x200, 0x200);
    dat_335504 = 0x200;
    dat_335508 = 0x200;
}

/* 0x11690c: waits for the vertical retrace. */
void sub_11690c(void)
{
    while (!(inp(0x3da) & 8))
        ;
}

/* 0x11691b: unchains the video memory and clears it. */
void sub_11691b(void)
{
    int i;

    outp(0x3ce, 5);
    outp(0x3cf, inp(0x3cf) & 0xef);
    outp(0x3ce, 6);
    outp(0x3cf, inp(0x3cf) & 0xfd);
    outp(0x3c4, 4);
    outp(0x3c5, (inp(0x3c5) & 0xf7) | 4);
    outp(0x3d4, 0x14);
    outp(0x3d5, inp(0x3d5) & 0xbf);
    outp(0x3d4, 0x17);
    outp(0x3d5, inp(0x3d5) | 0x40);
    for (i = 0; i < 0xfa00; i += 4)
        *(uint32_t *)(0xa0000 + i) = 0;
}

/* 0x1169a1: shows the page being drawn on and moves on to the next of four. */
void sub_1169a1(void)
{
    outpw(0x3d4, dat_335514 + 0x0c);
    dat_335514 = (dat_335514 + 0x4000) & 0xffff;
}

/* 0x1169c7: sets the mouse up: its rate and its range, 0 to 0x400 each way. */
void sub_1169c7(void)
{
    union REGS regs;

    regs.w.ax = 0x1c;
    regs.w.bx = 4;
    int386(0x33, &regs, &regs);
    regs.w.ax = 7;
    regs.w.cx = 0;
    regs.w.dx = 0x400;
    int386(0x33, &regs, &regs);
    regs.w.ax = 8;
    regs.w.cx = 0;
    regs.w.dx = 0x400;
    int386(0x33, &regs, &regs);
    dat_3354f4 = 0x200;
    dat_335504 = 0x200;
    dat_3354f0 = 0x200;
    dat_335508 = 0x200;
    dat_3354e0 = 0;
    dat_3354e8 = 0;
    dat_3354dc = 0;
    dat_335500 = 0;
    sub_1167f6(0x200, 0x200);
}

/* 0x116a7f: sets a BIOS video mode. */
void sub_116a7f(int mode)
{
    union REGS regs;

    regs.h.ah = 0;
    regs.h.al = mode;
    int386(0x10, &regs, &regs);
}

/* 0x116aa0: switches between the two video modes dat_335510 chooses, with the
 * screen faded out. */
void sub_116aa0(void)
{
    int saved;

    saved = dat_171cdc;
    sub_13d102();
    dat_171cdc = 0x100;
    sub_120718(0);
    dat_335510 ^= 1;
    sub_112857();
    sub_112904();
    sub_1152d1();
    dat_16dcbf = 0;
    sub_1129b6();
    sub_1152d1();
    dat_171cdc = 0x100;
    sub_120718(255);
    dat_171cdc = saved;
    sub_1169c7();
    sub_11686a();
    sub_116086();
    sub_13d13e();
}

/* 0x116b1e: the sum of the bytes. */
int sub_116b1e(const uint8_t *p, int length)
{
    int sum;
    int i;

    sum = 0;
    for (i = 0; i < length; i++)
        sum += *p++;
    return sum;
}

/* 0x116b3b: takes the 256 colours from the end of a PCX file of `size` bytes,
 * four bytes each. */
void sub_116b3b(const uint8_t *data, uint8_t *palette, int size)
{
    const uint8_t *p;
    const uint8_t *end;
    int i;

    end = data + size;
    data = end - 0x300;
    if (data[-1] != 12)
        return;
    p = data;
    do {
        palette[0] = 0;
        palette[1] = p[0];
        palette[2] = p[1];
        palette[3] = p[2];
        palette += 4;
        p += 3;
    } while (p != data + 0x300);
    palette -= 0x400;
    if (dat_16f686.field_00 == 0) {
        for (i = 0; i < 0x40; i += 4)
            *(uint32_t *)(palette + i) = *(uint32_t *)&dat_1fd130[i];
        for (i = 0x2c0; i < 0x400; i += 4)
            *(uint32_t *)(palette + i) = *(uint32_t *)&dat_1fd130[i];
    }
}

/* 0x116bbf: unpacks a PCX file's run-length coded rows into dst. */
void sub_116bbf(const uint8_t *data, uint8_t *dst)
{
    int rows;
    int x;
    int count;
    uint8_t value;

    rows = dat_16f686.field_08;
    data += sizeof(pcx_t);
    while (rows-- > 0) {
        x = 0;
        while (x < dat_16f686.field_04) {
            if (*data > 0xc0) {
                count = *data - 0xc0;
                value = data[1];
                x += count;
                while (count-- > 0)
                    *dst++ = value;
                data += 2;
            } else {
                x++;
                *dst++ = *data++;
            }
        }
    }
}

/* 0x116c1f: unpacks a 960x400 PCX picture and its colours; anything else is
 * left alone. Returns 1 either way. The original builds each 16-bit field with
 * the registers the other way round and tests the height in a register. */
int sub_116c1f(const uint8_t *data, uint8_t *dst, uint8_t *palette, int size)
{
    const pcx_t *head;

    head = (const pcx_t *)data;
    dat_16f686.field_04 = head->bytes_per_line[0] | head->bytes_per_line[1] << 8;
    dat_16f686.field_08 = head->ymax[0] | head->ymax[1] << 8;
    if (head->manufacturer == 10 && head->version == 5 && dat_16f686.field_04 == 960
        && dat_16f686.field_08 == 399) {
        sub_116b3b(data, palette, size);
        sub_116bbf(data, dst);
    }
    return 1;
}

/* 0x116c8f: the same for a picture of any size. The original ends by jumping
 * into 0x116c1f. */
int sub_116c8f(const uint8_t *data, uint8_t *dst, uint8_t *palette, int size)
{
    const pcx_t *head;

    head = (const pcx_t *)data;
    dat_16f686.field_04 = head->bytes_per_line[0] | head->bytes_per_line[1] << 8;
    dat_16f686.field_08 = head->ymax[0] | head->ymax[1] << 8;
    if (head->manufacturer == 10 && head->version == 5) {
        sub_116b3b(data, palette, size);
        sub_116bbf(data, dst);
    }
    return 1;
}

/* 0x116cd4: lists up to 256 files matching `pattern`, their names without the
 * extension in dat_342dd8. dat_16f692 counts them, and reaches 257 if there
 * are more. */
void sub_116cd4(const char *pattern)
{
    struct find_t found;
    char *name;
    char *p;
    char *end;
    int i;
    unsigned int error;

    name = dat_342dd8[0];
    p = name;
    end = p + sizeof(dat_342dd8);
    do
        *p++ = ' ';
    while (p != end);
    dat_16f692 = 0;
    error = _dos_findfirst(pattern, 0, &found);
    while (error == 0) {
        if (dat_16f692++ >= 256)
            break;
        for (i = 0; i < 8 && found.name[i] != '.'; i++)
            name[i] = found.name[i];
        name += 8;
        error = _dos_findnext(&found);
    }
    _dos_findclose(&found);
}
