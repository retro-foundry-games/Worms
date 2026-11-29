/* WRMS.EXE (Worms, Team17, 1995), code object, 0x1169c7-0x116d51. It follows
 * unit_11666b.c (docs/units.md). */
/* wcc-flags: -zq -oax -s -5r -bt=dos */
#include <dos.h>
#include <i86.h>
#include <stdint.h>

#include "worms.h"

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

/* PCX state, inferred: replace palette entries, bytes per row and rows. */
typedef struct {
    int32_t field_00;
    int32_t field_04;
    int32_t field_08;
} pcx_state_t;
STATIC_ASSERT(pcx_state_t_size, sizeof(pcx_state_t) == 0x0c);
/* 0x16f686 */
extern pcx_state_t dat_16f686;
extern int32_t dat_16f692;
extern int32_t dat_171cdc, dat_3354e8, dat_335500;
/* Colours of four bytes, the first one 0, which replace the picture's first 16
 * and last 80. */
extern uint32_t dat_1fd130[256];
/* The landscape pictures' names, without their extensions. */
extern char dat_342dd8[256][8];

extern void sub_116086(void);
extern void sub_11686a(void);
extern void sub_1167f6(int x, int y);
extern void sub_1129b6(void);

void sub_116b3b(const uint8_t *data, uint8_t *palette, int size);
void sub_116bbf(const uint8_t *data, uint8_t *dst);

/* 0x1169c7: sets the mouse up: its rate and its range, 0 to 0x400 each way. The original
 * ends in a jump to the epilogue in 0x1160a9; ours orders the last stores
 * differently. */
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
    regs.w.cx = 0;
    regs.w.dx = 0x400;
    regs.w.ax = 8;
    int386(0x33, &regs, &regs);
    dat_3354e0 = 0;
    dat_3354e8 = 0;
    dat_3354dc = 0;
    dat_335500 = 0;
    dat_3354f4 = 0x200;
    dat_335504 = 0x200;
    dat_3354f0 = 0x200;
    dat_335508 = 0x200;
    sub_1167f6(0x200, 0x200);
}

/* 0x116a7f: sets a BIOS video mode. The original ends in a jump to the
 * epilogue in 0x116820. */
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
 * four bytes each. The original keeps the end of the colours in ECX across the
 * test, and counts the two copies from dat_1fd130 in bytes. */
void sub_116b3b(const uint8_t *data, uint8_t *palette, int size)
{
    const uint8_t *p;
    const uint8_t *end;
    int i;

    end = data + size;
    if (end[-0x301] != 12)
        return;
    for (p = end - 0x300; p != end; p += 3) {
        palette[0] = 0;
        palette[1] = p[0];
        palette[2] = p[1];
        palette[3] = p[2];
        palette += 4;
    }
    palette -= 0x400;
    if (dat_16f686.field_00 == 0) {
        for (i = 0; i < 16; i++)
            ((uint32_t *)palette)[i] = dat_1fd130[i];
        for (i = 176; i < 256; i++)
            ((uint32_t *)palette)[i] = dat_1fd130[i];
    }
}

/* 0x116bbf: unpacks a PCX file's run-length coded rows into dst. The original
 * ends in a jump to 0x1161dd, outside this unit. */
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
