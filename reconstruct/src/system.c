/* WRMS.EXE (Worms, Team17, 1995), code object, 0x1160a9-0x116d51. Shared tails
 * tie 0x1160a9-0x116bbf into one translation unit, another object than
 * main.c's (docs/units.md). It ends after 0x116bbf and by 0x116d51: the
 * routines from 0x116c1f are kept in it, as their data lies in its block,
 * which is not shown. 0x1161e6 saves and restores the flags around its cli
 * with asm.h's macros. */
/* wcc-flags: -zq -ox -s -5r -bt=dos */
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
    char signature[4];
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
extern char file_crc_error_fmt[];
/* "rb", the two messages and the packed files' mark. */
extern char file_mode_read[], file_missing_f01_fmt[], file_missing_f02_fmt[], file_packed_mark[];
/* "rb", "wb" and the messages. */
extern char file_missing_f00_fmt[], file_depack_too_small_fmt[], file_mode_write[], file_not_saved_fmt[];
extern char input_no_mouse_text[];

/* The timer interrupt's own: its count, and two accumulators in 1/65536 with
 * their increments. Set up before it is installed. volatile as the original's
 * accesses show (docs/bytematching.md, Rules). */
extern volatile uint32_t input_timer_count;
extern volatile uint32_t input_timer_frac, input_chain_frac, input_timer_step, input_chain_step;
/* The key buffers' read and write positions; the keyboard interrupt uses the
 * second buffer's, input_typed_read and input_typed_write. */
extern volatile int32_t input_typed_read, input_typed_write;
/* The first buffer's positions are volatile as the original's accesses show,
 * though no interrupt uses them (docs/bytematching.md, Rules). */
extern volatile int32_t input_remote_read, input_remote_write;
extern uint8_t input_remote_keys[16], input_typed_keys[16];
/* The timer interrupt installed, and the one it replaced. */
extern void (__interrupt __far *input_timer_handler)(void);
extern void (__interrupt __far *input_timer_old_handler)(void);
/* The keyboard interrupt installed, and the one it replaced. */
extern void (__interrupt __far *input_keyboard_handler)(void);
extern void (__interrupt __far *input_keyboard_old_handler)(void);
void input_set_timer_rate(int divisor);
/* By scan code (0x00 to 0x58), what the keyboard interrupt queues for a key
 * pressed. The interrupt indexes it with any code below 0x80, as the original
 * does, reading the variables that follow for the codes past 0x58. */
extern uint8_t input_scan_keys[89];

void __interrupt __far input_timer_isr(void);
void __interrupt __far input_keyboard_isr(void);
void input_flush_kbd_keys(void);
int file_unpack(const uint8_t *src, uint8_t *dst);
void input_mouse_set_pos(int x, int y);
void file_pcx_palette(const uint8_t *data, uint8_t *palette, int size);
void file_pcx_decode_rows(const uint8_t *data, uint8_t *dst);

/* 0x1160a9: reads a code of 1 to 4 bytes: bit 7 of the first goes to bit 31,
 * bits 5-6 count the further bytes, and the value is one more than stored. */
uint32_t file_unpack_read_count(const uint8_t **src)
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
uint32_t file_unpack_read_distance(const uint8_t **src)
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
uint32_t file_checksum(const uint8_t *p, int length)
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
int file_unpack(const uint8_t *src, uint8_t *dst)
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
        code = file_unpack_read_count(&src);
        if (code & 0x80000000) {
            from = out - file_unpack_read_distance(&src);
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
    sum = file_checksum(end - length, length);
    if (sum != crc) {
        rt_printf(file_crc_error_fmt, crc, sum);
        rt_exit(1);
    }
    return length;
}

/* 0x1161e6: sets timer 0 to a square wave of the divisor given, with
 * interrupts disabled and then as the caller had them. */
void input_set_timer_rate(int divisor)
{
    asm_pushf_cli();
    outp(0x43, 0x36);
    outp(0x40, divisor & 0xff);
    outp(0x40, (divisor >> 8) & 0xff);
    asm_popf();
}

/* 0x116210: the timer interrupt. Advances the tick counter by input_timer_step and
 * passes on to the old handler at the rate input_chain_step gives. */
void __interrupt __far input_timer_isr(void)
{
    input_timer_count++;
    input_timer_frac += input_timer_step;
    input_timer_ticks += input_timer_frac >> 16;
    input_timer_frac &= 0xffff;
    input_chain_frac += input_chain_step;
    if (input_chain_frac & 0xffff0000) {
        input_chain_frac &= 0xffff;
        _chain_intr(input_timer_old_handler);
    } else {
        asm_out_20(0x20);
    }
}

/* 0x11628d: installs the timer interrupt. */
void input_install_timer(void)
{
    input_timer_step = 0xb1c7;
    input_timer_frac = 0;
    input_chain_step = 0x4111;
    input_chain_frac = 0;
    input_timer_handler = input_timer_isr;
    input_timer_count = 0;
    input_timer_ticks = 0;
    input_timer_old_handler = _dos_getvect(8);
    _dos_setvect(8, input_timer_handler);
    input_set_timer_rate(0x40a2);
}

/* 0x11630c: takes it out again. */
void input_remove_timer(void)
{
    _dos_setvect(8, input_timer_old_handler);
    input_set_timer_rate(0);
}

/* 0x11632f: empties both key buffers. The original runs on into 0x116339. */
void input_flush_keys(void)
{
    input_remote_write = input_remote_read;
    input_flush_kbd_keys();
}

/* 0x116339: empties the second key buffer. */
void input_flush_kbd_keys(void)
{
    input_typed_read = 0;
    input_typed_write = input_typed_read;
}

/* 0x11634e: takes the next key of the first buffer, 0 if there is none. */
uint8_t input_get_key(void)
{
    uint8_t key;

    key = 0;
    if (input_remote_read != input_remote_write)
        key = input_remote_keys[input_remote_read++];
    input_remote_read &= 15;
    return key;
}

/* 0x116379: adds a key to the first buffer; when full the newest is lost. */
void input_put_key(uint8_t key)
{
    if (key != 0) {
        input_remote_keys[input_remote_write++] = key;
        input_remote_write &= 15;
        if (input_remote_write == input_remote_read)
            input_remote_write = (input_remote_write - 1) & 15;
    }
}

/* 0x1163b7: takes the next key of the second buffer, 0 if there is none. */
uint8_t input_get_kbd_key(void)
{
    uint8_t key;

    key = 0;
    if (input_typed_read != input_typed_write)
        key = input_typed_keys[input_typed_read++];
    input_typed_read &= 15;
    return key;
}

/* 0x1163e2: adds a key to the second buffer. */
void input_put_kbd_key(uint8_t key)
{
    if (key != 0) {
        input_typed_keys[input_typed_write++] = key;
        input_typed_write &= 15;
        if (input_typed_write == input_typed_read)
            input_typed_write = (input_typed_write - 1) & 15;
    }
}

/* 0x116420: the keyboard interrupt. Reads the scan code and acknowledges it,
 * and while replay_state is below 3 sets or clears the key's byte of input_keys_held,
 * queuing on a press the key's entry of input_scan_keys. The flags are saved with
 * pushfd ahead of the cli and restored at the end. */
void __interrupt __far input_keyboard_isr(void)
{
    int code, key;

    asm_pushf_cli();
    code = asm_kbd_read();
    if (replay_state < 3) {
        key = code & 0x7f;
        if (code >> 7) {
            input_keys_held[key] = 0;
        } else {
            input_keys_held[key] = 1;
            input_put_kbd_key(input_scan_keys[key]);
        }
    }
    asm_out_20(0x20);
    asm_popf();
}

/* 0x116485: installs the keyboard interrupt. Ours loads the handler's address
 * before the two stores of 0, the original after the call. */
void input_install_keyboard(void)
{
    int i;

    for (i = 0; i < 256; i++)
        input_keys_held[i] = 0;
    input_remote_write = 0;
    input_remote_read = 0;
    input_flush_kbd_keys();
    input_keyboard_handler = input_keyboard_isr;
    input_keyboard_old_handler = _dos_getvect(9);
    _dos_setvect(9, input_keyboard_handler);
}

/* 0x1164ee: takes it out again. */
void input_remove_keyboard(void)
{
    _dos_setvect(9, input_keyboard_old_handler);
}

/* 0x11650a: a file's length; exits if there is no such file. */
int file_length_or_exit(const char *name)
{
    FILE *file;
    int length;

    file = fopen(name, file_mode_read);
    if (file == NULL) {
        printf(file_missing_f01_fmt, name);
        exit(1);
    }
    fseek(file, 0, SEEK_END);
    length = ftell(file);
    fclose(file);
    return length;
}

/* 0x11655b: a file's length, 0 if there is no such file. */
int file_length(const char *name)
{
    FILE *file;
    int length;

    file = fopen(name, file_mode_read);
    if (file == NULL)
        return 0;
    fseek(file, 0, SEEK_END);
    length = ftell(file);
    fclose(file);
    return length;
}

/* 0x116590: whether a file can be opened. */
int file_can_open(const char *name)
{
    FILE *file;

    input_tick_save();
    file = fopen(name, file_mode_read);
    if (file == NULL) {
        input_tick_restore();
        return 0;
    }
    fclose(file);
    input_tick_restore();
    return 1;
}

/* 0x1165c5: the length a file has unpacked: its own, unless it starts with the
 * packed files' mark. */
int file_unpacked_length(const char *name)
{
    char mark[5];
    int length;
    FILE *file;

    length = file_length_or_exit(name);
    file = fopen(name, file_mode_read);
    if (file == NULL) {
        printf(file_missing_f02_fmt, name);
        exit(1);
    }
    fseek(file, 0, SEEK_SET);
    fread(mark, 4, 1, file);
    mark[4] = 0;
    if (stricmp(mark, file_packed_mark) == 0) {
        fseek(file, 8, SEEK_SET);
        fread(&length, 4, 1, file);
    }
    fclose(file);
    return length;
}

/* 0x11666b: loads a file, unpacking it if it is packed. What it returns is
 * fread's count of the one item asked for. */
int file_load(const char *name, void *dst)
{
    FILE *file;
    unsigned int unpacked;
    unsigned int length;

    input_tick_save();
    unpacked = file_unpacked_length(name);
    length = file_length_or_exit(name);
    if (unpacked == length) {
        file = fopen(name, file_mode_read);
        if (file == NULL) {
            printf(file_missing_f00_fmt, name);
            exit(1);
        }
        length = fread(dst, length, 1, file);
        fclose(file);
    } else {
        file = fopen(name, file_mode_read);
        if (file == NULL) {
            printf(file_missing_f00_fmt, name);
            exit(1);
        }
        if (length > sizeof(file_read_buffer)) {
            printf(file_depack_too_small_fmt, name);
            exit(1);
        }
        length = fread(file_read_buffer, length, 1, file);
        fclose(file);
        file_unpack(file_read_buffer, dst);
    }
    input_tick_restore();
    return length;
}

/* 0x116752: reads up to `length` bytes of a file as one item; 0 if there is no
 * such file. */
int file_load_raw(const char *name, void *dst, int length)
{
    FILE *file;
    int count;

    input_tick_save();
    file = fopen(name, file_mode_read);
    if (file == NULL) {
        input_tick_restore();
        return 0;
    }
    count = fread(dst, length, 1, file);
    fclose(file);
    input_tick_restore();
    return count;
}

/* 0x1167a4: writes a file; exits if it cannot be opened. */
int file_save(const char *name, const void *data, int length)
{
    int size;
    FILE *file;
    int count;

    size = length;
    file = fopen(name, file_mode_write);
    if (file == NULL) {
        printf(file_not_saved_fmt, name);
        exit(1);
    }
    count = fwrite(data, size, 1, file);
    fclose(file);
    return count;
}

/* 0x1167f6: puts the mouse pointer at (x, y). */
void input_mouse_set_pos(int x, int y)
{
    union REGS regs;

    regs.w.ax = 4;
    regs.w.cx = x;
    regs.w.dx = y;
    int386(0x33, &regs, &regs);
}

/* 0x116820: exits without a mouse driver. */
void input_mouse_require(void)
{
    union REGS regs;

    unsigned int present;

    regs.w.ax = 0;
    int386(0x33, &regs, &regs);
    present = regs.w.ax;
    if (present == 0) {
        gfx_set_bios_mode(3);
        printf(input_no_mouse_text);
        exit(2);
    }
}

/* 0x11686a: reads the mouse, then puts its pointer back in the middle, so that
 * the next reading is the movement. */
void input_mouse_poll(void)
{
    union REGS regs;
    int32_t value;

    regs.w.ax = 3;
    int386(0x33, &regs, &regs);
    value = input_mouse_x;
    input_mouse_prev_x = value;
    value = input_mouse_y;
    input_mouse_prev_y = value;
    value = input_mouse_left;
    input_mouse_left_prev = value;
    value = input_mouse_right;
    input_mouse_right_prev = value;
    input_mouse_x = regs.w.cx;
    input_mouse_y = regs.w.dx;
    input_mouse_left = regs.w.bx & 1;
    input_mouse_right = regs.w.bx & 2;
    input_mouse_set_pos(0x200, 0x200);
    input_mouse_prev_x = 0x200;
    input_mouse_prev_y = 0x200;
}

/* 0x11690c: waits for the vertical retrace. */
void gfx_wait_vretrace(void)
{
    while (!(inp(0x3da) & 8))
        ;
}

/* 0x11691b: unchains the video memory and clears it. */
void gfx_set_mode_x(void)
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
void gfx_flip_page(void)
{
    outpw(0x3d4, gfx_page_offset + 0x0c);
    gfx_page_offset = (gfx_page_offset + 0x4000) & 0xffff;
}

/* 0x1169c7: sets the mouse up: its rate and its range, 0 to 0x400 each way. */
void input_mouse_init(void)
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
    input_mouse_x = 0x200;
    input_mouse_prev_x = 0x200;
    input_mouse_y = 0x200;
    input_mouse_prev_y = 0x200;
    input_mouse_left = 0;
    input_mouse_left_prev = 0;
    input_mouse_right = 0;
    input_mouse_right_prev = 0;
    input_mouse_set_pos(0x200, 0x200);
}

/* 0x116a7f: sets a BIOS video mode. */
void gfx_set_bios_mode(int mode)
{
    union REGS regs;

    regs.h.ah = 0;
    regs.h.al = mode;
    int386(0x10, &regs, &regs);
}

/* 0x116aa0: switches between the two video modes gfx_planar_mode chooses, with the
 * screen faded out. */
void gfx_toggle_video_mode(void)
{
    int saved;

    saved = pal_fade_colours;
    input_tick_save();
    pal_fade_colours = 0x100;
    pal_fade_wait(0);
    gfx_planar_mode ^= 1;
    view_draw_bottom_panel();
    view_reset_power_wind_bars();
    view_draw_frame();
    gfx_video_mode_set = 0;
    gfx_present_buffer_set_mode();
    view_draw_frame();
    pal_fade_colours = 0x100;
    pal_fade_wait(255);
    pal_fade_colours = saved;
    input_mouse_init();
    input_mouse_poll();
    input_mouse_drop_motion();
    input_tick_restore();
}

/* 0x116b1e: the sum of the bytes. */
int file_byte_sum(const uint8_t *p, int length)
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
void file_pcx_palette(const uint8_t *data, uint8_t *palette, int size)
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
    if (file_pcx_state.keep_palette == 0) {
        for (i = 0; i < 0x40; i += 4)
            *(uint32_t *)(palette + i) = *(uint32_t *)&pal_fixed_colours[i];
        for (i = 0x2c0; i < 0x400; i += 4)
            *(uint32_t *)(palette + i) = *(uint32_t *)&pal_fixed_colours[i];
    }
}

/* 0x116bbf: unpacks a PCX file's run-length coded rows into dst. */
void file_pcx_decode_rows(const uint8_t *data, uint8_t *dst)
{
    int rows;
    int x;
    int count;
    uint8_t value;

    rows = file_pcx_state.rows;
    data += sizeof(pcx_t);
    while (rows-- > 0) {
        x = 0;
        while (x < file_pcx_state.bytes_per_line) {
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
 * left alone. Returns 1 either way. */
int file_pcx_decode_landscape(const uint8_t *data, uint8_t *dst, uint8_t *palette, int size)
{
    const pcx_t *head;
    int w;

    head = (const pcx_t *)data;
    w = head->bytes_per_line[0];
    w |= head->bytes_per_line[1] << 8;
    file_pcx_state.bytes_per_line = w;
    w = head->ymax[0];
    w |= head->ymax[1] << 8;
    file_pcx_state.rows = w;
    if (head->manufacturer == 10 && head->version == 5 && file_pcx_state.bytes_per_line == 960
        && file_pcx_state.rows == 399) {
        file_pcx_palette(data, palette, size);
        file_pcx_decode_rows(data, dst);
    }
    return 1;
}

/* 0x116c8f: the same for a picture of any size. It ends by jumping into
 * 0x116c1f. */
int file_pcx_decode(const uint8_t *data, uint8_t *dst, uint8_t *palette, int size)
{
    const pcx_t *head;
    int w;

    head = (const pcx_t *)data;
    w = head->bytes_per_line[0];
    w |= head->bytes_per_line[1] << 8;
    file_pcx_state.bytes_per_line = w;
    w = head->ymax[0];
    w |= head->ymax[1] << 8;
    file_pcx_state.rows = w;
    if (head->manufacturer == 10 && head->version == 5) {
        file_pcx_palette(data, palette, size);
        file_pcx_decode_rows(data, dst);
    }
    return 1;
}

/* 0x116cd4: lists up to 256 files matching `pattern`, their names without the
 * extension in landscape_names. file_list_count counts them, and reaches 257 if there
 * are more. */
void file_list_matching(const char *pattern)
{
    struct find_t found;
    char *name;
    char *p;
    char *end;
    int i;
    unsigned int error;

    name = landscape_names[0];
    p = name;
    end = p + sizeof(landscape_names);
    do
        *p++ = ' ';
    while (p != end);
    file_list_count = 0;
    error = _dos_findfirst(pattern, 0, &found);
    while (error == 0) {
        if (file_list_count++ >= 256)
            break;
        for (i = 0; i < 8 && found.name[i] != '.'; i++)
            name[i] = found.name[i];
        name += 8;
        error = _dos_findnext(&found);
    }
    _dos_findclose(&found);
}
